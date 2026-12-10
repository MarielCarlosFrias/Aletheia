#ifndef OPTIONSPANEL_H
#define OPTIONSPANEL_H

#include <QWidget>

class QComboBox;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QDoubleSpinBox;
class QCheckBox;

// Agrupa os widgets do painel de opcoes (inspector) para que a sua
// construcao possa viver fora do MainWindow. O MainWindow e dono dos
// widgets (inicializados na lista de inicializacao) e preenche esta
// struct; OptionsPanel::buildInspector monta o layout e devolve o
// QScrollArea pronto a adicionar a um splitter.
struct OptionWidgets {
    // Seccao "Remover fundo"
    QComboBox* removalMethodCombo = nullptr;
    QComboBox* modelCombo = nullptr;
    QLineEdit* modelPathEdit = nullptr;
    QPushButton* btnLoadModel = nullptr;
    QPushButton* btnRemove = nullptr;
    QWidget* aiRemovalWidget = nullptr;
    QWidget* colorRemovalWidget = nullptr;
    QPushButton* btnKeyColorSample = nullptr;
    QPushButton* btnAutoDetectKeyColor = nullptr;
    QPushButton* pickKeyColorFromImage = nullptr;
    QSpinBox* colorToleranceSpin = nullptr;
    QCheckBox* colorContiguousCheckBox = nullptr;
    QCheckBox* colorPixelArtCheckBox = nullptr;
    QDoubleSpinBox* chromaDespillSpin = nullptr;
    QSpinBox* chromaFeatherSpin = nullptr;
    QPushButton* btnRemoveByColor = nullptr;
    // Seccao "Ajustes de saida"
    QComboBox* presetCombo = nullptr;
    QComboBox* bgColorCombo = nullptr;
    QComboBox* saveFormatCombo = nullptr;
    QSpinBox* exportQualitySpin = nullptr;
    QSpinBox* pngCompressionSpin = nullptr;
    QCheckBox* preserveMetadataCheckBox = nullptr;
    QSpinBox* outputWidthSpin = nullptr;
    QSpinBox* outputHeightSpin = nullptr;
    QCheckBox* flipH = nullptr;
    QCheckBox* flipV = nullptr;
    QComboBox* rotationCombo = nullptr;
    QCheckBox* refineCheckBox = nullptr;
    QDoubleSpinBox* edgeRefinementSpin = nullptr;
    QCheckBox* noiseCheckBox = nullptr;
    QSpinBox* noiseThresholdSpin = nullptr;
    QCheckBox* stickerCheckBox = nullptr;
    QSpinBox* stickerWidthSpin = nullptr;
    QPushButton* stickerColorButton = nullptr;
    QCheckBox* shadowCheckBox = nullptr;
    QSpinBox* shadowBlurSpin = nullptr;
    QSpinBox* shadowOffsetXSpin = nullptr;
    QSpinBox* shadowOffsetYSpin = nullptr;
    QDoubleSpinBox* shadowOpacitySpin = nullptr;
    // Seccao "Acoes e Retoque"
    QComboBox* brushModeCombo = nullptr;
    QSpinBox* brushRadiusSpin = nullptr;
    QPushButton* btnUndo = nullptr;
    QPushButton* btnRedo = nullptr;
    QPushButton* btnAutoCrop = nullptr;
    QPushButton* btnDragOut = nullptr;
    QPushButton* revertOriginal = nullptr;
};

// Constroi o painel inspector completo (3 seccoes colapsaveis dentro
// de um QScrollArea de largura fixa) e devolve o widget raiz.
// noiseThreshold e o valor inicial do spin de limiar de alfa.
class OptionsPanel {
public:
    static QWidget* buildInspector(const OptionWidgets& w,
                                   int noiseThreshold,
                                   QWidget* parent);
};

#endif // OPTIONSPANEL_H
