#include "inferenceworker.h"
#include "backgroundremover.h"
#include "imagepostprocessor.h"
#include "i18n.h"

#include <QtConcurrent/QtConcurrent>

InferenceWorker::InferenceWorker(QObject* parent)
    : QObject(parent),
      cache_(std::make_shared<ModelCache>())
{
    connect(&watcher_, &QFutureWatcher<InferenceResult>::finished,
            this, [this]() {
        // result() volta a lancar se a thread lancou uma excecao; a
        // propria thread de trabalho ja apanha tudo, por isso aqui
        // nunca deve falhar.
        emit finished(watcher_.result());
    });
}

bool InferenceWorker::isRunning() const
{
    return watcher_.isRunning();
}

void InferenceWorker::resetModel()
{
    QMutexLocker lock(&cache_->mutex);
    cache_->remover.reset();
    cache_->loadedPath.clear();
    ++cache_->epoch;
}

void InferenceWorker::cancel()
{
    // Marca o pedido de cancelamento na cache partilhada: se o modelo
    // ainda esta a carregar (sem instancia de BackgroundRemover),
    // o worker verifica esta flag depois de o carregar e aborta antes
    // de iniciar a inferencia.
    cache_->cancelRequested.store(true);
    std::shared_ptr<BackgroundRemover> remover;
    {
        QMutexLocker lock(&cache_->mutex);
        remover = cache_->remover;
    }
    if (remover) {
        remover->requestCancel();
    }
}

std::shared_ptr<BackgroundRemover> InferenceWorker::obtainRemover(
    const std::shared_ptr<ModelCache>& cache,
    const QString& modelPath,
    QString* errorMessage)
{
    if (errorMessage) errorMessage->clear();
    if (!cache) return nullptr;
    quint64 startEpoch = 0;
    {
        QMutexLocker lock(&cache->mutex);
        if (cache->remover && cache->loadedPath == modelPath)
            return cache->remover;
        startEpoch = cache->epoch;
    }

    // Carrega fora do lock: a GUI pode pedir resetModel() enquanto o
    // ONNX carrega (segundos) sem ficar bloqueada.
    std::shared_ptr<BackgroundRemover> loaded;
    try {
        loaded = std::make_shared<BackgroundRemover>(modelPath);
    } catch (const Ort::Exception& e) {
        if (errorMessage)
            *errorMessage = QString::fromUtf8(e.what());
        return nullptr;
    } catch (const std::exception& e) {
        if (errorMessage)
            *errorMessage = QString::fromUtf8(e.what());
        return nullptr;
    }

    {
        QMutexLocker lock(&cache->mutex);
        // Se o modelo foi trocado/apagado durante a carga, este
        // resultado ficou obsoleto: devolve-o para o job atual, mas
        // nao o instala na cache.
        if (cache->epoch != startEpoch)
            return loaded;
        if (cache->remover && cache->loadedPath == modelPath)
            return cache->remover;
        cache->remover = loaded;
        cache->loadedPath = modelPath;
    }
    return loaded;
}

void InferenceWorker::start(const QImage& image,
                            const QString& modelPath,
                            quint64 generation)
{
    // Mensagens traduzidas antes da thread: I18n le QSettings, que nao
    // deve ser usado fora da thread principal.
    const QString errModel = TR("model unavailable");
    const QString errOnnx = TR("ONNX error: ");
    const QString errGeneric = TR("Failure: ");
    const QString errUnknown = TR("Unknown error during inference.");
    const QString errCancelled = TR("Inference cancelled by user.");

    // Um novo pedido enquanto o anterior ainda esta a terminar nao pode
    // criar dois jobs em paralelo sobre a mesma cache.
    if (watcher_.isRunning()) return;

    // Limpa um eventual pedido de cancelamento anterior.
    cache_->cancelRequested.store(false);

    watcher_.setFuture(QtConcurrent::run(
        [cache = cache_, img = image, modelPath, generation,
         errModel, errOnnx, errGeneric, errUnknown, errCancelled]()
            -> InferenceResult {
            try {
                QString modelError;
                const std::shared_ptr<BackgroundRemover> remover =
                    InferenceWorker::obtainRemover(cache, modelPath,
                                                 &modelError);
                if (!remover) {
                    return { QImage(),
                             modelError.isEmpty()
                                 ? errModel
                                 : errModel + QStringLiteral(": ") + modelError,
                             generation };
                }
                // Se o utilizador cancelou durante o carregamento do
                // modelo, aborta antes de iniciar a inferencia. Nao
                // chamar requestCancel() aqui: envenenaria o modelo
                // recem-carregado (que fica em cache) para a proxima
                // inferencia.
                if (cache->cancelRequested.exchange(false)) {
                    return { QImage(), errCancelled, generation };
                }
                // A inferencia devolve a mascara alfa CRUA (sem efeitos).
                // A GUI aplica applyMaskEffects() no onRemoveFinished e
                // guarda a base para o live preview reaplicar os efeitos
                // quando as opcoes mudam. A geometria (crop/rotacao/
                // resize) so e aplicada no export.
                QImage result = remover->removeBackground(img);
                // Cancelamento pedido depois de Run() terminar mas antes
                // de o resultado ser entregue: descarta-o.
                if (cache->cancelRequested.exchange(false)) {
                    return { QImage(), errCancelled, generation };
                }
                return { result, QString(), generation };
            } catch (const Ort::Exception& e) {
                return { QImage(),
                         errOnnx + QString::fromUtf8(e.what()),
                         generation };
            } catch (const std::exception& e) {
                const QString msg = QString::fromUtf8(e.what());
                if (msg.contains("cancelada", Qt::CaseInsensitive)
                    || msg.contains("cancelled", Qt::CaseInsensitive)) {
                    return { QImage(), errCancelled, generation };
                }
                return { QImage(), errGeneric + msg, generation };
            } catch (...) {
                // Uma excecao desconhecida nao pode escapar do
                // QtConcurrent: result() voltaria a lancar na GUI.
                return { QImage(), errUnknown, generation };
            }
        }));
}
