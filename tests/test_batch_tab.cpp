// Teste do controlador da aba Lote: resumo "ready" com preflight sem
// escrita, progresso dentro da propia aba, resultados persistentes apos
// o fim e reset de busy/progress em retornos precoces (modelo em falta,
// pasta invalida). O modo Cor nao usa ONNX, pelo que o lote corre de
// verdade com imagens pequenas. Corre com ctest (batch_tab_test).
#include <QApplication>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QTimer>
#include <QWidget>
#include <cstdio>
#include <memory>

#include "batchtabcontroller.h"
#include "inferenceworker.h" // ModelCache

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static void spin()
{
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}

static bool writeImage(const QString& path, const QColor& color)
{
    QImage img(32, 24, QImage::Format_RGB32);
    img.fill(color);
    return img.save(path, "PNG");
}

int main(int argc, char* argv[])
{
    // Isolar as definicoes como no teste da GUI.
    QTemporaryDir settingsDir;
    if (!settingsDir.isValid()) {
        std::printf("FALHOU: sem diretorio temporario de settings\n");
        return 1;
    }
    qputenv("XDG_CONFIG_HOME", settingsDir.path().toUtf8());
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope,
                       settingsDir.path());
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                       settingsDir.path());

    QApplication app(argc, argv);
    app.setOrganizationName("aletheia");
    app.setApplicationName("aletheia-batch-tab-test");
    qputenv("ALETHEIA_NO_UPDATE_CHECK", "1");
    qputenv("ALETHEIA_LANG", "en");

    QTemporaryDir tmp;
    if (!tmp.isValid()) {
        std::printf("FALHOU: sem diretorio temporario\n");
        return 1;
    }
    const QString inDir = tmp.path() + "/in";
    const QString outDir = tmp.path() + "/out";
    QDir().mkpath(inDir);
    QDir().mkpath(outDir);
    CHECK(writeImage(inDir + "/a.png", QColor(255, 0, 255)),
          "imagem a.png criada");
    CHECK(writeImage(inDir + "/b.png", QColor(0, 255, 0)),
          "imagem b.png criada");
    {
        QFile f(inDir + "/notes.txt");
        CHECK(f.open(QIODevice::WriteOnly) && f.write("texto") > 0,
              "ficheiro de texto (nao imagem) criado");
    }

    // Guarda para fechar caixas modais (avisos de pasta/modelo).
    QTimer modalGuard;
    QObject::connect(&modalGuard, &QTimer::timeout, []() {
        if (QWidget* modal = QApplication::activeModalWidget())
            modal->close();
    });
    modalGuard.start(100);

    QPlainTextEdit log;
    auto modelCache = std::make_shared<ModelCache>();
    QString capturedOutputDir;
    QString extension = QStringLiteral("png");
    bool colorMode = true;
    QString modelPath; // vazia no modo cor

    BatchTabController::Config config;
    config.log = &log;
    config.modelCache = modelCache;
    config.optionsProvider = [&]() {
        ProcessingOptions o;
        o.useColorRemoval = colorMode;
        o.modelPath = modelPath;
        o.chromaKeyColor = QColor(255, 0, 255);
        o.chromaKeyTolerance = 0;
        o.chromaKeyPreservePixelArt = true;
        return o;
    };
    config.outputExtensionProvider = [&]() { return extension; };
    config.outputFormatHasAlpha = [&]() { return extension == "png"; };
    config.outputFolderOpener = [&](const QString& dir) {
        capturedOutputDir = dir;
    };

    BatchTabController controller;
    controller.init(config);
    QWidget* tab = controller.createTab();
    tab->resize(900, 600);
    tab->show();
    spin();

    auto* ready = tab->findChild<QLabel*>("batchReadySummary");
    auto* progress = tab->findChild<QProgressBar*>("batchProgress");
    auto* currentFile = tab->findChild<QLabel*>("batchCurrentFile");
    auto* counts = tab->findChild<QLabel*>("batchCounts");
    auto* openOutput = tab->findChild<QPushButton*>("batchOpenOutput");
    auto* input = tab->findChild<QLineEdit*>("batchInput");
    auto* output = tab->findChild<QLineEdit*>("batchOutput");
    auto* processBtn = tab->findChild<QPushButton*>("processBatchButton");
    CHECK(ready && progress && currentFile && counts && openOutput,
          "cartoes do lote existem (ready/progress/current/counts/open)");
    CHECK(input && output && processBtn, "campos e botao do lote existem");
    CHECK(progress && tab->isAncestorOf(progress),
          "progresso do lote vive dentro da aba Lote");
    CHECK(progress && !progress->isVisible(),
          "progresso escondido antes de correr");
    CHECK(openOutput && !openOutput->isEnabled(),
          "abrir pasta de saida desativado antes de qualquer resultado");

    QList<bool> busySignals;
    QObject::connect(&controller, &BatchTabController::busyChanged,
                     &controller, [&](bool busy) { busySignals.append(busy); });

    // ---- Resumo ready: 2 imagens + formato, sem escrever nada ----
    input->setText(inDir);
    output->setText(outDir);
    spin();
    CHECK(ready && ready->text().contains("2 image(s)")
              && ready->text().contains("PNG")
              && ready->text().contains("Color"),
          "resumo ready conta 2 imagens, formato PNG e metodo Cor");
    extension = QStringLiteral("jpg");
    controller.notifyOptionsChanged();
    spin();
    CHECK(ready && ready->text().contains("JPG"),
          "resumo ready atualiza com a mundanca de formato");
    extension = QStringLiteral("png");
    controller.notifyOptionsChanged();
    spin();

    // ---- Corrida real em modo Cor (sem ONNX) ----
    int finishedOk = -1, finishedErrors = -1;
    QEventLoop loop;
    QObject::connect(&controller, &BatchTabController::finished,
                     &controller, [&](int ok, int errors) {
        finishedOk = ok;
        finishedErrors = errors;
        loop.quit();
    });
    QTimer::singleShot(60000, &loop, &QEventLoop::quit);
    controller.processBatch();
    spin();
    CHECK(controller.isRunning() && progress && progress->isVisible(),
          "durante o lote o progresso fica visivel na aba");
    CHECK(currentFile && currentFile->text().endsWith(".png"),
          "ficheiro corrente mostrado durante o lote");
    loop.exec();
    spin();

    CHECK(!controller.isRunning(), "lote terminou");
    CHECK(finishedOk == 2 && finishedErrors == 0,
          "lote em modo Cor processou as 2 imagens sem erros");
    CHECK(QFile::exists(outDir + "/a_rembg.png")
              && QFile::exists(outDir + "/b_rembg.png"),
          "ficheiros de saida existem");
    CHECK(counts && counts->text().contains("2/2")
              && counts->text().contains("2 OK")
              && counts->text().contains("0 failed"),
          "contagens de sucesso ficam persistentes apos o fim");
    CHECK(progress && !progress->isVisible(),
          "barra de progresso esconde-se no fim do lote");
    CHECK(ready && ready->text().contains("2 image(s)"),
          "resumo ready e mantido apos o lote");
    CHECK(openOutput && openOutput->isEnabled(),
          "abrir pasta de saida fica ativo porque a pasta existe");
    openOutput->click();
    spin();
    CHECK(capturedOutputDir == outDir,
          "opener injetado recebeu a pasta de saida sem abrir janela");
    CHECK(busySignals.size() >= 2 && busySignals.first() == true
              && busySignals.last() == false,
          "busyChanged(true) no inicio e busyChanged(false) no fim");

    // ---- Modelo em falta: retorno precoce nao pode deixar busy/progress ----
    {
        colorMode = false;
        modelPath = tmp.path() + "/modelo_inexistente.onnx";
        BatchTabController c2;
        c2.init(config);
        QWidget* tab2 = c2.createTab();
        tab2->show();
        spin();
        auto* in2 = tab2->findChild<QLineEdit*>("batchInput");
        auto* out2 = tab2->findChild<QLineEdit*>("batchOutput");
        auto* prog2 = tab2->findChild<QProgressBar*>("batchProgress");
        auto* open2 = tab2->findChild<QPushButton*>("batchOpenOutput");
        in2->setText(inDir);
        out2->setText(outDir);
        spin();
        QList<bool> busy2;
        QObject::connect(&c2, &BatchTabController::busyChanged,
                         &c2, [&](bool b) { busy2.append(b); });
        c2.processBatch();
        spin();
        CHECK(!c2.isRunning(), "modelo em falta: lote nao fica a correr");
        CHECK(prog2 && !prog2->isVisible(),
              "modelo em falta: progresso nao fica visivel");
        CHECK(busy2.isEmpty() || busy2.last() == false,
              "modelo em falta: busy e reposto (nunca fica preso em true)");
        CHECK(open2 && !open2->isEnabled(),
              "modelo em falta: abrir pasta de saida nao fica ativo");
        tab2->deleteLater();
    }

    // ---- Pasta de entrada invalida: mesmo reset ----
    {
        BatchTabController c3;
        c3.init(config);
        QWidget* tab3 = c3.createTab();
        tab3->show();
        spin();
        auto* in3 = tab3->findChild<QLineEdit*>("batchInput");
        auto* prog3 = tab3->findChild<QProgressBar*>("batchProgress");
        auto* open3 = tab3->findChild<QPushButton*>("batchOpenOutput");
        in3->setText(tmp.path() + "/pasta_que_nao_existe");
        spin();
        QList<bool> busy3;
        QObject::connect(&c3, &BatchTabController::busyChanged,
                         &c3, [&](bool b) { busy3.append(b); });
        c3.processBatch();
        spin();
        CHECK(!c3.isRunning(), "pasta invalida: lote nao fica a correr");
        CHECK(prog3 && !prog3->isVisible(),
              "pasta invalida: progresso nao fica visivel");
        CHECK(busy3.isEmpty() || busy3.last() == false,
              "pasta invalida: busy e reposto");
        CHECK(open3 && !open3->isEnabled(),
              "pasta invalida: abrir pasta de saida nao fica ativo");
        tab3->deleteLater();
    }

    modalGuard.stop();
    tab->deleteLater();

    if (failures == 0)
        std::printf("\nTODOS OS TESTES DO LOTE (ABA) PASSARAM\n");
    else
        std::printf("\n%d TESTE(S) DO LOTE FALHARAM\n", failures);
    return failures == 0 ? 0 : 1;
}
