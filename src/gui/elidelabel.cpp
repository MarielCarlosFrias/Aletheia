#include "elidelabel.h"

#include <QResizeEvent>

ElideLabel::ElideLabel(QWidget* parent)
    : QLabel(parent)
{
    // Pode encolher abaixo do texto completo: quem manda e a elisao.
    // A politica fica Preferred (a de QLabel): com Ignored o layout
    // encolhe o rotulo a zero em rodapes apertados.
    setMinimumWidth(0);
}

ElideLabel::ElideLabel(const QString& text, QWidget* parent)
    : QLabel(parent)
{
    setMinimumWidth(0);
    setText(text);
}

void ElideLabel::setText(const QString& text)
{
    fullText_ = text;
    updateElidedText();
}

QString ElideLabel::fullText() const
{
    return fullText_;
}

QSize ElideLabel::minimumSizeHint() const
{
    // Largura minima quase nula (uns poucos px chegam para mostrar a
    // elipse); a altura e a normal da linha de texto. Assim um texto
    // longo nunca rouba espaco aos botoes ou a outros rotulos.
    const QSize base = QLabel::minimumSizeHint();
    return QSize(qMin(base.width(), 8), base.height());
}

void ElideLabel::resizeEvent(QResizeEvent* event)
{
    QLabel::resizeEvent(event);
    updateElidedText();
}

void ElideLabel::updateElidedText()
{
    // Margem minima de 1px para o texto nao colar na borda.
    const int available = qMax(0, width() - 1);
    const QString elided =
        fontMetrics().elidedText(fullText_, Qt::ElideRight, available);
    if (elided != QLabel::text()) {
        // QLabel::setText (nao-virtual) para evitar recursao: a
        // versao visivel e derivada, o completo fica em fullText_.
        QLabel::setText(elided);
    }
    // Tooltip so quando truncado: mostra o texto integral.
    if (elided != fullText_) {
        setToolTip(fullText_);
    } else if (!toolTip().isEmpty() && toolTip() == fullText_) {
        setToolTip(QString());
    }
}
