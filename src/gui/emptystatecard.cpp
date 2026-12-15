#include "emptystatecard.h"
#include "i18n.h"
#include "uiicons.h"

#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>

EmptyStateCard::EmptyStateCard(QWidget* parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("dropZone"));
    setFrameShape(QFrame::StyledPanel);
    setMinimumSize(440, 260);
    setMaximumSize(640, 360);

    auto* cardLayout = new QVBoxLayout(this);
    cardLayout->setContentsMargins(36, 32, 36, 32);
    cardLayout->setSpacing(14);
    cardLayout->setAlignment(Qt::AlignCenter);

    auto* iconLabel = new QLabel;
    iconLabel->setObjectName(QStringLiteral("dropZoneIcon"));
    iconLabel->setAlignment(Qt::AlignCenter);
    // Icone vetorial da marca (renderizado em 2x para ecras HiDPI).
    QPixmap iconPixmap = QIcon(QStringLiteral(":/assets/aletheia.svg"))
                             .pixmap(QSize(48, 48));
    iconPixmap.setDevicePixelRatio(2.0);
    iconLabel->setPixmap(iconPixmap);
    QFont iconFont = iconLabel->font();
    iconFont.setPointSize(38);
    iconLabel->setFont(iconFont);

    auto* titleLabel = new QLabel(TR("Drag and drop an image here"));
    titleLabel->setObjectName(QStringLiteral("dropZoneTitle"));
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setWeight(QFont::Bold);
    titleLabel->setFont(titleFont);

    auto* subLabel = new QLabel(TR("PNG, JPG, WebP, BMP or TIFF • 100% local and private"));
    subLabel->setObjectName(QStringLiteral("dropZoneSubtitle"));
    subLabel->setAlignment(Qt::AlignCenter);
    subLabel->setWordWrap(true);
    QFont subFont = subLabel->font();
    subFont.setPointSize(10);
    subLabel->setFont(subFont);

    auto* btnRow = new QHBoxLayout;
    btnRow->setSpacing(12);
    btnRow->setAlignment(Qt::AlignCenter);

    auto* btnPick = new QPushButton(TR("Open image (Ctrl+O)"));
    btnPick->setObjectName(QStringLiteral("dropZonePickBtn"));
    btnPick->setIcon(UIIcons::get(UIIcons::Name::Open));
    btnPick->setCursor(Qt::PointingHandCursor);
    connect(btnPick, &QPushButton::clicked, this, &EmptyStateCard::openRequested);

    auto* btnPaste = new QPushButton(TR("Paste (Ctrl+V)"));
    btnPaste->setObjectName(QStringLiteral("dropZonePasteBtn"));
    btnPaste->setCursor(Qt::PointingHandCursor);
    connect(btnPaste, &QPushButton::clicked, this, &EmptyStateCard::pasteRequested);

    auto* btnModels = new QPushButton(TR("Manage models"));
    btnModels->setObjectName(QStringLiteral("dropZoneModelsBtn"));
    btnModels->setFlat(true);
    btnModels->setCursor(Qt::PointingHandCursor);
    btnModels->setToolTip(TR("Download or verify an ONNX model"));
    connect(btnModels, &QPushButton::clicked,
            this, &EmptyStateCard::modelsRequested);

    btnRow->addWidget(btnPick);
    btnRow->addWidget(btnPaste);

    cardLayout->addWidget(iconLabel);
    cardLayout->addWidget(titleLabel);
    cardLayout->addWidget(subLabel);
    cardLayout->addSpacing(6);
    cardLayout->addLayout(btnRow);
    cardLayout->addWidget(btnModels, 0, Qt::AlignCenter);
}
