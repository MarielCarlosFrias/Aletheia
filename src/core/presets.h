#ifndef PRESETS_H
#define PRESETS_H

#include <array>

// Predefinicoes do painel de opcoes (presetCombo_).
// O indice 0 ("Personalizado") e uma saida de escape: nao altera nada.
namespace Presets {

enum ComboIndex {
    Custom = 0,
    StandardTransparent = 1,       // Padrão (Transparent)
    EcommerceWhiteShadow = 2,      // E-commerce (White + Shadow)
    StickerWhiteOutline = 3,       // Sticker (White Outline)
    PortraitBlurredBackground = 4, // Portrait (Blurred Background)
};

// Campos que variam entre predefinicoes. Os restantes (refinamento de
// bordas = 50, sticker width = 6, sombra blur 10 / offset 4,6 / opac. 50)
// sao base comum e ficam no codigo da GUI.
struct Spec {
    int bgComboIndex;     // indice do combo "Fundo" (0 transparente, 1 branco, 4 desfoque)
    bool sticker;
    bool shadow;
    bool refineEdges;
    bool cleanNoise;
    int noiseThreshold;
};

inline const std::array<Spec, 5>& table()
{
    static const std::array<Spec, 5> presets = {{
        /* Custom             (nao aplicado) */ {0, false, false, false, false, 30},
        /* StandardTransparent            */ {0, false, false, true,  false, 30},
        /* EcommerceWhiteShadow           */ {1, false, true,  true,  true,  25},
        /* StickerWhiteOutline            */ {0, true,  false, true,  false, 30},
        /* PortraitBlurredBackground      */ {4, false, false, true,  true,  20},
    }};
    return presets;
}

// true quando o indice corresponde a uma predefinicao aplicavel.
inline bool isApplicable(int index)
{
    return index >= 1 && index < static_cast<int>(table().size());
}

} // namespace Presets

#endif
