#include <QApplication>
#include <cstdio>
#include <QIcon>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>
#include <cmath>

#include "apptheme.h"
#include "uiicons.h"

namespace {

double channelLinear(double value)
{
    return value <= 0.04045 ? value / 12.92
                            : std::pow((value + 0.055) / 1.055, 2.4);
}

double luminance(const QColor& color)
{
    return 0.2126 * channelLinear(color.redF())
        + 0.7152 * channelLinear(color.greenF())
        + 0.0722 * channelLinear(color.blueF());
}

double contrast(const QColor& first, const QColor& second)
{
    const double a = luminance(first);
    const double b = luminance(second);
    return (qMax(a, b) + 0.05) / (qMin(a, b) + 0.05);
}

class ThemeTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void themeCatalogRoundTrips();
    void everyThemeHasReadableSemanticColors();
    void legacyDarkSettingStillResolves();
    void everyIconRenders();
    void cleanupTestCase();

private:
    QTemporaryDir settingsDir_;
};

void ThemeTest::initTestCase()
{
    QVERIFY(settingsDir_.isValid());
    qputenv("XDG_CONFIG_HOME", settingsDir_.path().toUtf8());
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope,
                       settingsDir_.path());
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                       settingsDir_.path());
    qunsetenv("ALETHEIA_THEME");
    qunsetenv("BG_REMOVER_THEME");
    QSettings("aletheia", "aletheia").clear();
}

void ThemeTest::themeCatalogRoundTrips()
{
    const QList<AppTheme::ThemeMode> expected = {
        AppTheme::ThemeMode::Light,
        AppTheme::ThemeMode::Dark,
        AppTheme::ThemeMode::Midnight,
        AppTheme::ThemeMode::Ocean,
        AppTheme::ThemeMode::Sand,
        AppTheme::ThemeMode::HighContrast,
    };
    QVERIFY(AppTheme::themeModes() == expected);
    for (const AppTheme::ThemeMode mode : expected) {
        QVERIFY2(AppTheme::themeFromId(AppTheme::themeId(mode)) == mode,
                 qPrintable(QStringLiteral("Theme ID failed round-trip: %1")
                                .arg(AppTheme::themeId(mode))));
    }
    QVERIFY(AppTheme::themeFromId(QStringLiteral("contrast"))
            == AppTheme::ThemeMode::HighContrast);
    QVERIFY(AppTheme::themeFromId(QStringLiteral("not-a-theme"))
            == AppTheme::ThemeMode::Dark);
}

void ThemeTest::everyThemeHasReadableSemanticColors()
{
    for (const AppTheme::ThemeMode mode : AppTheme::themeModes()) {
        const AppTheme::Palette p = AppTheme::palette(mode);
        const QByteArray id = AppTheme::themeId(mode).toLatin1();
#define CHECK_CONTRAST(foreground, background, minimum) \
        QVERIFY2(contrast(p.foreground, p.background) >= (minimum), \
                 qPrintable(QStringLiteral("%1: %2/%3 = %4") \
                     .arg(QLatin1String(id), #foreground, #background) \
                     .arg(contrast(p.foreground, p.background))))
        CHECK_CONTRAST(text, bg, 4.5);
        CHECK_CONTRAST(text, surface, 4.5);
        CHECK_CONTRAST(textMuted, surface, 4.5);
        CHECK_CONTRAST(textMuted, surfaceSubtle, 4.5);
        CHECK_CONTRAST(accentText, accent, 4.5);
        CHECK_CONTRAST(onSuccess, success, 4.5);
        CHECK_CONTRAST(onWarning, warning, 4.5);
        CHECK_CONTRAST(onDanger, danger, 4.5);
        CHECK_CONTRAST(onInfo, info, 4.5);
        CHECK_CONTRAST(focus, bg, 3.0);
        CHECK_CONTRAST(focus, surface, 3.0);
#undef CHECK_CONTRAST
    }
}

void ThemeTest::legacyDarkSettingStillResolves()
{
    QSettings settings("aletheia", "aletheia");
    settings.clear();
    settings.setValue("theme/dark", false);
    QVERIFY(AppTheme::currentMode() == AppTheme::ThemeMode::Light);
    settings.setValue("theme/dark", true);
    QVERIFY(AppTheme::currentMode() == AppTheme::ThemeMode::Dark);
    settings.setValue("theme/mode", "midnight");
    QVERIFY(AppTheme::currentMode() == AppTheme::ThemeMode::Midnight);
    settings.clear();
}

void ThemeTest::everyIconRenders()
{
    const UIIcons::Name names[] = {
        UIIcons::Name::Open, UIIcons::Name::Settings,
        UIIcons::Name::Compare, UIIcons::Name::PanelRight,
        UIIcons::Name::ZoomIn, UIIcons::Name::ZoomOut,
        UIIcons::Name::Fit, UIIcons::Name::More,
        UIIcons::Name::Copy, UIIcons::Name::Save,
        UIIcons::Name::Undo, UIIcons::Name::Redo,
        UIIcons::Name::Crop, UIIcons::Name::Folder,
        UIIcons::Name::Play, UIIcons::Name::Cancel,
        UIIcons::Name::Download, UIIcons::Name::Refresh,
        UIIcons::Name::Trash, UIIcons::Name::Check,
        UIIcons::Name::Info,
    };
    for (const UIIcons::Name name : names) {
        const QIcon icon = UIIcons::get(name);
        QVERIFY(!icon.isNull());
        QVERIFY(!icon.pixmap(24, 24).isNull());
    }
}

void ThemeTest::cleanupTestCase()
{
    QSettings("aletheia", "aletheia").clear();
}

} // namespace

// Main explicito (em vez de QTEST_MAIN) com stdout sem buffer: no
// Windows o stdout redirecionado pelo ctest e totalmente bufferizado
// e uma falha/abort perdia toda a saida do QtTest (teste mudo).
int main(int argc, char* argv[])
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);
    ThemeTest test;
    return QTest::qExec(&test, argc, argv);
}
#include "test_theme.moc"
