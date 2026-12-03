#ifndef EXPORTFORMAT_H
#define EXPORTFORMAT_H

#include <QString>
#include "processingoptions.h"

// Unico sitio onde vive o mapeamento formato <-> indice do combo da GUI.
// Antes este mapeamento estava espalhado por saveFormatFilter() /
// saveFormatExtension() / saveFormatIsAlphaCapable() na MainWindow.

namespace ExportFormat {

// Indice no combo da GUI -> extensao sem ponto ("png", "jpg", "webp").
inline QString extensionForIndex(int index)
{
    switch (index) {
    case 1: return QStringLiteral("jpg");
    case 2: return QStringLiteral("webp");
    default: return QStringLiteral("png");
    }
}

// Extensao (com ou sem ponto, sem cuidado de maiusculas) -> indice no combo.
inline int indexForExtension(const QString& extension)
{
    QString e = extension.toLower();
    if (e.startsWith(QLatin1Char('.')))
        e.remove(0, 1);
    if (e == QLatin1String("jpg") || e == QLatin1String("jpeg"))
        return 1;
    if (e == QLatin1String("webp"))
        return 2;
    return 0;
}

// Filtro para o dialogo de guardar ficheiro.
inline QString filterForIndex(int index)
{
    switch (index) {
    case 1: return QStringLiteral("JPEG (*.jpg *.jpeg)");
    case 2: return QStringLiteral("WebP (*.webp)");
    default: return QStringLiteral("PNG (*.png)");
    }
}

// O formato tem canal alfa? JPEG nao; PNG e WebP sim.
inline bool isAlphaCapableExtension(const QString& extension)
{
    const QString e = extension.toLower();
    return e == QLatin1String("png") || e == QLatin1String("webp");
}

inline bool isAlphaCapableIndex(int index)
{
    return isAlphaCapableExtension(extensionForIndex(index));
}

// Opcao de saida com o fundo certo para o formato: quando o formato
// nao tem alfa (JPEG) e as opcoes pedem fundo transparente, troca para
// branco opaco — caso contrario o Qt compoe sobre preto e o resultado
// surpreende. Devolve true quando aplicou o fallback.
// hasCustomBackground: o utilizador escolheu um fundo solido/imagem a
// mao (nesse caso nunca precisamos do fallback, o estilo ja nao e
// BgTransparent).
inline bool applyAlphaSafeBackground(ProcessingOptions& options,
                                     bool hasCustomBackground)
{
    const bool alphaFree = !isAlphaCapableExtension(options.outputFormat);
    const bool needSolidBg = hasCustomBackground || alphaFree;
    if (needSolidBg && options.backgroundStyle == ProcessingOptions::BgTransparent) {
        options.backgroundStyle = ProcessingOptions::BgSolidColor;
        options.backgroundColor = Qt::white;
        return true;
    }
    return false;
}

} // namespace ExportFormat

#endif
