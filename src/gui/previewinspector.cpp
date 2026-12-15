#include "elidelabel.h"
#include "previewinspector.h"
#include "maskeditcanvas.h"
#include "i18n.h"

#include <QLabel>
#include <QScrollArea>
#include <QScrollBar>
#include <QStackedWidget>
#include <QTimer>
#include <QPixmap>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QPointer>
#include <QApplication>

PreviewInspector::PreviewInspector(QObject* parent)
    : QObject(parent)
{
}

void PreviewInspector::init(QLabel* originalLabel,
                            QLabel* zoomLabel,
                            QScrollArea* originalScroll,
                            QScrollArea* resultScroll,
                            MaskEditCanvas* maskEditCanvas,
                            QStackedWidget* workspaceStack,
                            ElideLabel* imageStatusLabel)
{
    m_originalLabel = originalLabel;
    m_zoomLabel = zoomLabel;
    m_originalScroll = originalScroll;
    m_resultScroll = resultScroll;
    m_maskEditCanvas = maskEditCanvas;
    m_workspaceStack = workspaceStack;
    m_imageStatusLabel = imageStatusLabel;
}

void PreviewInspector::setOriginal(const QImage& img)
{
    m_originalImage = img;
    m_originalScaled = QPixmap();
    m_originalScaledSize = QSize();
    // Troca primeiro para a area de edicao: o preview so tem tamanho
    // util depois de o stack mostrar a pagina do editor.
    updateWorkspaceStack();
    updatePreviewZoom();
}

void PreviewInspector::setResult(const QImage& img)
{
    m_resultImage = img;
    updatePreviewZoom();
}

void PreviewInspector::clearResult()
{
    m_resultImage = QImage();
}

void PreviewInspector::setPreviewZoom(int percent)
{
    m_previewZoomPercent = qBound(50, percent, 3200);
    if (m_zoomLabel)
        m_zoomLabel->setText(QString::number(m_previewZoomPercent) + "%");
    updatePreviewZoom();
    updateWorkspaceStack();
}

void PreviewInspector::setPreviewZoomActualSize()
{
    if (m_resultImage.isNull() || !m_resultScroll) return;
    const QSize viewport = m_resultScroll->viewport()->size();
    const QSize imgSize = m_resultImage.size();
    if (imgSize.width() <= 0 || viewport.isEmpty()) return;
    // `fitted` = imagem escalada para caber no viewport; precisamos
    // `resultDisplay == imgSize`, i.e. `percent = 100 / fittedScale`.
    const QSize fitted = imgSize.scaled(viewport, Qt::KeepAspectRatio);
    if (fitted.width() <= 0) return;
    const double percent = 100.0 * imgSize.width() / fitted.width();
    setPreviewZoom(qRound(percent));
}

void PreviewInspector::zoomAt(int percent, const QPoint& globalPos)
{
    if (m_resultImage.isNull() || !m_maskEditCanvas) return;

    const QWidget* canvas = m_maskEditCanvas;
    const QPoint canvasPos = canvas->mapFromGlobal(globalPos);
    const bool overCanvas =
        canvasPos.x() >= 0 && canvasPos.y() >= 0
        && canvasPos.x() < canvas->width()
        && canvasPos.y() < canvas->height();
    if (!overCanvas) {
        // Cursor fora do resultado: zoom sem ancoragem.
        setPreviewZoom(percent);
        return;
    }

    const QSize imageSize = m_resultImage.size();
    if (imageSize.width() <= 0) return;
    const double oldScale = double(canvas->width()) / imageSize.width();
    setPreviewZoom(percent);
    const double newScale =
        double(m_maskEditCanvas->width()) / imageSize.width();
    if (qFuzzyCompare(oldScale, newScale)) return;

    // Mantem o mesmo pixel da imagem sob o cursor: ajusta as barras
    // de rolagem para a nova escala.
    const QPointF imgPt(canvasPos.x() / oldScale,
                        canvasPos.y() / oldScale);
    if (!m_resultScroll) return;
    const QPoint viewportPos =
        m_resultScroll->viewport()->mapFromGlobal(globalPos);
    const QPoint target(
        static_cast<int>(imgPt.x() * newScale) - viewportPos.x(),
        static_cast<int>(imgPt.y() * newScale) - viewportPos.y());

    // Os limites das barras atualizam-se apos o resize; agenda o
    // ajuste para o proximo ciclo de eventos.
    QScrollBar* h = m_resultScroll->horizontalScrollBar();
    QScrollBar* v = m_resultScroll->verticalScrollBar();
    QTimer::singleShot(0, this, [h, v, target]() {
        h->setValue(target.x());
        v->setValue(target.y());
    });
}

void PreviewInspector::updatePreviewZoom()
{
    if (m_originalImage.isNull()) return;
    if (!m_originalLabel || !m_originalScroll) return;

    // O painel Original e referencia fixa: fica sempre ajustado ao
    // espaco disponivel, independentemente do zoom.
    const QSize originalViewport = m_originalScroll->viewport()->size();
    if (originalViewport.isEmpty()) return;
    const QSize fittedOriginal = m_originalImage.size().scaled(
        originalViewport, Qt::KeepAspectRatio);
    // Escala a QImage (e nao a QPixmap) e guarda o resultado: o
    // preview do original so muda quando a janela muda de tamanho.
    if (m_originalScaled.isNull() || m_originalScaledSize != fittedOriginal) {
        m_originalScaled = QPixmap::fromImage(
            m_originalImage.scaled(fittedOriginal, Qt::KeepAspectRatio,
                                   Qt::SmoothTransformation));
        m_originalScaledSize = fittedOriginal;
    }
    m_originalLabel->setPixmap(m_originalScaled);
    m_originalLabel->resize(fittedOriginal);

    // O zoom (botoes, Ctrl+/- e Ctrl+roda) aplica-se so ao Resultado,
    // que e a area de trabalho.
    if (m_resultImage.isNull() || !m_maskEditCanvas || !m_resultScroll)
        return;
    const QSize resultViewport = m_resultScroll->viewport()->size();
    if (resultViewport.isEmpty()) return;
    const QSize fittedResult = m_resultImage.size().scaled(
        resultViewport, Qt::KeepAspectRatio);
    const QSize resultDisplay = fittedResult * m_previewZoomPercent / 100;
    m_maskEditCanvas->setDisplaySize(resultDisplay);
}

void PreviewInspector::fadeTo(QWidget* widget, double /*opacity*/)
{
    if (!widget) return;
    QGraphicsOpacityEffect* effect =
        qobject_cast<QGraphicsOpacityEffect*>(widget->graphicsEffect());
    if (!effect) {
        effect = new QGraphicsOpacityEffect(widget);
        widget->setGraphicsEffect(effect);
    } else {
        // Stop/restart: reinicia uma animação em curso nesta página.
        const QList<QPropertyAnimation*> all =
            QApplication::instance()->findChildren<QPropertyAnimation*>();
        for (QPropertyAnimation* a : all) {
            if (a->targetObject() == effect) {
                a->disconnect();   // não remover efeito ao parar
                a->stop();
            }
        }
    }
    effect->setOpacity(0.0);
    QPropertyAnimation* anim = new QPropertyAnimation(effect, "opacity");
    anim->setDuration(180);
    anim->setStartValue(0.0);      // fade-in 0→1
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    // Remove o efeito no fim: composição permanente em páginas com
    // scroll areas grandes é dispendiosa e não é necessária. Só remove
    // se não houver uma animação mais recente a usar o mesmo efeito.
    QPointer<QGraphicsOpacityEffect> guard(effect);
    QObject::connect(anim, &QAbstractAnimation::finished, widget,
                     [widget, guard]() {
        if (widget->graphicsEffect() == guard.data()) {
            // setGraphicsEffect(nullptr) liberta o efeito (o widget é o seu pai).
            widget->setGraphicsEffect(nullptr);
        }
    });
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void PreviewInspector::updateWorkspaceStack()
{
    if (!m_workspaceStack) return;
    const bool hasImage = !m_originalImage.isNull();
    const int target = hasImage ? 1 : 0;
    // Só anima quando a página muda (o zoom também chama esta função).
    const bool pageChanged = m_workspaceStack->currentIndex() != target;
    m_workspaceStack->setCurrentIndex(target);
    if (pageChanged) fadeTo(m_workspaceStack->widget(target), 1.0);
    if (!m_imageStatusLabel) return;
    if (hasImage) {
        m_imageStatusLabel->setText(
            QString("%1 \u00d7 %2 px \u2022 Zoom %3%")
                .arg(m_originalImage.width())
                .arg(m_originalImage.height())
                .arg(m_previewZoomPercent));
    } else {
        m_imageStatusLabel->setText(
            TR("No image selected"));
    }
}
