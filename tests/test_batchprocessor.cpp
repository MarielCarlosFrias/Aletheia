// Teste de regressao do lote do CLI: uma imagem invalida nao pode
// abortar as imagens seguintes; uma falha ao carregar o modelo e
// fatal. Corre com ctest (alvo batchprocessor_test) e recebe o
// caminho de u2netp.onnx como argumento.
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QImageReader>
#include <QTemporaryDir>
#include <cstdio>

#include "batchprocessor.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static bool writeGarbage(const QString& path)
{
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    return f.write("isto nao e uma imagem") > 0;
}

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    app.setApplicationName("aletheia_test");

    if (argc < 2) {
        std::printf("FALHOU: falta o caminho do modelo ONNX\n");
        return 1;
    }
    const QString modelPath = QString::fromLocal8Bit(argv[1]);

    QTemporaryDir tmp;
    if (!tmp.isValid()) {
        std::printf("FALHOU: nao foi possivel criar diretorio temporario\n");
        return 1;
    }

    const QString inDir = tmp.path() + "/in";
    const QString outDir = tmp.path() + "/out";
    QDir().mkpath(inDir);
    QDir().mkpath(outDir);

    // "a_broken.png" vem antes de "b_valid.png" na ordenacao do
    // QDir::Name; o lote tem de continuar depois do erro.
    CHECK(writeGarbage(inDir + "/a_broken.png"),
          "caso1: imagem invalida criada");
    QImage valid(40, 30, QImage::Format_RGB32);
    valid.fill(Qt::red);
    CHECK(valid.save(inDir + "/b_valid.png", "PNG"),
          "caso1: imagem valida criada");

    ProcessingOptions options;
    options.modelPath = modelPath;
    BatchProcessor processor(options);
    const BatchProcessor::Result r =
        processor.processDirectory(inDir, outDir);

    CHECK(!r.fatal, "caso1: erro numa imagem nao e fatal");
    CHECK(r.total == 2, "caso1: total = 2");
    CHECK(r.ok == 1, "caso1: imagem valida processada");
    CHECK(r.errors == 1, "caso1: imagem invalida contada como erro");

    const QString outFile = outDir + "/b_valid_rembg.png";
    CHECK(QFile::exists(outFile),
          "caso1: saida da imagem valida existe");
    const QImage out(outFile);
    CHECK(out.size() == QSize(40, 30),
          "caso1: saida mantem o tamanho da imagem valida");

    // ---- Caso 2: falha ao carregar o modelo e fatal ----
    const QString emptyModel = tmp.path() + "/modelo_vazio.onnx";
    {
        QFile f(emptyModel);
        CHECK(f.open(QIODevice::WriteOnly | QIODevice::Truncate),
              "caso2: modelo vazio criado");
    }
    ProcessingOptions badOptions;
    badOptions.modelPath = emptyModel;
    BatchProcessor badProcessor(badOptions);
    const BatchProcessor::Result bad =
        badProcessor.processDirectory(inDir, outDir);

    CHECK(bad.fatal, "caso2: modelo invalido -> fatal");
    CHECK(bad.total == 2, "caso2: total = 2");
    CHECK(bad.errors == bad.total,
          "caso2: todas as imagens contam como erro");
    CHECK(!bad.errorMessages.isEmpty(),
          "caso2: mensagem de erro do modelo presente");

    // ---- Caso 3: o formato de saida define a extensao do ficheiro ----
    // Antes, "-f jpg" gravava JPEG dentro de um ficheiro .png: nome e
    // conteudo discordantes, e o filtro de imagens do lote nao os
    // reconhecia.
    const QString jpgDir = tmp.path() + "/jpg";
    QDir().mkpath(jpgDir);
    CHECK(valid.save(jpgDir + "/c_foto.png", "PNG"),
          "caso3: imagem de origem criada");
    ProcessingOptions jpgOptions;
    jpgOptions.modelPath = modelPath;
    jpgOptions.outputFormat = QStringLiteral("jpg");
    BatchProcessor jpgProcessor(jpgOptions);
    const BatchProcessor::Result jpg =
        jpgProcessor.processDirectory(jpgDir, jpgDir);

    CHECK(!jpg.fatal, "caso3: formato jpg aceite");
    CHECK(jpg.ok == 1, "caso3: imagem processada em jpg");
    CHECK(QFile::exists(jpgDir + "/c_foto_rembg.jpg"),
          "caso3: extensao .jpg no ficheiro de saida");
    CHECK(!QFile::exists(jpgDir + "/c_foto_rembg.png"),
          "caso3: nao ha ficheiro .png com conteudo jpeg");
    {
        QImageReader reader(jpgDir + "/c_foto_rembg.jpg");
        CHECK(reader.format() == "jpeg",
              "caso3: o conteudo do ficheiro e JPEG");
    }

    // ---- Caso 4: formato de saida invalido e fatal ----
    ProcessingOptions badFormatOptions;
    badFormatOptions.modelPath = modelPath;
    badFormatOptions.outputFormat = QStringLiteral("tiff");
    BatchProcessor badFormatProcessor(badFormatOptions);
    const BatchProcessor::Result badFormat =
        badFormatProcessor.processDirectory(jpgDir, jpgDir);
    CHECK(badFormat.fatal, "caso4: formato invalido -> fatal");

    // ---- Caso 5: processamento paralelo (-j) ----
    // O lote usa um pool fixo de threads (antes criava uma thread por
    // imagem). Com varias imagens em paralelo o resultado tem de ser
    // o mesmo: todos os ficheiros processados, nenhum erro.
    const QString parDir = tmp.path() + "/par";
    QDir().mkpath(parDir);
    for (int i = 0; i < 6; ++i) {
        QImage img(60 + i * 5, 40 + i * 5, QImage::Format_RGB32);
        img.fill(QColor(20 * i, 90, 200 - 10 * i));
        CHECK(img.save(parDir + QString("/p_%1.png").arg(i), "PNG"),
              "caso5: imagem paralela criada");
    }
    ProcessingOptions parOptions;
    parOptions.modelPath = modelPath;
    parOptions.maxConcurrentImages = 3;
    BatchProcessor parProcessor(parOptions);
    const BatchProcessor::Result par =
        parProcessor.processDirectory(parDir, parDir);
    CHECK(!par.fatal, "caso5: lote paralelo sem erro fatal");
    CHECK(par.total == 6, "caso5: total = 6");
    CHECK(par.ok == 6, "caso5: todas as imagens processadas em paralelo");
    CHECK(par.errors == 0, "caso5: nenhum erro no lote paralelo");
    for (int i = 0; i < 6; ++i) {
        const QString out = parDir + QString("/p_%1_rembg.png").arg(i);
        if (!QFile::exists(out)) {
            std::printf("FALHOU: caso5: falta %s\n", qPrintable(out));
            ++failures;
        }
    }
    std::printf("OK: caso5: ficheiros de saida presentes\n");

    // ---- Caso 6: limite configuravel de megapixels ----
    // A verificacao usa apenas o cabecalho da imagem (QImageReader),
    // sem a descodificar, e e aplicada antes do pipeline.
    const QString bigDir = tmp.path() + "/big";
    QDir().mkpath(bigDir);
    {
        // 1200x1000 = 1.2 MP; criar em memoria e gravar e rapido.
        QImage big(1200, 1000, QImage::Format_RGB32);
        big.fill(Qt::white);
        CHECK(big.save(bigDir + "/d_grande.png", "PNG"),
              "caso6: imagem > 1 MP criada");
        QImage small(80, 60, QImage::Format_RGB32);
        small.fill(Qt::white);
        CHECK(small.save(bigDir + "/e_pequena.png", "PNG"),
              "caso6: imagem pequena criada");
    }
    ProcessingOptions limitOptions;
    limitOptions.useColorRemoval = true;
    limitOptions.maxImageMegapixels = 1;
    {
        QString error;
        const bool ok = BatchProcessor::processImageFile(
            bigDir + "/d_grande.png", bigDir + "/d_out.png",
            limitOptions, nullptr, &error);
        CHECK(!ok, "caso6: imagem acima do limite e rejeitada");
        CHECK(error.contains("limite") || error.contains("limit"),
              "caso6: mensagem explica o limite excedido");
        CHECK(!QFile::exists(bigDir + "/d_out.png"),
              "caso6: nada foi escrito para a imagem rejeitada");
    }
    {
        QString error;
        const bool ok = BatchProcessor::processImageFile(
            bigDir + "/e_pequena.png", bigDir + "/e_out.png",
            limitOptions, nullptr, &error);
        CHECK(ok, "caso6: imagem dentro do limite e processada");
        CHECK(QFile::exists(bigDir + "/e_out.png"),
              "caso6: saida da imagem pequena existe");
    }

    if (failures == 0)
        std::printf("Todos os testes do BatchProcessor passaram.\n");
    return failures == 0 ? 0 : 1;
}
