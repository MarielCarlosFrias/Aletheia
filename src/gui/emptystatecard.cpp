#include "emptystatecard.h"
#include "i18n.h"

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

    auto* subLabel = new QLabel(TR("Supported formats: PNG, JPG, WebP, BMP\nor use the quick buttons below"));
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
    btnPick->setCursor(Qt::PointingHandCursor);
    connect(btnPick, &QPushButton::clicked, this, &EmptyStateCard::openRequested);

    auto* btnPaste = new QPushButton(TR("Paste from clipboard (Ctrl+V)"));
    btnPaste->setObjectName(QStringLiteral("dropZonePasteBtn"));
    btnPaste->setCursor(Qt::PointingHandCursor);
    connect(btnPaste, &QPushButton::clicked, this, &EmptyStateCard::pasteRequested);

    auto* btnModels = new QPushButton(TR("Manage models"));
    btnModels->setObjectName(QStringLiteral("dropZoneModelsBtn"));
    btnModels->setCursor(Qt::PointingHandCursor);
    btnModels->setToolTip(TR("Download or verify an ONNX model"));
    connect(btnModels, &QPushButton::clicked,
            this, &EmptyStateCard::modelsRequested);

    btnRow->addWidget(btnPick);
    btnRow->addWidget(btnPaste);
    btnRow->addWidget(btnModels);

    cardLayout->addWidget(iconLabel);
    cardLayout->addWidget(titleLabel);
    cardLayout->addWidget(subLabel);
    cardLayout->addSpacing(6);
    cardLayout->addLayout(btnRow);
}
