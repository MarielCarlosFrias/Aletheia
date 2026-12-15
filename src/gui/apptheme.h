#ifndef APPTHEME_H
#define APPTHEME_H

#include <QColor>
#include <QList>
#include <QString>
#include <QWidget>

class QApplication;

// Central de temas do app: paletas Fusion + folha de estilo (QSS)
// para os modos escuro e claro, com persistencia via QSettings.
namespace AppTheme {

enum class ThemeMode {
    Dark,
    Light,
    System,
    Midnight,
    Ocean,
    Sand,
    HighContrast
};

// IDs estaveis para QSettings, ALETHEIA_THEME e integracao com o CLI.
QList<ThemeMode> themeModes(); // Todos os temas personalizados, sem Sistema.
QString themeId(ThemeMode mode);
ThemeMode themeFromId(const QString& id);

struct Palette {
    QColor bg;             // fundo da janela
    QColor surface;        // cards / paineis
    QColor surfaceHover;   // hover de cards e botoes
    QColor border;
    QColor text;
    QColor textMuted;
    QColor inputBg;
    QColor accent;
    QColor accentHover;
    QColor accentPressed;
    QColor accentText;
    QColor scrollHandle;
    QColor scrollHandleHover;
    QColor logBg;
    // --- Tokens semanticos adicionados (design) ---
    QColor success;        // verde para accoes/positivo
    QColor danger;         // vermelho de erro/destrutivo
    QColor hoverBody;      // hover de linhas/corpo (menos intenso)
    QColor surfaceSubtle;  // superficie terciaria, sem competir com cards
    QColor textDisabled;
    QColor borderStrong;
    QColor focus;
    QColor warning;
    QColor info;
    QColor onSuccess;
    QColor onWarning;
    QColor onDanger;
    QColor onInfo;
};

Palette palette(bool dark); // Compatibilidade: Dark/Light.
Palette palette(ThemeMode mode);
QString stylesheet(bool dark); // Compatibilidade: Dark/Light.
QString stylesheet(ThemeMode mode);
ThemeMode currentMode();
bool effectiveDark();

// Aplica o tema (estilo Fusion + paleta + QSS) e re-polish de todos
// os widgets. Persiste a escolha em QSettings.
void apply(bool dark);
void apply(ThemeMode mode);

// Applies the window hints used by the System mode. Safe on platforms where
// the window manager does not implement the KDE blur property.
void applySystemWindowEffects(QWidget* window);

// Tema atual: env ALETHEIA_THEME=dark|light tem prioridade
// (BG_REMOVER_THEME ainda funciona)
// (util para testes/snapshots); caso contrario, QSettings.
bool isDark();

// Inverte o tema, aplica e persiste. Retorna o novo estado (true = escuro).
bool toggle();

} // namespace AppTheme

#endif
