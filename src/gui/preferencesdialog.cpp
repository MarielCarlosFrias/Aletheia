#include "preferencesdialog.h"

#include "i18n.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

QLabel* sectionTitle(const QString& text)
{
    auto* label = new QLabel(text);
    label->setObjectName(QStringLiteral("preferencesSectionTitle"));
    return label;
}

QLabel* hintLabel(const QString& text)
{
    auto* label = new QLabel(text);
    label->setObjectName(QStringLiteral("preferencesHint"));
    label->setWordWrap(true);
    return label;
}

QWidget* fieldWithHint(QWidget* field, const QString& hint)
{
    auto* container = new QWidget;
    auto* layout = new QVBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(5);
    layout->addWidget(field);
    layout->addWidget(hintLabel(hint));
    return container;
}

} // namespace

PreferencesDialog::PreferencesDialog(QComboBox* language, QComboBox* theme,
                                     QComboBox* provider, QWidget* parent)
    : QDialog(parent)
{
    setObjectName(QStringLiteral("preferencesDialog"));
    setWindowTitle(TR("Preferences"));
    setModal(true);
    setMinimumWidth(460);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 22, 24, 20);
    layout->setSpacing(18);

    auto* title = new QLabel(TR("Preferences"));
    title->setObjectName(QStringLiteral("preferencesTitle"));
    layout->addWidget(title);

    auto* form = new QFormLayout;
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    form->setHorizontalSpacing(18);
    form->setVerticalSpacing(10);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    auto* themeLabel = new QLabel(TR("Appearance"));
    themeLabel->setBuddy(theme);
    form->addRow(themeLabel, fieldWithHint(
        theme, TR("Applied immediately and saved for future sessions.")));
    layout->addWidget(sectionTitle(TR("Appearance")));
    layout->addLayout(form);

    auto* languageForm = new QFormLayout;
    languageForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    languageForm->setRowWrapPolicy(QFormLayout::WrapLongRows);
    auto* languageLabel = new QLabel(TR("Language"));
    languageLabel->setBuddy(language);
    languageForm->addRow(languageLabel, fieldWithHint(
        language, TR("Applied after restarting Aletheia.")));
    layout->addWidget(sectionTitle(TR("Language and region")));
    layout->addLayout(languageForm);

    auto* providerForm = new QFormLayout;
    providerForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    providerForm->setRowWrapPolicy(QFormLayout::WrapLongRows);
    auto* providerLabel = new QLabel(TR("Execution provider"));
    providerLabel->setBuddy(provider);
    providerForm->addRow(providerLabel, fieldWithHint(
        provider, TR("Used the next time the AI model is loaded.")));
    layout->addWidget(sectionTitle(TR("AI runtime")));
    layout->addLayout(providerForm);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    buttons->button(QDialogButtonBox::Close)->setText(TR("Close"));
    buttons->button(QDialogButtonBox::Close)->setObjectName(
        QStringLiteral("closePreferencesButton"));
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);

    setTabOrder(theme, language);
    setTabOrder(language, provider);
    setTabOrder(provider, buttons->button(QDialogButtonBox::Close));
}

