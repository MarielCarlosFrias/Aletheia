// Testes unitarios da tabela de predefinicoes (Presets).
// Garante que os presets continuam com a semantica combinada com o
// utilizador (indices do combo de fundo + flags por preset).
// Corre com ctest (alvo presets_test).
#include <QCoreApplication>
#include <cstdio>

#include "presets.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);

    const auto& t = Presets::table();
    CHECK(t.size() == 5, "tabela tem 5 entradas (Custom + 4 presets)");

    // Custom nao e aplicavel.
    CHECK(!Presets::isApplicable(Presets::Custom), "indice 0 (Custom) nao aplica");
    CHECK(Presets::isApplicable(Presets::StandardTransparent), "indice 1 aplicavel");
    CHECK(Presets::isApplicable(Presets::PortraitBlurredBackground), "indice 4 aplicavel");
    CHECK(!Presets::isApplicable(5), "indice fora da tabela nao aplica");
    CHECK(!Presets::isApplicable(-1), "indice negativo nao aplica");

    // Padrão (Transparent): fundo transparente, sem sticker/sombra,
    // refinamento ligado, ruido desligado, limiar 30.
    const Presets::Spec& standard = t[Presets::StandardTransparent];
    CHECK(standard.bgComboIndex == 0, "padrao: fundo transparente");
    CHECK(!standard.sticker && !standard.shadow, "padrao: sem sticker nem sombra");
    CHECK(standard.refineEdges && !standard.cleanNoise, "padrao: refine on, ruido off");
    CHECK(standard.noiseThreshold == 30, "padrao: limiar de ruido 30");

    // E-commerce: fundo branco, sombra ligada, ruido limpo.
    const Presets::Spec& ecom = t[Presets::EcommerceWhiteShadow];
    CHECK(ecom.bgComboIndex == 1, "e-commerce: fundo branco");
    CHECK(!ecom.sticker && ecom.shadow, "e-commerce: sombra, sem sticker");
    CHECK(ecom.cleanNoise && ecom.noiseThreshold == 25, "e-commerce: ruido on, limiar 25");

    // Sticker: fundo transparente + sticker.
    const Presets::Spec& sticker = t[Presets::StickerWhiteOutline];
    CHECK(sticker.bgComboIndex == 0, "sticker: fundo transparente");
    CHECK(sticker.sticker && !sticker.shadow, "sticker: sticker on, sombra off");
    CHECK(sticker.noiseThreshold == 30, "sticker: limiar 30");

    // Retrato: fundo desfocado (indice 4), ruido limpo com limiar 20.
    const Presets::Spec& portrait = t[Presets::PortraitBlurredBackground];
    CHECK(portrait.bgComboIndex == 4, "retrato: fundo desfocado");
    CHECK(portrait.cleanNoise && portrait.noiseThreshold == 20, "retrato: ruido on, limiar 20");
    CHECK(!portrait.sticker && !portrait.shadow, "retrato: sem sticker nem sombra");

    if (failures == 0)
        std::printf("Todos os testes de Presets passaram.\n");
    return failures == 0 ? 0 : 1;
}
