#include "collapsiblesection.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStyle>

CollapsibleSection::CollapsibleSection(const QString& title,
                                       bool expanded,
                                       QWidget* parent)
    : QWidget(parent),
      content_(new QWidget(this)),
      expanded_(expanded),
      title_(title)
{
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    // Cabecalho: um botao que ocupa a linha toda estilizado pelo AppTheme.
    header_ = new QPushButton(this);
    header_->setObjectName("collapsibleHeader");
    header_->setCheckable(true);
    header_->setChecked(expanded);
    // O nome acessivel e o tooltip nao incluem a seta (que e lida
    // em voz alta e nao acrescenta informacao).
    header_->setAccessibleName(title);
    header_->setToolTip(title);
    updateToggleStyle();
    outer->addWidget(header_);

    contentLayout_ = new QVBoxLayout(content_);
    contentLayout_->setContentsMargins(2, 4, 2, 8);
    contentLayout_->setSpacing(7);
    outer->addWidget(content_);

    content_->setVisible(expanded);

    connect(header_, &QPushButton::clicked, this,
            [this](bool checked) {
        setExpanded(checked);
    });
}

void CollapsibleSection::setExpanded(bool expanded)
{
    if (expanded_ == expanded) return;
    expanded_ = expanded;
    content_->setVisible(expanded);
    // Bloqueia os sinais para nao reentrar no slot ligado a clicked().
    header_->blockSignals(true);
    header_->setChecked(expanded);
    header_->blockSignals(false);
    updateToggleStyle();
    emit expandedChanged(expanded);
}

void CollapsibleSection::updateToggleStyle()
{
    header_->setText(QString::fromUtf8(expanded_ ? "\u25be " : "\u25b8 ")
                     + title_);
}
