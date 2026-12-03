#include "recentfiles.h"

#include <QSettings>

static QSettings makeSettings(const QString& path)
{
    if (path.isEmpty())
        return QSettings(QStringLiteral("aletheia"), QStringLiteral("aletheia"));
    return QSettings(path, QSettings::IniFormat);
}

RecentFiles::RecentFiles(const QString& settingsPath)
    : m_settingsPath(settingsPath)
{
    reload();
}

QStringList RecentFiles::readAll() const
{
    QSettings settings = makeSettings(m_settingsPath);
    const QStringList files = settings.value(QStringLiteral("recent/files")).toStringList();
    QStringList result;
    for (const QString& f : files) {
        if (!f.isEmpty() && !result.contains(f))
            result << f;
        if (result.size() >= kMaxEntries)
            break;
    }
    return result;
}

void RecentFiles::writeAll(const QStringList& files) const
{
    QSettings settings = makeSettings(m_settingsPath);
    settings.setValue(QStringLiteral("recent/files"), files);
    settings.sync();
}

void RecentFiles::reload()
{
    m_files = readAll();
}

void RecentFiles::add(const QString& path)
{
    if (path.isEmpty())
        return;
    m_files.removeAll(path);
    m_files.prepend(path);
    while (m_files.size() > kMaxEntries)
        m_files.removeLast();
    writeAll(m_files);
}

void RecentFiles::clear()
{
    m_files.clear();
    writeAll(m_files);
}
