#ifndef RECENTFILES_H
#define RECENTFILES_H

#include <QStringList>

// Lista de ficheiros recentes persistida em QSettings.
// Por omissao usa o grupo aletheia/aletheia (chave "recent/files");
// um caminho INI explicito pode ser passado ao construtor (testes).
class RecentFiles {
public:
    // settingsPath vazio => QSettings("aletheia", "aletheia");
    // caso contrario le/escreve nesse ficheiro INI (testes).
    explicit RecentFiles(const QString& settingsPath = QString());

    const QStringList& files() const { return m_files; }

    // Insere no topo, remove duplicados, limita a kMaxEntries e persiste.
    void add(const QString& path);
    // Esvazia a lista e persiste.
    void clear();
    // Relê a lista do disco (descarta alterações em memória).
    void reload();

    static constexpr int kMaxEntries = 10;

private:
    QStringList readAll() const;
    void writeAll(const QStringList& files) const;

    QString m_settingsPath;
    QStringList m_files;
};

#endif
