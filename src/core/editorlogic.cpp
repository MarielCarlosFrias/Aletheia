#include "editorlogic.h"

#include "exportformat.h"
#include "imagepostprocessor.h"

#include <QColor>
#include <QDebug>
#include <QFileInfo>
#include <QImageWriter>

namespace EditorLogic {

QImage applyOutputBackground(const QImage& rendered,
                             const ProcessingOptions& options,
                             const QImage& originalImage,
                             QString* warning)
{
    if (options.backgroundStyle == ProcessingOptions::BgBlurredOriginal
            && !originalImage.isNull()) {
        return ImagePostProcessor::compositeBlurredBackground(
            rendered, originalImage, options.blurRadius);
    }
    if (options.backgroundStyle == ProcessingOptions::BgCustomImage
            && !options.backgroundImagePath.isEmpty()) {
        const QImage bgImg =
            ImagePostProcessor::loadImage(options.backgroundImagePath);
        if (!bgImg.isNull())
            return ImagePostProcessor::compositeBackgroundImage(rendered, bgImg);
        const QString msg = QStringLiteral(
            "background image could not be loaded: %1 - output keeps a transparent background")
            .arg(options.backgroundImagePath);
        qWarning().noquote() << "[EditorLogic]" << msg;
        if (warning) *warning = msg;
    } else if (options.backgroundStyle == ProcessingOptions::BgSolidColor) {
        return ImagePostProcessor::compositeBackground(
            rendered, options.backgroundColor);
    }
    return rendered;
}

QImage renderForExport(const QImage& rendered,
                       const ProcessingOptions& options,
                       const QImage& originalImage,
                       QString* warning)
{
    const QImage withBackground =
        applyOutputBackground(rendered, options, originalImage, warning);
    return ImagePostProcessor::applyGeometry(withBackground, options);
}

QImage mergeBrushEdits(const QImage& newRendered,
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

SavePlan planSave(ProcessingOptions baseOptions,
                  int formatIndex,
                  bool hasValidBackgroundColor)
{
    SavePlan plan;
    plan.extension = ExportFormat::extensionForIndex(formatIndex);
    plan.filter = ExportFormat::filterForIndex(formatIndex);
    plan.formatSupported = QImageWriter::supportedImageFormats().contains(
        plan.extension.toLatin1());
    plan.options = baseOptions;
    plan.options.outputFormat = plan.extension;
    plan.alphaFreeOutput = !ExportFormat::isAlphaCapableIndex(formatIndex);
    plan.alphaFallbackApplied = ExportFormat::applyAlphaSafeBackground(
        plan.options, hasValidBackgroundColor);
    return plan;
}

qint64 imageMegapixels(int width, int height)
{
    if (width <= 0 || height <= 0) return 0;
    return static_cast<qint64>(width) * height / 1000000;
}

bool shouldWarnLargeImage(int width, int height)
{
    return imageMegapixels(width, height) > kLargeImageWarningMegapixels;
}

QString formatFileSize(qint64 bytes)
{
    if (bytes >= 1024 * 1024)
        return QStringLiteral("%1 MB").arg(bytes / 1048576.0, 0, 'f', 1);
    if (bytes >= 1024)
        return QStringLiteral("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    return QStringLiteral("%1 B").arg(bytes);
}

QString imageStatusText(const QString& fileName, qint64 sizeBytes)
{
    return QStringLiteral("%1  (%2)")
        .arg(fileName, formatFileSize(sizeBytes));
}

QString dragTempBaseName(const QString& currentImagePath)
{
    if (currentImagePath.isEmpty())
        return QStringLiteral("bg_removed");
    return QFileInfo(currentImagePath).completeBaseName()
        + QStringLiteral("_rembg");
}

} // namespace EditorLogic
