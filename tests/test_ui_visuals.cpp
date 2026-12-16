// Harness de matriz visual da UI: constroi uma MainWindow real (nova por
// celula, para cada estado partir de zero) em modo offscreen e grava PNGs
// de cada estado (Editor vazio/com resultado, Lote ready/running/
// completed, Modelos disponivel/a descarregar, Ajuda) em Light e Dark a
// 900x600 e 1320x860, mais o resultado do Editor e as Preferencias em
// Midnight/Ocean/Sand/High contrast a 1320x860.
// Falha se alguma imagem for nula, nao gravar, se o inspector tiver
// scroll horizontal, se um botao primario ficar sem tamanho visivel, se
// botoes do rodape/do lote forem comprimidos abaixo do minimo ou se os
// rotulos do cartao do lote ficarem esmagados.
// As capturas vao para ALETHEIA_SCREENSHOT_DIR (ou diretorio temporario).
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <memory>
#include <cstdio>
#include <string>
#include <algorithm>
#include <QList>

#include "apptheme.h"
#include "mainwindow.h"

static int failures = 0;
static int savedCount = 0;
static QString g_shotDir;
static QString g_testImg;
static QString g_batchIn;
static QString g_batchOut;
// true quando a imagem vem de ALETHEIA_TEST_IMAGE (capturas de docs):
// ai a cor de fundo e detetada antes de remover.
static bool g_demoMode = false;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static void spin()
{
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}

// Espera que as animacoes curtas (fade entre vazio/resultado) terminem,
// para a captura nao guardar um frame intermédio.
static void settle()
{
    QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    QTest::qWait(260);
}

static void shot(QWidget* w, const QString& name)
{
    const QPixmap pm = w->grab();
    if (pm.isNull()) {
        std::printf("FALHOU: captura nula: %s\n", name.toUtf8().constData());
        ++failures;
        return;
    }
    const QString path = g_shotDir + "/" + name + ".png";
    if (!pm.save(path, "PNG")) {
        std::printf("FALHOU: nao foi possivel gravar: %s\n", path.toUtf8().constData());
        ++failures;
        return;
    }
    ++savedCount;
    std::printf("OK: captura %s (%dx%d)\n", name.toUtf8().constData(),
                pm.width(), pm.height());
}

static void setTheme(MainWindow& window, const QString& id)
{
    auto* combo = window.findChild<QComboBox*>("themeModeCombo");
    const int idx = combo ? combo->findData(id) : -1;
    if (idx >= 0) combo->setCurrentIndex(idx);
    spin();
}

// Verifica geometria da aba visivel: sem scroll horizontal no inspector,
// botoes primarios com tamanho visivel positivo e dentro da janela,
// botoes de acao nunca comprimidos abaixo do minimo (ai o texto ficaria
// cortado a meio, sem elipse) e rotulos de linha unica com altura de
// linha (se esmagados, o texto sobrepoe-se e fica ilegivel).
// So olha para widgets visiveis: isVisible() ja exclui os que estao em
// paginas de aba fechadas.
static void checkGeometry(MainWindow& window, int w, int h, const char* tag)
{
    CHECK(window.width() >= w - 1 && window.height() >= h - 1,
          QString::fromLatin1("janela comporta %1x%2 (ficou %3x%4)")
              .arg(w).arg(h).arg(window.width()).arg(window.height())
              .toUtf8().constData());
    auto* inspector = window.findChild<QScrollArea*>("inspectorScroll");
    CHECK(inspector
              && inspector->horizontalScrollBarPolicy() == Qt::ScrollBarAlwaysOff
              && !inspector->horizontalScrollBar()->isVisible(),
          QString::fromLatin1("inspector sem scroll horizontal em %1").arg(tag)
              .toUtf8().constData());
    const char* primaries[] = {"saveButton", "primaryAction", "processBatchButton",
                               "downloadModel", "dropZonePickBtn"};
    for (const char* name : primaries) {
        for (QPushButton* b : window.findChildren<QPushButton*>(name)) {
            if (!b->isVisible()) continue;
            const QSize s = b->size();
            CHECK(s.width() > 0 && s.height() > 0,
                  QString::fromLatin1("botao primario '%1' com tamanho visivel positivo em %2")
                      .arg(name).arg(tag).toUtf8().constData());
            const QPoint tl = b->mapTo(&window, QPoint(0, 0));
            if (!(tl.x() >= 0 && tl.x() + s.width() <= window.width() + 1)) {
                auto polName = [](const QSizePolicy& p) {
                    switch (p.horizontalPolicy()) {
                    case QSizePolicy::Ignored:         return "Ign";
                    case QSizePolicy::Preferred:       return "Pref";
                    case QSizePolicy::Expanding:       return "Exp";
                    case QSizePolicy::Minimum:         return "Min";
                    case QSizePolicy::MinimumExpanding:return "MinExp";
                    case QSizePolicy::Fixed:           return "Fix";
                    case QSizePolicy::Maximum:         return "Max";
                    default:                           return "?";
                    }
                };
                std::printf("DBG %s %s: x=%d w=%d right=%d win=%d\n",
                            tag, name, tl.x(), s.width(), tl.x() + s.width(),
                            window.width());
                // Cadeia de ancestrais do botao (quem estica/empurra).
                for (QWidget* p = b->parentWidget(); p; p = p->parentWidget())
                    std::printf("DBG   ^ %s '%s' w=%d minHintW=%d minW=%d pol=%s\n",
                                p->metaObject()->className(),
                                p->objectName().toUtf8().constData(),
                                p->width(), p->minimumSizeHint().width(),
                                p->minimumWidth(), polName(p->sizePolicy()));
                if (auto* root = window.findChild<QFrame*>("inspector")) {
                    QList<std::pair<int, QString>> rows;
                    for (QWidget* d : root->findChildren<QWidget*>()) {
                        const int mw = d->minimumSizeHint().width();
                        if (mw < 80) continue;
                        rows.append({mw, QStringLiteral("%1 '%2' minHintW=%3 minW=%4 pol=%5 vis=%6")
                                            .arg(QString::fromUtf8(d->metaObject()->className()),
                                                 d->objectName(),
                                                 QString::number(mw), QString::number(d->minimumWidth()),
                                                 QString::fromLatin1(polName(d->sizePolicy())),
                                                 d->isVisible() ? "y" : "n")});
                    }
                    std::sort(rows.begin(), rows.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
                    int shown = 0;
                    for (const auto& r : rows) {
                        if (++shown > 10) break;
                        std::printf("DBG   %s\n", r.second.toUtf8().constData());
                    }
                }
            }
            CHECK(tl.x() >= 0 && tl.x() + s.width() <= window.width() + 1,
                  QString::fromLatin1("botao primario '%1' dentro da janela em %2")
                      .arg(name).arg(tag).toUtf8().constData());
        }
    }
    // Botoes de acao (rodape do editor e cartoes do lote): nunca
    // comprimidos abaixo do minimo.
    const char* secondary[] = {"copyButton", "copyTransparentButton", "saveButton",
                               "batchOpenOutput", "btnSelectFolder", "btnSelectOutput",
                               "processBatchButton", "downloadModel", "cancelDownload",
                               "refreshModels", "deleteModel"};
    for (const char* name : secondary) {
        for (QPushButton* b : window.findChildren<QPushButton*>(name)) {
            if (!b->isVisible()) continue;
            const QSize min = b->minimumSizeHint();
            CHECK(b->width() + 1 >= min.width()
                      && b->height() + 1 >= min.height(),
                  QString::fromLatin1("botao '%1' nao comprimido em %2 (tem %3x%4, minimo %5x%6)")
                      .arg(name).arg(tag)
                      .arg(b->width()).arg(b->height())
                      .arg(min.width()).arg(min.height())
                      .toUtf8().constData());
        }
    }
    // Rotulos de linha unica: altura de linha legivel.
    const char* lineLabels[] = {"batchCurrentFile", "batchCounts",
                                "batchReadySummary", "batchCardTitle",
                                "imageStatusLabel", "statusMessageLabel"};
    for (const char* name : lineLabels) {
        for (QLabel* l : window.findChildren<QLabel*>(name)) {
            if (!l->isVisible()) continue;
            CHECK(l->height() >= 12,
                  QString::fromLatin1("rotulo '%1' com altura de linha em %2 (ficou %3)")
                      .arg(name).arg(tag).arg(l->height()).toUtf8().constData());
        }
    }
}

// No modo demo o jobFinished tambem dispara quando a inferencia falha (o
// MainWindow emite o sinal antes do dialogo de erro, para nao bloquear
// capturas offscreen). Sem um marcador positivo no log, uma remocao ou um
// lote totalmente falhançao passariam apenas o CHECK(done).
static void checkDemoLogSuccess(const MainWindow& window, const char* tag)
{
    QString text;
    for (const QPlainTextEdit* e : window.findChildren<QPlainTextEdit*>())
        text += e->toPlainText();
    CHECK(text.contains(QStringLiteral("[OK]")),
          QString("demo %1: log com marcador [OK]").arg(QLatin1String(tag)).toUtf8().constData());
    CHECK(!text.contains(QStringLiteral("[ERROR]")),
          QString("demo %1: log sem [ERROR]").arg(QLatin1String(tag)).toUtf8().constData());
}

// Corre uma remocao real (resultado verdadeiro no editor): IA no modo demo
// (capturas de documentacao, modelo semeado via ALETHEIA_DATA_HOME) e modo
// cor nas restantes celulas (nao depende de ONNX nem de rede). A procura
// e por objectName + visibilidade, neutra quanto ao idioma.
static void runColorRemoval(MainWindow& window)
{
    if (auto* method = window.findChild<QComboBox*>("removalMethod")) {
        if (!g_demoMode)
            method->setCurrentIndex(1); // Color / Chroma Key
        spin();
    }
    QPushButton* primary = nullptr;
    for (QPushButton* b : window.findChildren<QPushButton*>()) {
        if (b->objectName() == QLatin1String("primaryAction") && b->isVisible())
            { primary = b; break; }
    }
    if (!primary) {
        std::printf("FALHOU: botao de accao primaria nao encontrado\n");
        ++failures;
        return;
    }
    bool done = false;
    QEventLoop loop;
    QObject::connect(&window, &MainWindow::jobFinished, &loop,
                     [&done, &loop]() { done = true; loop.quit(); });
    QTimer guard;
    QObject::connect(&guard, &QTimer::timeout, []() {
        if (QWidget* modal = QApplication::activeModalWidget()) modal->close();
    });
    guard.start(50);
    primary->click();
    if (!done) {
        QTimer::singleShot(60000, &loop, &QEventLoop::quit);
        loop.exec();
    }
    guard.stop();
    spin();
    CHECK(done, "remocao termina (resultado real no editor)");
    if (g_demoMode)
        checkDemoLogSuccess(window, "editor");
}

// Corre o lote real em modo cor (nao depende de ONNX nem de rede).
static void runBatch(MainWindow& window)
{
    auto* btn = window.findChild<QPushButton*>("processBatchButton");
    if (!btn) { std::printf("FALHOU: processBatchButton ausente\n"); ++failures; return; }
    bool done = false;
    QEventLoop loop;
    QObject::connect(&window, &MainWindow::jobFinished, &loop,
                     [&done, &loop]() { done = true; loop.quit(); });
    QTimer guard;
    QObject::connect(&guard, &QTimer::timeout, []() {
        if (QWidget* modal = QApplication::activeModalWidget()) modal->close();
    });
    guard.start(50);
    btn->click();
    if (!done) {
        QTimer::singleShot(60000, &loop, &QEventLoop::quit);
        loop.exec();
    }
    guard.stop();
    spin();
    CHECK(done, "lote termina (resultado real)");
    if (g_demoMode)
        checkDemoLogSuccess(window, "lote");
}

// Uma celula completa da matriz: janela nova, estados puros.
static void renderCell(const QString& theme, const QSize& size)
{
    const QString tag = QStringLiteral("%1-%2x%3")
        .arg(theme).arg(size.width()).arg(size.height());
    auto window = std::make_unique<MainWindow>(nullptr, QString());
    window->resize(size);
    window->show();
    spin();
    setTheme(*window, theme);
    window->resize(size);
    window->show();
    spin();
    auto* tabs = window->findChild<QTabWidget*>("mainTabs");
    CHECK(tabs && tabs->count() == 4, "quatro abas presentes");

    // ---- Editor: vazio e com resultado real ----
    if (tabs) tabs->setCurrentIndex(0);
    spin();
    checkGeometry(*window, size.width(), size.height(),
                  tag.toUtf8().constData());
    settle();
    shot(window.get(), QStringLiteral("editor-empty-%1").arg(tag));

    window->openPath(g_testImg);
    spin();
    runColorRemoval(*window);
    checkGeometry(*window, size.width(), size.height(),
                  tag.toUtf8().constData());
    settle();
    shot(window.get(), QStringLiteral("editor-result-%1").arg(tag));

    // ---- Lote: ready (puro), running (composto), completed (real) ----
    if (tabs) tabs->setCurrentIndex(1);
    spin();
    if (auto* inEdit = window->findChild<QLineEdit*>("batchInput"))
        inEdit->setText(g_batchIn);
    if (auto* outEdit = window->findChild<QLineEdit*>("batchOutput"))
        outEdit->setText(g_batchOut);
    spin();
    checkGeometry(*window, size.width(), size.height(),
                  tag.toUtf8().constData());
    shot(window.get(), QStringLiteral("batch-ready-%1").arg(tag));
    {
        auto* progress = window->findChild<QProgressBar*>("batchProgress");
        auto* current = window->findChild<QLabel*>("batchCurrentFile");
        auto* counts = window->findChild<QLabel*>("batchCounts");
        if (progress) {
            progress->setRange(0, 2);
            progress->setValue(1);
            progress->setVisible(true);
        }
        // Nomes reais da pasta (funciona com a pasta de demo tambem).
        const QStringList files = QDir(g_batchIn).entryList(
            QStringList() << "*.png" << "*.jpg" << "*.jpeg" << "*.webp",
            QDir::Files, QDir::Name);
        if (current && !files.isEmpty()) current->setText(files.first());
        if (counts) counts->setText(QStringLiteral("1/3 concluído · 1 OK · 0 falhou"));
        spin();
        checkGeometry(*window, size.width(), size.height(),
                      tag.toUtf8().constData());
        shot(window.get(), QStringLiteral("batch-running-%1").arg(tag));
        if (progress) progress->setVisible(false);
    }
    // Lote em modo cor fora do modo demo (nao depende de ONNX); no modo
    // demo o lote usa IA, tal como o editor.
    if (!g_demoMode) {
        if (auto* method = window->findChild<QComboBox*>("removalMethod"))
            method->setCurrentIndex(1);
    }
    runBatch(*window);
    checkGeometry(*window, size.width(), size.height(),
                  tag.toUtf8().constData());
    shot(window.get(), QStringLiteral("batch-completed-%1").arg(tag));

    // ---- Modelos: disponivel e a descarregar (composto) ----
    if (tabs) tabs->setCurrentIndex(2);
    spin();
    checkGeometry(*window, size.width(), size.height(),
                  tag.toUtf8().constData());
    shot(window.get(), QStringLiteral("models-available-%1").arg(tag));
    {
        auto* progress = window->findChild<QProgressBar*>("modelDownloadProgress");
        auto* cancel = window->findChild<QPushButton*>("cancelDownload");
        if (progress) { progress->setValue(42); progress->setVisible(true); }
        if (cancel) cancel->setEnabled(true);
        spin();
        checkGeometry(*window, size.width(), size.height(),
                      tag.toUtf8().constData());
        shot(window.get(), QStringLiteral("models-downloading-%1").arg(tag));
        if (progress) progress->setVisible(false);
        if (cancel) cancel->setEnabled(false);
    }

    // ---- Ajuda ----
    if (tabs) tabs->setCurrentIndex(3);
    spin();
    shot(window.get(), QStringLiteral("help-%1").arg(tag));
}

int main(int argc, char* argv[])
{
    QTemporaryDir settingsDir;
    QTemporaryDir workDir;
    if (!settingsDir.isValid() || !workDir.isValid()) {
        std::printf("FALHOU: sem diretorios temporarios\n");
        return 1;
    }
    qputenv("XDG_CONFIG_HOME", settingsDir.path().toUtf8());
    // Isolar tambem os modelos instalados do utilizador para a matriz
    // ser deterministica (como em test_models).
    // ALETHEIA_DATA_HOME (so para capturas de documentacao) permite um
    // caminho legivel na linha "os modelos ficam em ..." das capturas.
    QString dataHome = QString::fromLocal8Bit(qgetenv("ALETHEIA_DATA_HOME"));
    if (dataHome.isEmpty())
        dataHome = workDir.path() + "/data";
    qputenv("XDG_DATA_HOME", dataHome.toUtf8());
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope,
                       settingsDir.path());
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                       settingsDir.path());

    QApplication app(argc, argv);
    app.setOrganizationName("aletheia");
    app.setApplicationName("aletheia-ui-visuals");
    qputenv("ALETHEIA_NO_UPDATE_CHECK", "1");
    // O idioma so e forçado a pt quando a env nao vem do ambiente: as
    // capturas de documentacao correm o mesmo binario em EN e PT.
    if (qgetenv("ALETHEIA_LANG").isEmpty())
        qputenv("ALETHEIA_LANG", "pt");

    if (const char* env = std::getenv("ALETHEIA_SCREENSHOT_DIR")) {
        g_shotDir = QString::fromLocal8Bit(env);
        QDir().mkpath(g_shotDir);
    } else {
        g_shotDir = workDir.path() + "/shots";
        QDir().mkpath(g_shotDir);
    }

    // Imagem de teste deterministica: fundo magenta + circulo verde.
    // ALETHEIA_TEST_IMAGE permite apontar a outra imagem (usado para
    // regenerar as capturas de documentacao).
    g_testImg = QString::fromLocal8Bit(qgetenv("ALETHEIA_TEST_IMAGE"));
    if (g_testImg.isEmpty()) {
        g_testImg = workDir.path() + "/teste.png";
    } else {
        g_demoMode = true;
    }
    if (!g_demoMode) {
        QImage img(320, 240, QImage::Format_RGB32);
        img.fill(QColor(255, 0, 255));
        QPainter p(&img);
        p.setBrush(QColor(0, 200, 0));
        p.setPen(Qt::NoPen);
        p.drawEllipse(110, 70, 100, 100);
        p.end();
        if (!img.save(g_testImg, "PNG")) {
            std::printf("FALHOU: nao foi possivel criar a imagem de teste\n");
            return 1;
        }
    }
    // Pasta de lote com duas imagens. ALETHEIA_BATCH_IN/OUT permitem
    // pastas proprias (capturas de documentacao com caminhos legiveis).
    g_batchIn = QString::fromLocal8Bit(qgetenv("ALETHEIA_BATCH_IN"));
    if (g_batchIn.isEmpty())
        g_batchIn = workDir.path() + "/lote_in";
    g_batchOut = QString::fromLocal8Bit(qgetenv("ALETHEIA_BATCH_OUT"));
    if (g_batchOut.isEmpty())
        g_batchOut = workDir.path() + "/lote_out";
    QDir().mkpath(g_batchIn);
    QDir().mkpath(g_batchOut);
    if (!g_demoMode) {
        QImage ia(64, 48, QImage::Format_RGB32);
        ia.fill(QColor(255, 0, 255));
        ia.save(g_batchIn + "/a.png", "PNG");
        QImage ib(64, 48, QImage::Format_RGB32);
        ib.fill(QColor(0, 0, 255));
        ib.save(g_batchIn + "/b.png", "PNG");
    }

    // ---- Todos os IDs de tema aplicam e persistem ----
    {
        auto window = std::make_unique<MainWindow>(nullptr, QString());
        window->show();
        spin();
        const char* ids[] = {"system", "light", "dark", "midnight",
                             "ocean", "sand", "contrast"};
        QSettings settings("aletheia", "aletheia");
        for (const char* id : ids) {
            setTheme(*window, QString::fromLatin1(id));
            const QString stored = settings.value("theme/mode").toString();
            const bool applied =
                AppTheme::currentMode()
                == AppTheme::themeFromId(QString::fromLatin1(id));
            CHECK(stored == QLatin1String(id) && applied,
                  QString::fromLatin1("tema '%1' aplicado e persistido (guardado: '%2')")
                      .arg(id, stored).toUtf8().constData());
        }
    }

    // ---- Matriz principal: Light e Dark em 900x600 e 1320x860 ----
    const char* themes[] = {"light", "dark"};
    const QSize sizes[] = {QSize(900, 600), QSize(1320, 860)};
    for (const char* theme : themes) {
        for (const QSize& sz : sizes) {
            renderCell(QString::fromLatin1(theme), sz);
        }
    }

    // ---- Temas extra no resultado do Editor + Preferencias (1320x860) ----
    const char* extraThemes[] = {"midnight", "ocean", "sand", "contrast"};
    for (const char* theme : extraThemes) {
        const QString tag = QStringLiteral("%1-1320x860").arg(theme);
        auto window = std::make_unique<MainWindow>(nullptr, QString());
        window->resize(1320, 860);
        window->show();
        spin();
        setTheme(*window, QString::fromLatin1(theme));
        window->resize(1320, 860);
        spin();
        auto* tabs = window->findChild<QTabWidget*>("mainTabs");
        if (tabs) tabs->setCurrentIndex(0);
        spin();
        window->openPath(g_testImg);
        spin();
        runColorRemoval(*window);
        settle();
        shot(window.get(), QStringLiteral("editor-result-%1").arg(tag));
        auto* prefs = window->findChild<QDialog*>("preferencesDialog");
        if (prefs) {
            prefs->show();
            spin();
            shot(prefs, QStringLiteral("preferences-%1").arg(tag));
            prefs->close();
            spin();
        } else {
            std::printf("FALHOU: preferencesDialog ausente\n");
            ++failures;
        }
    }

    std::printf("\n%d capturas guardadas em %s\n", savedCount,
                g_shotDir.toUtf8().constData());
    if (failures == 0)
        std::printf("\nTODOS OS TESTES VISUAIS DA UI PASSARAM\n");
    else
        std::printf("\n%d TESTE(S) VISUAIS FALHARAM\n", failures);
    return failures == 0 ? 0 : 1;
}
