#ifndef PREVIEWINSPECTOR_H
#define PREVIEWINSPECTOR_H

#include <QObject>
#include <QImage>
#include <QPixmap>
#include <QPoint>
#include <QSize>

class QLabel;
class QScrollArea;
class QStackedWidget;
class QWidget;
class MaskEditCanvas;
class ElideLabel;

// Pre-visualizacao e zoom do editor.
//
// Guarda as duas imagens (original e resultado), o nivel de zoom e toda
// a logica de escalar/ancorar o preview. Extraido do MainWindow para
// que a janela principal fique menor e a logica de preview possa ser
// testada isoladamente.
//
// Os widgets nao sao criados aqui: sao os da janela principal, ligados
// com init() depois de construidos.
class PreviewInspector : public QObject {
    Q_OBJECT
public:
    explicit PreviewInspector(QObject* parent = nullptr);

    void init(QLabel* originalLabel,
              QLabel* zoomLabel,
              QScrollArea* originalScroll,
              QScrollArea* resultScroll,
              MaskEditCanvas* maskEditCanvas,
              QStackedWidget* workspaceStack,
              ElideLabel* imageStatusLabel);

    // Define a imagem original (abre a area de edicao).
    void setOriginal(const QImage& img);
    // Define o resultado (a mascara editada).
    void setResult(const QImage& img);
    void clearResult();

    void setPreviewZoom(int percent);
    void zoomAt(int percent, const QPoint& globalPos);
    // 1:1 zoom real (pixels nativos) em vez de `fitted`.
    void setPreviewZoomActualSize();
    void updatePreviewZoom();
    void updateWorkspaceStack();

    int previewZoomPercent() const { return m_previewZoomPercent; }
    const QImage& originalImage() const { return m_originalImage; }
    const QImage& resultImage() const { return m_resultImage; }

private:
    // Fade sutil de 0.0 (invisível) a 1.0 (normal) na troca de páginas.
    void fadeTo(QWidget* widget, double opacity);

private:
    QLabel* m_originalLabel = nullptr;
    QLabel* m_zoomLabel = nullptr;
    QScrollArea* m_originalScroll = nullptr;
    QScrollArea* m_resultScroll = nullptr;
    MaskEditCanvas* m_maskEditCanvas = nullptr;
    QStackedWidget* m_workspaceStack = nullptr;
    ElideLabel* m_imageStatusLabel = nullptr;

    QImage m_originalImage;
    QImage m_resultImage;
    int m_previewZoomPercent = 100;
    // Preview do original ja escalado: sem este cache, cada passo de
    // zoom voltava a converter e escalar a imagem inteira (dezenas de MB
    // por evento numa foto grande).
    QPixmap m_originalScaled;
    QSize m_originalScaledSize;
};

#endif // PREVIEWINSPECTOR_H
