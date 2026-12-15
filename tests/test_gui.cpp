// Teste de fumo da interface: constroi a janela real com o backend
// offscreen do Qt, abre imagens, verifica controlos/atalhos e corre uma
// inferencia completa quando u2netp.onnx esta disponivel.
//
// Corre com ctest (gui_test_pt/gui_test_en). O modelo e opcional: sem
// ele, o caso de inferencia valida a recuperacao da UI depois do erro.
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QMimeData>
#include <QShortcut>
#include <QTextCursor>
#include <QComboBox>
#include <QDir>
#include <QDialog>
#include <QDoubleSpinBox>
#include <QEventLoop>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QAction>
#include <QImage>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QPixmap>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QSettings>
#include <QSpinBox>
#include <QTest>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QTimer>
#include <QWidget>
#include <cstdio>
#include <functional>

#include "mainwindow.h"
#include "maskeditcanvas.h"
#include "helpwidget.h"
#include "elidelabel.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static void spin()
{
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}

// Texto completo de um rotulo: ElideLabel expoe a versao elidida em
// text() (depende da largura/fonte, ex.: Windows), por isso os checks
// de conteudo usam fullText() quando disponivel.
static QString labelFullText(QLabel* label)
{
    if (!label) return QString();
    if (auto* elide = qobject_cast<ElideLabel*>(label))
        return elide->fullText();
    return label->text();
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
    auto* initialSave = window.findChild<QPushButton*>("saveButton");
    auto* initialCopy = window.findChild<QPushButton*>("copyButton");
    CHECK(initialSave && !initialSave->isEnabled()
              && initialCopy && !initialCopy->isEnabled(),
          "sem imagem, Salvar e Copiar ficam desativados");
    auto* emptyOpen = window.findChild<QPushButton*>("dropZonePickBtn");
    auto* emptyPaste = window.findChild<QPushButton*>("dropZonePasteBtn");
    auto* emptyModels = window.findChild<QPushButton*>("dropZoneModelsBtn");
    CHECK(emptyOpen && emptyOpen->isVisible() && !emptyOpen->isFlat(),
          "estado vazio: Abrir e a acao principal");
    CHECK(emptyPaste && emptyPaste->isVisible() && !emptyPaste->isFlat(),
          "estado vazio: Colar e uma acao secundaria");
    CHECK(emptyModels && emptyModels->isFlat(),
          "estado vazio: Gerir modelos tem hierarquia terciaria");

    const auto toolbars = window.findChildren<QHBoxLayout*>(
        "workspacePrimaryToolbar");
    CHECK(toolbars.size() == 1, "Editor tem exatamente uma toolbar principal");
    QHBoxLayout* primaryToolbar = toolbars.isEmpty() ? nullptr : toolbars.first();
    QWidget* toolbarParent = primaryToolbar
        ? primaryToolbar->parentWidget() : nullptr;
    auto* compareToolbar = window.findChild<QPushButton*>("viewModeActive");
    auto* inspectorToolbar =
        window.findChild<QPushButton*>("inspectorToggleButton");
    auto* fitToolbar = window.findChild<QPushButton*>("fitButton");
    auto* actualToolbar = window.findChild<QPushButton*>("actualSizeButton");
    CHECK(toolbarParent && compareToolbar && inspectorToolbar && fitToolbar
              && actualToolbar
              && toolbarParent->isAncestorOf(compareToolbar)
              && toolbarParent->isAncestorOf(inspectorToolbar)
              && toolbarParent->isAncestorOf(fitToolbar)
              && toolbarParent->isAncestorOf(actualToolbar),
          "Comparar, Inspector e zoom pertencem a mesma toolbar");
    auto* viewOptions = window.findChild<QPushButton*>("viewOptionsButton");
    CHECK(viewOptions && viewOptions->menu(),
          "opcoes secundarias de visualizacao tem menu");
    if (viewOptions && viewOptions->menu()) {
        auto* pixelated = viewOptions->menu()->findChild<QAction*>(
            "pixelatedAction");
        auto* grid = viewOptions->menu()->findChild<QAction*>(
            "pixelGridAction");
        CHECK(pixelated && pixelated->isCheckable()
                  && grid && grid->isCheckable(),
              "Pixelado e Grelha sao acoes marcaveis no menu");
    }
    // ---- 1b. Inspector por etapas: Remove -> Refine -> Export ----
    {
        auto* removeSec = window.findChild<QWidget*>("removeSection");
        auto* refineSec = window.findChild<QWidget*>("refineSection");
        auto* exportSec = window.findChild<QWidget*>("exportSection");
        CHECK(removeSec && refineSec && exportSec,
              "inspector tem seccoes Remove, Refine e Export");
        if (removeSec && refineSec && exportSec) {
            auto* inspector = window.findChild<QFrame*>("inspector");
            auto* lay = inspector ? inspector->layout() : nullptr;
            int idxRemove = -1, idxRefine = -1, idxExport = -1;
            if (lay) {
                for (int i = 0; i < lay->count(); ++i) {
                    QWidget* item = lay->itemAt(i)->widget();
                    if (item == removeSec) idxRemove = i;
                    else if (item == refineSec) idxRefine = i;
                    else if (item == exportSec) idxExport = i;
                }
            }
            CHECK(idxRemove >= 0 && idxRefine > idxRemove && idxExport > idxRefine,
                  "ordem das seccoes: Remove -> Refine -> Export");
        }

        auto* customSec = window.findChild<QWidget*>("customModelSection");
        auto* modelPath = window.findChild<QLineEdit*>("modelPath");
        auto* browseBtn = window.findChild<QPushButton*>("browseModelButton");
        CHECK(customSec && modelPath && browseBtn
                  && customSec->isAncestorOf(modelPath)
                  && customSec->isAncestorOf(browseBtn),
              "caminho e navegacao do modelo ficam em customModelSection");
        auto* modelCombo = window.findChild<QComboBox*>("modelCombo");
        if (modelCombo && modelPath && modelCombo->count() > 1) {
            const int origIndex = modelCombo->currentIndex();
            const QString origPath = modelPath->text();
            modelCombo->setCurrentIndex(0);
            spin();
            CHECK(!modelPath->isVisible(),
                  "customModelSection fechada para modelos da lista");
            modelCombo->setCurrentIndex(modelCombo->count() - 1);
            spin();
            CHECK(modelPath->isVisible(),
                  "escolher modelo personalizado expande customModelSection");
            modelCombo->setCurrentIndex(origIndex);
            modelPath->setText(origPath);
            spin();
        }

        auto* edgeOpts = window.findChild<QWidget*>("edgeOptions");
        auto* noiseOpts = window.findChild<QWidget*>("noiseOptions");
        auto* stickerOpts = window.findChild<QWidget*>("stickerOptions");
        auto* shadowOpts = window.findChild<QWidget*>("shadowOptions");
        CHECK(edgeOpts && noiseOpts && stickerOpts && shadowOpts,
              "contentores edge/noise/sticker/shadow existem");
        if (refineSec && edgeOpts && noiseOpts && stickerOpts && shadowOpts) {
            if (auto* header =
                    refineSec->findChild<QPushButton*>("collapsibleHeader"))
                header->click();
            spin();
            auto* refineCb = window.findChild<QCheckBox*>("refineEdges");
            auto* noiseCb = window.findChild<QCheckBox*>("cleanNoise");
            auto* stickerCb = window.findChild<QCheckBox*>("stickerCheckBox");
            auto* shadowCb = window.findChild<QCheckBox*>("shadowCheckBox");
            auto* edgeSpin =
                window.findChild<QDoubleSpinBox*>("edgeRefinementIntensity");
            CHECK(refineCb && noiseCb && stickerCb && shadowCb,
                  "checkboxes de efeitos existem na seccao Refine");
            if (refineCb && noiseCb && stickerCb && shadowCb) {
                const double edgeValue = edgeSpin ? edgeSpin->value() : -1.0;
                CHECK(!edgeOpts->isVisible() && !noiseOpts->isVisible()
                          && !stickerOpts->isVisible() && !shadowOpts->isVisible(),
                      "opcoes dos efeitos comecam ocultas");
                refineCb->setChecked(true);
                spin();
                CHECK(edgeOpts->isVisible() && !noiseOpts->isVisible()
                          && !stickerOpts->isVisible() && !shadowOpts->isVisible(),
                      "Refine edges mostra apenas edgeOptions");
                noiseCb->setChecked(true);
                spin();
                CHECK(edgeOpts->isVisible() && noiseOpts->isVisible()
                          && !stickerOpts->isVisible() && !shadowOpts->isVisible(),
                      "Clean noise mostra apenas noiseOptions adicional");
                stickerCb->setChecked(true);
                spin();
                CHECK(stickerOpts->isVisible() && !shadowOpts->isVisible(),
                      "Sticker mostra apenas stickerOptions adicional");
                shadowCb->setChecked(true);
                spin();
                CHECK(shadowOpts->isVisible(),
                      "Drop shadow mostra shadowOptions");
                refineCb->setChecked(false);
                spin();
                CHECK(!edgeOpts->isVisible() && noiseOpts->isVisible()
                          && stickerOpts->isVisible() && shadowOpts->isVisible(),
                      "desligar Refine edges esconde apenas edgeOptions");
                if (edgeSpin)
                    CHECK(edgeSpin->value() == edgeValue,
                          "valores dos efeitos nao mudam com a visibilidade");
                refineCb->setChecked(true);
                noiseCb->setChecked(false);
                stickerCb->setChecked(false);
                shadowCb->setChecked(false);
                spin();
            }
        }

        // Formato de saida: so os controlos relevantes ficam ativos.
        {
            auto* formatCombo =
                window.findChild<QComboBox*>("saveFormatCombo");
            auto* quality = window.findChild<QSpinBox*>("exportQuality");
            auto* compression = window.findChild<QSpinBox*>("pngCompression");
            if (formatCombo && quality && compression) {
                formatCombo->setCurrentIndex(0);
                spin();
                CHECK(compression->isEnabled() && !quality->isEnabled(),
                      "PNG: compressao ativa, qualidade inativa");
                formatCombo->setCurrentIndex(1);
                spin();
                CHECK(quality->isEnabled() && !compression->isEnabled(),
                      "JPEG: qualidade ativa, compressao inativa");
                formatCombo->setCurrentIndex(0);
                spin();
            }
        }
    }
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

    // ---- 2. Cabecalho enxuto e Preferencias ----
    auto* titleBar = window.findChild<QFrame*>("titleBar");
    auto* preferencesButton =
        window.findChild<QPushButton*>("preferencesButton");
    auto* preferences = window.findChild<QDialog*>("preferencesDialog");
    CHECK(preferencesButton && preferencesButton->isVisible(),
          "botao Preferencias esta visivel no cabecalho");
    CHECK(titleBar && !titleBar->findChild<QComboBox*>("langCombo")
              && !titleBar->findChild<QComboBox*>("themeModeCombo")
              && !titleBar->findChild<QComboBox*>("providerCombo"),
          "idioma, tema e provider saem do cabecalho principal");
    CHECK(preferences && !preferences->isVisible(),
          "dialogo de preferencias comeca fechado");
    if (preferences) {
        preferences->show();
        spin();
        auto* languageField = preferences->findChild<QComboBox*>("langCombo");
        auto* themeField = preferences->findChild<QComboBox*>("themeModeCombo");
        auto* providerField = preferences->findChild<QComboBox*>("providerCombo");
        CHECK(languageField && languageField->isVisible()
                  && !languageField->accessibleName().isEmpty(),
              "Preferencias mostra idioma com nome acessivel");
        CHECK(themeField && themeField->isVisible()
                  && !themeField->accessibleName().isEmpty(),
              "Preferencias mostra tema com nome acessivel");
        CHECK(providerField && providerField->isVisible()
                  && !providerField->accessibleName().isEmpty(),
              "Preferencias mostra provider com nome acessivel");
        if (themeField) {
            const QStringList expectedThemes = {
                "system", "light", "dark", "midnight",
                "ocean", "sand", "contrast"
            };
            for (const QString& id : expectedThemes) {
                CHECK(themeField->findData(id) >= 0,
                      qPrintable("Preferencias inclui tema " + id));
            }
        }
        preferences->close();
        spin();
    }

    // ---- 3. Idioma e seletor ----
    // PT e EN estao sempre presentes; X aparece quando o dicionario X
    // esta embutido (ES/FR/DE/IT conforme existirem em translations/).
    auto* lang = window.findChild<QComboBox*>("langCombo");
    CHECK(lang && lang->count() >= 2,
          "seletor de idioma tem pelo menos PT e EN");
    CHECK(lang && lang->findData(QStringLiteral("pt")) >= 0
              && lang->findData(QStringLiteral("en")) >= 0,
          "seletor de idioma inclui PT e EN");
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
              && labelFullText(imageName).startsWith(
                     QFileInfo(firstPath).fileName()),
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
    CHECK(initialSave && !initialSave->isEnabled()
              && initialCopy && !initialCopy->isEnabled(),
          "abrir imagem sem resultado nao ativa Salvar nem Copiar");
    auto* status = window.findChild<QLabel*>("imageStatusLabel");
    CHECK(status && labelFullText(status).contains("160")
              && labelFullText(status).contains("100"),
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
              && labelFullText(imageName).startsWith(
                     QFileInfo(secondPath).fileName()),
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

    // ---- 14. Pincel Restaurar/Apagar + Desfazer/Refazer (regressao) ----
    // Na release 1.4.4, editingDone() re-setava a imagem a cada traco e
    // limpava o historico; e o Restore restaurava a partir da propria
    // imagem recortada (transparente) — pintar nao fazia nada visivel.
    {
        auto* inspectorScroll =
            window.findChild<QScrollArea*>("inspectorScroll");
        CHECK(inspectorScroll
                  && inspectorScroll->horizontalScrollBarPolicy()
                      == Qt::ScrollBarAlwaysOff,
              "inspector sem rolagem horizontal");
        // Campos com politica Ignored encolhem de verdade: sem isto, o
        // sizeHint do texto (ex.: "Arrastar resultado" em PT) forca
        // largura minima e recorta o lado direito do painel.
        {
            auto* undoProbe = window.findChild<QPushButton*>("undoButton");
            CHECK(undoProbe
                      && undoProbe->sizePolicy().horizontalPolicy()
                          == QSizePolicy::Ignored,
                  "inspector: campos encolhem (Ignored) sem recortar");
        }

        // Cor alvo do chroma: ao abrir a imagem, o botao mostra o hex
        // detetado nos cantos (nao apenas um fundo de cor anonimo).
        window.openPath(firstPath);
        spin();
        auto* keyColorBtn =
            window.findChild<QPushButton*>("colorPickerButton");
        CHECK(keyColorBtn && keyColorBtn->text().startsWith(QLatin1Char('#'))
                  && keyColorBtn->text().size() == 7
                  && keyColorBtn->text()
                      != QStringLiteral("#FF00FF"),
              "caso14: cor alvo mostra o hex detetado ao abrir");
        auto* brushCombo = window.findChild<QComboBox*>("brushMode");
        auto* brushRadius = window.findChild<QSpinBox*>("brushRadius");
        auto* undoBtn = window.findChild<QPushButton*>("undoButton");
        auto* redoBtn = window.findChild<QPushButton*>("redoButton");
        // Cenario deterministico (igual a updateResultDisplay): corte
        // transparente + fonte de restauracao = imagem original magenta.
        QImage before(100, 100, QImage::Format_RGBA8888);
        before.fill(qRgba(255, 0, 255, 0));
        if (canvas) {
            QImage orig = before;
            orig.fill(qRgba(255, 0, 255, 255));
            canvas->setImage(before, QColor());
            canvas->setRestoreSource(orig);
            canvas->setDisplaySize(QSize(200, 200));
            before = canvas->getEditedImage();
        }
        CHECK(canvas && brushCombo && brushRadius && undoBtn && redoBtn
                  && !before.isNull(),
              "canvas/pincel/undo existem para o caso 14");
        if (canvas && brushCombo && brushRadius && undoBtn && redoBtn
            && !before.isNull()) {
            brushCombo->setCurrentIndex(0);  // Restore
            brushRadius->setValue(3);
            spin();
            const int tx = qMax(0, before.width() * 8 / 100);
            const int ty = qMax(0, before.height() * 8 / 100);
            const QPoint pressPos(canvas->width() * 8 / 100,
                                  canvas->height() * 8 / 100);
            CHECK(qAlpha(before.pixel(tx, ty)) == 0,
                  "caso14: pixel alvo comeca removido (alfa 0)");
            QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, pressPos);
            QTest::mouseMove(canvas, pressPos + QPoint(4, 0));
            QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier,
                                pressPos + QPoint(4, 0));
            spin();
            CHECK(qAlpha(canvas->getEditedImage().pixel(tx, ty)) == 255,
                  "caso14: Restaurar repinta o pixel removido");
            CHECK(undoBtn->isEnabled(), "caso14: Desfazer fica ativo apos pintar");
            undoBtn->click();
            spin();
            CHECK(qAlpha(canvas->getEditedImage().pixel(tx, ty)) == 0,
                  "caso14: Desfazer anula o traco");
            CHECK(redoBtn->isEnabled(), "caso14: Refazer fica ativo apos desfazer");
            redoBtn->click();
            spin();
            CHECK(qAlpha(canvas->getEditedImage().pixel(tx, ty)) == 255,
                  "caso14: Refazer reaplica o traco");

            // Modo Apagar sobre o pixel restaurado acima. A posicao e
            // recalculada: o editingDone pode ter reajustado o tamanho
            // do canvas ao zoom do preview.
            brushCombo->setCurrentIndex(1);
            spin();
            const QPoint pressPos2(canvas->width() * 8 / 100,
                                   canvas->height() * 8 / 100);
            QTest::mousePress(canvas, Qt::LeftButton, Qt::NoModifier, pressPos2);
            QTest::mouseRelease(canvas, Qt::LeftButton, Qt::NoModifier, pressPos2);
            spin();
            CHECK(qAlpha(canvas->getEditedImage().pixel(tx, ty)) == 0,
                  "caso14: Apagar apaga pixel restaurado");
            undoBtn->click();
            spin();
            CHECK(qAlpha(canvas->getEditedImage().pixel(tx, ty)) == 255,
                  "caso14: Desfazer restaura apos Apagar");
        }
    }

    // ---- 14b. Ajuda navegavel (ancoras locais) e responsiva (<920px) ----
    {
        auto* help = window.findChild<QTextBrowser*>("helpView");
        CHECK(help != nullptr, "aba Ajuda tem helpView");
        if (help) {
            const QString html = help->toHtml();
            const QString repo =
                QStringLiteral("https://github.com/MarielCarlosFrias/aletheia");
            CHECK(html.contains(repo) && html.contains(repo + "/issues")
                      && html.contains(repo + "/releases"),
                  "ajuda preserva URLs do repositorio/issues/releases");
#ifdef ALETHEIA_VERSION
            CHECK(html.contains(
                      QStringLiteral("Aletheia %1").arg(QLatin1String(ALETHEIA_VERSION))),
                  "ajuda mostra a versao atual (ALETHEIA_VERSION)");
#endif
            const char* anchors[] = {"quick-start", "removal-modes", "refine-export",
                                     "batch-models", "shortcuts", "formats", "faq"};
            for (const char* anchor : anchors) {
                const QString a = QString::fromLatin1(anchor);
                CHECK(html.contains(QStringLiteral("href=\"#%1\"").arg(a))
                          && (html.contains(QStringLiteral("name=\"%1\"").arg(a))
                              || html.contains(QStringLiteral("id=\"%1\"").arg(a))),
                      QString::fromLatin1("ajuda tem ancora local '%1' com link no indice").arg(a).toUtf8().constData());
            }
            const char* shortcuts[] = {"Ctrl+O", "Ctrl+D", "Ctrl+S", "Ctrl+C",
                                       "Ctrl+Z", "Ctrl+M", "F1", "Ctrl+Q"};
            for (const char* sc : shortcuts)
                CHECK(html.contains(QLatin1String(sc)),
                      QString::fromLatin1("ajuda lista o atalho %1").arg(sc).toUtf8().constData());
        }

        // Responsividade num widget isolado (o layout da janela nao deixa
        // controlar a largura do helpView diretamente).
        HelpWidget standalone;
        standalone.resize(1000, 600);
        standalone.show();
        spin();
        const QString wideHtml = standalone.toHtml();
        CHECK(wideHtml.contains("width=\"33%\""),
              "layout largo (>920px) mostra recursos em varias colunas");
        standalone.resize(600, 600);
        spin();
        const QString narrowHtml = standalone.toHtml();
        CHECK(!narrowHtml.contains("width=\"33%\"")
                  && !narrowHtml.contains("width=\"50%\""),
              "layout estreito (<920px) passa a uma coluna");
        const char* shortcuts[] = {"Ctrl+O", "Ctrl+D", "Ctrl+S", "Ctrl+C",
                                   "Ctrl+Z", "Ctrl+M", "F1", "Ctrl+Q"};
        for (const char* sc : shortcuts)
            CHECK(narrowHtml.contains(QLatin1String(sc)),
                  QString::fromLatin1("atalho %1 continua presente em estreito").arg(sc).toUtf8().constData());
        standalone.resize(1000, 600);
        spin();
        CHECK(standalone.toHtml().contains("width=\"33%\""),
              "voltar acima de 920px repoe o layout em colunas");
        standalone.close();
    }

    // ---- 14c. Copiar para a area de transferencia (botoes e Ctrl+C) ----
    {
        auto* copyBtn = window.findChild<QPushButton*>("copyButton");
        auto* copyTransBtn =
            window.findChild<QPushButton*>("copyTransparentButton");
        auto* log14 = window.findChild<QPlainTextEdit*>("logEdit");
        QClipboard* clipboard = QApplication::clipboard();
        CHECK(copyBtn && copyTransBtn && log14 && copyBtn->isEnabled(),
              "caso14c: botoes Copiar ativos com resultado");
        if (copyBtn && copyTransBtn && log14 && copyBtn->isEnabled()) {
            const auto actAndWait = [&](const std::function<void()>& act) {
                bool done = false;
                QEventLoop loop;
                const QMetaObject::Connection conn = QObject::connect(
                    &window, &MainWindow::jobFinished, &loop,
                    [&done, &loop]() { done = true; loop.quit(); });
                act();
                QTimer::singleShot(30000, &loop, &QEventLoop::quit);
                loop.exec();
                QObject::disconnect(conn);
                spin();
                return done;
            };
            // Botao Copiar: a imagem processada vai para o clipboard.
            clipboard->clear();
            spin();
            CHECK(actAndWait([&]() { copyBtn->click(); })
                      && !clipboard->image().isNull(),
                  "caso14c: botao Copiar coloca a imagem no clipboard");
            // Botao Copiar PNG transparente: mime image/png presente.
            clipboard->clear();
            spin();
            const bool transDone =
                actAndWait([&]() { copyTransBtn->click(); });
            const QMimeData* mime = clipboard->mimeData();
            CHECK(transDone && mime
                      && mime->hasFormat(QStringLiteral("image/png")),
                  "caso14c: Copiar PNG transparente expoe image/png");
            // O atalho Ctrl+C: procura o QShortcut registado e dispara-o
            // (o keyClick do harness nao passa pelo gestor de atalhos).
            QShortcut* scCopy14 = nullptr;
            for (QShortcut* sc : window.findChildren<QShortcut*>()) {
                if (sc->key() == QKeySequence::Copy) {
                    scCopy14 = sc;
                    break;
                }
            }
            CHECK(scCopy14 != nullptr, "caso14c: atalho Ctrl+C registado");
            // Ctrl+C com selecao num campo: copia o texto selecionado.
            clipboard->clear();
            spin();
            log14->setPlainText(QStringLiteral("caminho/selecionado"));
            window.activateWindow();
            spin();
            log14->setFocus();
            log14->selectAll();
            spin();
            if (scCopy14) emit scCopy14->activated();
            spin();
            CHECK(clipboard->text()
                      == QStringLiteral("caminho/selecionado"),
                  "caso14c: Ctrl+C com selecao copia o texto do campo");
            // Ctrl+C sem selecao: copia a imagem (mesmo com foco no campo).
            clipboard->clear();
            spin();
            {
                QTextCursor cursor = log14->textCursor();
                cursor.clearSelection();
                cursor.movePosition(QTextCursor::End);
                log14->setTextCursor(cursor);
            }
            spin();
            CHECK(actAndWait([&]() {
                          if (scCopy14) emit scCopy14->activated();
                      }) && !clipboard->image().isNull(),
                  "caso14c: Ctrl+C sem selecao copia a imagem");
        }
    }

    // ---- 15. Trocar de tema em runtime (incl. Sistema) sem fantasmas ----
    // Regressao: o modo Sistema ligava WA_TranslucentBackground a cada
    // resize e apply() nao fazia re-polish: header duplicado/sobreposto.
    {
        auto* themeCombo = window.findChild<QComboBox*>("themeModeCombo");
        auto* langCombo15 = window.findChild<QComboBox*>("langCombo");
        CHECK(themeCombo != nullptr, "combo de tema existe");
        if (preferences) preferences->show();
        spin();
        if (themeCombo) {
            for (const char* mode : {"system", "light", "dark", "midnight",
                                     "ocean", "sand", "contrast", "system"}) {
                const int idx = themeCombo->findData(QString::fromLatin1(mode));
                if (idx >= 0) themeCombo->setCurrentIndex(idx);
                spin();
                CHECK(window.isVisible() && langCombo15
                          && langCombo15->width() > 0,
                      "tema alternado: janela e header continuam validos");
                CHECK(!window.testAttribute(Qt::WA_TranslucentBackground),
                      "tema sistema: janela opaca (sem translucidez)");
            }
            const int darkIdx = themeCombo->findData(QStringLiteral("dark"));
            if (darkIdx >= 0) themeCombo->setCurrentIndex(darkIdx);
            spin();
        }
        if (preferences) preferences->close();
        spin();
    }

    // ---- 16. Conta-gotas do modo Cor (clicar na imagem escolhe a cor) ----
    {
        window.openPath(firstPath);
        spin();
        auto* pickBtn = window.findChild<QPushButton*>("pickKeyColorFromImage");
        auto* keyBtn = window.findChild<QPushButton*>("colorPickerButton");
        auto* origLabel = window.findChild<QLabel*>("originalPreview");
        QComboBox* methodCombo = nullptr;
        for (QComboBox* c : window.findChildren<QComboBox*>()) {
            if (c->count() > 1 && c->itemText(1).contains(QStringLiteral("Chroma"))) {
                methodCombo = c;
                break;
            }
        }
        CHECK(pickBtn && keyBtn && origLabel && methodCombo,
              "caso16: ferramentas de cor do chroma existem");
        if (pickBtn && keyBtn && origLabel && methodCombo) {
            methodCombo->setCurrentIndex(1);  // Cor / Chroma Key
            spin();
            CHECK(pickBtn->isChecked() && pickBtn->width() > 0,
                  "caso16: entrar no modo Cor liga o conta-gotas visivel");
            CHECK(keyBtn->text().startsWith(QLatin1Char('#')),
                  "caso16: cor alvo identificada (hex) no modo Cor");
            QTest::mouseClick(origLabel, Qt::LeftButton, Qt::NoModifier,
                              QPoint(origLabel->width() / 2,
                                     origLabel->height() / 2));
            spin();
            CHECK(pickBtn->isChecked(),
                  "caso16: conta-gotas fica ativo apos escolher");
            // Segundo clique direto, sem religar botao nem trocar de modo.
            QTest::mouseClick(origLabel, Qt::LeftButton, Qt::NoModifier,
                              QPoint(origLabel->width() / 2,
                                     origLabel->height() / 2));
            spin();
            CHECK(pickBtn->isChecked()
                      && keyBtn->text().startsWith(QLatin1Char('#')),
                  "caso16: segundo clique volta a escolher a cor");
            // Desliga ao voltar ao modo IA...
            methodCombo->setCurrentIndex(0);
            spin();
            CHECK(!pickBtn->isChecked(),
                  "caso16: sair do modo Cor desliga o conta-gotas");
            // ...e pelo botao Pick no modo Cor.
            methodCombo->setCurrentIndex(1);
            spin();
            pickBtn->click();
            spin();
            CHECK(!pickBtn->isChecked(),
                  "caso16: botao Pick desliga manualmente");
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
