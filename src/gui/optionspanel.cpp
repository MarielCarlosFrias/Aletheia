#include "optionspanel.h"
#include "collapsiblesection.h"
#include "i18n.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSettings>
#include <QSizePolicy>
#include <QSpinBox>
#include <QVBoxLayout>

namespace {
// Inspector responsivo: nenhum controlo pode forçar largura mínima,
// senao a area de rolagem ganha scroll horizontal e os campos do lado
// direito ficam recortados. Campos encolhem (Expanding) e embrulham
// para a linha seguinte (WrapLongRows) em vez de transbordar.
void makeShrinkable(QWidget* root)
{
    root->setMinimumWidth(0);
    const QList<QWidget*> all = root->findChildren<QWidget*>();
    for (QWidget* w : all) {
        w->setMinimumWidth(0);
        if (qobject_cast<QSpinBox*>(w) || qobject_cast<QDoubleSpinBox*>(w)
            || qobject_cast<QComboBox*>(w) || qobject_cast<QLineEdit*>(w)
            || qobject_cast<QPushButton*>(w)) {
            // Ignored (e nao Expanding): so assim o layout ignora o
            // sizeHint do texto — em PT, "Arrastar resultado" ou nomes
            // de combo longos forcavam ~420px e recortavam o painel.
            w->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        } else if (qobject_cast<QCheckBox*>(w)) {
            w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        }
    }
}

// Persiste a abertura/fechadura de uma secção colapsável por chave.
void persistExpanded(CollapsibleSection* section, const QString& key)
{
    const QString settingsKey = QString("inspector/section/%1/expanded").arg(key);
    QSettings settings("aletheia", "aletheia");
    if (settings.contains(settingsKey))
        section->setExpanded(settings.value(settingsKey).toBool());
    QObject::connect(section, &CollapsibleSection::expandedChanged,
                     section, [settingsKey](bool expanded) {
        QSettings settings("aletheia", "aletheia");
        settings.setValue(settingsKey, expanded);
    });
}
} // namespace

QWidget* OptionsPanel::buildInspector(const OptionWidgets& w,
                                      int noiseThreshold,
                                      QWidget* parent)
{
    auto* inspector = new QFrame(parent);
    inspector->setObjectName("inspector");
    auto* inspectorLayout = new QVBoxLayout(inspector);
    inspectorLayout->setContentsMargins(12, 12, 12, 12);
    inspectorLayout->setSpacing(8);

    // O inspector passa a ter seccoes colapsaveis: a principal (acao
    // de remover) comeca aberta; as restantes comecam fechadas para o
    // painel nao parecer uma lista infinita de opcoes.
    auto* secRemove = new CollapsibleSection(
        TR("Remove background"), true, parent);
    auto* secRemoveLayout = secRemove->contentLayout();
    persistExpanded(secRemove, "remove");

    w.removalMethodCombo->addItem(TR("🧠 AI (Neural network)"));
    w.removalMethodCombo->addItem(TR("🎨 Color / Chroma Key (Pixel Art)"));
    secRemoveLayout->addWidget(w.removalMethodCombo);

    // Modo 1: IA
    auto* aiLayout = new QVBoxLayout(w.aiRemovalWidget);
    aiLayout->setContentsMargins(0, 0, 0, 0);
    aiLayout->setSpacing(7);
    auto* modelForm = new QFormLayout;
    modelForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    modelForm->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    modelForm->setRowWrapPolicy(QFormLayout::WrapLongRows);
    modelForm->addRow(TR("Model"), w.modelCombo);
    auto* modelPathLayout = new QHBoxLayout;
    modelPathLayout->addWidget(w.modelPathEdit);
    modelPathLayout->addWidget(w.btnLoadModel);
    modelForm->addRow(TR("File"), modelPathLayout);
    aiLayout->addLayout(modelForm);
    w.btnRemove->setObjectName("primaryAction");
    w.btnRemove->setMinimumHeight(38);
    aiLayout->addWidget(w.btnRemove);
    secRemoveLayout->addWidget(w.aiRemovalWidget);

    // Modo 2: Cor / Chroma Key (Pixel Art)
    auto* colorLayout = new QVBoxLayout(w.colorRemovalWidget);
    colorLayout->setContentsMargins(0, 0, 0, 0);
    colorLayout->setSpacing(7);
    auto* colorForm = new QFormLayout;
    colorForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    colorForm->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    colorForm->setRowWrapPolicy(QFormLayout::WrapLongRows);

    // Duas linhas: amostra da cor (hex visivel) e, abaixo, Detetar +
    // conta-gotas (Escolher) lado a lado. Numa linha so, os tres
    // botoes nao cabiam em paineis estreitos.
    w.btnKeyColorSample->setObjectName("colorPickerButton");
    w.btnKeyColorSample->setCursor(Qt::PointingHandCursor);
    w.btnKeyColorSample->setToolTip(TR("Click to choose the color to be removed"));
    w.btnAutoDetectKeyColor->setToolTip(TR("Detects the dominant color in image corners"));
    auto* keyColorRow = new QHBoxLayout;
    keyColorRow->addWidget(w.btnKeyColorSample, 1);
    colorForm->addRow(TR("Target color"), keyColorRow);
    auto* keyColorActionsRow = new QHBoxLayout;
    keyColorActionsRow->addWidget(w.btnAutoDetectKeyColor, 1);
    if (w.pickKeyColorFromImage) keyColorActionsRow->addWidget(w.pickKeyColorFromImage, 1);
    colorForm->addRow(keyColorActionsRow);

    w.colorToleranceSpin->setRange(0, 100);
    w.colorToleranceSpin->setValue(0);
    w.colorToleranceSpin->setSuffix(" %");
    w.colorToleranceSpin->setToolTip(TR("0% for exact pixel art; increase for noisy backgrounds"));
    colorForm->addRow(TR("Tolerance"), w.colorToleranceSpin);
    colorForm->addRow(TR("Despill"),
                      w.chromaDespillSpin);
    colorForm->addRow(TR("Feather"), w.chromaFeatherSpin);
    colorLayout->addLayout(colorForm);

    w.colorContiguousCheckBox->setChecked(false);
    w.colorContiguousCheckBox->setToolTip(TR("Unchecked: removes color in entire image (including holes between limbs);\nChecked: removes only background connected to the borders."));
    colorLayout->addWidget(w.colorContiguousCheckBox);

    w.colorPixelArtCheckBox->setChecked(true);
    w.colorPixelArtCheckBox->setToolTip(TR("Keeps edges perfectly sharp without feathering (essential for Pixel Art & Sprites)."));
    colorLayout->addWidget(w.colorPixelArtCheckBox);

    w.btnRemoveByColor->setObjectName("primaryAction");
    w.btnRemoveByColor->setMinimumHeight(38);
    colorLayout->addWidget(w.btnRemoveByColor);
    w.colorRemovalWidget->setVisible(false);
    secRemoveLayout->addWidget(w.colorRemovalWidget);

    inspectorLayout->addWidget(secRemove);

    // Seccao 2: Ajustes de saida
    auto* secOutput = new CollapsibleSection(
        TR("Output adjustments"), false, parent);
    auto* secOutputLayout = secOutput->contentLayout();
    persistExpanded(secOutput, "output");
    auto* outputForm = new QFormLayout;
    outputForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    outputForm->setRowWrapPolicy(QFormLayout::WrapLongRows);
    outputForm->addRow(TR("Preset"), w.presetCombo);
    outputForm->addRow(TR("Background on save"),
                       w.bgColorCombo);
    // Formato de saida: PNG e WebP guardam transparencia; JPEG
    // compoe sobre o fundo escolhido (branco por omissao).
    w.saveFormatCombo->addItem(TR("PNG (transparent)"));
    w.saveFormatCombo->addItem(TR("JPEG"));
    w.saveFormatCombo->addItem(TR("WebP"));
    outputForm->addRow(TR("Format"),
                       w.saveFormatCombo);
    outputForm->addRow(TR("JPEG/WebP quality"),
                       w.exportQualitySpin);
    outputForm->addRow(TR("PNG compression"),
                       w.pngCompressionSpin);
    outputForm->addRow(w.preserveMetadataCheckBox);

    auto* sizeRow = new QHBoxLayout;
    sizeRow->setContentsMargins(0, 0, 0, 0);
    sizeRow->addWidget(w.outputWidthSpin);
    sizeRow->addWidget(new QLabel(TR("×")));
    sizeRow->addWidget(w.outputHeightSpin);
    outputForm->addRow(TR("Final size"), sizeRow);
    outputForm->addRow(TR("Rotation"), w.rotationCombo);
    if (w.flipH) outputForm->addRow(w.flipH);
    if (w.flipV) outputForm->addRow(w.flipV);
    auto* qualitySpin = w.exportQualitySpin;
    auto* compressionSpin = w.pngCompressionSpin;
    const auto updateQualityControls = [qualitySpin, compressionSpin](int index) {
        qualitySpin->setEnabled(index != 0);
        compressionSpin->setEnabled(index == 0);
    };
    QObject::connect(w.saveFormatCombo, QOverload<int>::of(
                         &QComboBox::currentIndexChanged),
                     w.saveFormatCombo, updateQualityControls);
    updateQualityControls(w.saveFormatCombo->currentIndex());
    secOutputLayout->addLayout(outputForm);

    // Ajustes agrupados numa superficie propria: leem-se como um
    // bloco coerente em vez de 5 linhas soltas.
    auto* settingsBlock = new QFrame;
    settingsBlock->setObjectName("settingsBlock");
    auto* settingsBlockLayout = new QVBoxLayout(settingsBlock);
    settingsBlockLayout->setContentsMargins(11, 10, 11, 10);
    settingsBlockLayout->setSpacing(6);
    settingsBlockLayout->addWidget(w.refineCheckBox);
    auto* edgeRow = new QHBoxLayout;
    edgeRow->setContentsMargins(22, 0, 0, 0);
    edgeRow->addWidget(new QLabel(TR("Intensity")));
    edgeRow->addWidget(w.edgeRefinementSpin, 1);
    w.edgeRefinementSpin->setAccessibleName(
        TR("Refinement intensity"));
    settingsBlockLayout->addLayout(edgeRow);

    settingsBlockLayout->addWidget(w.noiseCheckBox);
    auto* noiseRow = new QHBoxLayout;
    noiseRow->setContentsMargins(22, 0, 0, 0);
    w.noiseThresholdSpin->setRange(0, 255);
    w.noiseThresholdSpin->setValue(noiseThreshold);
    w.noiseThresholdSpin->setSuffix(" /255");
    w.noiseThresholdSpin->setToolTip(
        TR("Alpha below this value becomes fully transparent"));
    noiseRow->addWidget(new QLabel(TR("Threshold")));
    noiseRow->addWidget(w.noiseThresholdSpin, 1);
    w.noiseThresholdSpin->setAccessibleName(
        TR("Noise threshold"));
    settingsBlockLayout->addLayout(noiseRow);

    settingsBlockLayout->addWidget(w.stickerCheckBox);
    auto* stickerWidthRow = new QHBoxLayout;
    stickerWidthRow->setContentsMargins(22, 0, 0, 0);
    stickerWidthRow->addWidget(new QLabel(TR("Width")));
    stickerWidthRow->addWidget(w.stickerWidthSpin, 1);
    w.stickerWidthSpin->setAccessibleName(
        TR("Outline width"));
    settingsBlockLayout->addLayout(stickerWidthRow);
    auto* stickerColorRow = new QHBoxLayout;
    stickerColorRow->setContentsMargins(22, 0, 0, 0);
    stickerColorRow->addWidget(new QLabel(TR("Color")));
    stickerColorRow->addWidget(w.stickerColorButton, 1);
    w.stickerColorButton->setAccessibleName(
        TR("Sticker outline color"));
    settingsBlockLayout->addLayout(stickerColorRow);

    settingsBlockLayout->addWidget(w.shadowCheckBox);
    auto* shadowBlurRow = new QHBoxLayout;
    shadowBlurRow->setContentsMargins(22, 0, 0, 0);
    shadowBlurRow->addWidget(new QLabel(TR("Blur")));
    shadowBlurRow->addWidget(w.shadowBlurSpin, 1);
    w.shadowBlurSpin->setAccessibleName(
        TR("Shadow blur"));
    settingsBlockLayout->addLayout(shadowBlurRow);
    auto* shadowOffsetRow = new QHBoxLayout;
    shadowOffsetRow->setContentsMargins(22, 0, 0, 0);
    shadowOffsetRow->addWidget(new QLabel(TR("Offset")));
    shadowOffsetRow->addWidget(w.shadowOffsetXSpin);
    shadowOffsetRow->addWidget(new QLabel(TR("×")));
    shadowOffsetRow->addWidget(w.shadowOffsetYSpin);
    settingsBlockLayout->addLayout(shadowOffsetRow);
    auto* shadowOpacityRow = new QHBoxLayout;
    shadowOpacityRow->setContentsMargins(22, 0, 0, 0);
    shadowOpacityRow->addWidget(new QLabel(TR("Opacity")));
    shadowOpacityRow->addWidget(w.shadowOpacitySpin, 1);
    w.shadowOpacitySpin->setAccessibleName(
        TR("Shadow opacity"));
    settingsBlockLayout->addLayout(shadowOpacityRow);
    secOutputLayout->addWidget(settingsBlock);

    inspectorLayout->addWidget(secOutput);

    // Seccao 3: Acoes e Retoque
    auto* secManual = new CollapsibleSection(
        TR("Actions and Retouch"),
        false, parent);
    auto* secManualLayout = secManual->contentLayout();
    persistExpanded(secManual, "manual");
    auto* brushForm = new QFormLayout;
    brushForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    brushForm->setRowWrapPolicy(QFormLayout::WrapLongRows);
    brushForm->addRow(TR("Brush"), w.brushModeCombo);
    brushForm->addRow(TR("Size"), w.brushRadiusSpin);
    secManualLayout->addLayout(brushForm);
    auto* undoRow = new QHBoxLayout;
    undoRow->addWidget(w.btnUndo);
    undoRow->addWidget(w.btnRedo);
    secManualLayout->addLayout(undoRow);
    auto* actionRow = new QHBoxLayout;
    actionRow->addWidget(w.btnAutoCrop);
    actionRow->addWidget(w.btnDragOut);
    secManualLayout->addLayout(actionRow);
    if (w.revertOriginal) secManualLayout->addWidget(w.revertOriginal);
    auto* brushHint = new QLabel(TR("After removing the background, use the brush to touch up details, auto-crop or drag the result."));
    brushHint->setObjectName("inspectorHint");
    brushHint->setWordWrap(true);
    secManualLayout->addWidget(brushHint);
    inspectorLayout->addWidget(secManual);
    inspectorLayout->addStretch();

    inspector->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    makeShrinkable(inspector);

    // Excecao ao Ignored geral: a fila da cor alvo precisa dos tres
    // botoes visiveis (amostra, Detetar, Escolher/conta-gotas). Com
    // Ignored, Detetar/Escolher encolhiam para largura zero e a
    // ferramenta de escolher a cor na imagem desaparecia.
    if (w.btnKeyColorSample) {
        w.btnKeyColorSample->setSizePolicy(QSizePolicy::Preferred,
                                           QSizePolicy::Preferred);
        w.btnKeyColorSample->setMinimumWidth(68);
    }
    if (w.btnAutoDetectKeyColor) {
        w.btnAutoDetectKeyColor->setSizePolicy(QSizePolicy::Expanding,
                                               QSizePolicy::Preferred);
    }
    if (w.pickKeyColorFromImage) {
        w.pickKeyColorFromImage->setSizePolicy(QSizePolicy::Expanding,
                                               QSizePolicy::Preferred);
    }

    // O inspector vive dentro de uma area rolavel VERTICAL: rola em vez
    // de cortar os campos dos formularios. Rolagem horizontal desligada
    // de vez — os controlos encolhem (makeShrinkable) e as linhas longas
    // embrulham; o utilizador pode alargar pelo divisor ate 520px.
    auto* inspectorScroll = new QScrollArea(parent);
    inspectorScroll->setObjectName("inspectorScroll");
    inspectorScroll->setWidget(inspector);
    inspectorScroll->setWidgetResizable(true);
    inspectorScroll->setFrameShape(QFrame::NoFrame);
    inspectorScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    inspectorScroll->setMinimumWidth(260);
    inspectorScroll->setMaximumWidth(520);
    return inspectorScroll;
}
