// Testes unitarios de ExportFormat: o mapeamento formato <-> indice do
// combo, filtros do dialogo e o fallback de fundo para formatos sem alfa.
// Corre com ctest (alvo exportformat_test).
#include <QCoreApplication>
#include <cstdio>

#include "exportformat.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);

    CHECK(ExportFormat::extensionForIndex(0) == QStringLiteral("png"),
          "indice 0 -> png");
    CHECK(ExportFormat::extensionForIndex(1) == QStringLiteral("jpg"),
          "indice 1 -> jpg");
    CHECK(ExportFormat::extensionForIndex(2) == QStringLiteral("webp"),
          "indice 2 -> webp");
    CHECK(ExportFormat::extensionForIndex(99) == QStringLiteral("png"),
          "indice fora do intervalo -> png (omissao segura)");

    CHECK(ExportFormat::indexForExtension("png") == 0, "png -> 0");
    CHECK(ExportFormat::indexForExtension("JPG") == 1, "JPG maiusculo -> 1");
    CHECK(ExportFormat::indexForExtension("jpeg") == 1, "jpeg -> 1");
    CHECK(ExportFormat::indexForExtension(".JPEG") == 1, ".JPEG com ponto -> 1");
    CHECK(ExportFormat::indexForExtension("webp") == 2, "webp -> 2");
    CHECK(ExportFormat::indexForExtension("bmp") == 0, "desconhecido -> png");

    CHECK(ExportFormat::filterForIndex(0).contains("*.png"), "filtro PNG");
    CHECK(ExportFormat::filterForIndex(1).contains("*.jpg"), "filtro JPEG");
    CHECK(ExportFormat::filterForIndex(2).contains("*.webp"), "filtro WebP");

    CHECK(ExportFormat::isAlphaCapableExtension("png"), "PNG tem alfa");
    CHECK(ExportFormat::isAlphaCapableExtension("WEBP"), "WebP tem alfa");
    CHECK(!ExportFormat::isAlphaCapableExtension("jpg"), "JPEG nao tem alfa");
    CHECK(ExportFormat::isAlphaCapableIndex(0), "indice 0 (png) tem alfa");
    CHECK(ExportFormat::isAlphaCapableIndex(2), "indice 2 (webp) tem alfa");
    CHECK(!ExportFormat::isAlphaCapableIndex(1), "indice 1 (jpg) nao tem alfa");

    // Fallback de alfa: transparente + formato sem alfa -> branco opaco.
    {
        ProcessingOptions opts;  // default: BgTransparent
        opts.outputFormat = QStringLiteral("jpg");
        const bool applied = ExportFormat::applyAlphaSafeBackground(opts, false);
        CHECK(applied, "jpg+transparente aplica fallback");
        CHECK(opts.backgroundStyle == ProcessingOptions::BgSolidColor,
              "fallback muda para fundo solido");
        CHECK(opts.backgroundColor == Qt::white, "fallback usa branco");
    }
    {
        ProcessingOptions opts;
        opts.outputFormat = QStringLiteral("png");
        const bool applied = ExportFormat::applyAlphaSafeBackground(opts, false);
        CHECK(!applied, "png+transparente mantem transparente");
        CHECK(opts.backgroundStyle == ProcessingOptions::BgTransparent,
              "png mantem BgTransparent");
    }
    {
        // Fundo escolhido pelo utilizador + formato sem alfa: tambem
        // aplica o fallback (o estilo deixa de ser transparente).
        ProcessingOptions opts;
        opts.outputFormat = QStringLiteral("jpg");
        opts.backgroundStyle = ProcessingOptions::BgBlurredOriginal;
        const bool applied = ExportFormat::applyAlphaSafeBackground(opts, true);
        CHECK(!applied, "fundo nao-transparente nao sofre fallback");
        CHECK(opts.backgroundStyle == ProcessingOptions::BgBlurredOriginal,
              "fundo escolhido pelo utilizador e preservado");
    }
    {
        ProcessingOptions opts;
        opts.outputFormat = QStringLiteral("jpg");
        opts.backgroundStyle = ProcessingOptions::BgSolidColor;
        opts.backgroundColor = Qt::blue;
        const bool applied = ExportFormat::applyAlphaSafeBackground(opts, true);
        CHECK(!applied, "fundo solido existente nao e substituido");
        CHECK(opts.backgroundColor == Qt::blue, "cor de fundo existente preservada");
    }

    if (failures == 0)
        std::printf("Todos os testes de ExportFormat passaram.\n");
    return failures == 0 ? 0 : 1;
}
