#include "modelmanager.h"
#include "i18n.h"
#include "modelpathresolver.h"
#include "modelvalidator.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProgressBar>
#include <QPushButton>
#include <QStorageInfo>
#include <QStringList>
#include <QTreeWidgetItem>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

namespace {

QString formatSize(qint64 bytes)
{
    if (bytes >= 1024 * 1024)
        return QString::number(bytes / (1024.0 * 1024.0), 'f', 0) + " MB";
    if (bytes >= 1024)
        return QString::number(bytes / 1024.0, 'f', 0) + " kB";
    return QString::number(bytes) + " B";
}

QString modelStateText(ModelFileState state)
{
    switch (state) {
    case ModelFileState::Installed:
        return TR("Installed ✓");
    case ModelFileState::Incomplete:
        return TR("Incomplete");
    case ModelFileState::Corrupt:
        return TR("Corrupt");
    case ModelFileState::Missing:
        break;
    }
    return TR("Available");
}

} // namespace

ModelManagerWidget::ModelManagerWidget(QWidget* parent)
    : QWidget(parent),
      tree_(new QTreeWidget),
      detailLabel_(new QLabel),
      btnDownload_(new QPushButton(TR("Download"))),
      btnCancel_(new QPushButton(TR("Cancel"))),
      btnDelete_(new QPushButton(TR("Delete from disk"))),
      progress_(new QProgressBar),
      statusLabel_(new QLabel(TR("Models are stored in: ")
          + ModelPathResolver::userModelsDir())),
      nam_(new QNetworkAccessManager(this))
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(10);

    auto* title = new QLabel(TR("Model catalog"));
    title->setObjectName("inspectorTitle");
    layout->addWidget(title);

    auto* hint = new QLabel(TR("Larger models produce better cutouts (especially hair and fine edges), but take longer to process. Choose, download and the model becomes available in the Editor tab and in the CLI. All over HTTPS, with integrity checks when available."));
    hint->setObjectName("inspectorHint");
    hint->setWordWrap(true);
    layout->addWidget(hint);

    tree_->setObjectName("modelCatalog");
    tree_->setRootIsDecorated(false);
    tree_->setAlternatingRowColors(true);
    tree_->setSelectionMode(QAbstractItemView::SingleSelection);
    tree_->setColumnCount(4);
    tree_->setHeaderLabels({TR("Model"),
                            TR("Use case"),
                            TR("Size"),
                            TR("Status")});
    tree_->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    tree_->header()->setSectionResizeMode(1, QHeaderView::Stretch);
    tree_->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    tree_->header()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    layout->addWidget(tree_, 1);

    detailLabel_->setObjectName("modelDetail");
    detailLabel_->setWordWrap(true);
    layout->addWidget(detailLabel_);

    btnDownload_->setObjectName("downloadModel");
    btnCancel_->setObjectName("cancelDownload");
    btnDelete_->setObjectName("deleteModel");
    progress_->setObjectName("modelDownloadProgress");
    auto* buttons = new QHBoxLayout;
    buttons->addWidget(btnDownload_);
    buttons->addWidget(btnCancel_);
    buttons->addWidget(btnRefresh_ = new QPushButton(
        TR("Refresh")));
    btnRefresh_->setObjectName("refreshModels");
    buttons->addStretch();
    buttons->addWidget(btnDelete_);
    layout->addLayout(buttons);

    progress_->setRange(0, 100);
    progress_->setValue(0);
    progress_->setVisible(false);
    layout->addWidget(progress_);

    statusLabel_->setObjectName("inspectorHint");
    statusLabel_->setWordWrap(true);
    layout->addWidget(statusLabel_);

    connect(tree_, &QTreeWidget::itemSelectionChanged,
            this,  [this]() {
        const CatalogEntry e = selectedEntry();
        // Orientacao da escolha: caso de uso em primeiro, descricao
        // completa a seguir.
        QString detail;
        if (!e.useCase.isEmpty()) detail = e.useCase + "\n";
        detail += e.description;
        detailLabel_->setText(detail.trimmed());
        updateButtonsState();
    });
    connect(btnDownload_, &QPushButton::clicked,
            this,         &ModelManagerWidget::downloadSelected);
    connect(btnCancel_,   &QPushButton::clicked,
            this,         &ModelManagerWidget::cancelDownload);
    connect(btnDelete_,   &QPushButton::clicked,
            this,         &ModelManagerWidget::deleteSelected);
    connect(btnRefresh_,  &QPushButton::clicked,
            this,         &ModelManagerWidget::refreshList);
    connect(&validationWatcher_,
            &QFutureWatcher<ModelFileValidation>::finished,
            this, &ModelManagerWidget::onValidationFinished);

    refreshList();
    setDownloading(false);
}

QList<ModelManagerWidget::CatalogEntry>
ModelManagerWidget::catalog()
{
    static const QString base =
        "https://github.com/danielgatis/rembg/releases/download/v0.0.0";

    return {
        // Todos os modelos do catalogo tem tamanho e SHA256 verificados
        // no download (o U2-Netp e o modelo leve recomendado).
        { "u2netp.onnx",
          TR("U²-Netp — fast"),
          TR("Lightweight model (~4.6 MB), ideal for testing and weaker machines. It is the program's default model."),
          4574861, base + "/u2netp.onnx",
          "309c8469258dda742793dce0ebea8e6dd393174f89934733ecc8b14c76f4ddd8",
          TR("Quick tests, weaker machines"), true },
        { "silueta.onnx",
          TR("Silueta — balanced"),
          TR("Compressed U²-Net (~43 MB): quality close to the full model with a 4x smaller download."),
          44173029, base + "/silueta.onnx",
          "75da6c8d2f8096ec743d071951be73b4a8bc7b3e51d9a6625d63644f90ffeedb",
          TR("Balanced quality and size"), false },
        { "u2net.onnx",
          TR("U²-Net — maximum quality"),
          TR("Full model (~176 MB). Best general segmentation; slower on CPU."),
          175997641, base + "/u2net.onnx", "8d10d2f3bb75ae3b6d527c77944fc5e7dcd94b29809d47a739a7a728a912b491",
          TR("Best general quality"), false },
        { "u2net_human_seg.onnx",
          TR("U²-Net Human Seg — people"),
          TR("Specialized in people (~176 MB): portraits, group photos and footage with humans."),
          175997641, base + "/u2net_human_seg.onnx", "01eb6a29a5c4d8edb30b56adad9bb3a2a0535338e480724a213e0acfd2d1c73c",
          TR("People and portraits"), false },
        { "isnet-general-use.onnx",
          TR("ISNet General Use — better edges"),
          TR("ISNet generation (~178 MB), typically with cleaner edges and less residue than U²-Net."),
          178648008, base + "/isnet-general-use.onnx", "60920e99c45464f2ba57bee2ad08c919a52bbf852739e96947fbb4358c0d964a",
          TR("Cleaner edges, general use"), false },
        { "isnet-anime.onnx",
          TR("ISNet Anime — illustration"),
          TR("Optimized for anime/illustration (~176 MB): keeps lines and flat areas intact."),
          176069933, base + "/isnet-anime.onnx", "f15622d853e8260172812b657053460e20806f04b9e05147d49af7bed31a6e99",
          TR("Anime and illustrations"), false },
        { "bria-rmbg-1.4.onnx",
          TR("BRIA RMBG-1.4 — high definition"),
          TR("Modern model from BRIA AI (~176 MB): excellent precision in hair, pets and fine studio cutouts."),
          176153355,
          "https://huggingface.co/briaai/RMBG-1.4/resolve/main/onnx/model.onnx",
          "8cafcf770b06757c4eaced21b1a88e57fd2b66de01b8045f35f01535ba742e0f",
          TR("Hair, pets, studio cutouts"), false },
        { "bria-rmbg-2.0.onnx",
          TR("BRIA RMBG-2.0 — maximum precision"),
          TR("Latest version from BRIA AI (~977 MB): professional-grade segmentation with highest accuracy on complex details."),
          1024331469,
          base + "/bria-rmbg-2.0.onnx",
          "5b486f08200f513f460da46dd701db5fbb47d79b4be4b708a19444bcd4e79958",
          TR("Highest precision (very large)"), false },
        { "birefnet-general.onnx",
          TR("BiRefNet — state of the art"),
          TR("Bilateral Reference Network (~928 MB): maximum fidelity and microscopic detail on edges."),
          972666916,
          base + "/BiRefNet-general-epoch_244.onnx",
          "58f621f00f5d756097615970a88a791584600dcf7c45b18a0a6267535a1ebd3c",
          TR("Maximum edge fidelity (very large)"), false },
    };
}

ModelManagerWidget::CatalogEntry
ModelManagerWidget::selectedEntry() const
{
    const QList<QTreeWidgetItem*> sel = tree_->selectedItems();
    if (sel.isEmpty()) return CatalogEntry();
    const int idx = tree_->indexOfTopLevelItem(sel.first());
    const QList<CatalogEntry> entries = catalog();
    if (idx < 0 || idx >= entries.size()) return CatalogEntry();
    return entries[idx];
}

void ModelManagerWidget::refreshList()
{
    const CatalogEntry selected = selectedEntry();
    const QString selectedFile = selected.fileName;

    // A fila e reconstruida; a verificacao em curso (se houver)
    // termina e so atualiza a linha se o caminho ainda for o mesmo.
    validationQueue_.clear();

    tree_->clear();
    const QList<CatalogEntry> entries = catalog();
    for (const CatalogEntry& e : entries) {
        auto* item = new QTreeWidgetItem(tree_);
        // A recomendacao e sempre texto (nunca so cor/icone).
        item->setText(0, e.recommended
            ? e.title + QStringLiteral("  ★ ") + TR("Recommended")
            : e.title);
        item->setText(1, e.useCase);
        item->setText(2, formatSize(e.sizeBytes));
        const QString installedPath =
            ModelPathResolver::findUserModel(e.fileName);

        // Verificacao rapida (tamanho) para a lista abrir sem
        // bloquear: o SHA256 de modelos de ~178 MB corre depois,
        // em segundo plano. Ate la terminar, o estado diz "Verifying…"
        // e NUNCA "verificado".
        const ModelFileValidation quick = validateModelFile(
            installedPath, e.sizeBytes, QString());
        const bool willVerify = quick.state == ModelFileState::Installed
            && !e.sha256Hex.isEmpty();
        item->setText(3, willVerify ? TR("Verifying…")
                                    : modelStateText(quick.state));

        QString tip = e.description + "\n"
            + (installedPath.isEmpty() ? e.fileName : installedPath);
        if (quick.state == ModelFileState::Incomplete) {
            tip += "\n" + TR("Size: %1 of %2")
                       .arg(formatSize(quick.actualSize),
                            formatSize(e.sizeBytes));
        } else if (quick.state == ModelFileState::Corrupt) {
            tip += "\n" + TR("Unexpected size: %1 (expected %2)")
                       .arg(formatSize(quick.actualSize),
                            formatSize(e.sizeBytes));
        } else if (quick.state == ModelFileState::Installed
                   && !e.sha256Hex.isEmpty()) {
            tip += "\n" + TR("Verifying integrity (SHA256)…");
        }
        item->setToolTip(0, tip);
        item->setToolTip(3, tip);

        item->setData(0, Qt::UserRole, e.fileName);
        item->setData(0, Qt::UserRole + 1, installedPath);
        item->setData(0, Qt::UserRole + 2, e.sizeBytes);

        if (quick.state == ModelFileState::Installed
            && !e.sha256Hex.isEmpty()) {
            const bool alreadyRunning =
                validationRunning_
                && currentValidation_.path == installedPath
                && currentValidation_.expectedSize == e.sizeBytes;
            if (!alreadyRunning) {
                ValidationJob job;
                job.fileName = e.fileName;
                job.path = installedPath;
                job.expectedSize = e.sizeBytes;
                job.sha256Hex = e.sha256Hex;
                const QFileInfo info(installedPath);
                job.fileSize = info.size();
                job.lastModifiedMs =
                    info.lastModified().toMSecsSinceEpoch();
                validationQueue_.append(job);
            }
        }
    }

    // Repõe a seleção anterior, se possível.
    for (int i = 0; i < tree_->topLevelItemCount(); ++i) {
        if (tree_->topLevelItem(i)->data(0, Qt::UserRole).toString()
                == selectedFile) {
            tree_->setCurrentItem(tree_->topLevelItem(i));
            break;
        }
    }
    updateButtonsState();
    startNextValidation();
}

void ModelManagerWidget::updateButtonsState()
{
    const bool hasSelection = !tree_->selectedItems().isEmpty();
    btnDownload_->setEnabled(hasSelection && !reply_);
    btnDelete_->setEnabled(hasSelection && !reply_);
    btnCancel_->setEnabled(reply_ != nullptr);
}

void ModelManagerWidget::startNextValidation()
{
    if (validationRunning_ || validationQueue_.isEmpty()) return;

    currentValidation_ = validationQueue_.takeFirst();
    validationRunning_ = true;
    const ValidationJob job = currentValidation_;
    validationWatcher_.setFuture(QtConcurrent::run([job]() {
        return validateModelFile(job.path, job.expectedSize,
                                 job.sha256Hex);
    }));
}

void ModelManagerWidget::onValidationFinished()
{
    validationRunning_ = false;
    ModelFileValidation validation = validationWatcher_.result();

    // O ficheiro pode ter sido apagado ou substituido enquanto o
    // hash corria. Comparar tamanho E mtime evita aplicar um hash
    // antigo a um ficheiro novo do mesmo tamanho; nesse caso o
    // estado atual (so tamanho) manda.
    const QFileInfo info(currentValidation_.path);
    const bool unchanged = info.exists()
        && info.size() == currentValidation_.fileSize
        && info.lastModified().toMSecsSinceEpoch()
               == currentValidation_.lastModifiedMs;
    const ModelFileValidation current = validateModelFile(
        currentValidation_.path, currentValidation_.expectedSize,
        QString());
    if (!unchanged || current.state != ModelFileState::Installed)
        validation = current;

    updateRowStatus(currentValidation_, validation);
    startNextValidation();
}

void ModelManagerWidget::updateRowStatus(
    const ValidationJob& job,
    const ModelFileValidation& validation)
{
    for (int i = 0; i < tree_->topLevelItemCount(); ++i) {
        QTreeWidgetItem* item = tree_->topLevelItem(i);
        if (item->data(0, Qt::UserRole).toString() != job.fileName)
            continue;

        // A lista pode ter sido reconstruida com outro caminho (ex.:
        // modelo canonico criado entretanto); o resultado antigo nao
        // se aplica a esse caminho.
        if (item->data(0, Qt::UserRole + 1).toString() != job.path)
            return;

        item->setText(3, validation.state == ModelFileState::Installed
            ? (job.sha256Hex.isEmpty() ? TR("Installed ✓")
                                       : TR("Verified ✓"))
            : modelStateText(validation.state));
        QString tip;
        switch (validation.state) {
        case ModelFileState::Installed:
            tip = job.sha256Hex.isEmpty()
                ? TR("Installed.")
                : TR("Integrity verified (SHA256).");
            break;
        case ModelFileState::Incomplete:
            tip = TR("Incomplete file: %1 of %2.")
                      .arg(formatSize(validation.actualSize),
                           formatSize(job.expectedSize));
            break;
        case ModelFileState::Corrupt:
            tip = TR("Corrupt file: SHA256 or size does not match the expected value. Download it again.");
            break;
        case ModelFileState::Missing:
            tip = TR("Model not installed.");
            break;
        }
        item->setToolTip(3, tip);
        return;
    }
}

void ModelManagerWidget::setDownloading(bool downloading)
{
    progress_->setVisible(downloading);
    tree_->setEnabled(!downloading);
    btnRefresh_->setEnabled(!downloading);
    updateButtonsState();
    if (!downloading && progress_->maximum() == 0)
        progress_->setRange(0, 100);
}

void ModelManagerWidget::downloadSelected()
{
    if (reply_) return;
    const CatalogEntry e = selectedEntry();
    if (e.fileName.isEmpty()) return;

    const QString modelsDir = ModelPathResolver::userModelsDir();
    QDir().mkpath(modelsDir);
    pendingFileName_ = e.fileName;
    pendingSha256Hex_ = e.sha256Hex;
    pendingSizeBytes_ = e.sizeBytes;

    const QString partPath = modelsDir + "/" + e.fileName + ".part";
    // Um .part maior que o esperado so pode estar corrompido: recomeca.
    qint64 existingBytes = QFileInfo(partPath).exists()
        ? QFileInfo(partPath).size() : 0;
    if (e.sizeBytes > 0 && existingBytes > e.sizeBytes) {
        QFile::remove(partPath);
        existingBytes = 0;
    }

    // Espaco livre antes de comecar (modelos chegam a ~1 GB).
    if (e.sizeBytes > 0) {
        const QStorageInfo storage(modelsDir);
        if (storage.isValid() && storage.isReady()) {
            const qint64 remaining = qMax<qint64>(
                0, e.sizeBytes - existingBytes);
            const qint64 reserve = 16LL * 1024 * 1024;
            if (storage.bytesAvailable() < remaining + reserve) {
                statusLabel_->setText(
                    TR("Error: not enough free disk space (%1 needed, %2 available).")
                        .arg(formatSize(remaining + reserve),
                             formatSize(storage.bytesAvailable())));
                return;
            }
        }
    }

    writeFailed_ = false;
    resuming_ = existingBytes > 0
        && (e.sizeBytes <= 0 || existingBytes < e.sizeBytes);
    responseChecked_ = false;
    resumeOffset_ = resuming_ ? existingBytes : 0;
    activeOffset_ = 0;

    outFile_.setFileName(partPath);
    const QIODevice::OpenMode mode = resuming_
        ? (QIODevice::WriteOnly | QIODevice::Append)
        : (QIODevice::WriteOnly | QIODevice::Truncate);
    if (!outFile_.open(mode)) {
        statusLabel_->setText(
            TR("Error: could not write to ") + modelsDir);
        return;
    }

    hasher_.reset(e.sha256Hex.isEmpty() ? nullptr
        : new QCryptographicHash(QCryptographicHash::Sha256));
    if (resuming_ && hasher_) {
        // Alimenta o hash com os bytes ja no disco para que o SHA256
        // final cubra o ficheiro completo e nao apenas o resto.
        QFile existing(partPath);
        if (!existing.open(QIODevice::ReadOnly)
            || !hasher_->addData(&existing)) {
            // Nao foi possivel reler o .part: recomeca do zero.
            outFile_.close();
            QFile::remove(partPath);
            resuming_ = false;
            resumeOffset_ = 0;
            if (!outFile_.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                statusLabel_->setText(
                    TR("Error: could not write to ") + modelsDir);
                return;
            }
            hasher_.reset(new QCryptographicHash(
                QCryptographicHash::Sha256));
        }
    }

    QNetworkRequest request(QUrl(e.url));
    request.setTransferTimeout(30000);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::NoLessSafeRedirectPolicy);
    if (resuming_) {
        request.setRawHeader(
            "Range", QByteArray("bytes=")
                + QByteArray::number(resumeOffset_) + "-");
    }
    reply_ = nam_->get(request);
    connect(reply_, &QNetworkReply::downloadProgress,
            this,   &ModelManagerWidget::onDownloadProgress);
    connect(reply_, &QNetworkReply::readyRead,
            this,   &ModelManagerWidget::onReadyRead);
    connect(reply_, &QNetworkReply::finished,
            this,   &ModelManagerWidget::onDownloadFinished);

    progress_->setRange(0, 100);
    progress_->setValue(0);
    statusLabel_->setText(
        (resuming_ ? TR("Resuming download… ") : TR("Downloading "))
        + e.title + QStringLiteral("…"));
    setDownloading(true);
}

void ModelManagerWidget::onDownloadProgress(
    qint64 received, qint64 total)
{
    const qint64 shownReceived = activeOffset_ + received;
    const qint64 shownTotal = pendingSizeBytes_ > 0
        ? pendingSizeBytes_
        : (total > 0 ? activeOffset_ + total : 0);
    if (shownTotal > 0) {
        progress_->setRange(0, 100);
        const int percent = static_cast<int>(qBound<qint64>(
            0LL, shownReceived * 100 / shownTotal, 100LL));
        progress_->setValue(percent);
        statusLabel_->setText(QString(TR("Downloading… %1 / %2 (%3%)"))
            .arg(formatSize(shownReceived), formatSize(shownTotal))
            .arg(percent));
    } else {
        progress_->setRange(0, 0);
        statusLabel_->setText(TR("Downloading… ")
            + formatSize(shownReceived));
    }
}

void ModelManagerWidget::onReadyRead()
{
    if (!reply_) return;
    if (!responseChecked_) {
        responseChecked_ = true;
        const int status = reply_->attribute(
            QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (resuming_ && status == 206) {
            // Servidor aceitou o Range: mantem o .part e continua no fim.
            activeOffset_ = resumeOffset_;
        } else if (resuming_ && status >= 400) {
            // Resposta HTTP de erro (ex.: 416 Range invalido): nao tocar
            // no .part nem escrever o corpo do erro; onDownloadFinished
            // trata o erro.
            return;
        } else if (resuming_) {
            // O servidor ignorou o Range (200) ou nao usa HTTP:
            // recomeca do zero para nao concatenar o ficheiro inteiro
            // depois do parcial.
            outFile_.close();
            if (!outFile_.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                writeFailed_ = true;
                statusLabel_->setText(
                    TR("Error: could not write to ") + outFile_.fileName());
                reply_->abort();
                return;
            }
            hasher_.reset(pendingSha256Hex_.isEmpty() ? nullptr
                : new QCryptographicHash(QCryptographicHash::Sha256));
            resuming_ = false;
            resumeOffset_ = 0;
            activeOffset_ = 0;
        }
    }
    const QByteArray data = reply_->readAll();
    if (writeFailed_ || data.isEmpty()) return;
    const qint64 written = outFile_.write(data);
    if (written != data.size()) {
        // Disco cheio ou sem permissao de escrita: aborta o download e
        // reporta como erro de escrita (nao como hash invalido).
        writeFailed_ = true;
        statusLabel_->setText(
            TR("Error: could not write to ")
            + outFile_.fileName()
            + TR(" — disk full or permission denied."));
        reply_->abort();
        return;
    }
    if (hasher_) hasher_->addData(data);
}

void ModelManagerWidget::onDownloadFinished()
{
    if (!reply_) return;
    outFile_.close();
    const bool failedWrites = writeFailed_;
    writeFailed_ = false;
    resuming_ = false;
    responseChecked_ = false;
    resumeOffset_ = 0;
    activeOffset_ = 0;

    const QNetworkReply::NetworkError err = reply_->error();
    const QString errorString = reply_->errorString();
    const int httpStatus = reply_->attribute(
        QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray actualHash;
    if (hasher_) actualHash = hasher_->result().toHex();
    const QString fileName = pendingFileName_;
    const QString expectedHash = pendingSha256Hex_;

    reply_->deleteLater();
    reply_ = nullptr;
    hasher_.reset();
    setDownloading(false);

    const QString partPath = ModelPathResolver::userModelsDir()
        + "/" + fileName + ".part";
    const QString finalPath = ModelPathResolver::userModelsDir()
        + "/" + fileName;

    if (err != QNetworkReply::NoError || failedWrites) {
        // Falha de escrita (disco cheio/permissao) e Range invalido nao
        // tem o que retomar. Rede/cancelamento mantem o .part para o
        // proximo clique retomar.
        if (failedWrites || httpStatus == 416) QFile::remove(partPath);
        statusLabel_->setText(
            failedWrites
                ? TR("Error: could not write to ") + partPath
                : (err == QNetworkReply::OperationCanceledError
                    ? TR("Download cancelled.")
                    : TR("Download error: ") + errorString));
        refreshList();
        return;
    }

    if (!expectedHash.isEmpty() && actualHash != expectedHash.toLatin1()) {
        QFile::remove(partPath);
        statusLabel_->setText(
            TR("Error: SHA256 verification failed (file corrupted or tampered with on the server). Download rejected and deleted."));
        refreshList();
        return;
    }

    // Todos os modelos do catalogo tem SHA256 publicado: para alem do
    // tamanho, a integridade e verificada criptograficamente.
    const qint64 actualSize = QFileInfo(partPath).size();
    if (pendingSizeBytes_ > 0 && actualSize != pendingSizeBytes_) {
        QFile::remove(partPath);
        statusLabel_->setText(
            TR("Error: unexpected size (%1 bytes, expected %2). Download rejected and deleted.")
                .arg(actualSize).arg(pendingSizeBytes_));
        refreshList();
        return;
    }

    // Nao apagar o modelo antigo antes de o novo estar no lugar: se
    // o rename falhar, o utilizador ficaria sem nenhuma versao.
    const QString backupPath = finalPath + ".old";
    QFile::remove(backupPath);
    const bool hadOld = QFile::exists(finalPath);
    if (hadOld && !QFile::rename(finalPath, backupPath)) {
        QFile::remove(partPath);
        statusLabel_->setText(
            TR("Error: could not replace the existing model."));
        refreshList();
        return;
    }

    if (QFile::rename(partPath, finalPath)) {
        if (hadOld) QFile::remove(backupPath);
        statusLabel_->setText(TR("Model installed: ")
                              + finalPath);
        refreshList();
        emit modelsChanged(fileName);
    } else {
        // Restaurar a versao anterior, se existia.
        if (hadOld) QFile::rename(backupPath, finalPath);
        statusLabel_->setText(
            TR("Error: could not finalize ") + finalPath);
        refreshList();
    }
}

void ModelManagerWidget::cancelDownload()
{
    if (reply_) reply_->abort();
}

void ModelManagerWidget::deleteSelected()
{
    const CatalogEntry e = selectedEntry();
    if (e.fileName.isEmpty()) return;

    const auto answer = QMessageBox::question(
        this, TR("Delete model"),
        TR("Delete \"%1\" from disk? This cannot be undone.")
            .arg(e.fileName),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) return;

    const QStringList paths =
        ModelPathResolver::findAllUserModels(e.fileName);
    if (paths.isEmpty()) {
        statusLabel_->setText(
            TR("Model not installed."));
        return;
    }

    QStringList removed;
    QStringList failed;
    for (const QString& path : paths) {
        if (QFile::remove(path))
            removed << path;
        else
            failed << path;
    }

    QString message;
    if (!removed.isEmpty()) {
        message = TR("Removed: ") + removed.join(", ");
    }
    if (!failed.isEmpty()) {
        if (!message.isEmpty()) message += "\n";
        message += TR("Could not remove: ") + failed.join(", ");
    }
    statusLabel_->setText(message);

    if (!removed.isEmpty()) {
        refreshList();
        emit modelsChanged(e.fileName);
    }
}
