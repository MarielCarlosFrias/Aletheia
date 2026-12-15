#include "uiicons.h"

#include <QApplication>
#include <QIconEngine>
#include <QPainter>
#include <QPalette>

namespace UIIcons {
namespace {

class ThemedIconEngine : public QIconEngine
{
public:
    explicit ThemedIconEngine(QString resourcePath)
        : resourcePath_(std::move(resourcePath))
    {
    }

    QIconEngine* clone() const override
    {
        return new ThemedIconEngine(resourcePath_);
    }

    QString key() const override
    {
        return QStringLiteral("aletheia-themed-svg");
    }

    QPixmap pixmap(const QSize& size, QIcon::Mode mode,
                   QIcon::State state) override
    {
        QPixmap source = QIcon(resourcePath_).pixmap(size);
        if (source.isNull()) return source;

        QColor color = QApplication::palette().color(QPalette::WindowText);
        if (mode == QIcon::Disabled) {
            color = QApplication::palette().color(
                QPalette::Disabled, QPalette::WindowText);
        } else if (mode == QIcon::Selected || state == QIcon::On) {
            color = QApplication::palette().color(QPalette::Highlight);
        }

        QImage image = source.toImage().convertToFormat(
            QImage::Format_ARGB32_Premultiplied);
        QPainter painter(&image);
        painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
        painter.fillRect(image.rect(), color);
        painter.end();
        return QPixmap::fromImage(image);
    }

    void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode,
               QIcon::State state) override
    {
        painter->drawPixmap(rect, pixmap(rect.size(), mode, state));
    }

private:
    QString resourcePath_;
};

} // namespace

QIcon get(Name name)
{
    const char* file = "info.svg";
    switch (name) {
    case Name::Open: file = "open.svg"; break;
    case Name::Settings: file = "settings.svg"; break;
    case Name::Compare: file = "compare.svg"; break;
    case Name::PanelRight: file = "panel-right.svg"; break;
    case Name::ZoomIn: file = "zoom-in.svg"; break;
    case Name::ZoomOut: file = "zoom-out.svg"; break;
    case Name::Fit: file = "fit.svg"; break;
    case Name::More: file = "more.svg"; break;
    case Name::Copy: file = "copy.svg"; break;
    case Name::Save: file = "save.svg"; break;
    case Name::Undo: file = "undo.svg"; break;
    case Name::Redo: file = "redo.svg"; break;
    case Name::Crop: file = "crop.svg"; break;
    case Name::Folder: file = "folder.svg"; break;
    case Name::Play: file = "play.svg"; break;
    case Name::Cancel: file = "cancel.svg"; break;
    case Name::Download: file = "download.svg"; break;
    case Name::Refresh: file = "refresh.svg"; break;
    case Name::Trash: file = "trash.svg"; break;
    case Name::Check: file = "check.svg"; break;
    case Name::Info: file = "info.svg"; break;
    case Name::Sparkles: file = "sparkles.svg"; break;
    case Name::Palette: file = "palette.svg"; break;
    }
    return QIcon(new ThemedIconEngine(
        QStringLiteral(":/icons/%1").arg(QLatin1String(file))));
}

} // namespace UIIcons
