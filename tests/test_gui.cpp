// Teste de fumo da interface: constroi a janela real com o backend
// offscreen do Qt, abre imagens, verifica controlos/atalhos e corre uma
// inferencia completa quando u2netp.onnx esta disponivel.
//
// Corre com ctest (gui_test_pt/gui_test_en). O modelo e opcional: sem
// ele, o caso de inferencia valida a recuperacao da UI depois do erro.
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QEventLoop>
#include <QFileInfo>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QPixmap>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <QWidget>
#include <cstdio>

#include "mainwindow.h"
#include "maskeditcanvas.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static void spin()
{
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}

static QPushButton* zoomButton(MainWindow& window, const QString& text)
{
    const QList<QPushButton*> buttons =
        window.findChildren<QPushButton*>("zoomButton");
    for (QPushButton* button : buttons) {
        if (button->text() == text) return button;
    }
    return nullptr;
}

int main(int argc, char* argv[])
{
    // Preferencias isoladas num diretorio temporario: o teste nao pode
    // alterar a geometria/modelo/idioma da instalacao do utilizador.
    // XDG_CONFIG_HOME cobre o Linux; setPath cobre os outros sistemas.
    QTemporaryDir tmp;
    if (!tmp.isValid()) {
        std::printf("FALHOU: nao foi possivel criar o diretorio temporario\n");
        return 1;
    }
    qputenv("XDG_CONFIG_HOME", tmp.path().toUtf8());

    // O QSettings usa o formato NATIVO: ficheiro .conf no Linux,
    // REGISTO no Windows e plist no macOS. O setDefaultFormat() nao
    // afeta o construtor QSettings(org, app), por isso o caminho do
    // formato nativo tambem tem de ser isolado - caso contrario o
    // teste escreve nas definicoes reais do utilizador e herda valores
    // de execucoes anteriores (foi assim que a pasta de saida do lote
    // falhou em macOS e Windows).
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope,
                       tmp.path());
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                       tmp.path());
    {
        // No Windows o caminho do registo nao pode ser mudado: limpa-
        // se o que estiver la antes de comecar.
        QSettings native(QSettings::NativeFormat, QSettings::UserScope,
                         "aletheia", "aletheia");
        native.clear();
    }

    QApplication app(argc, argv);
    app.setOrganizationName("aletheia");
    app.setApplicationName("aletheia-gui-test");

    // Nunca consultar a rede durante os testes.
    qputenv("ALETHEIA_NO_UPDATE_CHECK", "1");

    const bool english = qgetenv("ALETHEIA_LANG") == "en";
    const QString modelArg =
        argc > 1 ? QString::fromLocal8Bit(argv[1]) : QString();
    const bool hasModel =
        !modelArg.isEmpty() && QFileInfo::exists(modelArg);

    const QString firstPath = tmp.filePath("gui_test_first.png");
    const QString secondPath = tmp.filePath("gui_test_second.png");
    QImage first(160, 100, QImage::Format_ARGB32_Premultiplied);
    first.fill(QColor(180, 40, 40));
    QImage second(80, 60, QImage::Format_ARGB32_Premultiplied);
    second.fill(QColor(30, 120, 200));
    CHECK(first.save(firstPath), "imagem de teste 1 criada");
    CHECK(second.save(secondPath), "imagem de teste 2 criada");

    // Comecar de uma janela limpa: sem isto, as definicoes guardadas
    // (de uma execucao anterior ou de outro teste) alteram o
    // comportamento por omissao da interface.
    {
        QSettings appSettings("aletheia", "aletheia");
        appSettings.clear();
    }

    MainWindow window(nullptr, hasModel ? modelArg : QString());
    window.resize(1100, 720);
    window.show();
    spin();

    // ---- 1. Estrutura principal e estado vazio ----
    auto* tabs = window.findChild<QTabWidget*>("mainTabs");
    auto* stack = window.findChild<QStackedWidget*>("workspaceStack");
    auto* dropZone = window.findChild<QWidget*>("dropZone");
    CHECK(tabs != nullptr, "aba principal existe");
    CHECK(tabs && tabs->count() == 4, "quatro abas: Editor, Lote, Modelos, Ajuda");
    CHECK(stack != nullptr, "stack da area de trabalho existe");
    CHECK(stack && stack->currentIndex() == 0,
          "sem imagem, o estado vazio e mostrado");
    CHECK(dropZone != nullptr, "cartao de arrastar/soltar existe");
    CHECK(window.windowTitle().startsWith("Aletheia"),
          "titulo da janela contem Aletheia");
    // Menu Ficheiro com Abrir recente existe.
    {
        auto* fileMenu = window.menuBar()->actions().isEmpty()
            ? nullptr
            : window.menuBar()->actions().first()->menu();
        CHECK(fileMenu != nullptr, "menu Ficheiro existe");
        bool hasRecent = false;
        if (fileMenu) {
            for (QAction* a : fileMenu->actions()) {
                if (a->menu() && a->menu()->title().contains(
                        english ? "recent" : "recente", Qt::CaseInsensitive)) {
                    hasRecent = true;
                    break;
                }
            }
        }
        CHECK(hasRecent, "menu Abrir recente existe");
    }

    // ---- 2. Idioma e seletor ----
    // PT e EN estao sempre presentes; ES aparece quando o dicionario
    // espanhol esta embutido (como no binario de producao).
    auto* lang = window.findChild<QComboBox*>("langCombo");
    CHECK(lang && (lang->count() == 2 || lang->count() == 3),
          "seletor de idioma tem PT e EN (e ES quando ha dicionario)");
    CHECK(lang && lang->currentIndex() == (english ? 1 : 0),
          "idioma inicial segue ALETHEIA_LANG");
    CHECK(tabs && tabs->tabText(1) == (english ? "Batch" : "Lote"),
          "aba Lote traduzida");
    CHECK(tabs && tabs->tabText(3) == (english ? "Help" : "Ajuda"),
          "aba Ajuda traduzida");

    // ---- 3. Formato de saida ----
    auto* format = window.findChild<QComboBox*>("saveFormatCombo");
    CHECK(format && format->count() == 3, "formatos PNG, JPEG e WebP");
    CHECK(format && format->currentIndex() == 0, "PNG e o formato inicial");
    if (format) {
        format->setCurrentIndex(1);
        spin();
        CHECK(format->currentText().contains("JPEG"),
              "selecao de JPEG atualiza a combo");
        format->setCurrentIndex(0);
    }

    // ---- 4. Abrir imagem ----
    auto* imageName = window.findChild<QLabel*>("imageName");
    auto* original = window.findChild<QLabel*>("originalPreview");
    auto* canvas = window.findChild<MaskEditCanvas*>("resultCanvas");
    CHECK(imageName && original && canvas,
          "preview original e canvas do resultado existem");
    window.openPath(firstPath);
    spin();
    // O nome inclui o tamanho do ficheiro: "foto.png  (1.2 MB)".
    CHECK(imageName
              && imageName->text().startsWith(QFileInfo(firstPath).fileName()),
          "nome da imagem aberta aparece na barra");
    // O titulo da janela passa a incluir o nome do ficheiro.
    CHECK(window.windowTitle().contains(QFileInfo(firstPath).fileName()),
          "titulo da janela mostra o ficheiro aberto");
    // O ficheiro aparece no menu de recentes.
    {
        bool inRecent = false;
        for (QAction* ma : window.menuBar()->actions()) {
            if (!ma->menu()) continue;
            for (QAction* a : ma->menu()->actions()) {
                if (a->menu()) {
                    for (QAction* ra : a->menu()->actions()) {
                        if (ra->data().toString() == firstPath) {
                            inRecent = true;
                            break;
                        }
                    }
                }
            }
        }
        CHECK(inRecent, "ficheiro aberto aparece no menu Abrir recente");
    }
    CHECK(stack && stack->currentIndex() == 1,
          "abrir imagem troca o estado vazio pela area de edicao");
    auto* status = window.findChild<QLabel*>("imageStatusLabel");
    CHECK(status && status->text().contains("160")
              && status->text().contains("100"),
          "rodape mostra as dimensoes da imagem");
    if (original) {
        const QPixmap preview = original->pixmap();
        CHECK(!preview.isNull(), "preview original recebeu a imagem");
    }
    CHECK(canvas && canvas->getEditedImage().isNull(),
          "resultado antigo e limpo ao abrir imagem");

    // ---- 5. Trocar de imagem nao reutiliza o resultado anterior ----
    window.openPath(secondPath);
    spin();
    CHECK(imageName
              && imageName->text().startsWith(QFileInfo(secondPath).fileName()),
          "segunda imagem substitui a primeira");
    CHECK(canvas && canvas->getEditedImage().isNull(),
          "canvas continua vazio depois da troca");

    // ---- 6. Comparacao antes/depois ----
    auto* compare = window.findChild<QPushButton*>("viewModeActive");
    CHECK(compare != nullptr, "botao Comparar existe");
    if (compare && canvas) {
        compare->click();
        spin();
        CHECK(canvas->compareEnabled(), "modo Comparar ativa no canvas");
        compare->click();
        spin();
        CHECK(!canvas->compareEnabled(), "modo Comparar desativa no canvas");
    }

    // ---- 7. Zoom ----
    auto* zoomLabel = window.findChild<QLabel*>("zoomLabel");
    auto* fit = window.findChild<QPushButton*>("fitButton");
    QPushButton* zoomIn = zoomButton(window, "+");
    QPushButton* zoomOut = zoomButton(window, QString::fromUtf8("\u2212"));
    CHECK(zoomLabel && fit && zoomIn && zoomOut,
          "controlos de zoom existem");
    if (zoomLabel && fit && zoomIn && zoomOut) {
        zoomIn->click();
        spin();
        CHECK(zoomLabel->text() == "125%", "zoom + chega a 125%");
        fit->click();
        spin();
        CHECK(zoomLabel->text() == "100%", "Ajustar repoe 100%");
        zoomOut->click();
        spin();
        CHECK(zoomLabel->text() == "75%", "zoom - desce para 75%");
        fit->click();
    }

    // ---- 8. Modelo selecionado ----
    auto* modelCombo = window.findChild<QComboBox*>("modelCombo");
    auto* modelPath = window.findChild<QLineEdit*>("modelPath");
    CHECK(modelCombo && modelCombo->count() >= 1,
          "combo de modelos tem pelo menos a opcao personalizada");
    if (hasModel) {
        CHECK(modelPath && modelPath->text() == modelArg,
              "modelo indicado por argumento fica selecionado");
    } else {
        std::printf("SKIP: u2netp.onnx ausente; inferencia valida so o erro\n");
    }

    // ---- 9. Inferencia e estado ocupado ----
    auto* open = window.findChild<QPushButton*>("openButton");
    auto* remove = window.findChild<QPushButton*>("primaryAction");
    auto* progress = window.findChild<QProgressBar*>("progressBar");
    auto* batch = window.findChild<QPushButton*>("processBatchButton");
    auto* log = window.findChild<QPlainTextEdit*>("logEdit");
    CHECK(open && remove && progress && batch && log,
          "controlos de processamento existem");
    if (open && remove && progress && batch && log && canvas) {
        // O sinal e o guard da caixa modal sao ligados ANTES de pedir a
        // inferencia: sem modelo, a falha acontece de imediato (dentro
        // do proprio slot) e o dialogo modal bloqueia o teste.
        bool finished = false;
        QEventLoop loop;
        QObject::connect(&window, &MainWindow::jobFinished, &loop,
                         [&finished, &loop]() {
            finished = true;
            loop.quit();
        });
        QTimer modalGuard;
        QObject::connect(&modalGuard, &QTimer::timeout, []() {
            if (QWidget* modal = QApplication::activeModalWidget())
                modal->close();
        });
        modalGuard.start(100);

        window.openPath(firstPath);
        spin();
        window.removeBackground();
        spin();
        if (hasModel) {
            // Com modelo valido a inferencia arranca em segundo plano e
            // a GUI fica ocupada. Sem modelo a falha e imediata (dentro
            // do slot) e a janela nunca chega a ficar ocupada.
            CHECK(!open->isEnabled(), "inferencia desativa Abrir");
            CHECK(!batch->isEnabled(), "inferencia desativa Processar lote");
            CHECK(progress->isVisible(), "barra de progresso aparece");
            CHECK(!canvas->isEnabled(), "canvas bloqueado durante inferencia");
        }

        if (!finished) {
            QTimer::singleShot(180000, &loop, &QEventLoop::quit);
            loop.exec();
        }
        modalGuard.stop();
        spin();

        CHECK(finished, "sinal jobFinished chega ao fim da inferencia");
        CHECK(open->isEnabled(), "Abrir volta a estar ativo");
        CHECK(!progress->isVisible(), "barra de progresso desaparece");
        CHECK(canvas->isEnabled(), "canvas volta a aceitar edicao");
        if (hasModel) {
            CHECK(!canvas->getEditedImage().isNull(),
                  "resultado da inferencia chega ao canvas");
            CHECK(log->toPlainText().contains(
                      english ? "Background removed." : "Fundo removido."),
                  "log confirma a remocao do fundo");
        } else {
            CHECK(log->toPlainText().contains("[ERROR]"),
                  "sem modelo, o erro fica registado no log");
        }
    }

    // ---- 10. Modelo inexistente: erro amigavel, sem abortar ----
    // Antes, a excecao do ONNX (ficheiro em falta) escapava do slot e
    // abortava a aplicacao com SIGABRT. Este e o estado de um
    // utilizador novo que ainda nao descarregou nenhum modelo.
    if (modelPath && log) {
        modelPath->setText(tmp.filePath("modelo_inexistente.onnx"));
        spin();

        bool failed = false;
        QEventLoop failLoop;
        QObject::connect(&window, &MainWindow::jobFinished, &failLoop,
                         [&failed, &failLoop]() {
            failed = true;
            failLoop.quit();
        });
        QTimer missingModelGuard;
        QObject::connect(&missingModelGuard, &QTimer::timeout, []() {
            if (QWidget* modal = QApplication::activeModalWidget())
                modal->close();
        });
        missingModelGuard.start(50);

        window.removeBackground();
        if (!failed) {
            QTimer::singleShot(60000, &failLoop, &QEventLoop::quit);
            failLoop.exec();
        }
        missingModelGuard.stop();
        spin();

        const QString expected = english ? "model unavailable"
                                         : "modelo indisponível";
        CHECK(log->toPlainText().contains(expected),
              "modelo inexistente: o erro diz que o modelo esta indisponivel");
        CHECK(open && open->isEnabled(),
              "modelo inexistente: a janela continua utilizavel");
        if (hasModel) modelPath->setText(modelArg);
        spin();
    }

    // ---- 11. Lote e salvamento ----
    auto* input = window.findChild<QLineEdit*>("batchInput");
    auto* output = window.findChild<QLineEdit*>("batchOutput");
    auto* save = window.findChild<QPushButton*>("saveButton");
    auto* copy = window.findChild<QPushButton*>("copyButton");
    CHECK(input && output, "campos do lote existem");
    std::printf("lote: pasta de saida = '%s' (guardado: '%s')\n",
                output ? qPrintable(output->text()) : "<sem campo>",
                qPrintable(QSettings("aletheia", "aletheia")
                               .value("batch/outputDir").toString()));
    CHECK(output && output->text().contains("_rembg"),
          "pasta de saida padrao do lote e _rembg");
    CHECK(save && copy, "botoes Salvar e Copiar existem");

    // ---- 12. Lote completo (processa uma pasta de imagens) ----
    // O lote vive no BatchTabController: este caso garante que a
    // extracao nao quebrou o processamento de verdade.
    auto* processBatch = window.findChild<QPushButton*>("processBatchButton");
    if (processBatch && input && output && hasModel) {
        const QString batchIn = tmp.filePath("lote_in");
        const QString batchOut = tmp.filePath("lote_out");
        QDir().mkpath(batchIn);
        QImage batchImage(40, 30, QImage::Format_RGB32);
        batchImage.fill(Qt::blue);
        CHECK(batchImage.save(batchIn + "/a.png", "PNG"),
              "caso12: imagem do lote criada");
        input->setText(batchIn);
        output->setText(batchOut);

        bool batchDone = false;
        QEventLoop batchLoop;
        QObject::connect(&window, &MainWindow::jobFinished, &batchLoop,
                         [&batchDone, &batchLoop]() {
            batchDone = true;
            batchLoop.quit();
        });
        QTimer modalGuard2;
        QObject::connect(&modalGuard2, &QTimer::timeout, []() {
            if (QWidget* modal = QApplication::activeModalWidget())
                modal->close();
        });
        modalGuard2.start(100);

        processBatch->click();
        if (!batchDone) {
            QTimer::singleShot(120000, &batchLoop, &QEventLoop::quit);
            batchLoop.exec();
        }
        modalGuard2.stop();
        spin();

        CHECK(batchDone, "caso12: o lote termina");
        CHECK(QFile::exists(batchOut + "/a_rembg.png"),
              "caso12: o ficheiro processado existe");
        if (log) {
            CHECK(log->toPlainText().contains("[OK]"),
                  "caso12: o log regista a imagem processada");
        }
    } else if (!hasModel) {
        std::printf("SKIP: sem modelo, o lote completo nao e testado\n");
    }

    // ---- 13. Remocao por cor (corre na thread de trabalho) ----
    // A inundacao de regiao demorava segundos e bloqueava a janela;
    // agora e assincrona, tal como a inferencia.
    {
        const QString colorButtonText = english ? "Remove background color"
                                                : "Remover cor de fundo";
        QPushButton* byColor = nullptr;
        for (QPushButton* b : window.findChildren<QPushButton*>()) {
            if (b->text() == colorButtonText) { byColor = b; break; }
        }
        CHECK(byColor != nullptr, "caso13: botao de remocao por cor existe");
        if (byColor && log) {
            window.openPath(firstPath);
            spin();
            bool colorDone = false;
            QEventLoop colorLoop;
            QObject::connect(&window, &MainWindow::jobFinished, &colorLoop,
                             [&colorDone, &colorLoop]() {
                colorDone = true;
                colorLoop.quit();
            });
            QTimer colorGuard;
            QObject::connect(&colorGuard, &QTimer::timeout, []() {
                if (QWidget* modal = QApplication::activeModalWidget())
                    modal->close();
            });
            colorGuard.start(50);

            byColor->click();
            if (!colorDone) {
                QTimer::singleShot(60000, &colorLoop, &QEventLoop::quit);
                colorLoop.exec();
            }
            colorGuard.stop();
            spin();

            CHECK(colorDone, "caso13: a remocao por cor termina");
            CHECK(log->toPlainText().contains(
                      english ? "Color removal completed"
                              : "Remoção por cor concluída"),
                  "caso13: o log confirma a remocao por cor");
        }
    }

    window.close();
    spin();

    {
        // Nao deixar as definicoes do teste no registo do utilizador.
        QSettings native(QSettings::NativeFormat, QSettings::UserScope,
                         "aletheia", "aletheia");
        native.clear();
    }

    std::printf(failures == 0
        ? "\nTODOS OS TESTES GUI PASSARAM\n"
        : "\n%d TESTE(S) GUI FALHARAM\n", failures);
    return failures == 0 ? 0 : 1;
}
