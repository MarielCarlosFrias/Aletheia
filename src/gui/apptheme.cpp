#include "apptheme.h"

#include <QApplication>
#include <QPalette>
#include <QSettings>
#include <QStyleFactory>
#include <QStyle>
#include <QWindow>
#include <QRegion>

namespace AppTheme {

namespace {
QString nativeStyleName;
QPalette nativePalette;
bool nativeAppearanceCaptured = false;

// Re-polish apos trocar de QStyle/folha: sem isto, widgets ja visiveis
// mantem o aspeto antigo por cima do novo (fantasmas/duplicados no
// header ao mudar de tema em runtime).
void repolishAllWidgets()
{
    if (!qApp) return;
    const QList<QWidget*> widgets = qApp->allWidgets();
    for (QWidget* w : widgets) {
        if (!w) continue;
        w->style()->unpolish(w);
        w->style()->polish(w);
        w->updateGeometry();
        w->update();
    }
}
}

Palette palette(bool dark)
{
    Palette p;
    if (dark) {
        p.bg                 = QColor(0x17, 0x1a, 0x1d);
        p.surface            = QColor(0x20, 0x25, 0x2a);
        p.surfaceHover       = QColor(0x38, 0x41, 0x49);
        p.border             = QColor(0x38, 0x40, 0x47);
        p.text               = QColor(0xed, 0xf2, 0xf7);
        p.textMuted          = QColor(0x9b, 0xa6, 0xaf);
        p.inputBg            = QColor(0x2a, 0x31, 0x37);
        p.accent             = QColor(0x36, 0xa8, 0x5c);
        p.accentHover        = QColor(0x42, 0xcf, 0x74);
        p.accentPressed      = QColor(0x2f, 0x9c, 0x52);
        p.accentText         = QColor(0x10, 0x22, 0x17);
        p.scrollHandle       = QColor(0x34, 0x3a, 0x40);
        p.scrollHandleHover  = QColor(0x46, 0x50, 0x58);
        p.logBg              = QColor(0x1b, 0x20, 0x24);
        // Tokens de design (tema escuro).
        p.success            = QColor(0x36, 0xa8, 0x5c);
        p.danger             = QColor(0xc6, 0x28, 0x28);
        p.hoverBody          = QColor(0x2a, 0x31, 0x37);
    } else {
        p.bg                 = QColor(0xf3, 0xf5, 0xf7);
        p.surface            = QColor(0xff, 0xff, 0xff);
        p.surfaceHover       = QColor(0xe9, 0xed, 0xf1);
        p.border             = QColor(0xd1, 0xd7, 0xdd);
        p.text               = QColor(0x1f, 0x24, 0x29);
        p.textMuted          = QColor(0x5c, 0x66, 0x70);
        p.inputBg            = QColor(0xff, 0xff, 0xff);
        p.accent             = QColor(0x21, 0x7a, 0x3f);
        p.accentHover        = QColor(0x2a, 0x8f, 0x4c);
        p.accentPressed      = QColor(0x1b, 0x66, 0x33);
        p.accentText         = QColor(0xff, 0xff, 0xff);
        p.scrollHandle       = QColor(0xc6, 0xcd, 0xd4);
        p.scrollHandleHover  = QColor(0xaa, 0xb2, 0xba);
        p.logBg              = QColor(0xf7, 0xf9, 0xfa);
        // Tokens de design (tema claro).
        p.success            = QColor(0x16, 0x8d, 0x3e);
        p.danger             = QColor(0xd3, 0x2f, 0x2f);
        p.hoverBody          = QColor(0xe9, 0xed, 0xf1);
    }
    return p;
}

QString stylesheet(bool dark)
{
    const Palette p = palette(dark);
    const QString bg        = p.bg.name();
    const QString surface   = p.surface.name();
    const QString hover     = p.surfaceHover.name();
    const QString border    = p.border.name();
    const QString text      = p.text.name();
    const QString muted     = p.textMuted.name();
    const QString inputBg   = p.inputBg.name();
    const QString accent    = p.accent.name();
    const QString accentHov = p.accentHover.name();
    const QString accentTxt = p.accentText.name();
    const QString logBg     = p.logBg.name();
    // Tokens de design adicionados.
    const QString success    = p.success.name();
    const QString hoverBody  = p.hoverBody.name();

    QString q;
    q += QString("#studioRoot { background: %1; }\n").arg(bg);
    q += QString("QFrame#titleBar { min-height: 50px; max-height: 50px;"
                 " background: %1; border-bottom: 1px solid %2; }\n")
             .arg(surface, border);
    q += QString("QFrame#inspector { background: %1;"
                 " border: 1px solid %2; border-radius: 10px; }\n")
             .arg(surface, border);
    q += QString("QFrame#batchBar, QFrame#batchCard { background: %1;"
                 " border: 1px solid %2; border-radius: 10px; }\n")
             .arg(surface, border);
    q += QString("QFrame#editorFooter { background: %1;"
                 " border-top: 1px solid %2; border-bottom-left-radius: 10px;"
                 " border-bottom-right-radius: 10px; }\n")
             .arg(surface, border);
    q += QString("QFrame#dropZone { background: %1; border: 2px dashed %2;"
                 " border-radius: 16px; }\n").arg(surface, border);
    q += QString("QFrame#dropZone:hover, QFrame#dropZoneActive { border-color: %1; }\n").arg(accent);
    q += "QLabel#dropZoneIcon { font-size: 36px; margin-bottom: 2px; }\n";
    q += QString("QLabel#dropZoneTitle { font-size: 17px; font-weight: 700;"
                 " color: %1; }\n").arg(text);
    q += QString("QLabel#dropZoneSubtitle { font-size: 12px; color: %1;"
                 " margin-bottom: 6px; }\n").arg(muted);
    q += QString("QPushButton#dropZonePickBtn { background: %1; border: 1px solid %1;"
                 " color: %2; font-weight: 700; padding: 9px 18px; border-radius: 8px; }\n")
             .arg(accent, accentTxt);
    q += QString("QPushButton#dropZonePickBtn:hover { background: %1; }\n").arg(accentHov);
    q += QString("QPushButton#dropZonePasteBtn { background: %1; border: 1px solid %2;"
                 " color: %3; font-weight: 600; padding: 9px 18px; border-radius: 8px; }\n")
             .arg(inputBg, border, text);
    q += QString("QPushButton#dropZonePasteBtn:hover { background: %1; border-color: %2; }\n")
             .arg(hover, accent);
    q += QString("QPushButton#dropZonePickBtn:disabled,"
                 " QPushButton#dropZonePasteBtn:disabled"
                 " { background: %1; color: %2; border-color: %3; }\n")
             .arg(bg, muted, border);
    q += QString("QLabel#imageStatusLabel { color: %1; font-size: 12px; font-weight: 500; }\n").arg(muted);
    q += QString("QLabel#batchPageTitle { font-size: 22px; font-weight: 700; color: %1; }\n").arg(text);
    q += QString("QLabel#batchPageSubtitle { font-size: 13px; color: %1; }\n").arg(muted);
    q += QString("QPushButton#batchLogToggle { background: transparent; border: 0;"
                 " color: %1; text-align: left; font-size: 12px; font-weight: 500; }\n").arg(muted);
    q += QString("QPushButton#collapsibleHeader { background: transparent; border: 0;"
                 " text-align: left; padding: 8px 4px; font-weight: 700; color: %1; font-size: 13px; }\n").arg(text);
    q += QString("QPushButton#collapsibleHeader:hover { color: %1; }\n").arg(accent);
    q += QString("QFrame#previewPanel { background: %1;"
                 " border: 1px solid %2; border-radius: 10px; }\n")
             .arg(inputBg, border);
    // Hover suave nos panes (linha/corpo).
    q += QString("QFrame#previewPanel:hover { background: %1; }\n").arg(hoverBody);
    q += QString("QLabel#brandMark { min-width: 24px; max-width: 24px;"
                 " min-height: 24px; max-height: 24px;"
                 " background: transparent; border: 0; }\n");
    q += QString("QLabel#appTitle { color: %1; font-size: 15px;"
                 " font-weight: 600; }\n").arg(text);
    q += QString("QLabel#appSubtitle, QLabel#imageName,"
                 " QLabel#workspaceHint, QLabel#inspectorHint"
                 " { color: %1; }\n").arg(muted);
    q += "QLabel#appSubtitle { font-size: 12px; }\n";
    q += "QLabel#imageName { font-weight: 600; }\n";
    q += "QLabel#workspaceHint { font-size: 12px; }\n";
    q += "QPushButton#viewModeActive { padding: 6px 10px;"
         " font-size: 12px; }\n";
    q += QString("QPushButton#viewModeActive:checked { background: %1;"
                 " border: 1px solid %1; border-radius: 7px;"
                 " padding: 6px 10px; color: %2; font-size: 12px;"
                 " font-weight: 600; }\n").arg(accent, accentTxt);
    q += QString("QLabel#zoomLabel { min-width: 42px; color: %1;"
                 " font-size: 12px; qproperty-alignment: AlignCenter; }\n")
             .arg(muted);
    q += QString("QLabel#previewTitle { padding: 11px 13px;"
                 " font-weight: 600; color: %1; background: %2;"
                 " border-bottom: 1px solid %3; }\n").arg(text, surface, border);
    q += QString("QLabel#inspectorTitle { font-size: 12px;"
                 " font-weight: 700; color: %1; letter-spacing: 0.6px;"
                 " text-transform: uppercase; }\n").arg(muted);
    q += "QLabel#inspectorHint { font-size: 12px; line-height: 1.35; }\n";
    // Foco visivel em inputs: sem isto, saltar entre campos com o
    // Tab nao da nenhuma indicacao de onde o utilizador esta.
    q += QString("QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus {"
                 " border: 1px solid %1; }\n").arg(accent);
    // Indicador de foco visivel em botoes e checkboxes (navegacao por Tab).
    q += QString("QPushButton:focus { border: 2px solid %1; }\n").arg(accent);
    q += QString("QCheckBox:focus { outline: 2px solid %1; outline-offset: 2px; }\n").arg(accent);
    // Tooltips com o tema (o Fusion por omissao usa amarelo/escuro
    // do sistema, que destoa de ambos os temas).
    q += QString("QToolTip { background: %1; color: %2;"
                 " border: 1px solid %3; border-radius: 6px; padding: 5px; }\n")
             .arg(surface, text, border);
    q += QString("QLabel#batchTitle { font-weight: 700; color: %1; }\n")
             .arg(text);
    q += QString("QScrollArea { background: %1; border: 0; }\n").arg(inputBg);
    q += "QScrollArea#inspectorScroll { background: transparent;"
         " border: 0; }\n";
    q += QString("QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox { background: %1;"
                 " border: 1px solid %2; border-radius: 7px;"
                 " padding: 7px 9px; color: %3; }\n").arg(inputBg, border, text);
    q += QString("QPushButton { background: %1; border: 1px solid %2;"
                 " border-radius: 7px; padding: 8px 11px; color: %3; }\n")
             .arg(surface, border, text);
    q += QString("QPushButton:hover { background: %1; }\n").arg(hover);
    q += QString("QPushButton:disabled { background: %1; color: %2;"
                 " border-color: %3; }\n").arg(bg, muted, border);
    q += QString("QPushButton#primaryAction { background: %1;"
                 " border-color: %1; color: %2; font-weight: 700; }\n")
             .arg(accent, accentTxt);
    q += QString("QPushButton#primaryAction:hover { background: %1; }\n")
             .arg(accentHov);
    q += QString("QPushButton#saveButton { background: %1;"
                 " border-color: %1; color: %2; font-weight: 700; }\n")
             .arg(accent, accentTxt);
    q += QString("QPushButton#saveButton:hover { background: %1; }\n")
             .arg(accentHov);
    // As regras por id tem mais especificidade do que a regra geral
    // ":disabled": sem estas, um botao primario desativado continuava
    // com o fundo de destaque e parecia ativo.
    q += QString("QPushButton#primaryAction:disabled { background: %1;"
                 " color: %2; border-color: %3; }\n").arg(bg, muted, border);
    q += QString("QPushButton#saveButton:disabled { background: %1;"
                 " color: %2; border-color: %3; }\n").arg(bg, muted, border);
    // O botao do lote tem a mesma hierarquia do botao principal (o id e
    // usado pelos testes, por isso nao pode ser renomeado).
    q += QString("QPushButton#processBatchButton { background: %1;"
                 " border-color: %1; color: %2; font-weight: 700; }\n")
             .arg(accent, accentTxt);
    q += QString("QPushButton#processBatchButton:hover { background: %1; }\n")
             .arg(accentHov);
    q += QString("QPushButton#processBatchButton:disabled { background: %1;"
                 " color: %2; border-color: %3; }\n").arg(bg, muted, border);
    // Estado premido usa o token accentPressed.
    q += QString("QPushButton#primaryAction:pressed,"
                 " QPushButton#saveButton:pressed,"
                 " QPushButton#dropZonePickBtn:pressed"
                 " { background: %1; }\n").arg(p.accentPressed.name());
    // Foco visível mesmo nos botões com cor própria (sem mudar o layout).
    q += QString("QPushButton#primaryAction:focus,"
                 " QPushButton#saveButton:focus,"
                 " QPushButton#dropZonePickBtn:focus"
                 " { outline: 2px solid %1; outline-offset: 2px; }\n")
             .arg(accent);
    q += QString("QPushButton#logToggle { background: transparent; border: 0;"
                 " color: %1; text-align: left; }\n").arg(muted);
    q += QString("QPushButton#zoomButton:hover { background: %1; }\n")
             .arg(hover);
    q += "QPushButton#zoomButton { min-width: 30px; max-width: 30px;"
         " padding: 6px; font-size: 16px; }\n";
    // Copiar e acao secundaria: nao compete com "Salvar" (verde).
    q += QString("QPushButton#copyButton { background: transparent; }\n");
    q += "QPushButton#fitButton { padding: 6px 9px; font-size: 12px; }\n";
    q += "QPushButton#themeToggle { padding: 6px 10px; font-size: 12px; }\n";
    q += QString("QFrame#inspectorSeparator { color: %1; }\n").arg(border);
    // Bloco de ajustes agrupa os checkboxes/limiar numa unica
    // superficie, para se lerem como "um grupo" em vez de linhas
    // soltas com o mesmo peso visual.
    q += QString("QFrame#settingsBlock { background: %1;"
                 " border: 1px solid %2; border-radius: 8px; }\n")
             .arg(dark ? logBg : hover, border);
    q += "QFrame#settingsBlock QCheckBox { background: transparent; }\n";
    q += QString("QCheckBox::indicator { width: 15px; height: 15px; }\n");
    q += QString("QCheckBox::indicator:unchecked {"
                 " border: 1px solid %1; border-radius: 4px;"
                 " background: %2; }\n").arg(border, inputBg);
    q += QString("QCheckBox::indicator:checked {"
                 " border: 1px solid %1; border-radius: 4px;"
                 " background: %1; }\n").arg(accent);
    q += QString("QSplitter::handle { background: %1; }\n").arg(bg);

    // Abas principais (Editor / Modelos)
    q += QString("QTabWidget#mainTabs::pane { border: 1px solid %1;"
                 " border-radius: 10px; top: -1px; background: %2; }\n")
             .arg(border, bg);
    q += QString("QTabBar::tab { background: %1; color: %2;"
                 " padding: 8px 18px; margin-right: 4px;"
                 " border: 1px solid %3; border-bottom: none;"
                 " border-top-left-radius: 8px;"
                 " border-top-right-radius: 8px; }\n")
             .arg(surface, muted, border);
    q += QString("QTabBar::tab:selected { color: %1; background: %2;"
                 " border-color: %3; }\n").arg(text, bg, border);
    q += QString("QTabBar::tab:hover:!selected { background: %1;"
                 " color: %2; }\n").arg(hover, text);

    // Log
    q += QString("QPlainTextEdit { background: %1; border: 1px solid %2;"
                 " border-radius: 7px; color: %3; }\n").arg(logBg, border, text);

    // Aviso de nova versao: fundo verde, texto escolhido por contraste.
    const QString bannerBg = dark ? success : p.accentPressed.name();
    q += QString("QLabel#updateBanner { background: %1; color: %2;"
                 " border: 1px solid %1; border-radius: 7px;"
                 " padding: 7px 10px; font-weight: 600; }\n")
            .arg(bannerBg, dark ? QString("#102217") : QString("#FFFFFF"));

    // Aba de ajuda
    q += QString("QTextBrowser { background: %1; border: 1px solid %2;"
                 " border-radius: 10px; padding: 12px; color: %3; }\n")
             .arg(inputBg, border, text);
    q += QString("QTextBrowser a { color: %1; }\n").arg(accent);

    // Barra de progresso
    q += QString("QProgressBar { background: %1; border: 1px solid %2;"
                 " border-radius: 7px; text-align: center; color: %3;"
                 " min-height: 16px; }\n").arg(inputBg, border, text);
    q += QString("QProgressBar::chunk { background: %1;"
                 " border-radius: 6px; }\n").arg(accent);

    // Scrollbars discretas
    q += QString("QScrollBar:vertical { background: transparent; width: 10px;"
                 " margin: 0; }\n");
    q += QString("QScrollBar::handle:vertical { background: %1;"
                 " border-radius: 5px; min-height: 24px; }\n")
             .arg(p.scrollHandle.name());
    q += QString("QScrollBar::handle:vertical:hover { background: %1; }\n")
             .arg(p.scrollHandleHover.name());
    q += QString("QScrollBar:horizontal { background: transparent; height: 10px;"
                 " margin: 0; }\n");
    q += QString("QScrollBar::handle:horizontal { background: %1;"
                 " border-radius: 5px; min-width: 24px; }\n")
             .arg(p.scrollHandle.name());
    q += QString("QScrollBar::handle:horizontal:hover { background: %1; }\n")
             .arg(p.scrollHandleHover.name());
    q += "QScrollBar::add-line, QScrollBar::sub-line { height: 0; width: 0; }\n";
    q += "QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }\n";

    // Dropdown do QComboBox legivel no escuro
    q += QString("QComboBox QAbstractItemView { background: %1; color: %2;"
                 " selection-background-color: %3; selection-color: %4;"
                 " border: 1px solid %5; }\n")
             .arg(inputBg, text, accent, accentTxt, border);
    // Seta do combo e botões dos spins acompanham o tema.
    q += "QComboBox::drop-down { border: 0; width: 22px; }\n";
    q += QString("QComboBox::down-arrow { image: none;"
                 " border-left: 5px solid transparent;"
                 " border-right: 5px solid transparent;"
                 " border-top: 6px solid %1;"
                 " width: 0; height: 0; margin-right: 8px; }\n").arg(muted);
    q += "QSpinBox::up-button, QDoubleSpinBox::up-button,"
         " QSpinBox::down-button, QDoubleSpinBox::down-button"
         " { width: 16px; background: transparent; }\n";

    // Menus e checkboxes herdam a paleta
    q += QString("QCheckBox { color: %1; }\n").arg(text);
    q += QString("QMenu { background: %1; color: %2;"
                 " border: 1px solid %3; }\n").arg(surface, text, border);
    q += "QMenu::item { padding: 6px 24px; }\n";
    q += QString("QMenu::separator { height: 1px; background: %1;"
                 " margin: 4px 8px; }\n").arg(border);
    q += QString("QMenu::item:selected { background: %1; color: %2; }\n")
             .arg(accent, accentTxt);

    return q;
}

void apply(bool dark)
{
    apply(dark ? ThemeMode::Dark : ThemeMode::Light);
}

ThemeMode currentMode()
{
    QString env = qEnvironmentVariable("ALETHEIA_THEME").toLower();
    if (env.isEmpty()) env = qEnvironmentVariable("BG_REMOVER_THEME").toLower();
    if (env == "system") return ThemeMode::System;
    if (env == "dark") return ThemeMode::Dark;
    if (env == "light") return ThemeMode::Light;

    QSettings settings("aletheia", "aletheia");
    const QString stored = settings.value("theme/mode").toString().toLower();
    if (stored == "system") return ThemeMode::System;
    if (stored == "light") return ThemeMode::Light;
    if (stored == "dark") return ThemeMode::Dark;
    if (settings.contains("theme/dark"))
        return settings.value("theme/dark", true).toBool()
            ? ThemeMode::Dark : ThemeMode::Light;

    QSettings legacy("bg-remover", "bg-remover");
    return legacy.value("theme/dark", true).toBool()
        ? ThemeMode::Dark : ThemeMode::Light;
}

bool effectiveDark()
{
    if (currentMode() != ThemeMode::System)
        return currentMode() == ThemeMode::Dark;
    const QColor window = QApplication::palette().color(QPalette::Window);
    return window.lightnessF() < 0.5;
}

void apply(ThemeMode mode)
{
    if (!QApplication::instance()) return;

    if (!nativeAppearanceCaptured) {
        nativeStyleName = QApplication::style()->objectName();
        nativePalette = QApplication::palette();
        nativeAppearanceCaptured = true;
    }

    if (mode == ThemeMode::System) {
        if (!nativeStyleName.isEmpty() &&
            QApplication::style()->objectName() != nativeStyleName) {
            QApplication::setStyle(QStyleFactory::create(nativeStyleName));
        }
        QPalette pal = nativePalette;
        const Palette accent = palette(false);
        pal.setColor(QPalette::Highlight, accent.accent);
        pal.setColor(QPalette::HighlightedText, accent.accentText);
        QApplication::setPalette(pal);
        qApp->setStyleSheet(QString(
            "#studioRoot { background: transparent; }\n"
            "QPushButton#primaryAction, QPushButton#saveButton, "
            "QPushButton#processBatchButton { background: %1; color: %2; "
            "font-weight: 700; }\n"
            "QPushButton#primaryAction:hover, QPushButton#saveButton:hover, "
            "QPushButton#processBatchButton:hover { background: %3; }\n")
            .arg(accent.accent.name(), accent.accentText.name(),
                 accent.accentHover.name()));
        repolishAllWidgets();
        return;
    }

    const bool dark = mode == ThemeMode::Dark;
    const Palette p = palette(dark);

    QApplication::setStyle(QStyleFactory::create("Fusion"));
    QPalette pal;
    pal.setColor(QPalette::Window, p.bg);
    pal.setColor(QPalette::WindowText, p.text);
    pal.setColor(QPalette::Base, p.inputBg);
    pal.setColor(QPalette::AlternateBase, p.surface);
    pal.setColor(QPalette::Text, p.text);
    pal.setColor(QPalette::Button, p.surface);
    pal.setColor(QPalette::ButtonText, p.text);
    pal.setColor(QPalette::Highlight, p.accent);
    pal.setColor(QPalette::HighlightedText, p.accentText);
    pal.setColor(QPalette::ToolTipBase, p.surface);
    pal.setColor(QPalette::ToolTipText, p.text);
    pal.setColor(QPalette::PlaceholderText, p.textMuted);
    pal.setColor(QPalette::Disabled, QPalette::Text, p.textMuted);
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, p.textMuted);
    pal.setColor(QPalette::Disabled, QPalette::Window, p.surface);
    QApplication::setPalette(pal);
    qApp->setStyleSheet(stylesheet(dark));
    repolishAllWidgets();
}

bool isDark()
{
    return effectiveDark();
}

bool toggle()
{
    const bool dark = !effectiveDark();
    apply(dark ? ThemeMode::Dark : ThemeMode::Light);
    QSettings settings("aletheia", "aletheia");
    settings.setValue("theme/dark", dark);
    settings.setValue("theme/mode", dark ? "dark" : "light");
    return dark;
}

void applySystemWindowEffects(QWidget* window)
{
    if (!window) return;
    // Sem translucidez: alternar WA_TranslucentBackground numa janela
    // ja mostrada (era feito a cada resize) deixa fantasmas/duplicados
    // e um veu de blur sobre toda a janela em vez de redesenhar limpo.
    // O modo Sistema fica com estilo/paleta nativos opacos (ver apply()).
    window->setAttribute(Qt::WA_TranslucentBackground, false);
    window->setProperty("_KDE_NET_WM_BLUR_BEHIND_REGION", QVariant());
    if (window->windowHandle()) {
        window->windowHandle()->setProperty(
            "_KDE_NET_WM_BLUR_BEHIND_REGION", QVariant());
    }
}

} // namespace AppTheme
