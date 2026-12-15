#ifndef EDITORLOGIC_H
#define EDITORLOGIC_H

#include <QImage>
#include <QString>
#include <QtGlobal>

#include "processingoptions.h"

// Logica de negocio do Editor (GUI) sem dependencia de widgets:
// pipeline de exportacao/copia, fundo escolhido, edicoes de pincel e
// planeamento do save. Fica no core para poder ser testada sem UI.
namespace EditorLogic {

// Aplica o "Fundo ao salvar" sobre um resultado ja renderizado (os
// efeitos de mascara ja estao aplicados; falta apenas o fundo por
// baixo e a geometria, aplicada por renderForExport()).
QImage applyOutputBackground(const QImage& rendered,
                             const ProcessingOptions& options,
                             const QImage& originalImage,
                             QString* warning = nullptr);

// Pipeline completo de copia/arrastar/exportacao: fundo escolhido +
// geometria (crop/rotacao/resize/flip).
QImage renderForExport(const QImage& rendered,
                       const ProcessingOptions& options,
                       const QImage& originalImage,
                       QString* warning = nullptr);

// Re-aplica edicoes de pincel (pixeis onde oldEdited != oldBase) sobre
// um render novo, para nao perder correcoes manuais ao mudar efeitos.
QImage mergeBrushEdits(const QImage& newRendered,
                       const QImage& oldBase,
                       const QImage& oldEdited);

// Opcoes e metadados decididos ao pedir "Salvar": formato, filtro do
// dialogo, suporte do plugin, fallback de fundo branco para formatos
// sem alfa.
struct SavePlan {
    ProcessingOptions options;
    QString extension;
    QString filter;
    bool formatSupported = false;
    bool alphaFreeOutput = false;
    bool alphaFallbackApplied = false;
};

SavePlan planSave(ProcessingOptions baseOptions,
                  int formatIndex,
                  bool hasValidBackgroundColor);

// Limiar (em megapixels) acima do qual a GUI avisa que a imagem e
// grande. Mante-lo aqui permite testar a regra sem abrir a janela.
constexpr qint64 kLargeImageWarningMegapixels = 50;

qint64 imageMegapixels(int width, int height);
bool shouldWarnLargeImage(int width, int height);

// Formatacao usada na barra do editor e nos ficheiros temporarios de
// drag-out.
QString formatFileSize(qint64 bytes);
QString imageStatusText(const QString& fileName, qint64 sizeBytes);
QString dragTempBaseName(const QString& currentImagePath);

} // namespace EditorLogic

#endif // EDITORLOGIC_H
