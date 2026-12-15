#ifndef PREFERENCESDIALOG_H
#define PREFERENCESDIALOG_H

#include <QDialog>

class QComboBox;

class PreferencesDialog : public QDialog
{
    Q_OBJECT
public:
    PreferencesDialog(QComboBox* language, QComboBox* theme,
                      QComboBox* provider, QWidget* parent = nullptr);
};

#endif // PREFERENCESDIALOG_H
