#include "elidelabel.h"
#include "mainwindow.h"
#include "i18n.h"
#include "maskeditcanvas.h"
#include "previewinspector.h"
#include "inferenceworker.h"
#include "batchtabcontroller.h"
#include "updatechecker.h"
#include "optionspanel.h"
#include "preferencesdialog.h"
#include "uiicons.h"
#include "emptystatecard.h"
#include "exportformat.h"
#include "recentfiles.h"
#include "presets.h"
#include "helpwidget.h"
#include "imagepostprocessor.h"
#include "modelmanager.h"
#include "modelpathresolver.h"
#include <QCloseEvent>
#include <QFile>
#include <QFileDialog>
#include <QIcon>
#include <QImageReader>
#include <QImageWriter>
#include <QMessageBox>
#include <QScrollArea>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QProgressBar>
#include <QPlainTextEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>
#include <QSplitter>
#include <QApplication>
#include <QByteArray>
#include <QBuffer>
#include <QPixmap>
#include <QSizePolicy>
#include <QDir>
#include <QFileInfo>
#include <QTimer>
#include <QColorDialog>
#include <QDragEnterEvent>
#include <QDragLeaveEvent>
#include <QDropEvent>
#include <QCloseEvent>
#include <QKeySequence>
#include <QMimeData>
#include <QDrag>
#include <QUrl>
#include <QClipboard>
#include <QDesktopServices>
#include <QFontDatabase>
#include <QFontMetrics>
#include <QUuid>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QResizeEvent>
#include <QScrollBar>
#include <QSettings>
#include <QStyle>
#include <QShortcut>
#include <QSignalBlocker>
#include <QMenu>
#include <QAction>
#include <QTabWidget>
#include <QStackedWidget>
#include <QMenuBar>
#include <QtConcurrent/QtConcurrent>
#include <QWheelEvent>
#include <algorithm>
#include <iostream>

#include "apptheme.h"
#include "savepath.h"

namespace {
// Ctrl+C / Ctrl+V não devem roubar o atalho padrão dos campos de texto.
bool textFieldFocused()
{
    QWidget* w = QApplication::focusWidget();
    return w && (qobject_cast<QLineEdit*>(w)
                 || qobject_cast<QPlainTextEdit*>(w));
}
// C1: aplica o "Fundo ao salvar" sobre um resultado já renderizado
// (efeitos de máscara já presentes; apenas o fundo por baixo + geometria
// continuam). Sem isto o fundo escolhido só aparecia no canvas, não no output.
QImage applyOutputBackground(const QImage& rendered,
                             const ProcessingOptions& opts,
                             const QImage& originalImage,
                             QString* warning = nullptr)
{
    if (opts.backgroundStyle == ProcessingOptions::BgBlurredOriginal
            && !originalImage.isNull()) {
        return ImagePostProcessor::compositeBlurredBackground(
            rendered, originalImage, opts.blurRadius);
    }
    if (opts.backgroundStyle == ProcessingOptions::BgCustomImage
            && !opts.backgroundImagePath.isEmpty()) {
        QImage bgImg = ImagePostProcessor::loadImage(opts.backgroundImagePath);
        if (!bgImg.isNull())
            return ImagePostProcessor::compositeBackgroundImage(rendered, bgImg);
        const QString msg = QStringLiteral(
            "background image could not be loaded: %1 - output keeps a transparent background")
            .arg(opts.backgroundImagePath);
        qWarning().noquote() << "[MainWindow]" << msg;
        if (warning) *warning = msg;
    } else if (opts.backgroundStyle == ProcessingOptions::BgSolidColor) {
        return ImagePostProcessor::compositeBackground(rendered, opts.backgroundColor);
    }
    return rendered;
}

// Re-aplica edições de pincel (pixéis onde oldEdited != oldBase) sobre
// um render novo, para não perder correções manuais ao mudar efeitos.
QImage mergePincelEdits(const QImage& newRendered,
                        const QImage& oldBase,
                        const QImage& oldEdited)
{
    if (oldBase.isNull() || oldEdited.isNull() || newRendered.isNull())
        return newRendered;
    if (oldBase.size() != oldEdited.size()
            || oldBase.size() != newRendered.size())
        return newRendered;
    QImage merged = newRendered.convertToFormat(QImage::Format_RGBA8888);
    const QImage base = oldBase.convertToFormat(QImage::Format_RGBA8888);
    const QImage edited =
        oldEdited.convertToFormat(QImage::Format_RGBA8888);
    const int w = merged.width();
    const int h = merged.height();
    for (int y = 0; y < h; ++y) {
        QRgb* out = reinterpret_cast<QRgb*>(merged.scanLine(y));
        const QRgb* b = reinterpret_cast<const QRgb*>(base.constScanLine(y));
        const QRgb* e = reinterpret_cast<const QRgb*>(
            edited.constScanLine(y));
        for (int x = 0; x < w; ++x)
            if (e[x] != b[x]) out[x] = e[x];
    }
    return merged;
}

} // namespace

QColor MainWindow::currentBackgroundColor() const {
    int idx = bgColorCombo_->currentIndex();
    if (idx == 0) return QColor();
    if (idx == 1) return Qt::white;
    if (idx == 2) return Qt::black;
    if (idx == 3) return customBgColor_;
    return QColor();
}

ProcessingOptions MainWindow::currentProcessingOptions() const
{
    ProcessingOptions options;
    options.modelPath = modelPathEdit_->text();
    options.cleanNoise = noiseCheckBox_->isChecked();
    options.alphaThreshold = noiseThresholdSpin_->value();
    options.refineEdges = refineCheckBox_->isChecked();
    options.edgeRefinementIntensity =
        edgeRefinementSpin_->value() / 100.0f;
    options.backgroundColor = currentBackgroundColor();

    const int bgIdx = bgColorCombo_->currentIndex();
    if (bgIdx == 4) {
        options.backgroundStyle = ProcessingOptions::BgBlurredOriginal;
    } else if (bgIdx == 5 && !customBgImagePath_.isEmpty()) {
        options.backgroundStyle = ProcessingOptions::BgCustomImage;
        options.backgroundImagePath = customBgImagePath_;
    } else if (options.backgroundColor.isValid()) {
        options.backgroundStyle = ProcessingOptions::BgSolidColor;
    } else {
        options.backgroundStyle = ProcessingOptions::BgTransparent;
    }

    options.stickerOutline = stickerCheckBox_->isChecked();
    options.stickerWidth = stickerWidthSpin_->value();
    options.stickerColor = stickerColor_;

    options.dropShadow = shadowCheckBox_->isChecked();
    options.shadowBlur = shadowBlurSpin_->value();
    options.shadowOffsetX = shadowOffsetXSpin_->value();
    options.shadowOffsetY = shadowOffsetYSpin_->value();
    options.shadowOpacity = shadowOpacitySpin_->value() / 100.0f;

    options.jpegQuality = exportQualitySpin_->value();
    options.webpQuality = exportQualitySpin_->value();
    options.pngCompression = pngCompressionSpin_->value();
    options.preserveMetadata = preserveMetadataCheckBox_->isChecked();
    options.resizeWidth = outputWidthSpin_->value();
    options.resizeHeight = outputHeightSpin_->value();
    options.rotationDegrees = rotationCombo_->currentData().toInt();
    options.flipHorizontal = flipHCheckBox_->isChecked();
    options.flipVertical = flipVCheckBox_->isChecked();

    options.chromaDespill = chromaDespillSpin_->value() / 100.0f;
    options.chromaFeather = chromaFeatherSpin_->value();

    // C5: modo Cor/Chroma Key no Lote + detecção do modo de remoção.
    options.useColorRemoval = removalMethodCombo_->currentIndex() == 1;
    options.chromaKeyColor = keyColor_;
    options.chromaKeyTolerance = colorToleranceSpin_->value();
    options.chromaKeyContiguous = colorContiguousCheckBox_->isChecked();
    options.chromaKeyPreservePixelArt = colorPixelArtCheckBox_->isChecked();

    return options;
}

MainWindow::MainWindow(QWidget* parent, const QString& modelPath)
    : QMainWindow(parent),
      workspaceStack_(new QStackedWidget),
      dropZoneWidget_(nullptr),
      previewContainer_(nullptr),
      imageStatusLabel_(new ElideLabel(TR("No image selected"))),
      statusMessageLabel_(new ElideLabel),
      originalLabel_(new QLabel(TR("No image"))),
      imageNameLabel_(new ElideLabel(TR("No image selected"))),
      zoomLabel_(new QLabel("100%")),
      originalScroll_(new QScrollArea),
      resultScroll_(new QScrollArea),
      modelCombo_(new QComboBox),
      modelPathEdit_(new QLineEdit),
      btnOpen_(new QPushButton(TR("Open image"))),
      themeModeCombo_(new QComboBox),
      providerCombo_(new QComboBox),
      btnRemove_(new QPushButton(TR("Remove background"))),
      btnSave_(new QPushButton(TR("Save image"))),
      btnCopy_(new QPushButton),
      btnCopyTransparent_(new QPushButton),
      btnLoadModel_(new QPushButton(TR("Browse..."))),
      btnUndo_(new QPushButton(TR("Undo"))),
      btnRedo_(new QPushButton(TR("Redo"))),
      btnAutoCrop_(new QPushButton(TR("Auto-Crop"))),
      btnDragOut_(new QPushButton(TR("Drag result"))),
      revertOriginal_(new QPushButton(TR("Revert to original"))),
      presetCombo_(new QComboBox),
      bgColorCombo_(new QComboBox),
      brushModeCombo_(new QComboBox),
      brushRadiusSpin_(new QSpinBox),
      noiseThresholdSpin_(new QSpinBox),
      refineCheckBox_(new QCheckBox(TR("Refine edges"))),
      edgeRefinementSpin_(new QDoubleSpinBox),
      noiseCheckBox_(new QCheckBox(TR("Clean noise"))),
      stickerCheckBox_(new QCheckBox(TR("Sticker outline"))),
      stickerWidthSpin_(new QSpinBox),
      stickerColorButton_(new QPushButton),
      shadowCheckBox_(new QCheckBox(TR("Drop shadow"))),
      shadowBlurSpin_(new QSpinBox),
      shadowOffsetXSpin_(new QSpinBox),
      shadowOffsetYSpin_(new QSpinBox),
      shadowOpacitySpin_(new QDoubleSpinBox),
      removalMethodCombo_(new QComboBox),
      aiRemovalWidget_(new QWidget),
      colorRemovalWidget_(new QWidget),
      btnKeyColorSample_(new QPushButton),
      btnAutoDetectKeyColor_(new QPushButton(TR("Detect background"))),
      colorToleranceSpin_(new QSpinBox),
      colorContiguousCheckBox_(new QCheckBox(TR("Connected only (Wand)"))),
      colorPixelArtCheckBox_(new QCheckBox(TR("Pixel Art mode (sharp edges)"))),
      chromaDespillSpin_(new QDoubleSpinBox),
      chromaFeatherSpin_(new QSpinBox),
      btnRemoveByColor_(new QPushButton(TR("Remove background color"))),
      keyColor_(QColor(255, 0, 255)),
      saveFormatCombo_(new QComboBox),
      exportQualitySpin_(new QSpinBox),
      pngCompressionSpin_(new QSpinBox),
      preserveMetadataCheckBox_(new QCheckBox(
          TR("Preserve metadata (EXIF)"))),
      outputWidthSpin_(new QSpinBox),
      outputHeightSpin_(new QSpinBox),
      rotationCombo_(new QComboBox),
      progressBar_(new QProgressBar),
      logEdit_(new QPlainTextEdit),
      maskEditCanvas_(new MaskEditCanvas(this)),
      zoomDebounce_(new QTimer(this)),
      customBgColor_(QColor()),
      // Ordem igual a da declaracao na classe (evita -Wreorder).
      inference_(new InferenceWorker(this)),
      modelCache_(inference_->cache()),
      preview_(new PreviewInspector(this)),
      batch_(new BatchTabController(this)),
      updateChecker_(new UpdateChecker(this))
{
    originalLabel_->setAlignment(Qt::AlignCenter);

    originalScroll_->setWidget(originalLabel_);
    originalScroll_->setWidgetResizable(false);
    originalScroll_->setAlignment(Qt::AlignCenter);

    maskEditCanvas_->setMinimumSize(320, 240);
    maskEditCanvas_->setSizePolicy(
        QSizePolicy::Expanding, QSizePolicy::Expanding);
    resultScroll_->setWidget(maskEditCanvas_);
    resultScroll_->setWidgetResizable(false);
    resultScroll_->setAlignment(Qt::AlignCenter);

    // A lista de modelos inclui os instalados na aba "Modelos";
    // a selecao preferida (CLI ou QSettings) e aplicada no fim do
    // construtor, depois de restaurar as preferencias.
    populateModelCombo();
    modelPathEdit_->setMinimumWidth(0);

    configureWidgets();

    // Reescalar os previews em cada evento de resize e caro: acumula
    // 40 ms e recalcula uma unica vez quando o utilizador para de
    // arrastar a janela.
    zoomDebounce_->setSingleShot(true);
    zoomDebounce_->setInterval(40);
    connect(zoomDebounce_, &QTimer::timeout,
            this,          &MainWindow::updatePreviewZoom);

    QWidget* header = createHeaderBar();
    QWidget* workspace = createWorkspace();
    QWidget* editorSplitter = createInspectorSplitter(workspace);
    createTabs(editorSplitter);
    mainLayout_ = new QVBoxLayout();
    mainLayout_->setContentsMargins(16, 8, 16, 16);
    mainLayout_->setSpacing(10);
    mainLayout_->addWidget(header);
    mainLayout_->addWidget(progressBar_);
    mainLayout_->addWidget(mainTabs_, 1);
    auto* central = new QWidget(this);
    central->setLayout(mainLayout_);
    central->setObjectName("studioRoot");
    setCentralWidget(central);
    AppTheme::applySystemWindowEffects(this);

    // O tema (paleta Fusion + QSS global) e aplicado por
    // AppTheme::apply() em main.cpp; o botao de tema alterna
    // em tempo de execucao e persiste em QSettings.

    setWindowTitle("Aletheia " ALETHEIA_VERSION);
    setMinimumSize(900, 600);
    resize(1320, 860);

    connectSignals();
    restoreSettings();
    // restoreSettings pode ter restaurado a cor alvo: atualizar o botao.
    updateKeyColorButton();

    createMenus();
    // Modelo preferido: o argumento da linha de comandos tem
    // prioridade; sem argumento, usa o ultimo guardado em QSettings.
    QString preferred = modelPath;
    if (preferred.isEmpty()) {
        preferred = QSettings("aletheia", "aletheia")
                        .value("model/path").toString();
    }
    if (!preferred.isEmpty()) {
        const int idx = modelCombo_->findData(preferred);
        if (idx >= 0) {
            modelCombo_->setCurrentIndex(idx);
        } else {
            modelPathEdit_->setText(preferred);
            modelCombo_->setCurrentIndex(modelCombo_->count() - 1);
        }
    } else {
        // Primeiro arranque sem preferencia: escolher o primeiro modelo
        // instalado (o recomendado), nao o caminho personalizado vazio
        // — sem isto a primeira remocao por IA falhava com "modelo
        // indisponivel" ate o utilizador escolher um modelo a mao.
        for (int i = 0; i < modelCombo_->count(); ++i) {
            const QString path = modelCombo_->itemData(i).toString();
            if (path.isEmpty()) continue;
            modelCombo_->setCurrentIndex(i);
            modelPathEdit_->setText(path);
            break;
        }
    }

    updateWorkspaceStack();

    // Verificacao de nova versao (assincrona, silenciosa em falha).
    connect(updateChecker_, &UpdateChecker::updateAvailable,
            this, &MainWindow::showUpdateBanner);
    updateChecker_->check();
}

QWidget* MainWindow::createEmptyStateWidget()
{
    auto* container = new QWidget;
    auto* outerLayout = new QVBoxLayout(container);
    outerLayout->setContentsMargins(24, 24, 24, 24);
    outerLayout->setAlignment(Qt::AlignCenter);

    auto* card = new EmptyStateCard;
    connect(card, &EmptyStateCard::openRequested,
            this, &MainWindow::openImage);
    connect(card, &EmptyStateCard::pasteRequested,
            this, &MainWindow::pasteImageFromClipboard);
    connect(card, &EmptyStateCard::modelsRequested,
            this, [this]() {
        if (mainTabs_ && modelManager_) {
            const int index = mainTabs_->indexOf(modelManager_);
            if (index >= 0) mainTabs_->setCurrentIndex(index);
        }
    });
    outerLayout->addWidget(card, 0, Qt::AlignCenter);
    return container;
}

void MainWindow::updateWorkspaceStack()
{
    preview_->updateWorkspaceStack();
}

void MainWindow::editingDone()
{
    // Durante uma inferencia/lote o canvas fica desativado; ainda
    // assim, ignorar edicoes evita substituir o resultado antigo por
    // engano caso algum evento chegue fora de tempo.
    if (isBusy_) return;
    preview_->setResult(maskEditCanvas_->getEditedImage());
    updateExportActions();
    // NAO re-setImage: o canvas ja invalidou o renderCache_ e mantem o
    // historico de undo/redo; re-carregar reiniciava o historico.
    updatePreviewZoom();
}

void MainWindow::revertToOriginal()
{
    // C4: volta à imagem original; descarta remoção, efeitos + edições.
    if (isBusy_ || preview_->originalImage().isNull()) return;
    maskBaseImage_ = QImage();
    preview_->setResult(preview_->originalImage());
    updateExportActions();
    updateResultDisplay();
    logEdit_->appendPlainText(
        "[OK] " + TR("Reverted to original image."));
    btnAutoCrop_->setEnabled(true);
    btnDragOut_->setEnabled(true);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    AppTheme::applySystemWindowEffects(this);
    // Responsividade: em janelas estreitas esconde controlos secundários
    // da toolbar de canvas e reduz o inspector, para nada ser recortado.
    const bool narrow = width() < 1000;
    static const QStringList kSecondary = {
        QStringLiteral("actualSizeButton"),
    };
    for (const QString& name : kSecondary)
        if (QPushButton* b = findChild<QPushButton*>(name)) b->setVisible(!narrow);
    // O inspector nao tem teto fixo por largura da janela: quem manda e
    // o divisor (contentSplitter) entre 260 e 520px, com rolagem so
    // vertical. Limitar aqui a 320/340/360 recortava os campos mesmo
    // com a janela grande.
    zoomDebounce_->start();
}

void MainWindow::setPreviewZoom(int percent)
{
    preview_->setPreviewZoom(percent);
}

void MainWindow::zoomAt(int percent, const QPoint& globalPos)
{
    preview_->zoomAt(percent, globalPos);
}

void MainWindow::updatePreviewZoom()
{
    preview_->updatePreviewZoom();
}

void MainWindow::updateWindowTitle()
{
    const QString base = QStringLiteral("Aletheia %1").arg(ALETHEIA_VERSION);
    if (currentImagePath_.isEmpty()) {
        setWindowTitle(base);
    } else {
        setWindowTitle(base + " — " + QFileInfo(currentImagePath_).fileName());
    }
}

void MainWindow::addToRecentFiles(const QString& path)
{
    // Insere no topo, remove duplicados, limita e persiste.
    recentFiles_.add(path);
    rebuildRecentMenu();
}

void MainWindow::rebuildRecentMenu()
{
    if (!recentMenu_) return;
    recentMenu_->clear();
    const QStringList files = recentFiles_.files();
    if (files.isEmpty()) {
        QAction* none = recentMenu_->addAction(
            TR("(empty)"));
        none->setEnabled(false);
        return;
    }
    for (const QString& f : files) {
        if (!QFile::exists(f)) continue; // ficheiro ja nao existe
        QAction* act = recentMenu_->addAction(QFileInfo(f).fileName());
        act->setToolTip(f);
        act->setData(f);
        connect(act, &QAction::triggered, this, &MainWindow::openRecentFile);
    }
    recentMenu_->addSeparator();
    QAction* clear = recentMenu_->addAction(TR("Clear list"));
    connect(clear, &QAction::triggered, this, [this]() {
        recentFiles_.clear();
        rebuildRecentMenu();
    });
}

void MainWindow::openRecentFile()
{
    auto* act = qobject_cast<QAction*>(sender());
    if (!act) return;
    const QString path = act->data().toString();
    if (!path.isEmpty() && QFile::exists(path))
        openPath(path);
    else
        QMessageBox::warning(this, TR("Error"),
            TR("The file no longer exists:\n") + path);
}

void MainWindow::openImage() {
    if (isBusy_) return;
    const QString path = QFileDialog::getOpenFileName(
        this, TR("Open image"),
        !batch_->folderEdit()->text().isEmpty()
            ? batch_->folderEdit()->text() : QDir::homePath(),
        TR("Images (*.png *.jpg *.jpeg *.bmp *.webp *.tiff)"));
    if (path.isEmpty()) return;
    openPath(path);
}

void MainWindow::openPath(const QString& path) {
    // setAutoTransform aplica a orientacao EXIF (fotos de telemovel).
    const QImage img = ImagePostProcessor::loadImageExif(path);
    if (img.isNull()) {
        QString hint;
        ImagePostProcessor::isFormatSupported(path, &hint);
        QString msg = TR("Could not load:\n")
                + path;
        if (!hint.isEmpty()) {
            const QString suffix = QFileInfo(path).suffix().toLower();
            if (ImagePostProcessor::pluginDependentExtensions().contains(suffix)) {
                msg += TR("\n\nThe .%1 format requires the 'qt6-image-formats-plugins' package (HEIC/AVIF/WebP).")
                          .arg(suffix.toUpper());
            } else {
                msg += "\n\n" + hint;
            }
        }
        QMessageBox::warning(this, TR("Error"), msg);
        return;
    }
    // Aviso para imagens muito grandes: o processamento usa memoria
    // proporcional a w*h (máscara, flood-fill, undo stack).
    const qint64 megapixels =
        static_cast<qint64>(img.width()) * img.height() / 1000000;
    if (megapixels > 50) {
        QMessageBox::warning(this, TR("Large image"),
            TR("This image is %1 MP. Processing may be slow and use a lot of RAM. Consider resizing it first.")
                .arg(megapixels));
    }

    ++imageGeneration_;
    preview_->clearResult();
    maskBaseImage_ = QImage();
    btnSave_->setEnabled(false);
    btnCopy_->setEnabled(false);
    btnCopyTransparent_->setEnabled(false);
    btnAutoCrop_->setEnabled(false);
    btnDragOut_->setEnabled(false);
    preview_->setOriginal(img);
    currentImagePath_ = path;
    // Nome + tamanho do ficheiro na barra de ferramentas.
    {
        const qint64 sizeBytes = QFileInfo(path).size();
        QString sizeStr;
        if (sizeBytes >= 1024 * 1024)
            sizeStr = QStringLiteral("%1 MB").arg(sizeBytes / 1048576.0, 0, 'f', 1);
        else if (sizeBytes >= 1024)
            sizeStr = QStringLiteral("%1 KB").arg(sizeBytes / 1024.0, 0, 'f', 1);
        else
            sizeStr = QStringLiteral("%1 B").arg(sizeBytes);
        // ElideLabel guarda o nome completo e mostra-o no tooltip
        // quando truncado (nomes longos em janelas estreitas).
        imageNameLabel_->setText(
            QStringLiteral("%1  (%2)").arg(QFileInfo(path).fileName(), sizeStr));
    }
    updateWindowTitle();
    addToRecentFiles(path);
    // O canvas do resultado e limpo por completo: sem isto, Salvar e
    // Copiar continuavam a exportar a imagem anterior.
    maskEditCanvas_->clearImage();
    // Se o modo Comparar estiver ativo, o lado "antes" passa a ser a
    // imagem recem-aberta.
    maskEditCanvas_->setCompareImage(img);
    keyColor_ = ImagePostProcessor::detectCornerColor(img);
    updateKeyColorButton();
    btnAutoDetectKeyColor_->setEnabled(true);
    btnRemoveByColor_->setEnabled(true);
    logEdit_->appendPlainText("[INFO] " + TR("Loaded: ") + path);
}

void MainWindow::loadModel() {
    if (isBusy_) return;
    QString path = QFileDialog::getOpenFileName(
        this, TR("Load ONNX model"),
        QDir::homePath(), "ONNX (*.onnx)");
    if (path.isEmpty()) return;
    // Seleciona "Caminho customizado" sem deixar o slot limpar o
    // caminho escolhido; o indice fixo (2) apontava para outro modelo
    // quando havia modelos descarregados.
    {
        const QSignalBlocker blocker(modelCombo_);
        const int customIdx = modelCombo_->findData(QString());
        modelCombo_->setCurrentIndex(
            customIdx >= 0 ? customIdx : modelCombo_->count() - 1);
    }
    modelPathEdit_->setText(path);
    resetModel();
    logEdit_->appendPlainText(
        "[INFO] " + TR("Model set: ") + path);
}

void MainWindow::modelIndexChanged(int index) {
    if (index < 0 || index >= modelCombo_->count()) return;
    QString path = modelCombo_->itemData(index).toString();
    modelPathEdit_->setText(path);
    resetModel();

    // Pré-carregar modelo em background para evitar bloqueio na primeira inferência
    if (!path.isEmpty() && QFile::exists(path)) {
        logEdit_->appendPlainText("[INFO] " + TR("Preloading model..."));
        (void)QtConcurrent::run([cache = modelCache_, path]() {
            try {
                // Aquece a MESMA cache usada pela inferencia. Antes o
                // pré-carregamento usava outra cache (a estatica de
                // BackgroundRemover::get) e destruia a sessao no fim,
                // obrigando a ler o modelo outra vez na inferencia.
                (void)InferenceWorker::obtainRemover(cache, path, nullptr);
            } catch (const std::exception&) {
                // Log silencioso; o erro sera mostrado na inferencia.
            }
        });
    }
}

void MainWindow::bgColorChanged(int index) {
    if (presetCombo_->currentIndex() != 0) {
        const QSignalBlocker blocker(presetCombo_);
        presetCombo_->setCurrentIndex(0);
    }
    if (index == 3) {
        QColor color = QColorDialog::getColor(
            customBgColor_.isValid() ? customBgColor_ : Qt::white,
            this, TR("Choose background color"));
        if (color.isValid()) {
            customBgColor_ = color;
            bgColorCombo_->setItemData(3,
                QVariant::fromValue(color));
            bgColorCombo_->setItemText(3, color.name());
            bgColorCombo_->setCurrentIndex(3);
        } else {
            bgColorCombo_->setCurrentIndex(0);
        }
    } else if (index == 5) {
        const QString path = QFileDialog::getOpenFileName(
            this, TR("Choose background image"),
            QDir::homePath(),
            TR("Images (*.png *.jpg *.jpeg *.bmp *.webp *.tiff)"));
        if (!path.isEmpty()) {
            customBgImagePath_ = path;
            bgColorCombo_->setItemText(5, QFileInfo(path).fileName());
        } else if (customBgImagePath_.isEmpty()) {
            bgColorCombo_->setCurrentIndex(0);
        }
    }
    if (!preview_->resultImage().isNull()) {
        maskEditCanvas_->setBackgroundColor(currentBackgroundColor());
        updateCanvasOutputBackground();
    }
}

void MainWindow::removeBackground() {
    if (preview_->originalImage().isNull()) {
        QMessageBox::warning(this, TR("Warning"),
            TR("Open an image first."));
        return;
    }
    if (inference_->isRunning()) {
        // Cancela incondicionalmente: o worker trata do caso de o modelo
        // ainda estar a carregar (flag cancelRequested).
        inference_->cancel();
        logEdit_->appendPlainText("[INFO] " + TR("Cancellation requested."));
        return;
    }
    // Bloquear se outro job estiver ativo (lote, cor, save, copy, crop).
    if (isBusy_ || batch_->isRunning() || colorWatcher_.isRunning()
        || saveWatcher_.isRunning() || postProcessWatcher_.isRunning()
        || autoCropWatcher_.isRunning()) {
        if (batch_->isRunning()) {
            batch_->requestCancel();
            logEdit_->appendPlainText("[INFO] " + TR("Batch cancellation requested."));
        }
        return;
    }

    // A inferencia corre numa thread de trabalho: a janela continua
    // reativa e o modelo e carregado la dentro (pode demorar segundos).
    setUiBusy(true);
    progressBar_->setRange(0, 0);
    progressBar_->setValue(0);
    progressBar_->setVisible(true);
    logEdit_->appendPlainText(
        "[INFO] " + TR("Removing background..."));

    ProcessingOptions options = currentProcessingOptions();
    // A cor de fundo e apenas uma pre-visualizacao na imagem unica;
    // manter a mascara transparente permite continuar editando-a.
    options.backgroundColor = QColor();

    // Se outra imagem for aberta durante a inferencia, este numero
    // muda e o resultado antigo e descartado ao chegar.
    const quint64 generation = imageGeneration_;

    // O modelo e carregado DENTRO da thread de trabalho: a janela nao
    // congela enquanto o ONNX le o ficheiro (176 MB no U2-Net). Se o
    // modelo nao existir ou for invalido, o worker devolve o erro e
    // este chega pelo mesmo caminho (log + dialogo).
    inference_->start(preview_->originalImage(),
                      options.modelPath, generation);
}

void MainWindow::onRemoveFinished(const InferenceResult& res)
{
    progressBar_->setVisible(false);
    progressBar_->setRange(0, 100);
    progressBar_->setValue(0);
    setUiBusy(false);

    // A imagem pode ter sido trocada enquanto a inferencia corria.
    // Nunca aplicar o resultado antigo sobre a imagem nova.
    if (res.generation != imageGeneration_) {
        logEdit_->appendPlainText("[INFO] " + TR("Result from a previous image ignored."));
        emit jobFinished();
        maybeCloseAfterJobs();
        return;
    }
    if (!res.error.isEmpty()) {
        logEdit_->appendPlainText("[ERROR] " + res.error);
        // Sinal antes do dialogo: consumidores automaticos (ex.: a
        // ferramenta de screenshots em modo offscreen) nao ficam
        // bloqueados por uma caixa modal.
        emit jobFinished();
        // Durante o fecho nao bloquear a janela com uma caixa modal.
        if (!closeRequested_) {
            QMessageBox::critical(this, TR("Error"),
                TR("Failed to remove the background:\n") + res.error);
        }
        maybeCloseAfterJobs();
        return;
    }
    // Guarda a mascara crua como base para o live preview; aplica os
    // efeitos de mascara (sticker/sombra/limiar/refinamento) no preview.
    maskBaseImage_ = res.image;
    {
        ProcessingOptions fx = currentProcessingOptions();
        fx.backgroundStyle = ProcessingOptions::BgTransparent;
        fx.backgroundColor = QColor();
        preview_->setResult(
            ImagePostProcessor::applyMaskEffects(res.image, fx,
                                                 preview_->originalImage()));
    }
    updateExportActions();
    updateResultDisplay();
    btnAutoCrop_->setEnabled(true);
    btnDragOut_->setEnabled(true);
    logEdit_->appendPlainText("[OK] " + TR("Background removed."));
    // Mostra o provider e a resolucao de entrada do modelo usado (GPU vs
    // CPU fica visivel no log; o BackgroundRemover guarda-os em cache).
    {
        QMutexLocker lock(&modelCache_->mutex);
        if (modelCache_->remover) {
            logEdit_->appendPlainText(
                QString("[INFO] %1: %2 · %3×%4")
                    .arg(TR("Model"),
                         modelCache_->remover->provider(),
                         QString::number(modelCache_->remover->inputSize()),
                         QString::number(modelCache_->remover->inputSize())));
        }
    }
    emit jobFinished();
    maybeCloseAfterJobs();
}

void MainWindow::saveResult() {
    if (isBusy_) return;
    if (preview_->resultImage().isNull()) {
        QMessageBox::warning(this, TR("Warning"),
            TR("Remove the background first."));
        return;
    }

    const QString extension =
        ExportFormat::extensionForIndex(saveFormatCombo_->currentIndex());
    QSettings settings("aletheia", "aletheia");
    QString startDir = settings.value("output/lastSaveDir").toString();
    if (startDir.isEmpty() || !QDir(startDir).exists()) {
        startDir = currentImagePath_.isEmpty()
            ? QDir::homePath()
            : QFileInfo(currentImagePath_).absolutePath();
    }
    QString path = QFileDialog::getSaveFileName(
        this, TR("Save image"), startDir,
        ExportFormat::filterForIndex(saveFormatCombo_->currentIndex()));
    if (path.isEmpty()) return;
    const QString typedPath = path;
    const QString typedSuffix = QFileInfo(path).suffix();
    path = savePathWithExtension(
        path, extension,
        extension == "jpg" ? QStringList() << "jpeg"
                            : QStringList());
    if (path != typedPath && !typedSuffix.isEmpty()) {
        logEdit_->appendPlainText(
            "[INFO] " + TR("Extension adjusted to the chosen format: ") + path);
    }

    if (!QImageWriter::supportedImageFormats().contains(
            extension.toLatin1())) {
        QMessageBox::warning(this, TR("Warning"),
            TR("Format %1 is not supported by this Qt installation (on Linux install the 'qt6-image-formats-plugins' package). Use PNG instead.")
                .arg(extension.toUpper()));
        return;
    }

    ProcessingOptions saveOptions = currentProcessingOptions();
    saveOptions.outputFormat = extension;
    // Formatos sem canal alfa precisam de fundo solido, senao o Qt
    // compoe sobre preto e o resultado surpreende.
    const bool alphaFreeOutput = !ExportFormat::isAlphaCapableIndex(
        saveFormatCombo_->currentIndex());
    const bool fellBackToWhite = ExportFormat::applyAlphaSafeBackground(
        saveOptions, currentBackgroundColor().isValid());
    if (fellBackToWhite && alphaFreeOutput) {
        logEdit_->appendPlainText("[INFO] " + TR("Alpha-less format: white background applied on save."));
    }

    // O pós-processamento e a escrita (sticker, sombra, geometria,
    // qualidade e metadados) correm na thread de trabalho para não
    // congelar a interface com imagens grandes.
    pendingSavePath_ = path;
    const QString sourcePath = currentImagePath_;
    const QImage originalImage = preview_->originalImage();
    setUiBusy(true);
    progressBar_->setRange(0, 0);
    progressBar_->setValue(0);
    progressBar_->setVisible(true);
    btnSave_->setEnabled(false);
    logEdit_->appendPlainText(
        "[INFO] " + TR("Processing image for save..."));
    saveWatcher_.setFuture(QtConcurrent::run(
        [img = preview_->resultImage(), opts = saveOptions,
         outPath = path,
         source = sourcePath,
         orig = originalImage]() -> SaveOutcome {
            // O resultado do preview ja tem os efeitos de mascara
            // (sticker/sombra/limiar) aplicados pelo worker; no export
            // aplicamos apenas o fundo escolhido + geometria (crop/rotacao/
            // resize) para nao duplicar efeitos.
            QString bgWarning;
            const QImage processed =
                ImagePostProcessor::applyGeometry(
                    applyOutputBackground(img, opts, orig, &bgWarning), opts);
            QString error;
            const bool success = ImagePostProcessor::saveImage(
                processed, outPath, opts, source, &error);
            if (success && error.isEmpty())
                error = bgWarning; // aviso nao-fatal (ex.: fundo customizado ilegivel)
            return { success, error };
        }));
}

void MainWindow::onSaveProcessingFinished()
{
    progressBar_->setVisible(false);
    progressBar_->setRange(0, 100);
    progressBar_->setValue(0);
    setUiBusy(false);
    btnSave_->setEnabled(true);

    const SaveOutcome outcome = saveWatcher_.result();
    const QString path = pendingSavePath_;

    QSettings settings("aletheia", "aletheia");
    if (!outcome.success) {
        QMessageBox::critical(this, TR("Error"),
            TR("Could not save:\n") + path + "\n" + outcome.error);
    } else {
        settings.setValue("output/lastSaveDir",
                          QFileInfo(path).absolutePath());
        if (!outcome.error.isEmpty())
            logEdit_->appendPlainText(
                "[WARN] " + outcome.error);
        QMessageBox::information(this, TR("OK"),
            TR("Saved:\n") + path);
        logEdit_->appendPlainText(
            "[OK] " + TR("Image saved: ") + path);
    }
    emit jobFinished();
    maybeCloseAfterJobs();
}


void MainWindow::copyResult()
{
    if (isBusy_ || textFieldFocused()) return;
    if (preview_->resultImage().isNull()) {
        QMessageBox::warning(this, TR("Warning"),
            TR("Remove the background first."));
        return;
    }
    // O pós-processamento (sticker/sombra) corre na thread de trabalho
    // para nao congelar a UI; a copia acontece em onPostProcessFinished().
    pendingAction_ = PendingAction::CopyToClipboard;
    pendingPostOptions_ = currentProcessingOptions();
    setUiBusy(true);
    progressBar_->setRange(0, 0);
    progressBar_->setVisible(true);
    postProcessWatcher_.setFuture(QtConcurrent::run(
        [img = preview_->resultImage(), opts = pendingPostOptions_,
         orig = preview_->originalImage()]() {
            // Resultado do preview ja tem efeitos de mascara; aplica o
            // fundo escolhido + geometria (crop/rotacao/resize).
            return ImagePostProcessor::applyGeometry(
                applyOutputBackground(img, opts, orig), opts);
        }));
}

void MainWindow::onPostProcessFinished()
{
    progressBar_->setVisible(false);
    progressBar_->setRange(0, 100);
    setUiBusy(false);

    const QImage result = postProcessWatcher_.result();
    const PendingAction action = pendingAction_;
    pendingAction_ = PendingAction::None;

    if (action == PendingAction::CopyToClipboard) {
        QApplication::clipboard()->setImage(result);
        logEdit_->appendPlainText(
            "[OK] " + TR("Result copied to the clipboard."));
    } else if (action == PendingAction::CopyTransparent) {
        const QImage image = result.convertToFormat(QImage::Format_RGBA8888);
        QByteArray pngData;
        QBuffer buffer(&pngData);
        buffer.open(QIODevice::WriteOnly);
        QImageWriter writer(&buffer, "PNG");
        if (!writer.write(image)) {
            QMessageBox::warning(this, TR("Warning"),
                TR("Failed to encode PNG for clipboard."));
        } else {
            QMimeData* mime = new QMimeData;
            mime->setData("image/png", pngData);
            mime->setImageData(image);
            QApplication::clipboard()->setMimeData(mime);
            logEdit_->appendPlainText(
                "[OK] " + TR("Transparent PNG copied to clipboard."));
        }
    } else if (action == PendingAction::DragOut) {
        const QString tempDir = QDir::tempPath();
        const QString baseName = currentImagePath_.isEmpty()
            ? QStringLiteral("bg_removed")
            : QFileInfo(currentImagePath_).completeBaseName()
                  + QStringLiteral("_rembg");
        // Nome unico para nao colidir com arrastos anteriores nem entre
        // instancias; limpa arrastos com mais de 24h para nao acumular.
        const QDir tempDirObj(tempDir);
        const QDateTime maxAge = QDateTime::currentDateTime().addDays(-1);
        for (const QFileInfo& stale : tempDirObj.entryInfoList(
                 QStringList{QStringLiteral("*_rembg_*.png"),
                             QStringLiteral("bg_removed_*.png")},
                 QDir::Files)) {
            if (stale.lastModified() < maxAge)
                QFile::remove(stale.absoluteFilePath());
        }
        const QString tempPath = QDir(tempDir).filePath(
            baseName + QStringLiteral("_")
            + QUuid::createUuid().toString(QUuid::Id128).left(8)
            + QStringLiteral(".png"));
        if (!result.save(tempPath, "PNG")) {
            QMessageBox::warning(this, TR("Warning"),
                TR("Could not write the temporary file:\n") + tempPath);
        } else {
            auto* drag = new QDrag(this);
            auto* mimeData = new QMimeData;
            mimeData->setImageData(result);
            mimeData->setUrls({QUrl::fromLocalFile(tempPath)});
            drag->setMimeData(mimeData);
            const QPixmap preview = QPixmap::fromImage(
                result.scaled(128, 128, Qt::KeepAspectRatio,
                              Qt::SmoothTransformation));
            drag->setPixmap(preview);
            drag->setHotSpot(QPoint(preview.width() / 2, preview.height() / 2));
            drag->exec(Qt::CopyAction);
        }
    }
    emit jobFinished();
    maybeCloseAfterJobs();
}

void MainWindow::copyTransparentResult()
{
    if (isBusy_) return;
    if (preview_->resultImage().isNull()) {
        QMessageBox::warning(this, TR("Warning"),
            TR("Remove the background first."));
        return;
    }

    // O mesmo pipeline de exportacao e usado, mas sem fundo: sticker,
    // sombra, limpeza e geometria sao aplicados uma unica vez.
    ProcessingOptions options = currentProcessingOptions();
    options.backgroundStyle = ProcessingOptions::BgTransparent;
    options.backgroundColor = QColor();
    pendingAction_ = PendingAction::CopyTransparent;
    pendingPostOptions_ = options;
    setUiBusy(true);
    progressBar_->setRange(0, 0);
    progressBar_->setValue(0);
    progressBar_->setVisible(true);
    postProcessWatcher_.setFuture(QtConcurrent::run(
        [img = preview_->resultImage(), opts = pendingPostOptions_]() {
            return ImagePostProcessor::applyGeometry(img, opts);
        }));
}

void MainWindow::onSaveFormatChanged(int index)
{
    // PNG e WebP guardam transparencia; JPEG funde sobre o fundo
    // escolhido. A qualidade aplica-se a JPEG/WebP e a compressao a PNG.
    exportQualitySpin_->setEnabled(!isBusy_ && index != 0);
    pngCompressionSpin_->setEnabled(!isBusy_ && index == 0);
}

void MainWindow::showUpdateBanner(const QString& version)
{
    if (version.isEmpty()) return;

    // Banner clicavel no topo do workspace (widget do UpdateChecker).
    QLabel* banner = updateChecker_->banner();
    const QUrl releasesUrl(QStringLiteral(
        "https://github.com/MarielCarlosFrias/aletheia/releases"));
    banner->setText(
        TR("⬆ <a href=\"%1\" style=\"color:#102217;\">New version %2 available — click to open releases</a>")
            .arg(releasesUrl.toString(), version));
    banner->setVisible(true);

    // Inserido antes do divisor de preview (posicao 0 do workspace).
    if (auto* wl = workspaceLayout()) {
        if (wl->indexOf(banner) < 0)
            wl->insertWidget(0, banner);
    }

    // Evita ligacoes duplicadas se o banner for mostrado mais de uma vez.
    QObject::disconnect(banner, nullptr, this, nullptr);
    connect(banner, &QLabel::linkActivated, this,
            [releasesUrl](const QString&) {
        QDesktopServices::openUrl(releasesUrl);
    });
}

QVBoxLayout* MainWindow::workspaceLayout()
{
    // O workspace e o frame pai da barra de ferramentas de zoom.
    QWidget* w = originalScroll_;
    while (w && w->objectName() != QLatin1String("workspace"))
        w = w->parentWidget();
    return w ? qobject_cast<QVBoxLayout*>(w->layout()) : nullptr;
}

void MainWindow::updateExportActions()
{
    // Salvar/Copiar exigem um resultado pronto: abrir uma imagem nao
    // basta, e durante o processamento ficam desativados.
    const bool ready = !isBusy_ && !preview_->resultImage().isNull();
    btnSave_->setEnabled(ready);
    btnCopy_->setEnabled(ready);
    btnCopyTransparent_->setEnabled(ready);
}

void MainWindow::setUiBusy(bool busy)
{
    isBusy_ = busy;
    btnOpen_->setEnabled(!busy);
    if (busy) {
        btnRemove_->setText(TR("Cancel"));
        btnRemove_->setAccessibleName(TR("Cancel processing"));
        btnRemove_->setAccessibleDescription(
            TR("Cancels the current operation"));
        // A ação inversa (Cancelar) é marcada com o token de risco.
        const AppTheme::Palette theme = AppTheme::palette(AppTheme::isDark());
        btnRemove_->setStyleSheet(QString(
            "QPushButton { background-color: %1; border-color: %1;"
            " color: #FFFFFF; font-weight: 700; }")
            .arg(theme.danger.name()));
    } else {
        btnRemove_->setText(TR("Remove background"));
        btnRemove_->setAccessibleName(TR("Remove background"));
        btnRemove_->setAccessibleDescription(QString());
        btnRemove_->setStyleSheet(QString());
    }
    btnRemove_->setEnabled(true);
    // Manter navegação e seleção de modelo ativa durante inferência para responsividade
    btnLoadModel_->setEnabled(true);
    modelCombo_->setEnabled(true);
    modelPathEdit_->setEnabled(true);
    themeModeCombo_->setEnabled(true);
    providerCombo_->setEnabled(!busy);
    updateExportActions();
    batch_->setBusy(busy);
    saveFormatCombo_->setEnabled(!busy);
    presetCombo_->setEnabled(!busy);
    bgColorCombo_->setEnabled(!busy);
    refineCheckBox_->setEnabled(!busy);
    edgeRefinementSpin_->setEnabled(!busy);
    noiseCheckBox_->setEnabled(!busy);
    noiseThresholdSpin_->setEnabled(!busy);
    stickerCheckBox_->setEnabled(!busy);
    stickerWidthSpin_->setEnabled(!busy);
    stickerColorButton_->setEnabled(!busy);
    shadowCheckBox_->setEnabled(!busy);
    shadowBlurSpin_->setEnabled(!busy);
    shadowOffsetXSpin_->setEnabled(!busy);
    shadowOffsetYSpin_->setEnabled(!busy);
    shadowOpacitySpin_->setEnabled(!busy);
    exportQualitySpin_->setEnabled(!busy && saveFormatCombo_->currentIndex() != 0);
    pngCompressionSpin_->setEnabled(!busy && saveFormatCombo_->currentIndex() == 0);
    outputWidthSpin_->setEnabled(!busy);
    outputHeightSpin_->setEnabled(!busy);
    rotationCombo_->setEnabled(!busy);
    removalMethodCombo_->setEnabled(!busy);
    btnKeyColorSample_->setEnabled(!busy);
    btnAutoDetectKeyColor_->setEnabled(!busy && !preview_->originalImage().isNull());
    colorToleranceSpin_->setEnabled(!busy);
    colorContiguousCheckBox_->setEnabled(!busy);
    colorPixelArtCheckBox_->setEnabled(!busy);
    chromaDespillSpin_->setEnabled(!busy);
    chromaFeatherSpin_->setEnabled(!busy);
    btnRemoveByColor_->setEnabled(!busy && !preview_->originalImage().isNull());
    brushModeCombo_->setEnabled(!busy);
    brushRadiusSpin_->setEnabled(!busy);
    btnAutoCrop_->setEnabled(!busy && !preview_->resultImage().isNull());
    btnDragOut_->setEnabled(!busy && !preview_->resultImage().isNull());
    revertOriginal_->setEnabled(!busy && !preview_->originalImage().isNull());
    maskEditCanvas_->setEnabled(!busy);
    btnUndo_->setEnabled(!busy && maskEditCanvas_->canUndo());
    btnRedo_->setEnabled(!busy && maskEditCanvas_->canRedo());
}

void MainWindow::resetModel()
{
    // O modelo pode estar em uso numa thread de trabalho; o mutex
    // protege e a copia shared_ptr do worker mantem a sessao viva
    // ate o passo terminar.
    inference_->resetModel();
}

void MainWindow::populateModelCombo()
{
    const QString current = modelPathEdit_->text();
    const QSignalBlocker blocker(modelCombo_);
    modelCombo_->clear();

    // So lista modelos que existem no disco; antes os dois primeiros
    // apareciam sempre e falhavam na inferencia quando em falta.
    const auto addInstalled = [this](const QString& fileName,
                                     const QString& label) {
        const QString path = ModelPathResolver::resolve(fileName);
        if (QFile::exists(path))
            modelCombo_->addItem(label, path);
    };
    addInstalled("u2netp.onnx",
                 TR("U²-Netp — fast (~5 MB)"));
    addInstalled("u2net.onnx",
                 TR("U²-Net  — quality (~176 MB)"));

    // Modelos descarregados na aba "Modelos". Inclui os caminhos
    // antigos (GUI/CLI anteriores) para nao "desaparecerem" modelos
    // ja instalados; o download novo usa o caminho canonico.
    const auto addModelsFromDir = [this](const QDir& dir) {
        const QStringList onnx = dir.entryList(
            QStringList() << "*.onnx", QDir::Files, QDir::Name);
        for (const QString& f : onnx) {
            bool alreadyListed = false;
            for (int i = 0; i < modelCombo_->count(); ++i) {
                const QString listed =
                    QFileInfo(modelCombo_->itemData(i).toString())
                        .fileName();
                if (listed.compare(f, Qt::CaseInsensitive) == 0) {
                    alreadyListed = true;
                    break;
                }
            }
            if (!alreadyListed)
                modelCombo_->addItem(f, dir.absoluteFilePath(f));
        }
    };
    addModelsFromDir(QDir(ModelPathResolver::userModelsDir()));
    for (const QString& legacy : ModelPathResolver::legacyUserModelsDirs())
        addModelsFromDir(QDir(legacy));

    modelCombo_->addItem(TR("Custom path"), "");
    int idx = modelCombo_->findData(current);
    if (idx < 0 && !current.isEmpty()) {
        modelPathEdit_->setText(current);
        idx = modelCombo_->count() - 1;
    }
    modelCombo_->setCurrentIndex(qMax(0, idx));
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    saveSettings();

    // Cancelar o lote, mas deixar o passo em curso terminar: o
    // watcher ainda esta a usar o modelo e a imagem.
    if (batch_->isRunning())
        batch_->requestCancel();

    if (inference_->isRunning() || batch_->isRunning()
        || colorWatcher_.isRunning() || saveWatcher_.isRunning()
        || postProcessWatcher_.isRunning() || autoCropWatcher_.isRunning()) {
        if (!closeRequested_) {
            closeRequested_ = true;
            logEdit_->appendPlainText("[INFO] " + TR("Finishing processing before closing..."));
        }
        event->ignore();
        return;
    }

    closeRequested_ = false;
    QMainWindow::closeEvent(event);
}

void MainWindow::maybeCloseAfterJobs()
{
    if (!closeRequested_) return;
    if (inference_->isRunning() || batch_->isRunning()
        || colorWatcher_.isRunning() || saveWatcher_.isRunning()
        || postProcessWatcher_.isRunning() || autoCropWatcher_.isRunning()) return;

    // O close() volta a entrar em closeEvent(); sem jobs pendentes
    // a janela fecha normalmente.
    closeRequested_ = false;
    QTimer::singleShot(0, this, [this]() { close(); });
}

void MainWindow::dragEnterEvent(QDragEnterEvent* event)
{
    // Aceitar se qualquer um dos URLs for pasta ou imagem; antes so
    // o primeiro era considerado.
    for (const QUrl& url : event->mimeData()->urls()) {
        const QFileInfo fi(url.toLocalFile());
        if (fi.isDir()
            || BatchPlan::imageExts().contains(fi.suffix().toLower())) {
            event->acceptProposedAction();
            setDropZoneActive(true);
            return;
        }
    }
}

void MainWindow::dragLeaveEvent(QDragLeaveEvent* event)
{
    QMainWindow::dragLeaveEvent(event);
    setDropZoneActive(false);
}

void MainWindow::setDropZoneActive(bool active)
{
    if (!dropZoneWidget_) return;
    if (auto* card = dropZoneWidget_->findChild<QFrame*>("dropZone")) {
        card->setObjectName(active ? QStringLiteral("dropZoneActive")
                                   : QStringLiteral("dropZone"));
        card->style()->unpolish(card);
        card->style()->polish(card);
        card->update();
    }
}

void MainWindow::dropEvent(QDropEvent* event)
{
    setDropZoneActive(false);
    if (isBusy_) return;
    const QList<QUrl> urls = event->mimeData()->urls();
    if (urls.isEmpty()) return;

    QString folder;
    QString image;
    for (const QUrl& url : urls) {
        const QFileInfo fi(url.toLocalFile());
        if (folder.isEmpty() && fi.isDir())
            folder = fi.absoluteFilePath();
        else if (image.isEmpty()
                 && BatchPlan::imageExts().contains(
                        fi.suffix().toLower()))
            image = fi.absoluteFilePath();
    }

    // Uma imagem arrastada abre no Editor; a pasta vai para o Lote.
    if (!image.isEmpty()) {
        openPath(image);
        if (!folder.isEmpty() || urls.size() > 1) {
            logEdit_->appendPlainText(
                "[INFO] " + TR("Multiple items dropped; opening the first."));
        }
        event->acceptProposedAction();
        return;
    }
    if (!folder.isEmpty()) {
        batch_->folderEdit()->setText(folder);
        mainTabs_->setCurrentIndex(1);
        logEdit_->appendPlainText(
            "[INFO] " + TR("Batch folder: ") + folder);
        event->acceptProposedAction();
        return;
    }
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
    // Eyedropper: clique na imagem original com "Pick" ativo escolhe cor alvo.
    if (eyedropperActive_
            && event->type() == QEvent::MouseButtonPress
            && watched == originalScroll_->viewport()) {
        auto* me = static_cast<QMouseEvent*>(event);
        if (me->button() == Qt::LeftButton) {
            const QImage orig = preview_->originalImage();
            const QPoint lp = originalLabel_->mapFromGlobal(
                me->globalPosition().toPoint());
            if (!orig.isNull() && originalLabel_->width() > 0
                    && originalLabel_->height() > 0
                    && lp.x() >= 0 && lp.y() >= 0
                    && lp.x() < originalLabel_->width()
                    && lp.y() < originalLabel_->height()) {
                const int px = qBound(0, static_cast<int>(
                        lp.x() * orig.width() / originalLabel_->width()),
                        orig.width() - 1);
                const int py = qBound(0, static_cast<int>(
                        lp.y() * orig.height() / originalLabel_->height()),
                        orig.height() - 1);
                const QColor c = orig.pixel(px, py);
                if (c.isValid()) {
                    keyColor_ = c;
                    updateKeyColorButton();
                    logEdit_->appendPlainText(
                        "[INFO] " + TR("Picked color: ")
                        + keyColor_.name().toUpper());
                }
            }
            // Persistente: fica ativo para escolher outra cor com um
            // novo clique, sem ter de religar o botao/modo. So desliga
            // ao sair do modo Cor ou ao carregar no Pick outra vez.
            return true;
        }
    }
    if (event->type() == QEvent::Wheel) {
        auto* wheel = static_cast<QWheelEvent*>(event);
        const bool overPreview =
            watched == originalScroll_->viewport()
            || watched == resultScroll_->viewport();
        if (overPreview
            && wheel->modifiers().testFlag(Qt::ControlModifier)) {
            // Zoom ancorado no ponto sob o cursor.
            zoomAt(preview_->previewZoomPercent()
                       + (wheel->angleDelta().y() > 0 ? 10 : -10),
                   wheel->globalPosition().toPoint());
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::setOriginal(const QImage& img) {
    preview_->setOriginal(img);
}

void MainWindow::setResult(const QImage& img) {
    preview_->setResult(img);
    updateExportActions();
}

void MainWindow::updateResultDisplay() {
    if (preview_->resultImage().isNull()) {
        maskEditCanvas_->setImage(QImage(), QColor());
        return;
    }
    if (showMaskPreview_) {
        QImage maskImg = ImagePostProcessor::visualizeMask(preview_->resultImage(), true);
        maskEditCanvas_->setImage(maskImg, QColor());
        maskEditCanvas_->setEnabled(false);
    } else {
        maskEditCanvas_->setEnabled(true);
        maskEditCanvas_->setImage(preview_->resultImage(), currentBackgroundColor());
    }
    // Restore pode voltar a pixéis removidos da imagem original.
    maskEditCanvas_->setRestoreSource(preview_->originalImage());
    updateCanvasOutputBackground();
    updatePreviewZoom();
}

void MainWindow::updateCanvasOutputBackground()
{
    if (!maskEditCanvas_) return;
    if (showMaskPreview_) {
        maskEditCanvas_->setOutputBackground(
            MaskEditCanvas::BackgroundPreview::CheckerOrColor);
        return;
    }
    const int bgIdx = bgColorCombo_->currentIndex();
    if (bgIdx == 4) {
        maskEditCanvas_->setOutputBackground(
            MaskEditCanvas::BackgroundPreview::BlurOriginal, QImage(), 15);
    } else if (bgIdx == 5) {
        QImage customBg;
        if (!customBgImagePath_.isEmpty())
            customBg = ImagePostProcessor::loadImage(customBgImagePath_);
        maskEditCanvas_->setOutputBackground(
            MaskEditCanvas::BackgroundPreview::CustomImage, customBg, 15);
    } else {
        maskEditCanvas_->setOutputBackground(
            MaskEditCanvas::BackgroundPreview::CheckerOrColor);
    }
}

void MainWindow::pasteImageFromClipboard()
{
    if (isBusy_ || textFieldFocused()) return;
    const QClipboard* clipboard = QApplication::clipboard();
    const QImage img = clipboard->image();
    if (!img.isNull()) {
        ++imageGeneration_;
        preview_->clearResult();
        btnSave_->setEnabled(false);
        btnCopy_->setEnabled(false);
        btnCopyTransparent_->setEnabled(false);
        btnAutoCrop_->setEnabled(false);
        btnDragOut_->setEnabled(false);
        preview_->setOriginal(img);
        currentImagePath_.clear();
        updateWindowTitle();
        imageNameLabel_->setText(TR("Pasted from clipboard"));
        maskEditCanvas_->clearImage();
        maskEditCanvas_->setCompareImage(img);
        setOriginal(img);
        keyColor_ = ImagePostProcessor::detectCornerColor(img);
        updateKeyColorButton();
        btnAutoDetectKeyColor_->setEnabled(true);
        btnRemoveByColor_->setEnabled(true);
        logEdit_->appendPlainText("[INFO] " + TR("Image pasted from clipboard."));
        return;
    }

    const QMimeData* mime = clipboard->mimeData();
    if (mime && mime->hasUrls()) {
        for (const QUrl& url : mime->urls()) {
            const QString localFile = url.toLocalFile();
            const QFileInfo fi(localFile);
            if (BatchPlan::imageExts().contains(fi.suffix().toLower())) {
                openPath(localFile);
                return;
            }
        }
    }

    QMessageBox::information(this, TR("Clipboard"),
        TR("No image found in the clipboard."));
}

void MainWindow::autoCropResult()
{
    if (isBusy_ || preview_->resultImage().isNull()) return;
    if (autoCropWatcher_.isRunning()) return;

    // contentBounds percorre todos os pixels: em fotos grandes isto
    // congelava a UI; agora corre na thread de trabalho.
    setUiBusy(true);
    progressBar_->setRange(0, 0);
    progressBar_->setVisible(true);
    autoCropWatcher_.setFuture(QtConcurrent::run(
        [img = preview_->resultImage()]() {
            return ImagePostProcessor::autoCrop(img, 2);
        }));
}

void MainWindow::onAutoCropFinished()
{
    progressBar_->setVisible(false);
    progressBar_->setRange(0, 100);
    setUiBusy(false);

    const QImage cropped = autoCropWatcher_.result();
    if (cropped.size() == preview_->resultImage().size()) {
        logEdit_->appendPlainText("[INFO] " + TR("No empty border to crop."));
        emit jobFinished();
        maybeCloseAfterJobs();
        return;
    }

    preview_->setResult(cropped);
    updateExportActions();
    updateResultDisplay();
    logEdit_->appendPlainText(QString("[OK] %1: %2x%3")
        .arg(TR("Auto-crop applied"))
        .arg(preview_->resultImage().width())
        .arg(preview_->resultImage().height()));
    emit jobFinished();
    maybeCloseAfterJobs();
}

void MainWindow::presetChanged(int index)
{
    const QSignalBlocker bBg(bgColorCombo_);
    const QSignalBlocker bSticker(stickerCheckBox_);
    const QSignalBlocker bShadow(shadowCheckBox_);
    const QSignalBlocker bRefine(refineCheckBox_);
    const QSignalBlocker bNoise(noiseCheckBox_);
    const QSignalBlocker bNoiseThresh(noiseThresholdSpin_);
    const QSignalBlocker bEdge(edgeRefinementSpin_);
    const QSignalBlocker bStickerWidth(stickerWidthSpin_);
    const QSignalBlocker bShadowBlur(shadowBlurSpin_);
    const QSignalBlocker bShadowX(shadowOffsetXSpin_);
    const QSignalBlocker bShadowY(shadowOffsetYSpin_);
    const QSignalBlocker bShadowOpacity(shadowOpacitySpin_);

    // Valores base partilhados pelos presets. As opcoes especificas de
    // cada preset vem da tabela Presets::table() (ver core/presets.h).
    edgeRefinementSpin_->setValue(50);
    stickerWidthSpin_->setValue(6);
    stickerColor_ = Qt::white;
    updateStickerColorButton();
    shadowBlurSpin_->setValue(10);
    shadowOffsetXSpin_->setValue(4);
    shadowOffsetYSpin_->setValue(6);
    shadowOpacitySpin_->setValue(50);

    if (Presets::isApplicable(index)) {
        const Presets::Spec& spec = Presets::table()[static_cast<size_t>(index)];
        bgColorCombo_->setCurrentIndex(spec.bgComboIndex);
        stickerCheckBox_->setChecked(spec.sticker);
        shadowCheckBox_->setChecked(spec.shadow);
        refineCheckBox_->setChecked(spec.refineEdges);
        noiseCheckBox_->setChecked(spec.cleanNoise);
        noiseThresholdSpin_->setValue(spec.noiseThreshold);
    }

    if (!preview_->resultImage().isNull()) {
        maskEditCanvas_->setBackgroundColor(currentBackgroundColor());
        updateCanvasOutputBackground();
    }
}

void MainWindow::startDragOut()
{
    if (isBusy_) return;
    if (preview_->resultImage().isNull()) return;

    ProcessingOptions dragOptions = currentProcessingOptions();
    ExportFormat::applyAlphaSafeBackground(
        dragOptions, currentBackgroundColor().isValid());
    // Pós-processamento na thread de trabalho; o drag inicia em
    // onPostProcessFinished().
    pendingAction_ = PendingAction::DragOut;
    pendingPostOptions_ = dragOptions;
    setUiBusy(true);
    progressBar_->setRange(0, 0);
    progressBar_->setVisible(true);
    postProcessWatcher_.setFuture(QtConcurrent::run(
        [img = preview_->resultImage(), opts = dragOptions,
         orig = preview_->originalImage()]() {
            return ImagePostProcessor::applyGeometry(
                applyOutputBackground(img, opts, orig), opts);
        }));
}

void MainWindow::updateKeyColorButton()
{
    const QString hex = keyColor_.name(QColor::HexRgb).toUpper();
    const double luminance = (0.299 * keyColor_.red() + 0.587 * keyColor_.green() + 0.114 * keyColor_.blue()) / 255.0;
    const QString textColor = luminance > 0.5 ? "#000000" : "#FFFFFF";
    const AppTheme::Palette theme = AppTheme::palette(AppTheme::isDark());

    // Mostrar o hex detetado/escolhido: so o fundo como botao nao era
    // identificavel pelo utilizador ("a cor nao vem identificada").
    btnKeyColorSample_->setText(hex);
    btnKeyColorSample_->setStyleSheet(QString(
        "QPushButton { background-color: %1; color: %2;"
        " border: 1px solid %3; border-radius: 4px;"
        " padding: 4px; min-height: 24px; }")
        .arg(hex, textColor, theme.border.name()));
    btnKeyColorSample_->setToolTip(
        TR("Target color to remove (%1)").arg(hex));
}

void MainWindow::updateStickerColorButton()
{
    const QString hex = stickerColor_.name(QColor::HexRgb).toUpper();
    const double luminance =
        (0.299 * stickerColor_.red()
         + 0.587 * stickerColor_.green()
         + 0.114 * stickerColor_.blue()) / 255.0;
    const QString textColor = luminance > 0.5 ? "#000000" : "#FFFFFF";
    const AppTheme::Palette theme = AppTheme::palette(AppTheme::isDark());

    stickerColorButton_->setText(hex);
    stickerColorButton_->setStyleSheet(QString(
        "QPushButton { background-color: %1; color: %2; font-weight: bold; "
        "border: 1px solid %3; border-radius: 4px; padding: 4px; "
        "min-height: 24px; }")
        .arg(hex, textColor, theme.border.name()));
    stickerColorButton_->setToolTip(
        TR("Sticker outline color (%1)").arg(hex));
}

void MainWindow::pickStickerColor()
{
    const QColor color = QColorDialog::getColor(
        stickerColor_, this,
        TR("Choose outline color"));
    if (color.isValid()) {
        stickerColor_ = color;
        updateStickerColorButton();
    }
}

void MainWindow::removalMethodChanged(int index)
{
    aiRemovalWidget_->setVisible(index == 0);
    colorRemovalWidget_->setVisible(index == 1);
    // Entrar no modo Cor liga logo o conta-gotas: clicar na imagem
    // original define a cor alvo (sem ter de descobrir o botao Pick).
    if (btnKeyColorEyedropper_)
        btnKeyColorEyedropper_->setChecked(index == 1);
}

void MainWindow::pickKeyColor()
{
    const QColor c = QColorDialog::getColor(
        keyColor_, this,
        TR("Choose background color to remove"));
    if (c.isValid()) {
        keyColor_ = c;
        updateKeyColorButton();
    }
}

void MainWindow::autoDetectKeyColor()
{
    if (preview_->originalImage().isNull()) return;
    keyColor_ = ImagePostProcessor::detectCornerColor(preview_->originalImage());
    updateKeyColorButton();
    logEdit_->appendPlainText("[INFO] " + TR("Corner color detected: ") + keyColor_.name().toUpper());
}

void MainWindow::removeByColor()
{
    if (preview_->originalImage().isNull()) {
        QMessageBox::warning(this, TR("Warning"),
            TR("Open an image first."));
        return;
    }
    if (isBusy_ || colorWatcher_.isRunning() || inference_->isRunning()
        || saveWatcher_.isRunning() || postProcessWatcher_.isRunning()
        || autoCropWatcher_.isRunning()) return;

    const int tol = colorToleranceSpin_->value();
    const bool contiguous = colorContiguousCheckBox_->isChecked();
    const bool pixelArt = colorPixelArtCheckBox_->isChecked();
    const float despill = chromaDespillSpin_->value() / 100.0f;
    const int feather = chromaFeatherSpin_->value();

    // A inundacao de regiao percorre a imagem toda: numa foto de 6 MP
    // demora ~1,8 s, o que congelava a janela. Agora corre na thread
    // de trabalho, como a inferencia.
    setUiBusy(true);
    progressBar_->setRange(0, 0);
    progressBar_->setValue(0);
    progressBar_->setVisible(true);
    const quint64 generation = imageGeneration_;
    colorWatcher_.setFuture(QtConcurrent::run(
        [img = preview_->originalImage(), color = keyColor_,
         tol, contiguous, pixelArt, despill, feather, generation]() {
            ProcessingOptions opts;
            opts.cleanNoise = false;
            QImage mask = ImagePostProcessor::removeByColor(
                img, color, tol, contiguous, pixelArt, despill, feather);
            // Aplica os mesmos efeitos de mascara do modo IA para o
            // preview ser consistente com o que o export produz.
            return std::make_pair(
                ImagePostProcessor::applyMaskEffects(mask, opts), generation);
        }));
}

void MainWindow::onColorRemovalFinished()
{
    progressBar_->setVisible(false);
    progressBar_->setRange(0, 100);
    progressBar_->setValue(0);
    setUiBusy(false);

    const auto result = colorWatcher_.result();
    // Descartar resultado de uma imagem anterior (trocada durante o job).
    if (result.second != imageGeneration_) {
        logEdit_->appendPlainText("[INFO] " + TR("Result from a previous image ignored."));
        emit jobFinished();
        maybeCloseAfterJobs();
        return;
    }
    const QImage removed = result.first;
    if (!removed.isNull()) {
        // Guarda a mascara crua (antes dos efeitos) como base para o
        // live preview; o preview mostra com os efeitos aplicados.
        maskBaseImage_ = ImagePostProcessor::removeByColor(
            preview_->originalImage(), keyColor_,
            colorToleranceSpin_->value(),
            colorContiguousCheckBox_->isChecked(),
            colorPixelArtCheckBox_->isChecked(),
            chromaDespillSpin_->value() / 100.0f,
            chromaFeatherSpin_->value());
        preview_->setResult(removed);
        updateExportActions();
        updateResultDisplay();
        btnAutoCrop_->setEnabled(true);
        btnDragOut_->setEnabled(true);
        logEdit_->appendPlainText(QString("[OK] %1 (%2: %3, %4: %5%)")
            .arg(TR("Color removal completed"))
            .arg(TR("Color"))
            .arg(keyColor_.name().toUpper())
            .arg(TR("Tolerance"))
            .arg(colorToleranceSpin_->value()));
    } else {
        logEdit_->appendPlainText("[ERRO] " + TR("Color removal failed."));
    }
    emit jobFinished();
    maybeCloseAfterJobs();
}

// ---- Live preview: reaplicar efeitos de mascara quando as opcoes mudam ----

void MainWindow::scheduleEffectsReapply()
{
    if (isBusy_ || maskBaseImage_.isNull()) return;
    if (effectsWatcher_.isRunning()) {
        // Um pedido ja esta a correr; marcar para repetir no fim.
        effectsReapplyPending_ = true;
        return;
    }
    effectsReapplyPending_ = false;
    effectsGeneration_ = imageGeneration_;
    ProcessingOptions opts = currentProcessingOptions();
    opts.backgroundStyle = ProcessingOptions::BgTransparent;
    opts.backgroundColor = QColor();
    // Snapshot antes de re-renderizar, para re-aplicar edições de pincel.
    renderedOldBaseSnapshot_ =
        maskEditCanvas_ ? maskEditCanvas_->getUneditedImage() : QImage();
    renderedOldEditedSnapshot_ =
        maskEditCanvas_ ? maskEditCanvas_->getEditedImage() : QImage();

    const QImage base = maskBaseImage_;
    const QImage orig = preview_->originalImage();
    effectsWatcher_.setFuture(QtConcurrent::run(
        [base, opts, orig]() {
            return ImagePostProcessor::applyMaskEffects(base, opts, orig);
        }));
}

void MainWindow::onEffectsReapplied()
{
    if (effectsWatcher_.result().isNull()) return;
    // So aplica se a imagem ainda e a mesma (generation unchanged).
    if (effectsGeneration_ == imageGeneration_) {
        QImage rendered = effectsWatcher_.result();
        QImage merged = mergePincelEdits(
            rendered, renderedOldBaseSnapshot_, renderedOldEditedSnapshot_);
        preview_->setResult(merged);
        updateExportActions();
        updateResultDisplay();
    }
    if (effectsReapplyPending_) {
        effectsReapplyPending_ = false;
        scheduleEffectsReapply();
    }
}


// --------------------------------------------------------------------
// Blocos extraidos do construtor para leitura e manutencao.
// A ordem de chamada no construtor e a mesma do codigo original.
// ----------------------------------------------------------------

void MainWindow::configureWidgets()
{
    revertOriginal_->setObjectName("revertOriginalButton");
    revertOriginal_->setToolTip(
        TR("Discard the removal and revert to the original image"));
    revertOriginal_->setAccessibleName(TR("Revert to original image"));
    revertOriginal_->setEnabled(false);

    // in configureWidgets (flip simples de output):
    flipHCheckBox_ = new QCheckBox(TR("Mirror horizontal"));
    flipHCheckBox_->setObjectName("flipHorizontal");
    flipHCheckBox_->setAccessibleName(TR("Mirror horizontal"));
    flipVCheckBox_ = new QCheckBox(TR("Mirror vertical"));
    flipVCheckBox_->setObjectName("flipVertical");
    flipVCheckBox_->setAccessibleName(TR("Mirror vertical"));

    // Eyedropper: pick key color from original image.
    btnKeyColorEyedropper_ = new QPushButton(TR("Pick"));
    btnKeyColorEyedropper_->setObjectName("pickKeyColorFromImage");
    btnKeyColorEyedropper_->setCheckable(true);
    btnKeyColorEyedropper_->setToolTip(
        TR("Pick target color from the original image"));
    btnKeyColorEyedropper_->setAccessibleName(
        TR("Pick target color from image"));
    btnKeyColorEyedropper_->setCursor(Qt::PointingHandCursor);
    QObject::connect(btnKeyColorEyedropper_, &QPushButton::toggled,
                     this, [this](bool checked) {
        eyedropperActive_ = checked;
        // Cursor de precisao sobre a imagem original enquanto o
        // conta-gotas estiver ativo, para ser obvio onde clicar.
        const QCursor cursor = checked ? QCursor(Qt::CrossCursor)
                                       : QCursor(Qt::ArrowCursor);
        if (originalLabel_) originalLabel_->setCursor(cursor);
        if (originalScroll_) originalScroll_->viewport()->setCursor(cursor);
        if (checked && logEdit_) {
            logEdit_->appendPlainText(
                "[INFO] " + TR("Click the original image to pick the color to remove."));
        }
    });

    presetCombo_->addItem(TR("Custom"));
    presetCombo_->addItem(TR("Standard (Transparent)"));
    presetCombo_->addItem(TR("E-commerce (White + Shadow)"));
    presetCombo_->addItem(TR("Sticker (White Outline)"));
    presetCombo_->addItem(TR("Portrait (Blurred Background)"));
    presetCombo_->setCurrentIndex(0);

    bgColorCombo_->addItem(TR("Transparent"), QVariant());
    bgColorCombo_->addItem(
        TR("White"), QVariant::fromValue(QColor(Qt::white)));
    bgColorCombo_->addItem(
        TR("Black"), QVariant::fromValue(QColor(Qt::black)));
    bgColorCombo_->addItem(TR("Custom..."), QVariant());
    bgColorCombo_->addItem(TR("Original blur (Portrait)"), QVariant());
    bgColorCombo_->addItem(TR("Background image..."), QVariant());
    bgColorCombo_->setCurrentIndex(0);
    bgColorCombo_->setMaximumWidth(200);

    brushModeCombo_->addItem(TR("Restore"));
    brushModeCombo_->addItem(TR("Erase"));
    brushModeCombo_->setCurrentIndex(0);

    brushRadiusSpin_->setRange(1, 200);
    brushRadiusSpin_->setValue(10);
    brushRadiusSpin_->setSuffix(" px");

    edgeRefinementSpin_->setRange(0, 100);
    edgeRefinementSpin_->setSingleStep(5);
    edgeRefinementSpin_->setValue(50);
    edgeRefinementSpin_->setSuffix(" %");
    edgeRefinementSpin_->setToolTip(TR("Edge refinement intensity"));

    stickerWidthSpin_->setRange(1, 50);
    stickerWidthSpin_->setValue(6);
    stickerWidthSpin_->setSuffix(" px");
    stickerColorButton_->setObjectName("stickerColorButton");
    stickerColorButton_->setCursor(Qt::PointingHandCursor);
    stickerColorButton_->setToolTip(TR("Sticker outline color"));

    shadowBlurSpin_->setRange(0, 80);
    shadowBlurSpin_->setValue(10);
    shadowBlurSpin_->setSuffix(" px");
    shadowOffsetXSpin_->setRange(-100, 100);
    shadowOffsetXSpin_->setValue(4);
    shadowOffsetXSpin_->setSuffix(" px");
    shadowOffsetYSpin_->setRange(-100, 100);
    shadowOffsetYSpin_->setValue(6);
    shadowOffsetYSpin_->setSuffix(" px");
    shadowOpacitySpin_->setRange(0, 100);
    shadowOpacitySpin_->setSingleStep(5);
    shadowOpacitySpin_->setValue(50);
    shadowOpacitySpin_->setSuffix(" %");

    exportQualitySpin_->setRange(1, 100);
    exportQualitySpin_->setValue(90);
    exportQualitySpin_->setSuffix(" %");
    exportQualitySpin_->setToolTip(TR("JPEG and WebP quality"));
    pngCompressionSpin_->setRange(0, 9);
    pngCompressionSpin_->setValue(6);
    pngCompressionSpin_->setToolTip(TR("PNG compression level (0 none, 9 maximum)"));
    preserveMetadataCheckBox_->setChecked(true);
    preserveMetadataCheckBox_->setToolTip(TR("Copy EXIF, GPS and text metadata to JPEG and PNG"));

    outputWidthSpin_->setRange(0, 20000);
    outputHeightSpin_->setRange(0, 20000);
    outputWidthSpin_->setSpecialValueText(TR("Original"));
    outputHeightSpin_->setSpecialValueText(TR("Original"));
    outputWidthSpin_->setSuffix(" px");
    outputHeightSpin_->setSuffix(" px");
    rotationCombo_->addItem(TR("0°"), 0);
    rotationCombo_->addItem(TR("90°"), 90);
    rotationCombo_->addItem(TR("180°"), 180);
    rotationCombo_->addItem(TR("270°"), 270);

    chromaDespillSpin_->setRange(0, 100);
    chromaDespillSpin_->setSingleStep(5);
    chromaDespillSpin_->setValue(0);
    chromaDespillSpin_->setSuffix(" %");
    chromaDespillSpin_->setToolTip(TR("Removes background color from semi-transparent edges"));
    chromaFeatherSpin_->setRange(0, 5);
    chromaFeatherSpin_->setValue(0);
    chromaFeatherSpin_->setSuffix(" px");

    maskEditCanvas_->setMode(MaskEditCanvas::Restore);
    maskEditCanvas_->setBrushRadius(brushRadiusSpin_->value());

    btnUndo_->setEnabled(false);
    btnSave_->setEnabled(false);
    btnCopy_->setEnabled(false);
    btnCopyTransparent_->setEnabled(false);
    btnAutoCrop_->setEnabled(false);
    btnDragOut_->setEnabled(false);
    btnAutoCrop_->setToolTip(TR("Crops transparent empty space around the object"));
    btnDragOut_->setToolTip(TR("Click and drag to drop the PNG into Photoshop, Telegram or folder"));

    progressBar_->setRange(0, 100);
    progressBar_->setValue(0);
    progressBar_->setVisible(false);

    logEdit_->setReadOnly(true);
    logEdit_->setMaximumHeight(150);
    logEdit_->setVisible(false);
    logEdit_->setPlaceholderText(TR("Processing log..."));

    // Nomes estaveis para acessibilidade e para o teste GUI (offscreen)
    // encontrar os controlos sem depender da ordem do layout.
    originalLabel_->setObjectName("originalPreview");
    modelCombo_->setObjectName("modelCombo");
    modelPathEdit_->setObjectName("modelPath");
    saveFormatCombo_->setObjectName("saveFormatCombo");
    presetCombo_->setObjectName("presetCombo");
    bgColorCombo_->setObjectName("bgColorCombo");
    btnAutoCrop_->setObjectName("autoCropButton");
    btnDragOut_->setObjectName("dragOutButton");
    stickerCheckBox_->setObjectName("stickerCheckBox");
    stickerWidthSpin_->setObjectName("stickerWidth");
    shadowCheckBox_->setObjectName("shadowCheckBox");
    shadowBlurSpin_->setObjectName("shadowBlur");
    shadowOffsetXSpin_->setObjectName("shadowOffsetX");
    shadowOffsetYSpin_->setObjectName("shadowOffsetY");
    shadowOpacitySpin_->setObjectName("shadowOpacity");
    refineCheckBox_->setObjectName("refineEdges");
    edgeRefinementSpin_->setObjectName("edgeRefinementIntensity");
    noiseCheckBox_->setObjectName("cleanNoise");
    noiseThresholdSpin_->setObjectName("noiseThreshold");
    exportQualitySpin_->setObjectName("exportQuality");
    pngCompressionSpin_->setObjectName("pngCompression");
    preserveMetadataCheckBox_->setObjectName("preserveMetadata");
    outputWidthSpin_->setObjectName("outputWidth");
    outputHeightSpin_->setObjectName("outputHeight");
    rotationCombo_->setObjectName("rotation");
    colorToleranceSpin_->setObjectName("colorTolerance");
    chromaDespillSpin_->setObjectName("chromaDespill");
    chromaFeatherSpin_->setObjectName("chromaFeather");
    brushModeCombo_->setObjectName("brushMode");
    brushRadiusSpin_->setObjectName("brushRadius");
    progressBar_->setObjectName("progressBar");
    progressBar_->setAccessibleName(
        TR("Processing progress"));
    progressBar_->setFormat(
        TR("Processing..."));
    logEdit_->setObjectName("logEdit");
    // Log em fonte monoespaçada para alinhar as linhas de processamento.
    logEdit_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    // O log so esta visivel na aba Lote: espelha a ultima mensagem no
    // rodape do Editor para dar feedback em todas as abas.
    connect(logEdit_, &QPlainTextEdit::textChanged, this, [this]() {
        const QString last = logEdit_->toPlainText().trimmed().section('\n', -1);
        // ElideLabel trunca com reticencias na largura real do rodape
        // (o valor fixo de 420px cortava o texto em janelas estreitas).
        statusMessageLabel_->setText(last);
    });
    maskEditCanvas_->setObjectName("resultCanvas");
    // Acessibilidade: o canvas e os controlos do pincel precisam de
    // nome/descricao para leitores de ecra.
    maskEditCanvas_->setAccessibleName(
        TR("Result (editable mask)"));
    maskEditCanvas_->setAccessibleDescription(
        TR("Click to restore or erase areas of the mask."));
    // O inspector recebe os widgets ja construidos.
    preview_->init(originalLabel_, zoomLabel_, originalScroll_, resultScroll_,
                   maskEditCanvas_, workspaceStack_, imageStatusLabel_);
    brushModeCombo_->setAccessibleName(TR("Brush mode"));
    brushRadiusSpin_->setAccessibleName(TR("Brush radius"));
    btnUndo_->setObjectName("undoButton");
    btnUndo_->setToolTip(TR("Undo (Ctrl+Z)"));
    btnRedo_->setObjectName("redoButton");
    btnRedo_->setToolTip(TR("Redo (Ctrl+Y)"));
    // Acessibilidade: nomes semanticos para leitores de ecra nos
    // controlos do inspector e barra de ferramentas.
    btnRemove_->setAccessibleName(TR("Remove background"));
    btnSave_->setAccessibleName(TR("Save image"));
    btnCopy_->setAccessibleName(TR("Copy result"));
    btnCopyTransparent_->setAccessibleName(
        TR("Copy transparent PNG"));
    btnLoadModel_->setAccessibleName(
        TR("Browse model..."));
    modelCombo_->setAccessibleName(TR("Model"));
    btnAutoCrop_->setAccessibleName(TR("Auto-crop"));
    btnDragOut_->setAccessibleName(TR("Drag result"));
    btnRemoveByColor_->setAccessibleName(
        TR("Remove background color"));
    btnKeyColorSample_->setAccessibleName(
        TR("Target color to remove"));
    btnAutoDetectKeyColor_->setAccessibleName(
        TR("Detect background"));
    removalMethodCombo_->setAccessibleName(
        TR("Removal method"));
    colorToleranceSpin_->setAccessibleName(
        TR("Color tolerance"));
    bgColorCombo_->setAccessibleName(
        TR("Background on save"));
    presetCombo_->setAccessibleName(TR("Preset"));
    saveFormatCombo_->setAccessibleName(TR("Format"));
    removalMethodCombo_->setAccessibleDescription(
        TR("Choose between AI (neural network) or Color/Chroma Key (Pixel Art)"));

}

QWidget* MainWindow::createHeaderBar()
{
    auto* header = new QFrame;
    header->setObjectName("titleBar");
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(18, 0, 18, 0);
    headerLayout->setSpacing(10);
    auto* brandMark = new QLabel;
    brandMark->setObjectName("brandMark");
    brandMark->setFixedSize(24, 24);
    // Renderiza o icone em 2x e reduz para 24 px logicos: fica nitido
    // em ecras HiDPI e continua correto em ecras 1x.
    QPixmap brandPixmap =
        QIcon(":/assets/aletheia.svg").pixmap(QSize(48, 48));
    brandPixmap.setDevicePixelRatio(2.0);
    brandMark->setPixmap(brandPixmap);
    auto* title = new QLabel("Aletheia");
    title->setObjectName("appTitle");
    auto* subtitle = new QLabel(TR("Local background editor"));
    subtitle->setObjectName("appSubtitle");
    headerLayout->addWidget(brandMark);
    headerLayout->addWidget(title);
    headerLayout->addWidget(subtitle);
    headerLayout->addStretch();
    langCombo_ = new QComboBox;
    langCombo_->setObjectName("langCombo");
    langCombo_->setAccessibleName(TR("Language"));
    // Nomes de idioma sempre na propria lingua (pratica padrao). Um
    // idioma externo so aparece quando existe um dicionario embutido ou
    // instalado; PT/EN estao sempre disponiveis.
    langCombo_->addItem(I18n::nativeName(I18n::Lang::PtBr), "pt");
    langCombo_->addItem(I18n::nativeName(I18n::Lang::En), "en");
    const I18n::Lang kExtraLanguages[] = {
        I18n::Lang::Es, I18n::Lang::Fr, I18n::Lang::De, I18n::Lang::It,
    };
    for (const I18n::Lang extra : kExtraLanguages) {
        if (I18n::dictionaryAvailable(extra)) {
            langCombo_->addItem(
                I18n::nativeName(extra), I18n::code(extra));
        }
    }
    langCombo_->setToolTip(
        TR("Language (applies after restarting the app)"));
    const int activeLanguage = langCombo_->findData(
        I18n::code(I18n::lang()));
    langCombo_->setCurrentIndex(activeLanguage >= 0 ? activeLanguage : 0);
    themeModeCombo_->setObjectName("themeModeCombo");
    themeModeCombo_->setAccessibleName(TR("Theme"));
    themeModeCombo_->addItem(TR("System theme"), "system");
    themeModeCombo_->addItem(TR("Light theme"), "light");
    themeModeCombo_->addItem(TR("Dark theme"), "dark");
    themeModeCombo_->addItem(TR("Midnight theme"), "midnight");
    themeModeCombo_->addItem(TR("Ocean theme"), "ocean");
    themeModeCombo_->addItem(TR("Sand theme"), "sand");
    themeModeCombo_->addItem(TR("High contrast theme"), "contrast");
    themeModeCombo_->setToolTip(TR("Application color theme"));
    const int themeIndex = themeModeCombo_->findData(
        AppTheme::themeId(AppTheme::currentMode()));
    themeModeCombo_->setCurrentIndex(themeIndex >= 0 ? themeIndex : 0);
    providerCombo_->setObjectName("providerCombo");
    providerCombo_->setAccessibleName(TR("Execution provider"));
    providerCombo_->addItem(TR("Provider: Auto"), "auto");
    providerCombo_->addItem(TR("Provider: CPU"), "cpu");
    providerCombo_->addItem(TR("Provider: CUDA"), "cuda");
    providerCombo_->addItem(TR("Provider: DirectML"), "dml");
    providerCombo_->addItem(TR("Provider: CoreML"), "coreml");
    providerCombo_->setToolTip(TR(
        "Select the ONNX provider. The change applies to the next model load."));
    const QString configuredProvider = QSettings(
        "aletheia", "aletheia").value("runtime/provider", "auto").toString();
    const int providerIndex = providerCombo_->findData(configuredProvider);
    providerCombo_->setCurrentIndex(providerIndex >= 0 ? providerIndex : 0);

    auto* btnPreferences = new QPushButton(TR("Preferences"));
    btnPreferences->setObjectName("preferencesButton");
    btnPreferences->setIcon(UIIcons::get(UIIcons::Name::Settings));
    btnPreferences->setToolTip(TR("Appearance, language and AI runtime"));
    headerLayout->addWidget(btnPreferences);
    btnOpen_->setObjectName("openButton");
    btnOpen_->setIcon(UIIcons::get(UIIcons::Name::Open));
    btnOpen_->setToolTip(TR("Open image (Ctrl+O)"));
    headerLayout->addWidget(btnOpen_);

    connect(langCombo_, QOverload<int>::of(
                &QComboBox::currentIndexChanged),
            this, [this](int) {
        QSettings settings("aletheia", "aletheia");
        settings.setValue("lang", langCombo_->currentData().toString());
        QMessageBox::information(this, TR("Language"),
            TR("The language will be applied after restarting Aletheia."));
    });

    preferencesDialog_ = new PreferencesDialog(
        langCombo_, themeModeCombo_, providerCombo_, this);
    connect(btnPreferences, &QPushButton::clicked, this, [this]() {
        if (preferencesDialog_) preferencesDialog_->exec();
    });

    return header;
}

QWidget* MainWindow::createWorkspace()
{
    auto* originalPanel = new QFrame;
    originalPanel->setObjectName("previewPanel");
    auto* originalLayout = new QVBoxLayout(originalPanel);
    originalLayout->setContentsMargins(0, 0, 0, 0);
    auto* originalTitle = new QLabel(TR("Original"));
    originalTitle->setObjectName("previewTitle");
    originalLayout->addWidget(originalTitle);
    originalLayout->addWidget(originalScroll_);

    auto* resultPanel = new QFrame;
    resultPanel->setObjectName("previewPanel");
    auto* resultLayout = new QVBoxLayout(resultPanel);
    resultLayout->setContentsMargins(0, 0, 0, 0);
    auto* resultTitle = new QLabel(TR("Result"));
    resultTitle->setObjectName("previewTitle");
    resultLayout->addWidget(resultTitle);
    resultLayout->addWidget(resultScroll_);

    auto* previewSplitter = new QSplitter(Qt::Horizontal);
    previewSplitter->setObjectName("previewSplitter");
    previewSplitter->setChildrenCollapsible(false);
    previewSplitter->setHandleWidth(12);
    previewSplitter->addWidget(originalPanel);
    previewSplitter->addWidget(resultPanel);
    previewSplitter->setStretchFactor(0, 1);
    previewSplitter->setStretchFactor(1, 1);
    previewContainer_ = previewSplitter;

    dropZoneWidget_ = createEmptyStateWidget();

    workspaceStack_->setObjectName("workspaceStack");
    workspaceStack_->addWidget(dropZoneWidget_);
    workspaceStack_->addWidget(previewContainer_);

    auto* workspace = new QFrame;
    workspace->setObjectName("workspace");
    auto* workspaceLayout = new QVBoxLayout(workspace);
    workspaceLayout->setContentsMargins(0, 0, 0, 0);
    workspaceLayout->setSpacing(6);
    auto* workspaceToolbarFrame = new QFrame;
    workspaceToolbarFrame->setObjectName("workspaceToolbar");
    auto* workspaceToolbar = new QHBoxLayout(workspaceToolbarFrame);
    workspaceToolbar->setObjectName("workspacePrimaryToolbar");
    workspaceToolbar->setContentsMargins(2, 2, 2, 2);
    workspaceToolbar->setSpacing(6);
    // ElideLabel ja traz minimumWidth(0) e tooltip automatico; a
    // politica Ignored deixa o nome ocupar a sobra da toolbar e elidir
    // com reticencias quando nao cabe.
    imageNameLabel_->setObjectName("imageName");
    imageNameLabel_->setSizePolicy(QSizePolicy::Ignored,
                                   QSizePolicy::Preferred);
    workspaceToolbar->addWidget(imageNameLabel_, 1);
    auto* btnCompare = new QPushButton(TR("Compare"));
    btnCompare->setObjectName("viewModeActive");
    btnCompare->setIcon(UIIcons::get(UIIcons::Name::Compare));
    btnCompare->setAccessibleName(TR("Compare before and after"));
    btnCompare->setCheckable(true);
    btnCompare->setToolTip(
        TR("Drag the divider to see before/after (disables the brush)"));
    connect(btnCompare, &QPushButton::toggled, this,
            [this](bool on) {
        maskEditCanvas_->setCompareEnabled(on);
        maskEditCanvas_->setCompareImage(preview_->originalImage());
        logEdit_->appendPlainText(on
            ? "[INFO] " + TR("Before/after comparison enabled.")
            : "[INFO] " + TR("Comparison disabled."));
    });
    workspaceToolbar->addWidget(btnCompare);
    auto* inspectorToggle = new QPushButton(TR("Inspector"));
    inspectorToggle->setObjectName("inspectorToggleButton");
    inspectorToggle->setIcon(UIIcons::get(UIIcons::Name::PanelRight));
    inspectorToggle->setCheckable(true);
    inspectorToggle->setToolTip(TR("Show / hide inspector panel"));
    inspectorToggle->setAccessibleName(TR("Toggle inspector panel"));
    workspaceToolbar->addWidget(inspectorToggle);

    auto* zoomOutButton = new QPushButton("−");
    zoomOutButton->setObjectName("zoomButton");
    zoomOutButton->setAccessibleName(TR("Zoom out"));
    zoomOutButton->setToolTip(TR("Zoom out result (Ctrl + mouse wheel)"));
    auto* zoomInButton = new QPushButton("+");
    zoomInButton->setObjectName("zoomButton");
    zoomInButton->setAccessibleName(TR("Zoom in"));
    zoomInButton->setToolTip(TR("Zoom in result (Ctrl + mouse wheel)"));
    zoomLabel_->setObjectName("zoomLabel");
    auto* fitButton = new QPushButton(TR("Fit"));
    fitButton->setObjectName("fitButton");
    fitButton->setIcon(UIIcons::get(UIIcons::Name::Fit));
    fitButton->setToolTip(TR("Fit result to the workspace (Ctrl+0)"));
    auto* actualSizeButton = new QPushButton(TR("1:1"));
    actualSizeButton->setObjectName("actualSizeButton");
    actualSizeButton->setToolTip(TR("Zoom actual pixels (Ctrl+1)"));
    actualSizeButton->setAccessibleName(TR("Zoom actual pixels (1:1)"));
    workspaceToolbar->addWidget(zoomOutButton);
    workspaceToolbar->addWidget(zoomLabel_);
    workspaceToolbar->addWidget(zoomInButton);
    workspaceToolbar->addWidget(fitButton);
    workspaceToolbar->addWidget(actualSizeButton);

    auto* viewOptionsButton = new QPushButton(TR("View"));
    viewOptionsButton->setObjectName("viewOptionsButton");
    viewOptionsButton->setIcon(UIIcons::get(UIIcons::Name::More));
    viewOptionsButton->setToolTip(TR("Rendering and pixel grid options"));
    auto* viewMenu = new QMenu(viewOptionsButton);
    auto* pixelatedAction = new QAction(TR("Pixelated"), viewMenu);
    pixelatedAction->setObjectName("pixelatedAction");
    pixelatedAction->setCheckable(true);
    pixelatedAction->setToolTip(
        TR("Pixelated (no smoothing) vs smooth scaling"));
    auto* pixelGridAction = new QAction(TR("Grid"), viewMenu);
    pixelGridAction->setObjectName("pixelGridAction");
    pixelGridAction->setCheckable(true);
    pixelGridAction->setToolTip(TR("Pixel grid at high zoom"));
    viewMenu->addAction(pixelatedAction);
    viewMenu->addAction(pixelGridAction);
    viewOptionsButton->setMenu(viewMenu);
    workspaceToolbar->addWidget(viewOptionsButton);
    workspaceLayout->addWidget(workspaceToolbarFrame);
    workspaceLayout->addWidget(workspaceStack_, 1);

    auto* editorFooter = new QFrame;
    editorFooter->setObjectName("editorFooter");
    auto* editorFooterLayout = new QHBoxLayout(editorFooter);
    editorFooterLayout->setContentsMargins(14, 8, 14, 8);
    editorFooterLayout->setSpacing(10);
    imageStatusLabel_->setObjectName("imageStatusLabel");
    statusMessageLabel_->setObjectName("statusMessageLabel");
    statusMessageLabel_->setAccessibleName(
        TR("Latest status message"));
    // stretch proprio nos dois rotulos: sem ele o layout encolia o de
    // dimensoes a zero quando a mensagem de estado era longa. O
    // espaco livre e repartido 1:2 (dimensoes : mensagem).
    editorFooterLayout->addWidget(imageStatusLabel_, 1);
    editorFooterLayout->addWidget(statusMessageLabel_, 2);
    btnCopy_->setObjectName("copyButton");
    btnCopy_->setIcon(UIIcons::get(UIIcons::Name::Copy));
    btnCopy_->setToolTip(
        TR("Copy result to clipboard (Ctrl+C or Ctrl+Shift+C)"));
    btnCopy_->setText(TR("Copy"));
    editorFooterLayout->addWidget(btnCopy_);
    btnCopyTransparent_->setObjectName("copyTransparentButton");
    btnCopyTransparent_->setToolTip(
        TR("Copy transparent PNG to clipboard"));
    btnCopyTransparent_->setText(TR("Copy transparent PNG"));
    editorFooterLayout->addWidget(btnCopyTransparent_);
    btnSave_->setObjectName("saveButton");
    btnSave_->setIcon(UIIcons::get(UIIcons::Name::Save));
    editorFooterLayout->addWidget(btnSave_);
    workspaceLayout->addWidget(editorFooter);

    connect(inspectorToggle, &QPushButton::toggled, this, [this](bool checked) {
        if (auto* contentSplitter = findChild<QSplitter*>("contentSplitter")) {
            if (contentSplitter->count() >= 2)
                contentSplitter->widget(1)->setVisible(!checked);
        }
    });
    connect(zoomOutButton, &QPushButton::clicked, this, [this]() {
        setPreviewZoom(preview_->previewZoomPercent() - 25);
    });
    connect(zoomInButton, &QPushButton::clicked, this, [this]() {
        setPreviewZoom(preview_->previewZoomPercent() + 25);
    });
    connect(fitButton, &QPushButton::clicked, this, [this]() {
        setPreviewZoom(100);
    });
    connect(actualSizeButton, &QPushButton::clicked, this, [this]() {
        preview_->setPreviewZoomActualSize();
    });
    connect(pixelatedAction, &QAction::toggled, this, [this](bool on) {
        maskEditCanvas_->setSmoothScaling(!on);
    });
    connect(pixelGridAction, &QAction::toggled, this, [this](bool on) {
        maskEditCanvas_->setPixelGrid(on);
    });

    return workspace;
}

QWidget* MainWindow::createInspectorSplitter(QWidget* workspace)
{
    // O painel de opcoes (inspector) e construido pelo OptionsPanel:
    // o MainWindow e dono dos widgets, mas o layout vive fora daqui.
    OptionWidgets ow;
    ow.removalMethodCombo = removalMethodCombo_;
    ow.modelCombo = modelCombo_;
    ow.modelPathEdit = modelPathEdit_;
    ow.btnLoadModel = btnLoadModel_;
    ow.btnRemove = btnRemove_;
    ow.aiRemovalWidget = aiRemovalWidget_;
    ow.colorRemovalWidget = colorRemovalWidget_;
    ow.btnKeyColorSample = btnKeyColorSample_;
    ow.pickKeyColorFromImage = btnKeyColorEyedropper_;
    ow.btnAutoDetectKeyColor = btnAutoDetectKeyColor_;
    ow.colorToleranceSpin = colorToleranceSpin_;
    ow.colorContiguousCheckBox = colorContiguousCheckBox_;
    ow.colorPixelArtCheckBox = colorPixelArtCheckBox_;
    ow.chromaDespillSpin = chromaDespillSpin_;
    ow.chromaFeatherSpin = chromaFeatherSpin_;
    ow.btnRemoveByColor = btnRemoveByColor_;
    ow.presetCombo = presetCombo_;
    ow.bgColorCombo = bgColorCombo_;
    ow.saveFormatCombo = saveFormatCombo_;
    ow.exportQualitySpin = exportQualitySpin_;
    ow.pngCompressionSpin = pngCompressionSpin_;
    ow.preserveMetadataCheckBox = preserveMetadataCheckBox_;
    ow.outputWidthSpin = outputWidthSpin_;
    ow.outputHeightSpin = outputHeightSpin_;
    ow.rotationCombo = rotationCombo_;
    ow.flipH = flipHCheckBox_;
    ow.flipV = flipVCheckBox_;
    ow.refineCheckBox = refineCheckBox_;
    ow.edgeRefinementSpin = edgeRefinementSpin_;
    ow.noiseCheckBox = noiseCheckBox_;
    ow.noiseThresholdSpin = noiseThresholdSpin_;
    ow.stickerCheckBox = stickerCheckBox_;
    ow.stickerWidthSpin = stickerWidthSpin_;
    ow.stickerColorButton = stickerColorButton_;
    ow.shadowCheckBox = shadowCheckBox_;
    ow.shadowBlurSpin = shadowBlurSpin_;
    ow.shadowOffsetXSpin = shadowOffsetXSpin_;
    ow.shadowOffsetYSpin = shadowOffsetYSpin_;
    ow.shadowOpacitySpin = shadowOpacitySpin_;
    ow.brushModeCombo = brushModeCombo_;
    ow.brushRadiusSpin = brushRadiusSpin_;
    ow.btnUndo = btnUndo_;
    ow.btnRedo = btnRedo_;
    ow.btnAutoCrop = btnAutoCrop_;
    ow.btnDragOut = btnDragOut_;
    ow.revertOriginal = revertOriginal_;
    QWidget* inspectorScroll = OptionsPanel::buildInspector(
        ow, static_cast<int>(kAlphaThreshold), this);

    auto* contentSplitter = new QSplitter(Qt::Horizontal);
    contentSplitter->setObjectName("contentSplitter");
    contentSplitter->setChildrenCollapsible(false);
    contentSplitter->addWidget(workspace);
    contentSplitter->addWidget(inspectorScroll);
    contentSplitter->setStretchFactor(0, 1);

    return contentSplitter;
}

void MainWindow::createTabs(QWidget* editorContent)
{
    // Abas principais: Editor, Lote, Modelos e Ajuda.
    mainTabs_ = new QTabWidget;
    mainTabs_->setObjectName("mainTabs");
    mainTabs_->addTab(editorContent, TR("Editor"));
    {
        // A aba do lote e controlada pelo BatchTabController; o log e
        // partilhado, mas o progresso do lote vive na propria aba.
        BatchTabController::Config batchConfig;
        batchConfig.log = logEdit_;
        // Teto de altura para o log: aberto no fim do lote, nao pode
        // comer a aba inteira em janelas curtas (o resto rola).
        logEdit_->setMaximumHeight(240);
        batchConfig.modelCache = modelCache_;
        batchConfig.optionsProvider = [this]() {
            return currentProcessingOptions();
        };
        batchConfig.outputExtensionProvider = [this]() {
            return ExportFormat::extensionForIndex(saveFormatCombo_->currentIndex());
        };
        batchConfig.outputFormatHasAlpha = [this]() {
            return ExportFormat::isAlphaCapableIndex(saveFormatCombo_->currentIndex());
        };
        batchConfig.outputFolderOpener = [](const QString& dir) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(dir));
        };
        batch_->init(batchConfig);
        // O resumo "ready" do lote acompanha formato/metodo/modelo do
        // Editor e a mudanca para a aba Lote.
        connect(saveFormatCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
                batch_, &BatchTabController::notifyOptionsChanged);
        connect(removalMethodCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
                batch_, &BatchTabController::notifyOptionsChanged);
        connect(modelCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
                batch_, &BatchTabController::notifyOptionsChanged);
        connect(mainTabs_, &QTabWidget::currentChanged, batch_,
                [this](int) { batch_->notifyOptionsChanged(); });
        connect(batch_, &BatchTabController::busyChanged,
                this, &MainWindow::setUiBusy);
        connect(batch_, &BatchTabController::finished,
                this, [this](int ok, int errors) {
            emit jobFinished();
            maybeCloseAfterJobs();
            // Resumo visual no fim do lote (so se nao foi cancelado
            // durante o fecho da janela).
            if (!closeRequested_) {
                if (errors > 0) {
                    QMessageBox::warning(this,
                        TR("Batch finished with errors"),
                        TR("Processed: %1 OK, %2 failed.\nSee the log for details.")
                            .arg(ok).arg(errors));
                } else if (ok > 0) {
                    QMessageBox::information(this,
                        TR("Batch completed"),
                        TR("%1 images processed successfully.").arg(ok));
                }
            }
        });
    }
    // A pagina do lote rola verticalmente: com o log aberto no
    // fim, os cartoes mantem a altura natural em vez de serem
    // esmagados (em 900x600 o texto ficava ilegivel).
    auto* batchScroll = new QScrollArea;
    batchScroll->setObjectName("batchScroll");
    batchScroll->setFrameShape(QFrame::NoFrame);
    batchScroll->setWidgetResizable(true);
    batchScroll->setWidget(batch_->createTab());
    mainTabs_->addTab(batchScroll, TR("Batch"));
    modelManager_ = new ModelManagerWidget(this);
    mainTabs_->addTab(modelManager_, TR("Models"));
    mainTabs_->addTab(new HelpWidget(this), TR("Help"));
    connect(modelManager_, &ModelManagerWidget::modelsChanged,
            this, [this](const QString&) {
        populateModelCombo();
    });

}

void MainWindow::connectSignals()
{
    connect(themeModeCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int index) {
        const auto mode = themeModeCombo_->itemData(index).toString();
        const AppTheme::ThemeMode selected = AppTheme::themeFromId(mode);
        QSettings settings("aletheia", "aletheia");
        settings.setValue("theme/mode", mode);
        AppTheme::apply(selected);
        settings.setValue("theme/dark", AppTheme::effectiveDark());
        AppTheme::applySystemWindowEffects(this);
    });
    connect(providerCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int index) {
        const QString provider = providerCombo_->itemData(index).toString();
        QSettings settings("aletheia", "aletheia");
        settings.setValue("runtime/provider", provider);
        resetModel();
        logEdit_->appendPlainText(
            "[INFO] " + TR("Execution provider changed; model will reload."));
    });
    connect(btnOpen_,          &QPushButton::clicked,
            this,              &MainWindow::openImage);
    connect(btnRemove_,        &QPushButton::clicked,
            this,              &MainWindow::removeBackground);
    connect(btnSave_,          &QPushButton::clicked,
            this,              &MainWindow::saveResult);
    connect(btnCopy_,          &QPushButton::clicked,
            this,              &MainWindow::copyResult);
    connect(btnCopyTransparent_, &QPushButton::clicked,
            this,              &MainWindow::copyTransparentResult);
    connect(saveFormatCombo_, QOverload<int>::of(
                &QComboBox::currentIndexChanged),
            this,              &MainWindow::onSaveFormatChanged);
    connect(btnLoadModel_,     &QPushButton::clicked,
            this,              &MainWindow::loadModel);
    connect(btnUndo_,          &QPushButton::clicked,
            this,              [this]() {
        if (!isBusy_) maskEditCanvas_->undo();
    });
    connect(btnRedo_,          &QPushButton::clicked,
            this,              [this]() {
        if (!isBusy_) maskEditCanvas_->redo();
    });
    connect(maskEditCanvas_, &MaskEditCanvas::availabilityChanged,
            this, [this](bool canUndo, bool canRedo) {
        btnUndo_->setEnabled(!isBusy_ && canUndo);
        btnRedo_->setEnabled(!isBusy_ && canRedo);
    });
    btnUndo_->setEnabled(false);
    btnRedo_->setEnabled(false);

    connect(btnAutoCrop_,      &QPushButton::clicked,
            this,              &MainWindow::autoCropResult);
    connect(btnDragOut_,       &QPushButton::clicked,
            this,              &MainWindow::startDragOut);
    connect(revertOriginal_,   &QPushButton::clicked,
            this,              &MainWindow::revertToOriginal);
    connect(presetCombo_, QOverload<int>::of(
                &QComboBox::currentIndexChanged),
            this,              &MainWindow::presetChanged);
    connect(stickerCheckBox_,  &QCheckBox::toggled, this, [this](bool) {
        if (presetCombo_->currentIndex() != 0) presetCombo_->setCurrentIndex(0);
        scheduleEffectsReapply();
    });
    connect(shadowCheckBox_,   &QCheckBox::toggled, this, [this](bool) {
        if (presetCombo_->currentIndex() != 0) presetCombo_->setCurrentIndex(0);
        scheduleEffectsReapply();
    });
    connect(stickerWidthSpin_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int) { scheduleEffectsReapply(); });
    connect(shadowBlurSpin_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int) { scheduleEffectsReapply(); });
    connect(shadowOffsetXSpin_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int) { scheduleEffectsReapply(); });
    connect(shadowOffsetYSpin_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int) { scheduleEffectsReapply(); });
    connect(shadowOpacitySpin_, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double) { scheduleEffectsReapply(); });
    connect(refineCheckBox_, &QCheckBox::toggled, this, [this](bool) {
        if (presetCombo_->currentIndex() != 0) presetCombo_->setCurrentIndex(0);
        scheduleEffectsReapply();
    });
    connect(edgeRefinementSpin_, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double) { scheduleEffectsReapply(); });
    connect(noiseCheckBox_, &QCheckBox::toggled, this, [this](bool) {
        if (presetCombo_->currentIndex() != 0) presetCombo_->setCurrentIndex(0);
        scheduleEffectsReapply();
    });
    connect(noiseThresholdSpin_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int) { scheduleEffectsReapply(); });
    connect(&effectsWatcher_, &QFutureWatcher<QImage>::finished,
            this, &MainWindow::onEffectsReapplied);
    connect(stickerColorButton_, &QPushButton::clicked,
            this, &MainWindow::pickStickerColor);

    updateKeyColorButton();
    updateStickerColorButton();
    btnAutoDetectKeyColor_->setEnabled(false);
    btnRemoveByColor_->setEnabled(false);
    connect(removalMethodCombo_, QOverload<int>::of(
                &QComboBox::currentIndexChanged),
            this,              &MainWindow::removalMethodChanged);
    connect(btnKeyColorSample_, &QPushButton::clicked,
            this,              &MainWindow::pickKeyColor);
    connect(btnAutoDetectKeyColor_, &QPushButton::clicked,
            this,              &MainWindow::autoDetectKeyColor);
    connect(btnRemoveByColor_, &QPushButton::clicked,
            this,              &MainWindow::removeByColor);

    // A inferencia corre numa thread; o resultado volta pelo watcher.
    connect(inference_, &InferenceWorker::finished,
            this,       &MainWindow::onRemoveFinished);
    connect(&colorWatcher_, &QFutureWatcher<QPair<QImage, quint64>>::finished,
            this,            &MainWindow::onColorRemovalFinished);
    connect(&saveWatcher_, &QFutureWatcher<QImage>::finished,
            this,            &MainWindow::onSaveProcessingFinished);
    connect(&postProcessWatcher_, &QFutureWatcher<QImage>::finished,
            this,            &MainWindow::onPostProcessFinished);
    connect(&autoCropWatcher_, &QFutureWatcher<QImage>::finished,
            this,            &MainWindow::onAutoCropFinished);

    // Atalhos de teclado.
    auto* scOpen = new QShortcut(QKeySequence::Open, this);
    connect(scOpen, &QShortcut::activated, this, &MainWindow::openImage);
    auto* scSave = new QShortcut(QKeySequence::Save, this);
    connect(scSave, &QShortcut::activated, this, &MainWindow::saveResult);
    auto* scCopy = new QShortcut(QKeySequence("Ctrl+Shift+C"), this);
    connect(scCopy, &QShortcut::activated, this, &MainWindow::copyResult);
    // Ctrl+C tambem copia o resultado (documentado no README).
    auto* scCopyPlain = new QShortcut(QKeySequence::Copy, this);
    connect(scCopyPlain, &QShortcut::activated, this, &MainWindow::copyResult);
    // Ctrl+D executa a remocao de fundo (atalho documentado no README).
    auto* scRemove = new QShortcut(QKeySequence("Ctrl+D"), this);
    connect(scRemove, &QShortcut::activated, this, &MainWindow::removeBackground);
    // F1 abre a aba de Ajuda (procura pelo objectName do HelpWidget,
    // nao depende da ordem das abas).
    auto* scHelp = new QShortcut(QKeySequence("F1"), this);
    connect(scHelp, &QShortcut::activated, this, [this]() {
        if (!mainTabs_) return;
        for (int i = 0; i < mainTabs_->count(); ++i) {
            if (mainTabs_->widget(i)
                    && mainTabs_->widget(i)->findChild<QWidget*>("helpView")) {
                mainTabs_->setCurrentIndex(i);
                return;
            }
        }
    });
    auto* scPaste = new QShortcut(QKeySequence::Paste, this);
    connect(scPaste, &QShortcut::activated, this, &MainWindow::pasteImageFromClipboard);
    auto* scUndo = new QShortcut(QKeySequence::Undo, this);
    connect(scUndo, &QShortcut::activated, this, [this]() {
        if (isBusy_) return;
        // Cadeia de undo: strokes do pincel → remoção → original.
        if (maskEditCanvas_->canUndo()) maskEditCanvas_->undo();
        else revertToOriginal();
    });
    auto* scRedo = new QShortcut(QKeySequence::Redo, this);
    connect(scRedo, &QShortcut::activated, this, [this]() {
        if (!isBusy_) maskEditCanvas_->redo();
    });
    auto* scRedoY = new QShortcut(QKeySequence("Ctrl+Y"), this);
    connect(scRedoY, &QShortcut::activated, this, [this]() {
        if (!isBusy_) maskEditCanvas_->redo();
    });
    auto* scBrushSmaller = new QShortcut(QKeySequence("["), this);
    connect(scBrushSmaller, &QShortcut::activated, this, [this]() {
        if (!isBusy_) brushRadiusSpin_->setValue(
            qMax(1, brushRadiusSpin_->value() - 1));
    });
    auto* scBrushLarger = new QShortcut(QKeySequence("]"), this);
    connect(scBrushLarger, &QShortcut::activated, this, [this]() {
        if (!isBusy_) brushRadiusSpin_->setValue(
            qMin(200, brushRadiusSpin_->value() + 1));
    });
    auto* scZoomIn = new QShortcut(QKeySequence("Ctrl++"), this);
    connect(scZoomIn, &QShortcut::activated, this,
            [this]() { setPreviewZoom(preview_->previewZoomPercent() + 25); });
    auto* scZoomInEq = new QShortcut(QKeySequence("Ctrl+="), this);
    connect(scZoomInEq, &QShortcut::activated, this,
            [this]() { setPreviewZoom(preview_->previewZoomPercent() + 25); });
    auto* scZoomActual = new QShortcut(QKeySequence("Ctrl+1"), this);
    connect(scZoomActual, &QShortcut::activated, this,
            [this]() { preview_->setPreviewZoomActualSize(); });
    auto* scZoomOut = new QShortcut(QKeySequence("Ctrl+-"), this);
    connect(scZoomOut, &QShortcut::activated, this,
            [this]() { setPreviewZoom(preview_->previewZoomPercent() - 25); });
    auto* scFit = new QShortcut(QKeySequence("Ctrl+0"), this);
    connect(scFit, &QShortcut::activated, this,
            [this]() { setPreviewZoom(100); });
    auto* scQuit = new QShortcut(QKeySequence::Quit, this);
    connect(scQuit, &QShortcut::activated, this, &QWidget::close);

    // Abrir imagens e pastas arrastando para a janela.
    setAcceptDrops(true);

    // Ctrl + roda do rato sobre qualquer preview faz zoom do resultado.
    originalScroll_->viewport()->installEventFilter(this);
    resultScroll_->viewport()->installEventFilter(this);
    connect(modelCombo_, QOverload<int>::of(
                &QComboBox::currentIndexChanged),
            this,              &MainWindow::modelIndexChanged);
    // activated() (e não currentIndexChanged): navegar com as setas
    // não deve abrir um diálogo modal.
    connect(bgColorCombo_, QOverload<int>::of(
                &QComboBox::activated),
            this,              &MainWindow::bgColorChanged);
    connect(maskEditCanvas_, &MaskEditCanvas::editingDone,
            this,              &MainWindow::editingDone);
    connect(brushModeCombo_, QOverload<int>::of(
                &QComboBox::currentIndexChanged),
            this, [this](int idx) {
        maskEditCanvas_->setMode(
            idx == 0 ? MaskEditCanvas::Restore
                     : MaskEditCanvas::Erase);
    });
    connect(brushRadiusSpin_, QOverload<int>::of(
                &QSpinBox::valueChanged),
            this, [this](int value) {
        maskEditCanvas_->setBrushRadius(value);
    });

}

void MainWindow::createMenus()
{
    // Ação de toggle para visualização de máscara alfa-only
    actionShowMaskPreview_ = new QAction(TR("Show alpha mask"), this);
    actionShowMaskPreview_->setCheckable(true);
    actionShowMaskPreview_->setShortcut(QKeySequence("Ctrl+M"));
    actionShowMaskPreview_->setToolTip(TR("Toggle alpha mask visualization (alpha-only)"));
    connect(actionShowMaskPreview_, &QAction::toggled, this, [this](bool checked){
        showMaskPreview_ = checked;
        updateResultDisplay();
    });
    // Menu Ficheiro: abrir, recentes, sair.
    QMenu* fileMenu = menuBar()->addMenu(TR("File"));
    QAction* actOpen = fileMenu->addAction(TR("Open..."));
    actOpen->setShortcut(QKeySequence::Open);
    connect(actOpen, &QAction::triggered, this, &MainWindow::openImage);
    recentMenu_ = fileMenu->addMenu(TR("Open recent"));
    fileMenu->addSeparator();
    QAction* actQuit = fileMenu->addAction(TR("Quit"));
    actQuit->setShortcut(QKeySequence::Quit);
    connect(actQuit, &QAction::triggered, this, &QWidget::close);
    rebuildRecentMenu();

    QMenu* viewMenu = menuBar()->addMenu(TR("View"));
    viewMenu->addAction(actionShowMaskPreview_);

}
