#ifndef ELIDELABEL_H
#define ELIDELABEL_H

#include <QLabel>

// QLabel que elide o texto na largura atual em vez de o cortar a meio.
// Guarda sempre o texto completo: a ferramenta (tooltip) mostra-o quando
// o visivel esta truncado, para nao perder informacao em janelas
// estreitas (ex.: 900x600 com traducoes longas).
class ElideLabel : public QLabel {
    Q_OBJECT

public:
    explicit ElideLabel(QWidget* parent = nullptr);
    explicit ElideLabel(const QString& text, QWidget* parent = nullptr);

    // Repoe o texto completo (a versao visivel e recalculada).
    void setText(const QString& text);
    QString fullText() const;

    // Minimo quase nulo: sem isto um texto longo obrigava o layout a
    // encolher (a zero) os rotulos vizinhos.
    QSize minimumSizeHint() const override;

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updateElidedText();

    QString fullText_;
};

#endif // ELIDELABEL_H
