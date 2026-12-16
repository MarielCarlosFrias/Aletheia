#include "optionspanel.h"
#include "uiicons.h"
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
// direito ficam recortados. Campos encolhem (Ignored) e as linhas
// longas embrulham; o utilizador pode alargar pelo divisor ate 520px.
// Ignored tambem nos checkboxes: com Expanding, um texto longo (ex.:
// PT "Modo Pixel Art (bordas nitidas)") inflava o minimumSizeHint da
// seccao e empurrava o conteudo para fora da viewport (no Windows o
// QScrollArea mantem o conteudo no hint, cortando o lado direito da
// janela). Com Ignored o texto fica recortado no pior caso, nunca a
// janela.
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
            // Ignored como os restantes controlos: Expanding propaga o
            // minimumSizeHint (largura do texto) para o painel inteiro.
            w->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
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

    // O inspector esta organizado pelas etapas da tarefa:
    // 1) Remove (aberta por omissao), 2) Refine e 3) Export (fechadas).
    // As chaves de persistencia antigas ficam iguais: "remove",
    // "manual" (Refine) e "output" (Export).
    auto* secRemove = new CollapsibleSection(
        TR("1 · Remove"), true, parent);
    secRemove->setObjectName("removeSection");
    auto* secRemoveLayout = secRemove->contentLayout();
    persistExpanded(secRemove, "remove");

    w.removalMethodCombo->setObjectName("removalMethod");
    // Icones SVG do conjunto proprio (UIIcons) em vez de emoji: o
    // motor recolore-os com a palette ativa em qualquer tema.
    w.removalMethodCombo->addItem(TR("AI (Neural network)"));
    w.removalMethodCombo->setItemIcon(
        0, UIIcons::get(UIIcons::Name::Sparkles));
    w.removalMethodCombo->addItem(TR("Color / Chroma Key (Pixel Art)"));
    w.removalMethodCombo->setItemIcon(
        1, UIIcons::get(UIIcons::Name::Palette));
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
    aiLayout->addLayout(modelForm);

    // O caminho personalizado so aparece quando faz sentido: dentro de
    // uma divulgacao propria, fechada ate o utilizador escolher
    // "Custom path" no combo de modelos.
    auto* customModelSec = new CollapsibleSection(
        TR("Custom model file"), false, w.aiRemovalWidget);
    customModelSec->setObjectName("customModelSection");
    w.btnLoadModel->setObjectName("browseModelButton");
    auto* modelPathLayout = new QHBoxLayout;
    modelPathLayout->setContentsMargins(0, 0, 0, 0);
    modelPathLayout->addWidget(w.modelPathEdit, 1);
    modelPathLayout->addWidget(w.btnLoadModel);
    customModelSec->contentLayout()->addLayout(modelPathLayout);
    aiLayout->addWidget(customModelSec);
    QObject::connect(w.modelCombo,
                     QOverload<int>::of(&QComboBox::currentIndexChanged),
                     customModelSec,
                     [customModelSec, combo = w.modelCombo](int index) {
        // O ultimo item do combo e "Custom path" (data vazia).
        customModelSec->setExpanded(
            combo->itemData(index).toString().isEmpty());
    });
    customModelSec->setExpanded(w.modelCombo->itemData(
        w.modelCombo->currentIndex()).toString().isEmpty());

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
    w.btnAutoDetectKeyColor->setObjectName("detectKeyColorButton");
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

    // Seccao 2: Refine — retoque manual (pincel/crop) + efeitos, com as
    // opcoes de cada efeito escondidas ate a checkbox respetiva. Chave
    // de persistencia antiga "manual".
    auto* secRefine = new CollapsibleSection(
        TR("2 · Refine"), false, parent);
    secRefine->setObjectName("refineSection");
    auto* secRefineLayout = secRefine->contentLayout();
    persistExpanded(secRefine, "manual");
    auto* brushForm = new QFormLayout;
    brushForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    brushForm->setRowWrapPolicy(QFormLayout::WrapLongRows);
    brushForm->addRow(TR("Brush"), w.brushModeCombo);
    brushForm->addRow(TR("Size"), w.brushRadiusSpin);
    secRefineLayout->addLayout(brushForm);
    auto* undoRow = new QHBoxLayout;
    undoRow->addWidget(w.btnUndo);
    undoRow->addWidget(w.btnRedo);
    secRefineLayout->addLayout(undoRow);
    auto* actionRow = new QHBoxLayout;
    actionRow->addWidget(w.btnAutoCrop);
    actionRow->addWidget(w.btnDragOut);
    secRefineLayout->addLayout(actionRow);
    if (w.revertOriginal) secRefineLayout->addWidget(w.revertOriginal);
    auto* brushHint = new QLabel(TR("After removing the background, use the brush to touch up details, auto-crop or drag the result."));
    brushHint->setObjectName("inspectorHint");
    brushHint->setWordWrap(true);
    secRefineLayout->addWidget(brushHint);

    // Efeitos agrupados numa superficie propria: leem-se como um bloco
    // coerente, e cada um so mostra as suas opcoes quando ativo
    // (divulgacao progressiva), sem mudar valores nem sinais.
    auto* settingsBlock = new QFrame;
    settingsBlock->setObjectName("settingsBlock");
    auto* settingsBlockLayout = new QVBoxLayout(settingsBlock);
    settingsBlockLayout->setContentsMargins(11, 10, 11, 10);
    settingsBlockLayout->setSpacing(6);

    // Envolve as linhas dependentes de um efeito num contentor nomeado.
    const auto makeOptions =
        [](const QString& name, const QList<QLayout*>& rows) {
            auto* box = new QWidget;
            box->setObjectName(name);
            auto* boxLayout = new QVBoxLayout(box);
            boxLayout->setContentsMargins(22, 0, 0, 0);
            boxLayout->setSpacing(4);
            for (QLayout* row : rows) boxLayout->addLayout(row);
            return box;
        };
    const auto bindEffect = [](QCheckBox* check, QWidget* options) {
        QObject::connect(check, &QCheckBox::toggled, options,
                         [options](bool on) { options->setVisible(on); });
        options->setVisible(check->isChecked());
    };

    settingsBlockLayout->addWidget(w.refineCheckBox);
    auto* edgeRow = new QHBoxLayout;
    edgeRow->setContentsMargins(0, 0, 0, 0);
    edgeRow->addWidget(new QLabel(TR("Intensity")));
    edgeRow->addWidget(w.edgeRefinementSpin, 1);
    w.edgeRefinementSpin->setAccessibleName(
        TR("Refinement intensity"));
    auto* edgeOptions = makeOptions("edgeOptions", {edgeRow});
    settingsBlockLayout->addWidget(edgeOptions);
    bindEffect(w.refineCheckBox, edgeOptions);

    settingsBlockLayout->addWidget(w.noiseCheckBox);
    auto* noiseRow = new QHBoxLayout;
    noiseRow->setContentsMargins(0, 0, 0, 0);
    w.noiseThresholdSpin->setRange(0, 255);
    w.noiseThresholdSpin->setValue(noiseThreshold);
    w.noiseThresholdSpin->setSuffix(" /255");
    w.noiseThresholdSpin->setToolTip(
        TR("Alpha below this value becomes fully transparent"));
    noiseRow->addWidget(new QLabel(TR("Threshold")));
    noiseRow->addWidget(w.noiseThresholdSpin, 1);
    w.noiseThresholdSpin->setAccessibleName(
        TR("Noise threshold"));
    auto* noiseOptions = makeOptions("noiseOptions", {noiseRow});
    settingsBlockLayout->addWidget(noiseOptions);
    bindEffect(w.noiseCheckBox, noiseOptions);

    settingsBlockLayout->addWidget(w.stickerCheckBox);
    auto* stickerWidthRow = new QHBoxLayout;
    stickerWidthRow->setContentsMargins(0, 0, 0, 0);
    stickerWidthRow->addWidget(new QLabel(TR("Width")));
    stickerWidthRow->addWidget(w.stickerWidthSpin, 1);
    w.stickerWidthSpin->setAccessibleName(
        TR("Outline width"));
    auto* stickerColorRow = new QHBoxLayout;
    stickerColorRow->setContentsMargins(0, 0, 0, 0);
    stickerColorRow->addWidget(new QLabel(TR("Color")));
    stickerColorRow->addWidget(w.stickerColorButton, 1);
    w.stickerColorButton->setAccessibleName(
        TR("Sticker outline color"));
    auto* stickerOptions = makeOptions(
        "stickerOptions", {stickerWidthRow, stickerColorRow});
    settingsBlockLayout->addWidget(stickerOptions);
    bindEffect(w.stickerCheckBox, stickerOptions);

    settingsBlockLayout->addWidget(w.shadowCheckBox);
    auto* shadowBlurRow = new QHBoxLayout;
    shadowBlurRow->setContentsMargins(0, 0, 0, 0);
    shadowBlurRow->addWidget(new QLabel(TR("Blur")));
    shadowBlurRow->addWidget(w.shadowBlurSpin, 1);
    w.shadowBlurSpin->setAccessibleName(
        TR("Shadow blur"));
    auto* shadowOffsetRow = new QHBoxLayout;
    shadowOffsetRow->setContentsMargins(0, 0, 0, 0);
    shadowOffsetRow->addWidget(new QLabel(TR("Offset")));
    shadowOffsetRow->addWidget(w.shadowOffsetXSpin);
    shadowOffsetRow->addWidget(new QLabel(TR("×")));
    shadowOffsetRow->addWidget(w.shadowOffsetYSpin);
    auto* shadowOpacityRow = new QHBoxLayout;
    shadowOpacityRow->setContentsMargins(0, 0, 0, 0);
    shadowOpacityRow->addWidget(new QLabel(TR("Opacity")));
    shadowOpacityRow->addWidget(w.shadowOpacitySpin, 1);
    w.shadowOpacitySpin->setAccessibleName(
        TR("Shadow opacity"));
    auto* shadowOptions = makeOptions(
        "shadowOptions",
        {shadowBlurRow, shadowOffsetRow, shadowOpacityRow});
    settingsBlockLayout->addWidget(shadowOptions);
    bindEffect(w.shadowCheckBox, shadowOptions);

    secRefineLayout->addWidget(settingsBlock);
    inspectorLayout->addWidget(secRefine);

    // Seccao 3: Export — formato, qualidade, geometria e metadados.
    // Chave de persistencia antiga "output".
    auto* secExport = new CollapsibleSection(
        TR("3 · Export"), false, parent);
    secExport->setObjectName("exportSection");
    auto* secExportLayout = secExport->contentLayout();
    persistExpanded(secExport, "output");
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
    secExportLayout->addLayout(outputForm);

    inspectorLayout->addWidget(secExport);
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
