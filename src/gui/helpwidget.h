#ifndef HELPWIDGET_H
#define HELPWIDGET_H

#include <QTextBrowser>

class QResizeEvent;

// Aba "Ajuda": cartoes visuais com o resumo do programa, atalhos e
// links do projeto. O HTML e reconstruido com as cores da paleta
// ativa, por isso acompanha o tema escuro/claro automaticamente.
// Abaixo de 720px de largura o layout passa a uma coluna (reconstruido
// so ao cruzar o limiar, preservando a posicao de scroll).
class HelpWidget : public QTextBrowser {
    Q_OBJECT
public:
    explicit HelpWidget(QWidget* parent = nullptr);

protected:
    bool event(QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void rebuildHtml();

    // Limiar de layout estreito (720px logicos).
    static constexpr int kNarrowThreshold = 720;
    bool narrowLayout_ = false;
};

#endif
