#include "batchprocessor.h"
#include "backgroundremover.h"
#include "batchplan.h"
#include "i18n.h"
#include "imagepostprocessor.h"
#include <QDir>
#include <QFileInfo>
#include <QImage>
#include <QImageWriter>
#include <QImageReader>
#include <QMutex>
#include <chrono>
#include <iostream>
#include <utility>
#include <atomic>
#include <thread>
#include <vector>
#include <algorithm>

namespace {

// Thread auxiliar que transforma o pedido de cancelamento externo
// (flag atomica posta pelo handler de SIGINT) em requestCancel() na
// sessao ONNX, interrompendo a inferencia em curso em vez de esperar
// que a imagem atual acabe.
struct CancellerThread {
    std::atomic<bool> done{false};
    std::thread thread;

    CancellerThread() = default;
    CancellerThread(const CancellerThread&) = delete;
    CancellerThread& operator=(const CancellerThread&) = delete;

    ~CancellerThread()
    {
        done.store(true, std::memory_order_release);
        if (thread.joinable()) thread.join();
    }
};

} // namespace

BatchProcessor::BatchProcessor(ProcessingOptions options)
    : options_(std::move(options))
{}

bool BatchProcessor::processImageFile(
    const QString& inputPath,
    const QString& outputPath,
    const ProcessingOptions& options,
    const std::shared_ptr<BackgroundRemover>& remover,
    QString* errorMessage,
    const std::atomic<bool>* cancelFlag)
{
    if (errorMessage) errorMessage->clear();

    if (cancelFlag && cancelFlag->load()) {
        if (errorMessage) *errorMessage = I18n::tr("Cancelled by user");
        return false;
    }

    // Limite de dimensao antes de descodificar: ler apenas o cabecalho
    // evita alocar gigabytes por um ficheiro enorme/malicioso.
    if (options.maxImageMegapixels > 0) {
        const qint64 pixels = ImagePostProcessor::imagePixelCount(inputPath);
        const qint64 limitPixels =
            static_cast<qint64>(options.maxImageMegapixels) * 1000000LL;
        if (pixels > 0 && pixels > limitPixels) {
            if (errorMessage) {
                *errorMessage = I18n::tr(
                    "Image exceeds the size limit (%1 MP > %2 MP).")
                    .arg(QString::number(pixels / 1000000.0, 'f', 1))
                    .arg(options.maxImageMegapixels);
            }
            return false;
        }
    }

    const QImage img = ImagePostProcessor::loadImageExif(inputPath);
    if (img.isNull()) {
        QString err = I18n::tr("Failed to load the image");
        QString hint;
        if (!ImagePostProcessor::isFormatSupported(inputPath, &hint)
            && !hint.isEmpty()) {
            err += QStringLiteral(" (%1)").arg(hint);
        }
        if (errorMessage) *errorMessage = err;
        return false;
    }

    if (cancelFlag && cancelFlag->load()) {
        if (errorMessage) *errorMessage = I18n::tr("Cancelled by user");
        return false;
    }

    try {
        QImage cutout;
        if (options.useColorRemoval) {
            cutout = ImagePostProcessor::removeByColor(
                img, options.chromaKeyColor,
                options.chromaKeyTolerance,
                options.chromaKeyContiguous,
                options.chromaKeyPreservePixelArt,
                options.chromaDespill,
                options.chromaFeather);
        } else {
            if (!remover) {
                if (errorMessage)
                    *errorMessage = I18n::tr("model unavailable");
                return false;
            }
            cutout = remover->removeBackground(img);
        }
        if (cancelFlag && cancelFlag->load()) {
            if (errorMessage) *errorMessage = I18n::tr("Cancelled by user");
            return false;
        }
        // O original (img) e necessario para o fundo desfocado.
        const QImage processed =
            ImagePostProcessor::apply(cutout, options, img);
        QString saveError;
        if (!ImagePostProcessor::saveImage(
                processed, outputPath, options, inputPath, &saveError)) {
            if (errorMessage) {
                *errorMessage = I18n::tr("Failed to save the image")
                    + (saveError.isEmpty()
                           ? QString()
                           : QStringLiteral(": ") + saveError);
            }
            return false;
        }
        return true;
    } catch (const std::exception& e) {
        if (errorMessage) {
            *errorMessage = I18n::tr("Model failure: %1")
                .arg(QString::fromUtf8(e.what()));
        }
        return false;
    } catch (...) {
        if (errorMessage)
            *errorMessage = I18n::tr("Unknown model failure.");
        return false;
    }
}

BatchProcessor::Result BatchProcessor::processDirectory(
    const QString& inputDir,
    const QString& outputDir)
{
    Result result;
    QDir dir(inputDir);

    if (!dir.exists()) {
        std::cerr << I18n::tr("Input directory does not exist: ").toStdString()
                  << inputDir.toStdString() << std::endl;
        result.fatal = true;
        return result;
    }

    QDir outDir(outputDir);
    const QFileInfo outInfo(outputDir);
    if (outInfo.exists() && !outInfo.isDir()) {
        std::cerr << I18n::tr("Output path exists and is not a directory: ")
                         .toStdString()
                  << outputDir.toStdString() << std::endl;
        result.fatal = true;
        return result;
    }
    if (!outDir.exists() && !outDir.mkpath(".")) {
        std::cerr << I18n::tr("Could not create output directory: ").toStdString()
                  << outputDir.toStdString() << std::endl;
        result.fatal = true;
        return result;
    }

    // Formato de saida: o formato pedido decide tanto o codigo do
    // escritor como a extensao dos ficheiros. Antes o plano era criado
    // sem extensao, pelo que "-f jpg" gravava JPEG dentro de ficheiros
    // .png (nome e conteudo discordantes).
    const QString requested = options_.outputFormat.trimmed().toLower();
    QString writerFormat = QStringLiteral("png");
    QString extension = QStringLiteral("png");
    if (requested.isEmpty() || requested == "png") {
        writerFormat = QStringLiteral("png");
        extension = QStringLiteral("png");
    } else if (requested == "jpg" || requested == "jpeg") {
        writerFormat = QStringLiteral("jpeg");
        extension = QStringLiteral("jpg");
    } else if (requested == "webp") {
        writerFormat = QStringLiteral("webp");
        extension = QStringLiteral("webp");
    } else {
        std::cerr << I18n::tr("Invalid output format: ").toStdString()
                  << requested.toStdString() << ". "
                  << I18n::tr("Use png, jpg or webp.").toStdString()
                  << std::endl;
        result.fatal = true;
        return result;
    }

    // O plugin de escrita tem de existir neste build (o WebP e opcional
    // no Qt): sem esta verificacao o erro apareceria, imagem a imagem,
    // como "Falha ao salvar a imagem".
    if (!QImageWriter::supportedImageFormats().contains(
            writerFormat.toUtf8())) {
        std::cerr << I18n::tr("This build does not support the requested format: ")
                         .toStdString()
                  << requested.toStdString() << " ("
                  << writerFormat.toStdString() << ")" << std::endl;
        result.fatal = true;
        return result;
    }

    // Filtragem de imagens e atribuicao de nomes de saida agora
    // compartilhados com a GUI via BatchPlan (antes duplicado aqui
    // e em MainWindow::processBatch). A filtragem e case-insensitive,
    // portanto "foto.JPG" tambem e processado.
    const QList<BatchPlan::Entry> plan =
        BatchPlan::build(dir, outDir, extension);
    if (plan.isEmpty()) {
        std::cout << I18n::tr("No images found in: ").toStdString()
                  << inputDir.toStdString() << std::endl;
        return result;
    }

    result.total = plan.size();
    std::cout << I18n::tr("Processing ").toStdString()
              << plan.size()
              << I18n::tr(" images...").toStdString() << std::endl;

    // O idioma e detetado uma unica vez (cache estatico): garantir que
    // a leitura do QSettings acontece na thread principal e nao numa
    // das threads de trabalho.
    (void)I18n::lang();

    try {
        // Carrega o modelo uma vez (deteta falhas fatais antes de
        // processar), exceto no modo Chroma Key que nao usa ONNX. A
        // sessao e reutilizada por todas as imagens: evita re-hashear o
        // modelo e recarrega-lo a cada ficheiro.
        std::shared_ptr<BackgroundRemover> modelCheck;
        if (!options_.useColorRemoval) {
            modelCheck = BackgroundRemover::get(options_.modelPath);
        }

        // Limite superior de workers: evita criar milhares de threads
        // com -j 10000 (cada uma com ativacoes ONNX em memoria). Cada
        // sessao ONNX usa ate hwThreads threads intra-operativas, por
        // isso limitamos a concorrencia a hwThreads para nao exceder
        // as CPUs disponiveis (sobrescricao 2x tornava lotes mais lentos).
        const int hwThreads = std::max(
            1, static_cast<int>(std::thread::hardware_concurrency()));
        const int concurrency = std::clamp(
            options_.maxConcurrentImages, 1,
            std::min<int>(static_cast<int>(plan.size()), hwThreads));
        QMutex resultMutex;
        QMutex coutMutex;

        // Pool fixo de threads: antes era criado um std::async (e uma
        // thread do sistema) por imagem, o que esgota os recursos em
        // lotes grandes. As threads vao buscar o proximo indice a um
        // contador atomico.
        std::atomic<int> nextIndex{0};

        // Cancelamento coopera com a inferencia em curso: o handler de
        // SIGINT so marca a flag; esta thread chama requestCancel() na
        // sessao ONNX para terminar o Run() atual.
        CancellerThread canceller;
        if (modelCheck && cancelFlag_) {
            canceller.thread = std::thread([&canceller, this, &modelCheck]() {
                while (!canceller.done.load(std::memory_order_acquire)) {
                    if (cancelFlag_->load())
                        modelCheck->requestCancel();
                    std::this_thread::sleep_for(
                        std::chrono::milliseconds(20));
                }
            });
        }

        const auto processEntry = [&](const BatchPlan::Entry& entry, int idx) {
            const QString file = QFileInfo(entry.inputPath).fileName();
            const QString outName = QFileInfo(entry.outputPath).fileName();
            QString err;
            const bool ok = processImageFile(
                entry.inputPath, entry.outputPath, options_, modelCheck,
                &err, cancelFlag_);
            if (!ok) {
                // Cancelado a meio: nao conta como erro desta imagem; o
                // bloco pos-workers contabiliza todas as nao processadas.
                if (cancelFlag_ && cancelFlag_->load()) return;
                QMutexLocker lock(&resultMutex);
                result.errors++;
                result.errorMessages.append(
                    "[ERRO] " + file + ": " + err);
                QMutexLocker clog(&coutMutex);
                std::cerr << "[ERRO] " << file.toStdString() << ": "
                          << err.toStdString() << std::endl;
                return;
            }
            QMutexLocker lock(&resultMutex);
            result.ok++;
            QMutexLocker clog(&coutMutex);
            std::cout << "[" << (idx + 1) << "/" << result.total << "] "
                      << file.toStdString() << " -> "
                      << outName.toStdString() << std::endl;
        };

        const int workerCount = std::min<int>(concurrency, plan.size());
        std::vector<std::thread> workers;
        workers.reserve(workerCount);
        for (int w = 0; w < workerCount; ++w) {
            workers.emplace_back([&]() {
                for (;;) {
                    // Verifica o pedido de cancelamento externo (SIGINT)
                    // antes de iniciar a proxima imagem.
                    if (cancelFlag_ && cancelFlag_->load()) break;
                    const int idx = nextIndex.fetch_add(1);
                    if (idx >= plan.size()) break;
                    processEntry(plan[idx], idx);
                }
            });
        }
        for (auto& worker : workers) {
            worker.join();
        }

        // Se houve cancelamento externo, conta as imagens nao processadas
        // como erros e marca o resultado como cancelado (nao fatal).
        if (cancelFlag_ && cancelFlag_->load()) {
            const int processed = result.ok + result.errors;
            if (processed < result.total) {
                result.errors += result.total - processed;
                result.cancelled = true;
            }
        }
    } catch (const std::exception& e) {
        result.fatal = true;
        const QString msg = I18n::tr("Model failure: %1")
            .arg(QString::fromUtf8(e.what()));
        result.errorMessages.append(msg);
        std::cerr << msg.toStdString() << std::endl;
        // As imagens ainda nao processadas tambem contam como erro,
        // sem apagar o que ja foi feito com sucesso.
        const int processed = result.ok + result.errors;
        if (processed < result.total)
            result.errors += result.total - processed;
    } catch (...) {
        result.fatal = true;
        const QString msg = I18n::tr("Unknown model failure.");
        result.errorMessages.append(msg);
        std::cerr << msg.toStdString() << std::endl;
        const int processed = result.ok + result.errors;
        if (processed < result.total)
            result.errors += result.total - processed;
    }

    return result;
}

BatchProcessor::Result BatchProcessor::processFile(
    const QString& inputPath,
    const QString& outputPath)
{
    Result result;
    result.total = 1;

    const QFileInfo inputInfo(inputPath);
    if (!inputInfo.exists() || !inputInfo.isFile()) {
        std::cerr << I18n::tr("Input file does not exist: ").toStdString()
                  << inputPath.toStdString() << std::endl;
        result.fatal = true;
        return result;
    }

    const QString requested = options_.outputFormat.trimmed().toLower();
    QString writerFormat;
    if (requested.isEmpty() || requested == "png") {
        writerFormat = QStringLiteral("png");
    } else if (requested == "jpg" || requested == "jpeg") {
        writerFormat = QStringLiteral("jpeg");
    } else if (requested == "webp") {
        writerFormat = QStringLiteral("webp");
    } else {
        std::cerr << I18n::tr("Invalid output format: ").toStdString()
                  << requested.toStdString() << ". "
                  << I18n::tr("Use png, jpg or webp.").toStdString()
                  << std::endl;
        result.fatal = true;
        return result;
    }
    if (!QImageWriter::supportedImageFormats().contains(
            writerFormat.toUtf8())) {
        std::cerr << I18n::tr("This build does not support the requested format: ").toStdString()
                  << requested.toStdString() << std::endl;
        result.fatal = true;
        return result;
    }

    const QFileInfo outputInfo(outputPath);
    const QString outputDir = outputInfo.absolutePath();
    if (!QDir(outputDir).exists() && !QDir(outputDir).mkpath(".")) {
        std::cerr << I18n::tr("Could not create output directory: ").toStdString()
                  << outputDir.toStdString() << std::endl;
        result.fatal = true;
        return result;
    }

    if (cancelFlag_ && cancelFlag_->load()) {
        result.cancelled = true;
        result.errors = 1;
        return result;
    }

    try {
        std::shared_ptr<BackgroundRemover> remover;
        if (!options_.useColorRemoval)
            remover = BackgroundRemover::get(options_.modelPath);

        // Tambem no ficheiro unico o SIGINT interrompe a inferencia em
        // curso (o handler apenas marca cancelFlag_).
        CancellerThread canceller;
        if (remover && cancelFlag_) {
            canceller.thread = std::thread([&canceller, this, &remover]() {
                while (!canceller.done.load(std::memory_order_acquire)) {
                    if (cancelFlag_->load())
                        remover->requestCancel();
                    std::this_thread::sleep_for(
                        std::chrono::milliseconds(20));
                }
            });
        }

        QString error;
        const bool ok = processImageFile(
            inputPath, outputPath, options_, remover, &error, cancelFlag_);
        canceller.done.store(true, std::memory_order_release);
        if (canceller.thread.joinable()) canceller.thread.join();
        if (!ok) {
            if (cancelFlag_ && cancelFlag_->load()) {
                result.cancelled = true;
                result.errors = 1;
                return result;
            }
            result.errors = 1;
            result.errorMessages.append(error);
            std::cerr << error.toStdString() << std::endl;
            return result;
        }

        result.ok = 1;
        std::cout << inputInfo.fileName().toStdString() << " -> "
                  << outputInfo.fileName().toStdString() << std::endl;
    } catch (const std::exception& e) {
        result.errors = 1;
        const QString message = I18n::tr("Model failure: %1")
            .arg(QString::fromUtf8(e.what()));
        result.errorMessages.append(message);
        std::cerr << message.toStdString() << std::endl;
    } catch (...) {
        result.errors = 1;
        const QString message = I18n::tr("Unknown model failure.");
        result.errorMessages.append(message);
        std::cerr << message.toStdString() << std::endl;
    }

    return result;
}
