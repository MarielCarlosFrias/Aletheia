// Testes da logica de negocio extraida do Editor para o core:
// pipeline de exportacao (fundo + geometria), merge de edicoes de
// pincel, planeamento do save e regras de abertura (aviso de tamanho,
// formatacao do estado). Corre com ctest (alvo editorlogic_test).
#include <QCoreApplication>
#include <QColor>
#include <QImage>
#include <cstdio>

#include "editorlogic.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static QImage solidImage(int w, int h, const QColor& c)
{
    QImage img(w, h, QImage::Format_RGBA8888);
    img.fill(c);
    return img;
}

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);

    // --- applyOutputBackground ---
    {
        QImage rendered(4, 4, QImage::Format_RGBA8888);
        rendered.fill(QColor(0, 0, 0, 0));
        ProcessingOptions opts;
        opts.backgroundStyle = ProcessingOptions::BgSolidColor;
        opts.backgroundColor = QColor(10, 20, 30);
        const QImage out = EditorLogic::applyOutputBackground(
            rendered, opts, QImage());
        CHECK(qRed(out.pixel(0, 0)) == 10
              && qGreen(out.pixel(0, 0)) == 20
              && qBlue(out.pixel(0, 0)) == 30
              && qAlpha(out.pixel(0, 0)) == 255,
              "fundo solido e composto sobre transparencia");
    }
    {
        QImage rendered(4, 4, QImage::Format_RGBA8888);
        rendered.fill(QColor(0, 0, 0, 0));
        ProcessingOptions opts;
        opts.backgroundStyle = ProcessingOptions::BgCustomImage;
        opts.backgroundImagePath = QStringLiteral("/nao/existe/fundo.png");
        QString warning;
        const QImage out = EditorLogic::applyOutputBackground(
            rendered, opts, QImage(), &warning);
        CHECK(!warning.isEmpty(), "fundo customizado ilegivel gera aviso");
        CHECK(qAlpha(out.pixel(0, 0)) == 0,
              "fundo customizado ilegivel mantem transparencia");
    }
    {
        QImage rendered(4, 4, QImage::Format_RGBA8888);
        rendered.fill(QColor(255, 0, 0, 255));
        ProcessingOptions opts;
        opts.backgroundStyle = ProcessingOptions::BgBlurredOriginal;
        const QImage orig = solidImage(4, 4, QColor(0, 255, 0));
        const QImage out = EditorLogic::applyOutputBackground(
            rendered, opts, orig);
        CHECK(out.size() == rendered.size(),
              "fundo desfocado devolve imagem do mesmo tamanho");
    }

    // --- renderForExport aplica geometria ---
    {
        QImage rendered = solidImage(20, 10, QColor(255, 0, 0));
        rendered.fill(QColor(255, 0, 0, 255));
        ProcessingOptions opts;
        opts.resizeWidth = 10;
        opts.resizeHeight = 10;
        const QImage out = EditorLogic::renderForExport(
            rendered, opts, QImage());
        CHECK(out.size() == QSize(10, 10),
              "renderForExport aplica redimensionamento");
    }

    // --- mergeBrushEdits ---
    {
        QImage base = solidImage(2, 2, QColor(10, 10, 10));
        QImage edited = base;
        edited.setPixelColor(0, 0, QColor(200, 0, 0));
        QImage next = solidImage(2, 2, QColor(30, 30, 30));
        const QImage merged = EditorLogic::mergeBrushEdits(next, base, edited);
        CHECK(merged.pixelColor(0, 0) == QColor(200, 0, 0),
              "pixel editado pelo pincel e preservado");
        CHECK(merged.pixelColor(1, 1) == QColor(30, 30, 30),
              "pixels nao editados usam o render novo");
        const QImage mismatched = EditorLogic::mergeBrushEdits(
            next, base, solidImage(3, 3, QColor(1, 1, 1)));
        CHECK(mismatched.size() == next.size(),
              "tamanhos diferentes devolvem o render novo sem alterar");
    }

    // --- planSave ---
    {
        ProcessingOptions base;
        base.backgroundStyle = ProcessingOptions::BgTransparent;
        const EditorLogic::SavePlan jpg =
            EditorLogic::planSave(base, 1, false);
        CHECK(jpg.extension == "jpg", "indice 1 -> extensao jpg");
        CHECK(jpg.alphaFreeOutput, "JPEG e formato sem alfa");
        CHECK(jpg.alphaFallbackApplied, "JPEG transparente aplica fundo branco");
        CHECK(jpg.options.backgroundStyle == ProcessingOptions::BgSolidColor
              && jpg.options.backgroundColor == Qt::white,
              "opcoes de save recebem fundo branco");
        CHECK(jpg.options.outputFormat == "jpg",
              "outputFormat segue o formato escolhido");
        const EditorLogic::SavePlan png =
            EditorLogic::planSave(base, 0, false);
        CHECK(png.extension == "png" && !png.alphaFallbackApplied,
              "PNG transparente nao aplica fallback");
        ProcessingOptions solidBase;
        solidBase.backgroundStyle = ProcessingOptions::BgSolidColor;
        solidBase.backgroundColor = QColor(10, 20, 30);
        const EditorLogic::SavePlan solid =
            EditorLogic::planSave(solidBase, 1, true);
        CHECK(!solid.alphaFallbackApplied,
              "JPEG com fundo escolhido nao forca branco");
    }

    // --- regras de abertura ---
    {
        CHECK(!EditorLogic::shouldWarnLargeImage(4000, 4000),
              "16 MP nao avisa");
        CHECK(EditorLogic::shouldWarnLargeImage(8000, 8000),
              "64 MP avisa");
        CHECK(EditorLogic::imageMegapixels(8000, 8000) == 64,
              "megapixels = w*h/1e6");
        CHECK(EditorLogic::formatFileSize(512) == "512 B",
              "formatFileSize bytes");
        CHECK(EditorLogic::formatFileSize(2048) == "2.0 KB",
              "formatFileSize KB");
        CHECK(EditorLogic::formatFileSize(3 * 1048576) == "3.0 MB",
              "formatFileSize MB");
        CHECK(EditorLogic::imageStatusText("foto.png", 1024)
                  == "foto.png  (1.0 KB)",
              "imageStatusText nome + tamanho");
        CHECK(EditorLogic::dragTempBaseName("/tmp/ola mundo.png")
                  == "ola mundo_rembg",
              "dragTempBaseName usa o nome base");
        CHECK(EditorLogic::dragTempBaseName(QString())
                  == "bg_removed",
              "dragTempBaseName sem caminho usa nome padrao");
    }

    if (failures == 0)
        std::printf("Todos os testes de EditorLogic passaram.\n");
    return failures == 0 ? 0 : 1;
}
