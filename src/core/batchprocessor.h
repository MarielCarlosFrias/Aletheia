#ifndef BATCHPROCESSOR_H
#define BATCHPROCESSOR_H

#include <QString>
#include <QStringList>
#include <atomic>
#include <memory>
#include "processingoptions.h"

class BackgroundRemover;

class BatchProcessor {
public:
    struct Result {
        int total = 0;
        int ok = 0;
        int errors = 0;
        QStringList errorMessages;
        // Erro que impede o lote de continuar (entrada/saida invalida,
        // falha ao carregar o modelo). O CLI usa isto para o exit code.
        bool fatal = false;
        // Verdadeiro se o lote foi interrompido por pedido externo
        // (sinal SIGINT no CLI).
        bool cancelled = false;
    };

    explicit BatchProcessor(ProcessingOptions options);

    Result processDirectory(
        const QString& inputDir,
        const QString& outputDir);

    // Processa um ficheiro isolado. Em modo Chroma Key nao precisa de
    // modelo ONNX; caso contrario usa o mesmo motor e as mesmas opcoes
    // do processamento em lote.
    Result processFile(const QString& inputPath,
                       const QString& outputPath);

    // Pipeline de uma unica imagem, partilhado pelo CLI e pela aba Lote
    // da GUI: limite de dimensao, load com EXIF, remocao (IA ou cor),
    // efeitos/geometria e escrita atomica.
    // remover pode ser nullptr no modo Cor/Chroma Key. Devolve true em
    // sucesso; em falha preenche errorMessage com uma mensagem pronta a
    // mostrar (traduzida).
    static bool processImageFile(
        const QString& inputPath,
        const QString& outputPath,
        const ProcessingOptions& options,
        const std::shared_ptr<BackgroundRemover>& remover,
        QString* errorMessage = nullptr,
        const std::atomic<bool>* cancelFlag = nullptr);

    // Aponta para uma flag externa de cancelamento (ex.: handler de
    // SIGINT no CLI). O lote para no proximo indice livre e a inferencia
    // em curso e terminada via BackgroundRemover::requestCancel().
    void setCancelFlag(std::atomic<bool>* flag) { cancelFlag_ = flag; }

private:
    ProcessingOptions options_;
    std::atomic<bool>* cancelFlag_ = nullptr;
};

#endif
