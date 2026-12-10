#ifndef MASKEDITCANVAS_H
#define MASKEDITCANVAS_H

#include <QWidget>
#include <QImage>
#include <QColor>
#include <QPoint>
#include <QStack>

class MaskEditCanvas : public QWidget {
    Q_OBJECT
public:
    enum Mode { Restore, Erase };

    explicit MaskEditCanvas(QWidget* parent = nullptr);

    void setImage(const QImage& image,
                  const QColor& bgColor = QColor());
    void setBackgroundColor(const QColor& bgColor);
    void setBrushRadius(int radius);
    void setDisplaySize(const QSize& size);
    QImage getEditedImage() const;
    // Estado originalmente carregado (renderizado, antes de pincel).
    QImage getUneditedImage() const { return originalRgba_; }
    void undo();
    void redo();
    void clearEdits();
    // Limpa a imagem e repoe o canvas vazio (usado ao abrir outra imagem).
    void clearImage();
    // Define a imagem de origem para o pincel "Restore": tipicamente a
    // imagem original; sem isto, restaura para o estado ao carregar.
    void setRestoreSource(const QImage& img);

    // Fundo de preview/output no canvas (independente do checkerboard/cor).
    enum class BackgroundPreview { CheckerOrColor, BlurOriginal, CustomImage };
    void setOutputBackground(BackgroundPreview mode,
                             const QImage& customImage = QImage(),
                             int blurRadius = 15);
    bool canUndo() const;
    bool canRedo() const;

    // Comparacao "antes/depois": com o modo ativo, a area a esquerda
    // do divisor mostra a imagem original e a da lado direito o
    // resultado editado. Arrastar o divisor muda a proporcao; enquanto
    // o modo esta ativo o pincel fica suspenso.
    void setCompareEnabled(bool enabled);
    bool compareEnabled() const { return compareEnabled_; }
    void setCompareImage(const QImage& image);
    qreal compareRatio() const { return compareRatio_; }
    void setCompareRatio(qreal ratio);

signals:
    void editingDone();
    // Emitido sempre que a disponibilidade de desfazer/refazer muda.
    void availabilityChanged(bool canUndo, bool canRedo);
    // Emitido quando o utilizador arrasta o divisor de comparacao.
    void compareRatioChanged(qreal ratio);

public slots:
    void setMode(Mode mode);

    // Pan / zoom render quality.
    void setSmoothScaling(bool on);
    void setPixelGrid(bool on);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;
    void leaveEvent(QEvent*) override;

private:
    QPoint widgetToImage(const QPoint& wgt) const;
    QRect getPixmapRect() const;
    float scaleFactor() const;
    void applyBrush(const QPoint& imgPos);
    static QImage renderWithBackground(const QImage& img,
                                        const QColor& bgColor);
    int dividerX() const;
    void pushUndoImage(const QImage& image);
    void pushRedoImage(const QImage& image);
    static QImage popImage(QStack<QImage>& stack, qint64& bytes);
    static void trimStack(QStack<QImage>& stack, qint64& bytes);

    QImage originalImage_;
    QImage originalRgba_;   // originalImage_ normalizado em RGBA8888
    QImage restoreSourceRgba_;  // imagem de origem para o pincel Restore
    QImage editBuffer_;
    // Fundo renderizado no canvas para BgBlurredOriginal / BgCustomImage.
    BackgroundPreview outputBg_ = BackgroundPreview::CheckerOrColor;
    QImage customBgImage_;
    int blurRadius_ = 15;
    QColor bgColor_;
    Mode mode_;
    int brushRadius_;
    bool painting_;
    QPoint lastPoint_;
    QPoint cursorPos_;
    // Pan (middle-mouse): arrastar canvas com botão do meio.
    bool panning_ = false;
    QPoint panLastGlobal_;
    // Render quality.
    bool smoothScaling_ = true;
    bool pixelGrid_ = false;
    QStack<QImage> undoStack_;
    QStack<QImage> redoStack_;
    qint64 undoBytes_ = 0;
    qint64 redoBytes_ = 0;
    static constexpr int kMaxUndoLevels = 10;
    // Limite de memoria do historico (nao apenas numero de niveis):
    // fotos grandes em RGBA ocupam dezenas/centenas de MB por nivel.
    static constexpr qint64 kMaxUndoBytes = 256LL * 1024 * 1024;
    QImage renderCache_;        // composicao xadrez/fundo + alpha em cache
    bool renderCacheValid_ = false;

    bool compareEnabled_ = false;
    qreal compareRatio_ = 0.5;
    bool draggingDivider_ = false;
    QImage compareImage_;       // original, para o lado esquerdo
    QImage compareScaled_;      // compareImage_ escalado ao destino
    QSize compareScaledSize_;
};

#endif
