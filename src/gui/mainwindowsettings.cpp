#include "mainwindow.h"

#include "batchtabcontroller.h"
#include "maskeditcanvas.h"

#include <QSplitter>
#include <QSettings>
#include <QSignalBlocker>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QColor>
#include <QVariant>
#include <QFileInfo>

// Implementacao de MainWindow::restoreSettings/saveSettings, extraida
// do mainwindow.cpp. Historico QSettings em ambos os sentidos;
// nenhuma logica nova e acrescentada aqui.

void MainWindow::restoreSettings()
{
    QSettings settings("aletheia", "aletheia");
    const QByteArray geometry =
        settings.value("ui/geometry").toByteArray();
    if (!geometry.isEmpty()) restoreGeometry(geometry);
    // Restaura os divisores (preview original/resultado e
    // workspace/inspector) para o utilizador nao ter de os redimensionar
    // em todas as sessoes.
    if (auto* ps = findChild<QSplitter*>("previewSplitter")) {
        const QByteArray st = settings.value("ui/previewSplitter").toByteArray();
        if (!st.isEmpty()) ps->restoreState(st);
    }
    if (auto* cs = findChild<QSplitter*>("contentSplitter")) {
        const QByteArray st = settings.value("ui/contentSplitter").toByteArray();
        if (!st.isEmpty()) cs->restoreState(st);
        // Estados guardados por versoes antigas podem pedir um painel
        // inspector fora dos limites atuais (260..520px) ou maior que a
        // janela visivel: limitar, mantendo o workspace com o resto.
        if (cs->count() >= 2) {
            // No construtor a largura ainda e 0: limitar so o painel;
            // o splitter renormaliza o workspace ao mostrar/redimensionar.
            QList<int> sizes = cs->sizes();
            sizes[1] = qBound(260, sizes.at(1), 520);
            cs->setSizes(sizes);
        }
    }

    batch_->folderEdit()->setText(settings.value("batch/inputDir").toString());
    {
        // Um valor guardado vazio nao pode apagar a pasta por omissao.
        const QString savedOutput =
            settings.value("batch/outputDir").toString();
        batch_->outputDirEdit()->setText(
            savedOutput.isEmpty() ? QStringLiteral("./_rembg")
                                   : savedOutput);
    }
    brushRadiusSpin_->setValue(
        settings.value("brush/radius", 10).toInt());
    {
        const QSignalBlocker blocker(brushModeCombo_);
        const int bm = settings.value("brush/mode", 0).toInt();
        if (bm >= 0 && bm < brushModeCombo_->count())
            brushModeCombo_->setCurrentIndex(bm);
        // O blocker impede o sinal: sincronizar o canvas manualmente,
        // senao a combo mostra um modo e o pincel usa o outro.
        maskEditCanvas_->setMode(bm == 1 ? MaskEditCanvas::Erase
                                         : MaskEditCanvas::Restore);
    }
    refineCheckBox_->setChecked(
        settings.value("options/refineEdges", false).toBool());
    noiseCheckBox_->setChecked(
        settings.value("options/cleanNoise", false).toBool());
    noiseThresholdSpin_->setValue(
        settings.value("options/noiseThreshold", kAlphaThreshold).toInt());
    edgeRefinementSpin_->setValue(
        settings.value("options/edgeRefinementIntensity", 50).toInt());
    stickerCheckBox_->setChecked(
        settings.value("options/sticker", false).toBool());
    stickerWidthSpin_->setValue(
        settings.value("options/stickerWidth", 6).toInt());
    {
        const QVariant stickerColor = settings.value("options/stickerColor");
        if (stickerColor.isValid()) {
            const QColor color = stickerColor.value<QColor>();
            if (color.isValid()) stickerColor_ = color;
        }
    }
    shadowCheckBox_->setChecked(
        settings.value("options/shadow", false).toBool());
    shadowBlurSpin_->setValue(
        settings.value("options/shadowBlur", 10).toInt());
    shadowOffsetXSpin_->setValue(
        settings.value("options/shadowOffsetX", 4).toInt());
    shadowOffsetYSpin_->setValue(
        settings.value("options/shadowOffsetY", 6).toInt());
    shadowOpacitySpin_->setValue(
        settings.value("options/shadowOpacity", 50).toInt());
    {
        const QSignalBlocker blocker(removalMethodCombo_);
        const int rm = settings.value("removal/method", 0).toInt();
        if (rm >= 0 && rm < removalMethodCombo_->count())
            removalMethodCombo_->setCurrentIndex(rm);
        // Idem: mostrar/esconder os paineis IA/Cor manualmente.
        removalMethodChanged(removalMethodCombo_->currentIndex());
    }
    {
        const QSignalBlocker blocker(presetCombo_);
        const int ps = settings.value("output/preset", 0).toInt();
        if (ps >= 0 && ps < presetCombo_->count())
            presetCombo_->setCurrentIndex(ps);
    }
    colorToleranceSpin_->setValue(
        settings.value("color/tolerance", 0).toInt());
    colorContiguousCheckBox_->setChecked(
        settings.value("color/contiguous", false).toBool());
    colorPixelArtCheckBox_->setChecked(
        settings.value("color/pixelArt", true).toBool());
    chromaDespillSpin_->setValue(
        settings.value("color/despill", 0).toInt());
    chromaFeatherSpin_->setValue(
        settings.value("color/feather", 0).toInt());
    {
        const QVariant keyVar = settings.value("color/keyColor");
        if (keyVar.isValid()) {
            const QColor c = keyVar.value<QColor>();
            if (c.isValid()) keyColor_ = c;
        }
    }
    {
        const QSignalBlocker blocker(saveFormatCombo_);
        const int fmt = settings.value("output/saveFormat", 0).toInt();
        if (fmt >= 0 && fmt < saveFormatCombo_->count())
            saveFormatCombo_->setCurrentIndex(fmt);
    }
    exportQualitySpin_->setValue(
        settings.value("output/quality", 90).toInt());
    pngCompressionSpin_->setValue(
        settings.value("output/pngCompression", 6).toInt());
    preserveMetadataCheckBox_->setChecked(
        settings.value("output/preserveMetadata", true).toBool());
    outputWidthSpin_->setValue(
        settings.value("output/width", 0).toInt());
    outputHeightSpin_->setValue(
        settings.value("output/height", 0).toInt());
    {
        const QSignalBlocker blocker(rotationCombo_);
        const int rotation = settings.value("output/rotation", 0).toInt();
        const int index = rotationCombo_->findData(rotation);
        if (index >= 0) rotationCombo_->setCurrentIndex(index);
    }
    if (flipHCheckBox_)
        flipHCheckBox_->setChecked(settings.value("output/flipH", false).toBool());
    if (flipVCheckBox_)
        flipVCheckBox_->setChecked(settings.value("output/flipV", false).toBool());

    // Lista de ficheiros recentes (menu Ficheiro > Abrir recente).
    recentFiles_.reload();
    rebuildRecentMenu();

    const QVariant colorVar = settings.value("output/customColor");
    if (colorVar.isValid()) {
        const QColor color = colorVar.value<QColor>();
        if (color.isValid()) {
            customBgColor_ = color;
            bgColorCombo_->setItemData(3, QVariant::fromValue(color));
            bgColorCombo_->setItemText(3, color.name());
        }
    }
    // Restaura fundo personalizado (imagem), se ainda existir.
    const QString customBgImage =
        settings.value("output/customBgImage").toString();
    if (!customBgImage.isEmpty() && QFileInfo(customBgImage).isFile()) {
        customBgImagePath_ = customBgImage;
        bgColorCombo_->setItemText(5, QFileInfo(customBgImage).fileName());
    }
    {
        // Sem o QSignalBlocker, o indice 3 dispararia o dialogo de cor.
        const QSignalBlocker blocker(bgColorCombo_);
        const int idx =
            settings.value("output/bgIndex", 0).toInt();
        if (idx >= 0 && idx < bgColorCombo_->count())
            bgColorCombo_->setCurrentIndex(idx);
    }
}

void MainWindow::saveSettings()
{
    QSettings settings("aletheia", "aletheia");
    settings.setValue("ui/geometry", saveGeometry());
    if (auto* ps = findChild<QSplitter*>("previewSplitter"))
        settings.setValue("ui/previewSplitter", ps->saveState());
    if (auto* cs = findChild<QSplitter*>("contentSplitter"))
        settings.setValue("ui/contentSplitter", cs->saveState());
    settings.setValue("batch/inputDir", batch_->folderEdit()->text());
    settings.setValue("batch/outputDir", batch_->outputDirEdit()->text());
    settings.setValue("brush/radius", brushRadiusSpin_->value());
    settings.setValue("brush/mode", brushModeCombo_->currentIndex());
    settings.setValue("options/refineEdges",
                      refineCheckBox_->isChecked());
    settings.setValue("options/cleanNoise",
                      noiseCheckBox_->isChecked());
    settings.setValue("options/noiseThreshold",
                      noiseThresholdSpin_->value());
    settings.setValue("options/edgeRefinementIntensity",
                      edgeRefinementSpin_->value());
    settings.setValue("options/sticker", stickerCheckBox_->isChecked());
    settings.setValue("options/stickerWidth", stickerWidthSpin_->value());
    settings.setValue("options/stickerColor", stickerColor_);
    settings.setValue("options/shadow", shadowCheckBox_->isChecked());
    settings.setValue("options/shadowBlur", shadowBlurSpin_->value());
    settings.setValue("options/shadowOffsetX", shadowOffsetXSpin_->value());
    settings.setValue("options/shadowOffsetY", shadowOffsetYSpin_->value());
    settings.setValue("options/shadowOpacity", shadowOpacitySpin_->value());
    settings.setValue("removal/method", removalMethodCombo_->currentIndex());
    settings.setValue("output/preset", presetCombo_->currentIndex());
    settings.setValue("color/tolerance", colorToleranceSpin_->value());
    settings.setValue("color/contiguous", colorContiguousCheckBox_->isChecked());
    settings.setValue("color/pixelArt", colorPixelArtCheckBox_->isChecked());
    settings.setValue("color/despill", chromaDespillSpin_->value());
    settings.setValue("color/feather", chromaFeatherSpin_->value());
    settings.setValue("color/keyColor", keyColor_);
    settings.setValue("output/bgIndex", bgColorCombo_->currentIndex());
    settings.setValue("output/customColor", customBgColor_);
    // Fundo personalizado (imagem) escolhido pelo utilizador.
    settings.setValue("output/customBgImage", customBgImagePath_);
    settings.setValue("output/saveFormat",
                     saveFormatCombo_->currentIndex());
    settings.setValue("output/quality", exportQualitySpin_->value());
    settings.setValue("output/pngCompression", pngCompressionSpin_->value());
    // C10: persistência verificada (antes output/preserveMetadata só era lido).
    settings.setValue("output/preserveMetadata",
                     preserveMetadataCheckBox_->isChecked());
    settings.setValue("output/width", outputWidthSpin_->value());
    settings.setValue("output/height", outputHeightSpin_->value());
    settings.setValue("output/rotation", rotationCombo_->currentData().toInt());
    if (flipHCheckBox_)
        settings.setValue("output/flipH", flipHCheckBox_->isChecked());
    if (flipVCheckBox_)
        settings.setValue("output/flipV", flipVCheckBox_->isChecked());
    if (!modelPathEdit_->text().isEmpty())
        settings.setValue("model/path", modelPathEdit_->text());
}

