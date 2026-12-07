#pragma once

#include <QFrame>

// Cartao mostrado na area de trabalho quando nenhuma imagem esta
// carregada: convite para arrastar/soltar com atalhos para abrir e
// colar. Emitido sinais de intencao; o dono da janela decide a acao.
class EmptyStateCard : public QFrame
{
    Q_OBJECT
public:
    explicit EmptyStateCard(QWidget* parent = nullptr);

signals:
    void openRequested();
    void pasteRequested();
    void modelsRequested();
};
