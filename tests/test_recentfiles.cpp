// Testes unitarios de RecentFiles: deduplicacao, limite, persistencia
// e leitura tolerante a ficheiros em falta.
// Usa um INI temporario proprio para nao tocar nas definicoes do utilizador.
// Corre com ctest (alvo recentfiles_test).
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <cstdio>

#include "recentfiles.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    app.setApplicationName("aletheia_test");

    QTemporaryDir dir;
    if (!dir.isValid()) {
        std::printf("FALHOU: nao foi possivel criar diretorio temporario\n");
        return 1;
    }
    const QString ini = dir.filePath("test-settings.ini");

    {
        RecentFiles recent(ini);
        CHECK(recent.files().isEmpty(), "ficheiro novo -> lista vazia");

        recent.add("/a/one.png");
        recent.add("/b/two.png");
        CHECK(recent.files() == (QStringList() << "/b/two.png" << "/a/one.png"),
              "entradas mais recentes ficam no topo");

        recent.add("/a/one.png"); // duplicado
        CHECK(recent.files() == (QStringList() << "/a/one.png" << "/b/two.png"),
              "re-adicionar move para o topo e nao duplica");
    }

    {
        // Instancia nova le o que foi persistido.
        RecentFiles reloaded(ini);
        CHECK(reloaded.files() == (QStringList() << "/a/one.png" << "/b/two.png"),
              "persistencia entre instancias");
    }

    {
        RecentFiles recent(ini);
        for (int i = 0; i < 15; ++i)
            recent.add(QStringLiteral("/dir/file%1.png").arg(i));
        CHECK(recent.files().size() == RecentFiles::kMaxEntries,
              "lista limitada a 10 entradas");
        CHECK(recent.files().first() == QStringLiteral("/dir/file14.png"),
              "entrada mais recente no topo");
        CHECK(recent.files().last() == QStringLiteral("/dir/file5.png"),
              "entrada mais antiga sobrevivente e a 5.a");
    }

    {
        RecentFiles recent(ini);
        recent.clear();
        CHECK(recent.files().isEmpty(), "clear() esvazia a lista");
        RecentFiles reloaded(ini);
        CHECK(reloaded.files().isEmpty(), "clear() persiste no disco");
    }

    {
        // Ficheiro INI corrompido/lixo nao deve fazer crash; lista vazia.
        QFile junk(ini);
        const bool opened = junk.open(QIODevice::WriteOnly | QIODevice::Truncate);
        CHECK(opened, "consegue escrever INI de teste");
        junk.write("\x00\x01\x02\x03\nnot an ini at all \x7f\x00\n");
        junk.close();
        RecentFiles recent(ini);
        CHECK(recent.files().isEmpty(), "INI invalido -> lista vazia sem crash");
    }

    if (failures == 0)
        std::printf("Todos os testes de RecentFiles passaram.\n");
    return failures == 0 ? 0 : 1;
}
