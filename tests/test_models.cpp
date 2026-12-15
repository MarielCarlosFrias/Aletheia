// Teste da aba Modelos: catalogo orientado a decisao (modelo, caso de
// uso, tamanho, estado explicito), recomendacao por texto no modelo
// leve, acoes nomeadas (download/cancelar/refresh/apagar), progresso
// escondido antes de descarregar e estados que nunca mostram
// "verificado" antes da validacao SHA256 terminar. Sem rede: o diretorio
// de modelos e isolado via XDG_DATA_HOME. Corre com ctest (models_test).
#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QHeaderView>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QTimer>
#include <cstdio>

#include "apptheme.h"
#include "modelmanager.h"
#include "modelpathresolver.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static void spin()
{
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}

int main(int argc, char* argv[])
{
    QTemporaryDir settingsDir;
    QTemporaryDir dataDir;
    if (!settingsDir.isValid() || !dataDir.isValid()) {
        std::printf("FALHOU: sem diretorios temporarios\n");
        return 1;
    }
    qputenv("XDG_CONFIG_HOME", settingsDir.path().toUtf8());
    qputenv("XDG_DATA_HOME", dataDir.path().toUtf8());
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope,
                       settingsDir.path());
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                       settingsDir.path());

    QApplication app(argc, argv);
    app.setOrganizationName("aletheia");
    app.setApplicationName("aletheia-models-test");
    qputenv("ALETHEIA_NO_UPDATE_CHECK", "1");
    qputenv("ALETHEIA_LANG", "en");

    ModelManagerWidget w;
    w.resize(900, 600);
    w.show();
    spin();

    auto* tree = w.findChild<QTreeWidget*>("modelCatalog");
    auto* detail = w.findChild<QLabel*>("modelDetail");
    auto* btnDownload = w.findChild<QPushButton*>("downloadModel");
    auto* btnCancel = w.findChild<QPushButton*>("cancelDownload");
    auto* btnRefresh = w.findChild<QPushButton*>("refreshModels");
    auto* btnDelete = w.findChild<QPushButton*>("deleteModel");
    auto* progress = w.findChild<QProgressBar*>("modelDownloadProgress");
    CHECK(tree, "arvore do catalogo tem objectName modelCatalog");
    CHECK(detail && btnDownload && btnCancel && btnRefresh && btnDelete,
          "detalhe e acoes nomeadas existem");
    CHECK(progress && !progress->isVisible(),
          "progresso do download comeca escondido");
    if (!tree) return 1;

    CHECK(tree->columnCount() == 4, "quatro colunas: Model/Use case/Size/Status");
    if (tree->columnCount() == 4) {
        const QStringList headers = {
            tree->headerItem()->text(0), tree->headerItem()->text(1),
            tree->headerItem()->text(2), tree->headerItem()->text(3)
        };
        CHECK(headers == QStringList({"Model", "Use case", "Size", "Status"}),
              "cabecalhos Model/Use case/Size/Status");
    }

    CHECK(tree->topLevelItemCount() == 9, "nove modelos no catalogo");
    bool allHaveUseCaseAndSize = true;
    bool recommendedByText = false;
    for (int i = 0; i < tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem* item = tree->topLevelItem(i);
        if (item->text(1).isEmpty() || item->text(2).isEmpty())
            allHaveUseCaseAndSize = false;
        if (item->text(0).contains("Recommended"))
            recommendedByText = true;
    }
    CHECK(allHaveUseCaseAndSize, "todas as linhas tem caso de uso e tamanho");
    CHECK(recommendedByText, "modelo leve (U2-Netp) identificado como Recommended por texto");

    // Sem selecao: download/apagar desligados; cancel desligado fora de download.
    tree->clearSelection();
    spin();
    CHECK(btnDownload && !btnDownload->isEnabled(),
          "download so fica ativo com selecao");
    CHECK(btnCancel && !btnCancel->isEnabled(),
          "cancelar fica desativado fora de um download");
    CHECK(btnDelete && !btnDelete->isEnabled(),
          "apagar fica desativado sem selecao");

    // Selecionar a primeira linha atualiza detalhe e acoes.
    tree->setCurrentItem(tree->topLevelItem(0));
    spin();
    CHECK(detail && !detail->text().isEmpty(),
          "selecionar modelo mostra orientacao no painel de detalhe");
    CHECK(btnDownload && btnDownload->isEnabled(),
          "download ativo para item selecionavel");
    CHECK(btnDelete && btnDelete->isEnabled(),
          "apagar ativo para modelo instalado/selecionado");
    CHECK(btnCancel && !btnCancel->isEnabled(),
          "cancelar continua desativado sem download em curso");

    // Estados de texto: sem ficheiros, tudo "Available".
    const QString modelsDir = ModelPathResolver::userModelsDir();
    QDir().mkpath(modelsDir);
    bool allAvailable = tree->topLevelItemCount() == 9;
    for (int i = 0; i < tree->topLevelItemCount(); ++i)
        if (tree->topLevelItem(i)->text(3) != "Available")
            allAvailable = false;
    CHECK(allAvailable, "sem ficheiros instalados, estado = Available");

    // Ficheiro incompleto (menor que o esperado) -> Incomplete.
    {
        QFile f(modelsDir + "/u2netp.onnx");
        CHECK(f.open(QIODevice::WriteOnly), "ficheiro parcial criado");
        f.write(QByteArray(1000, 'x'));
        f.close();
    }
    btnRefresh->click();
    spin();
    CHECK(tree->topLevelItem(0)->text(3) == "Incomplete",
          "ficheiro parcial mostra Incomplete");

    // Ficheiro com tamanho errado (maior) -> Corrupt, sem esperar hash.
    {
        QFile f(modelsDir + "/silueta.onnx");
        CHECK(f.open(QIODevice::WriteOnly), "ficheiro corrompido criado");
        f.resize(44173029 + 1); // maior que o esperado: corrupto por tamanho
        f.close();
    }
    btnRefresh->click();
    spin();
    CHECK(tree->topLevelItem(1)->text(3) == "Corrupt",
          "tamanho inesperado mostra Corrupt");

    // Ficheiro com tamanho exato (esparsos, zeros) -> "Verifying..." antes
    // do hash terminar e NUNCA "Verified" (o hash de zeros nao corresponde).
    {
        QFile f(modelsDir + "/u2netp.onnx");
        CHECK(f.open(QIODevice::WriteOnly | QIODevice::Truncate),
              "ficheiro esparso criado");
        f.resize(4574861);
        f.close();
    }
    btnRefresh->click();
    // Sem processar eventos: a validacao corre em segundo plano, o texto
    // tem de ser "Verifying..." e nao pode dizer verificado.
    CHECK(tree->topLevelItem(0)->text(3) == "Verifying…",
          "tamanho certo com SHA256 pendente mostra Verifying… (nunca verificado antes)");
    {
        QElapsedTimer t;
        t.start();
        while (t.elapsed() < 15000
               && tree->topLevelItem(0)->text(3) == "Verifying…")
            spin();
        CHECK(tree->topLevelItem(0)->text(3) == "Corrupt",
              "apos o hash, ficheiro falso mostra Corrupt (hash nao corresponde)");
    }
    QFile::remove(modelsDir + "/u2netp.onnx");
    QFile::remove(modelsDir + "/silueta.onnx");

    // Estilos: download e o botao primario; apagar e visualmente secundario/perigoso.
    const QString qss = AppTheme::stylesheet(AppTheme::ThemeMode::Dark);
    CHECK(qss.contains("QPushButton#downloadModel"),
          "tema trata downloadModel como acao primaria");
    CHECK(qss.contains("QPushButton#deleteModel"),
          "tema define estilo secundario/perigoso para deleteModel");

    if (failures == 0)
        std::printf("\nTODOS OS TESTES DE MODELOS PASSARAM\n");
    else
        std::printf("\n%d TESTE(S) DE MODELOS FALHARAM\n", failures);
    return failures == 0 ? 0 : 1;
}
