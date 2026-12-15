// Regressao do cancelamento em BackgroundRemover:
// 1) requestCancel() antes de uma nova inferencia NAO pode envenenar a
//    chamada seguinte ("cancelamento fantasma").
// 2) Varias inferencias em paralelo na mesma sessao continuam a
//    funcionar depois de um pedido de cancelamento (geracao por run).
// Corre com ctest (alvo cancellation_test) e recebe u2netp.onnx.
#include <QCoreApplication>
#include <QFile>
#include <QImage>
#include <QPainter>
#include <cstdio>
#include <thread>
#include <vector>
#include <atomic>

#include "backgroundremover.h"

static int failures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { std::printf("FALHOU: %s\n", msg); ++failures; } \
    else { std::printf("OK: %s\n", msg); } \
} while (0)

static QImage sampleImage()
{
    QImage img(320, 320, QImage::Format_RGB32);
    img.fill(Qt::white);
    QPainter painter(&img);
    painter.fillRect(80, 80, 160, 160, Qt::darkGreen);
    painter.end();
    return img;
}

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    if (argc < 2) {
        std::printf("FALHOU: falta o caminho do modelo ONNX\n");
        return 1;
    }
    const QString modelPath = QString::fromLocal8Bit(argv[1]);
    if (!QFile::exists(modelPath)) {
        std::printf("FALHOU: modelo nao encontrado: %s\n",
                    qPrintable(modelPath));
        return 1;
    }

    try {
        BackgroundRemover remover(modelPath);
        const QImage img = sampleImage();

        // 1) Inferencia normal.
        const QImage first = remover.removeBackground(img);
        CHECK(!first.isNull(), "inferencia inicial devolve imagem");

        // 2) Pedido de cancelamento sem inferencia em curso: a chamada
        // seguinte tem de correr normalmente (antes falhava logo com
        // "Inferencia cancelada" porque a flag ficava true).
        remover.requestCancel();
        bool ghost = false;
        QImage second;
        try {
            second = remover.removeBackground(img);
        } catch (const std::exception& e) {
            ghost = true;
            std::printf("  excecao inesperada: %s\n", e.what());
        }
        CHECK(!ghost, "cancelamento anterior nao envenena a chamada seguinte");
        CHECK(!second.isNull(), "inferencia apos cancelamento devolve imagem");

        // 3) Depois de outro cancelamento, chamadas paralelas na mesma
        // sessao funcionam e nao sao canceladas por engano.
        remover.requestCancel();
        std::atomic<int> okCount{0};
        std::vector<std::thread> threads;
        for (int i = 0; i < 2; ++i) {
            threads.emplace_back([&]() {
                try {
                    const QImage r = remover.removeBackground(img);
                    if (!r.isNull()) ++okCount;
                } catch (const std::exception& e) {
                    std::printf("  excecao paralela: %s\n", e.what());
                }
            });
        }
        for (auto& t : threads) t.join();
        CHECK(okCount.load() == 2,
              "duas inferencias em paralelo concluem apos cancelamento");
    } catch (const std::exception& e) {
        std::printf("FALHOU: excecao: %s\n", e.what());
        return 1;
    }

    if (failures == 0)
        std::printf("Todos os testes de cancelamento passaram.\n");
    return failures == 0 ? 0 : 1;
}
