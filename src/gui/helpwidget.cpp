#include "helpwidget.h"
#include "apptheme.h"
#include "i18n.h"
#include <QApplication>
#include <QPalette>
#include <QResizeEvent>
#include <QScrollBar>
#include <QStringList>

namespace {

// Mistura a cor a em direcao a b no fator t (0..1).
QString blend(const QColor& a, const QColor& b, float t)
{
    const QColor c(
        int(a.red()   * (1 - t) + b.red()   * t),
        int(a.green() * (1 - t) + b.green() * t),
        int(a.blue()  * (1 - t) + b.blue()  * t));
    return c.name();
}

} // namespace

HelpWidget::HelpWidget(QWidget* parent)
    : QTextBrowser(parent)
{
    setOpenExternalLinks(true);
    setObjectName("helpView");
    setFrameShape(QFrame::NoFrame);

    narrowLayout_ = width() < kNarrowThreshold;
    // Acompanha o tema escuro/claro em tempo real.
    rebuildHtml();
}

bool HelpWidget::event(QEvent* event)
{
    // ApplicationPaletteChange vai para a QApplication; o widget recebe
    // PaletteChange. StyleChange tambem: AppTheme::apply muda a stylesheet.
    if (event->type() == QEvent::ApplicationPaletteChange
        || event->type() == QEvent::PaletteChange
        || event->type() == QEvent::StyleChange) {
        rebuildHtml();
    }
    return QTextBrowser::event(event);
}

void HelpWidget::resizeEvent(QResizeEvent* event)
{
    QTextBrowser::resizeEvent(event);
    // Reconstruir so ao cruzar o limiar de 920px, nao em cada pixel.
    const bool narrow = width() < kNarrowThreshold;
    if (narrow != narrowLayout_) {
        narrowLayout_ = narrow;
        rebuildHtml();
    }
}

void HelpWidget::rebuildHtml()
{
#ifdef ALETHEIA_VERSION
    const QString version = ALETHEIA_VERSION;
#else
    const QString version = QStringLiteral("1.0.0");
#endif

    const QString repo =
        QStringLiteral("https://github.com/MarielCarlosFrias/aletheia");
    const QString issues = repo + QStringLiteral("/issues");
    const QString releases = repo + QStringLiteral("/releases");
    const QString profile =
        QStringLiteral("https://github.com/MarielCarlosFrias");

    // Cores derivadas dos tokens do tema ativo: a ajuda acompanha todos
    // os temas (claro, escuro, oceano, areia e alto contraste).
    const QPalette pal = palette();
    const QColor base = pal.color(QPalette::Base);
    const bool dark = base.lightness() < 128;
    const AppTheme::Palette theme = AppTheme::palette(AppTheme::isDark());
    const QString text = theme.text.name();
    const QString muted = theme.textMuted.name();
    const QString accent = theme.accent.name();
    // Links e rotulos pequenos precisam de mais contraste que a barra de
    // acento; no escuro usa-se o tom hover, mais claro.
    const QString link = dark ? theme.accentHover.name() : theme.accent.name();
    const QString warning = theme.warning.name();
    const QString baseColor = base.name();

    // O QTextBrowser usa QPalette::Base como fundo. Os cartoes ficam
    // ligeiramente acima desse fundo (nunca abaixo), para se lerem como
    // superficies e nao como buracos no tema escuro.
    const QString card = blend(base, dark ? QColor(255, 255, 255)
                                          : QColor(0, 0, 0),
                               dark ? 0.055f : 0.035f);
    const QString softAccent = blend(card, theme.accent, dark ? 0.18f : 0.10f);
    const QString softWarm = blend(card, theme.warning, dark ? 0.16f : 0.12f);
    const QString codeBg = blend(base, QColor(0, 0, 0), dark ? 0.16f : 0.045f);
    // Sobre os paineis tingidos o texto muted normal perde contraste;
    // aproxima-se do texto principal e dos titulos coloridos.
    const QString body = blend(theme.textMuted, theme.text, 0.15f);
    const QString tintBody = blend(theme.textMuted, theme.text, 0.35f);
    const QString titleOnTint = blend(link, theme.text, 0.30f);
    const QString warnOnTint = blend(warning, theme.text, 0.35f);

    // Abaixo de 920px tudo passa a uma coluna: sem larguras fixas por
    // celula e uma celula por linha.
    const bool narrow = narrowLayout_;
    const QString col2 = narrow ? QString() : QStringLiteral(" width=\"49%\"");
    const QString col3 = narrow ? QString() : QStringLiteral(" width=\"33%\"");
    const QString col3b = narrow ? QString() : QStringLiteral(" width=\"32%\"");

    // Separadores explicitos: cellspacing em tabelas width="100%" soma-se
    // a largura e cria scroll horizontal. Uma celula com o fundo da
    // pagina da o mesmo espacamento sem estourar o layout.
    const auto hgap = [&](const QString& width) {
        return QStringLiteral("<td width=\"%1\" bgcolor=\"%2\"></td>")
            .arg(width, baseColor);
    };
    const auto vgap = [&](int colspan, int px) {
        return QStringLiteral(
                   "<tr><td colspan=\"%1\" bgcolor=\"%2\" height=\"%3\""
                   " style=\"font-size:2px; line-height:2px;\"></td></tr>")
            .arg(colspan)
            .arg(baseColor)
            .arg(px);
    };

    // Espaco vertical deterministico (uma linha quase invisivel).
    const auto vspace = [](int px) {
        return QStringLiteral(
                   "<p style=\"margin:0; font-size:%1px; line-height:%1px;\">"
                   "&nbsp;</p>")
            .arg(px);
    };

    // Cabecalho de seccao: barra de acento a esquerda + titulo. Evita
    // regras horizontais de 1px, que o motor de rich text do Qt desenha
    // com a altura da linha e nao com a altura pedida.
    const auto sectionHead = [&](const QString& id, const QString& title) {
        return QString(
                   "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">"
                   "<tr>"
                   "<td width=\"4\" bgcolor=\"%1\"></td>"
                   "<td style=\"padding:1px 0 1px 10px;\">"
                   "<a name=\"%2\"></a>"
                   "<span style=\"font-size:17px; color:%3;\"><b>%4</b></span>"
                   "</td></tr></table>")
                   .arg(accent, id, text, title)
               + vspace(12);
    };

    // Cartao com duas colunas de conteudo (numero/icone + texto).
    const auto cardText = [&](const QString& bg, const QString& marker,
                              const QString& markerColor, const QString& title,
                              const QString& desc) {
        return QString(
                   "<td bgcolor=\"%1\" valign=\"top\" style=\"padding:14px 16px;\">"
                   "<table cellpadding=\"0\" cellspacing=\"0\"><tr>"
                   "<td width=\"30\" valign=\"top\">"
                   "<span style=\"font-size:18px; color:%2;\"><b>%3</b></span></td>"
                   "<td valign=\"top\">"
                   "<b style=\"font-size:14px; color:%4;\">%5</b><br>"
                   "<span style=\"color:%6;\">%7</span></td>"
                   "</tr></table></td>")
            .arg(bg, markerColor, marker, text, title, body, desc);
    };

    // Linha de atalhos: tecla + descricao. A tecla e um chip com largura
    // propria dentro da celula, para a coluna nao virar um bloco enorme.
    const QString keyCol = narrow ? QStringLiteral(" width=\"38%\"")
                                  : QStringLiteral(" width=\"18%\"");
    const auto shortcutRow = [&](const QString& key, const QString& desc) {
        return QString(
                   "<tr>"
                   "<td%1 align=\"right\" style=\"padding:6px 8px;\">"
                   "<table cellpadding=\"0\" cellspacing=\"0\" align=\"right\"><tr>"
                   "<td bgcolor=\"%2\" style=\"padding:5px 10px;\">"
                   "<span style=\"font-family:monospace; color:%3;\">"
                   "<b>%4</b></span></td></tr></table></td>"
                   "<td style=\"padding:6px 14px;\">"
                   "<span style=\"color:%5;\">%6</span></td>"
                   "</tr>")
            .arg(keyCol, codeBg, link, key, muted, desc);
    };

    // Cartao de pergunta frequente.
    const auto faqCard = [&](const QString& q, const QString& a) {
        return QString(
                   "<tr><td bgcolor=\"%1\" style=\"padding:13px 16px;\">"
                   "<b style=\"color:%2;\">%3</b><br>"
                   "<span style=\"color:%4;\">%5</span></td></tr>")
            .arg(card, text, q, body, a);
    };

    QString html;

    // ===== Cabecalho: identidade + privacidade =====
    {
        QString badge;
        if (!narrow) {
            badge = QString(
                        "<td align=\"right\" valign=\"middle\""
                        " style=\"padding:20px 20px 20px 0;\">"
                        "<table cellpadding=\"0\" cellspacing=\"0\"><tr>"
                        "<td bgcolor=\"%1\" style=\"padding:7px 12px;\">"
                        "<span style=\"font-size:11px; color:%2;\">"
                        "<b>%3</b></span></td></tr></table></td>")
                .arg(softAccent, titleOnTint, TR("100% local"));
        }
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\""
            " bgcolor=\"%1\"><tr>"
            "<td width=\"6\" bgcolor=\"%2\"></td>"
            "<td valign=\"middle\" style=\"padding:20px 22px;\">"
            "<span style=\"font-size:24px; color:%3;\"><b>Aletheia %4</b></span><br>"
            "<span style=\"font-size:12px; color:%5;\">%6 · %7</span>"
            "</td>%8</tr></table>")
            .arg(card, accent, text, version, body,
                 TR("Local background editor"),
                 TR("Offline image background removal."),
                 badge);
        html += QString(
            "<p style=\"margin:10px 4px 0 4px;\">"
            "<span style=\"font-size:12px; color:%1;\">%2</span></p>")
            .arg(muted,
                 TR("100% Local and Private — your images are processed on your computer and never uploaded. Ideal for personal photos, documents and sprites."));
    }

    // ===== Indice local: pills no largo, links inline no estreito =====
    {
        const QPair<QString, QString> index[] = {
            { QStringLiteral("quick-start"), TR("Quick start") },
            { QStringLiteral("removal-modes"), TR("Removal modes") },
            { QStringLiteral("refine-export"), TR("Refine & export") },
            { QStringLiteral("batch-models"), TR("Batch & models") },
            { QStringLiteral("shortcuts"), TR("Shortcuts") },
            { QStringLiteral("formats"), TR("Formats") },
            { QStringLiteral("faq"), TR("FAQ") },
        };
        html += QString(
            "<p style=\"margin:20px 0 7px 0; color:%1;\">"
            "<span style=\"font-size:12px;\"><b>%2</b></span></p>")
            .arg(muted, TR("On this page:"));
        if (narrow) {
            QStringList links;
            for (const auto& entry : index) {
                links << QString(
                             "<a href=\"#%1\" style=\"color:%2;"
                             " text-decoration:none;\"><b>%3</b></a>")
                             .arg(entry.first, link, entry.second);
            }
            html += QString(
                "<p style=\"margin:0;\"><span style=\"font-size:12px;\">%1"
                "</span></p>").arg(links.join(QStringLiteral("  ·  ")));
        } else {
            QString pills;
            for (int i = 0; i < 7; ++i) {
                if (i > 0) pills += hgap(QStringLiteral("6"));
                pills += QString(
                             "<td bgcolor=\"%1\" align=\"center\""
                             " style=\"padding:8px 4px;\">"
                             "<a href=\"#%2\" style=\"color:%3;"
                             " text-decoration:none;\"><b>%4</b></a></td>")
                             .arg(card, index[i].first, link, index[i].second);
            }
            html += QString(
                "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">"
                "<tr>%1</tr></table>").arg(pills);
        }
    }

    // ===== 4 passos =====
    html += vspace(20);
    html += sectionHead(QStringLiteral("quick-start"),
                        TR("Quick 4-Step Workflow"));
    {
        const QPair<QString, QString> steps[] = {
            { TR("Open or Paste"),
              TR("Drag an image, press <b>Ctrl+O</b> or paste with <b>Ctrl+V</b>.") },
            { TR("Choose the Mode"),
              TR("<b>AI</b> for photos; <b>Color (Chroma Key)</b> for Pixel Art. Press <b>Ctrl+D</b> to run.") },
            { TR("Touch Up & Effects"),
              TR("Brush (Restore/Erase), Auto-Crop, Sticker, Shadow. <b>Ctrl+Z</b> undoes.") },
            { TR("Save or Drag-Out"),
              TR("<b>Ctrl+S</b> saves, <b>Ctrl+C</b> copies, or drag the result to another app.") },
        };
        QString rows;
        for (int i = 0; i < 4; ++i) {
            if (i > 0) rows += vgap(1, 6);
            rows += QStringLiteral("<tr>")
                + cardText(card, QString::number(i + 1), accent,
                           steps[i].first, steps[i].second)
                + QStringLiteral("</tr>");
        }
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">%1"
            "</table>").arg(rows);
    }

    // ===== IA vs Chroma Key =====
    html += vspace(14);
    html += sectionHead(QStringLiteral("removal-modes"),
                        TR("Which Removal Mode to Choose?"));
    {
        const auto modeCell = [&](const QString& bg, const QString& titleColor,
                                  const QString& title, const QString& desc) {
            return QString(
                       "<td%1 valign=\"top\" bgcolor=\"%2\""
                       " style=\"padding:16px;\">"
                       "<b style=\"font-size:15px; color:%3;\">%4</b><br><br>"
                       "<span style=\"color:%5;\">%6</span></td>")
                .arg(col2, bg, titleColor, title, tintBody, desc);
        };
        const QString aiCard = modeCell(
            softAccent, titleOnTint, TR("AI Mode (Neural Network)"),
            TR("For real photos, products, people and pets. Analyzes complex shapes and hair. Extra models (BRIA RMBG, BiRefNet, ISNet) in the <b>Models</b> tab. GPU via CUDA/DirectML when available."));
        const QString chromaCard = modeCell(
            softWarm, warnOnTint, TR("Color Mode / Chroma Key (Pixel Art)"),
            TR("For <b>Pixel Art</b>, sprites (magenta #FF00FF background), flat-color logos. Auto-detects corner color (<b>Detect background</b>), 100% crisp edges, instant execution."));
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">%1"
            "</table>")
            .arg(narrow
                     ? QStringLiteral("<tr>%1</tr>%2<tr>%3</tr>")
                           .arg(aiCard, vgap(1, 10), chromaCard)
                     : QStringLiteral("<tr>%1%2%3</tr>")
                           .arg(aiCard, hgap(QStringLiteral("2%")), chromaCard));
    }

    // ===== Ferramentas: grelha de cartoes =====
    html += vspace(18);
    html += sectionHead(QStringLiteral("refine-export"),
                        TR("Tools & Features"));
    {
        const auto toolCell = [&](const QString& title, const QString& desc) {
            return QString(
                       "<td%1 valign=\"top\" bgcolor=\"%2\""
                       " style=\"padding:13px 16px;\">"
                       "<b style=\"font-size:14px; color:%3;\">%4</b><br>"
                       "<span style=\"color:%5;\">%6</span></td>")
                .arg(col2, card, text, title, body, desc);
        };
        const QPair<QString, QString> tools[] = {
            { TR("Auto-Crop"),
              TR("Crops empty transparent margins around the subject.") },
            { TR("Drag Result"),
              TR("Drag the PNG straight into Photoshop, Discord or folders.") },
            { TR("Compare Mode"),
              TR("Interactive before/after slider in real time.") },
            { TR("Sticker / Shadow"),
              TR("Adjustable sticker outline and drop shadow.") },
            { TR("Light/Dark Theme"),
              TR("Toggle in the header; preference is saved.") },
            { TR("View Mask"),
              TR("<b>Ctrl+M</b> shows only the alpha mask channel.") },
        };
        QString rows;
        for (int i = 0; i < 6; i += 2) {
            if (i > 0) rows += vgap(narrow ? 1 : 3, 8);
            const QString left = toolCell(tools[i].first, tools[i].second);
            const QString right = toolCell(tools[i + 1].first, tools[i + 1].second);
            if (narrow) {
                rows += QStringLiteral("<tr>%1</tr>%2<tr>%3</tr>")
                            .arg(left, vgap(1, 8), right);
            } else {
                rows += QStringLiteral("<tr>%1%2%3</tr>")
                            .arg(left, hgap(QStringLiteral("2%")), right);
            }
        }
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">%1"
            "</table>").arg(rows);
    }

    // ===== Atalhos completos =====
    html += vspace(18);
    html += sectionHead(QStringLiteral("shortcuts"),
                        TR("Keyboard Shortcuts (complete)"));
    {
        const QPair<QString, QString> rows[] = {
            { "Ctrl+O", TR("open image") },
            { "Ctrl+V", TR("paste from clipboard") },
            { "Ctrl+D", TR("remove background (AI or Color)") },
            { "Ctrl+S", TR("save result") },
            { "Ctrl+C", TR("copy result") },
            { "Ctrl+Shift+C", TR("copy (alternate)") },
            { "Ctrl+Z", TR("undo brush / removal") },
            { "Ctrl+Y", TR("redo") },
            { "Ctrl+Shift+Z", TR("redo (alternate)") },
            { "Ctrl+M", TR("toggle alpha mask view") },
            { "Ctrl + roda", TR("zoom at cursor") },
            { "Ctrl++ / Ctrl+-", TR("zoom in / out") },
            { "Ctrl+=", TR("zoom in") },
            { "Ctrl+1", TR("zoom actual pixels (1:1)") },
            { "Ctrl+0", TR("fit to workspace") },
            { "[ / ]", TR("brush smaller / larger") },
            { "F1", TR("open this Help tab") },
            { "Ctrl+Q", TR("quit") },
        };
        QString shortcuts;
        for (int i = 0; i < 18; ++i) {
            if (i > 0) shortcuts += vgap(2, 4);
            shortcuts += shortcutRow(rows[i].first, rows[i].second);
        }
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">%1"
            "</table>").arg(shortcuts);
    }

    // ===== Formatos suportados =====
    html += vspace(18);
    html += sectionHead(QStringLiteral("formats"), TR("Image Formats"));
    {
        const auto formatCell = [&](const QString& width,
                                    const QString& label,
                                    const QString& value,
                                    const QString& valueColor) {
            return QString(
                       "<td%1 valign=\"top\" bgcolor=\"%2\""
                       " style=\"padding:13px 16px;\">"
                       "<span style=\"font-size:11px; color:%3;\">"
                       "<b>%4</b></span><br>"
                       "<span style=\"color:%5;\">%6</span></td>")
                .arg(width, card, link, label, valueColor, value);
        };
        const QString input = formatCell(
            col3, TR("Input"), QStringLiteral("PNG, JPEG, BMP, TIFF, WebP"), text);
        const QString output = formatCell(
            col3b, TR("Output"), QStringLiteral("PNG, JPEG, WebP"), text);
        const QString extra = formatCell(
            col3b, TR("Extra (with plugin)"),
            QStringLiteral("HEIC, AVIF, JP2, JXL"), body);
        const QString formatRows = narrow
            ? QStringLiteral("<tr>%1</tr>%2<tr>%3</tr>%2<tr>%4</tr>")
                  .arg(input, vgap(1, 8), output, extra)
            : QStringLiteral("<tr>%1%2%3%4%5</tr>")
                  .arg(input, hgap(QStringLiteral("1%")), output,
                       hgap(QStringLiteral("1%")), extra);
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">%1"
            "</table>").arg(formatRows);
        html += QString(
            "<p style=\"margin:8px 2px 0 2px;\">"
            "<span style=\"color:%1; font-size:11px;\">%2</span></p>")
            .arg(muted,
                 TR("Extra formats require the <code>qt6-image-formats-plugins</code> package (Linux: <code>sudo apt install qt6-image-formats-plugins</code>)."));
    }

    // ===== Lote e CLI =====
    html += vspace(18);
    html += sectionHead(QStringLiteral("batch-models"),
                        TR("Batch Processing & CLI"));
    {
        const QString commands =
            QStringLiteral("aletheia_cli ~/imagens -o ~/saida<br>")
            + QStringLiteral("aletheia_cli ~/imagens -o ~/saida -f webp -j 4<br>")
            + QStringLiteral("aletheia_cli ~/imagens -o ~/saida --max-megapixels 100<br>")
            + QStringLiteral("aletheia_cli --help · aletheia_cli --version");
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\""
            " bgcolor=\"%1\"><tr><td style=\"padding:15px 18px;\">"
            "<span style=\"color:%2;\">%3</span>"
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\""
            " bgcolor=\"%4\"><tr><td style=\"padding:11px 13px;\">"
            "<span style=\"font-family:monospace; font-size:12px; color:%5;\">"
            "%6</span></td></tr></table>"
            "<p style=\"margin:10px 0 0 0;\">"
            "<span style=\"color:%2; font-size:11px;\"><i>%7</i></span><br>"
            "<span style=\"color:%2; font-size:11px;\">%8</span></p>"
            "</td></tr></table>")
            .arg(card, body,
                 TR("The <b>Batch</b> tab converts whole folders in the GUI. The CLI provides the same engine for scripts and servers. Ctrl+C stops the batch cleanly (already processed images are kept)."),
                 codeBg, text, commands,
                 TR("Tip: use -j N to process N images in parallel."),
                 TR("Maximum input image size in megapixels (0 = no limit)."));
    }

    // ===== FAQ =====
    html += vspace(18);
    html += sectionHead(QStringLiteral("faq"), TR("FAQ"));
    {
        const QPair<QString, QString> items[] = {
            { TR("Are the edges blurry?"),
              TR("Try a high-precision model in the Models tab (BRIA RMBG 2.0 or BiRefNet). For Pixel Art, always use Color/Chroma Key mode with 0% tolerance.") },
            { TR("Can I use a GPU?"),
              TR("Yes — if ONNX Runtime has CUDA/DirectML, the app uses it automatically. Force with <code>ALETHEIA_PROVIDER=cuda</code> (or dml/coreml/cpu).") },
            { TR("Where are downloaded models stored?"),
              TR("In <code>~/.local/share/aletheia/models</code> (Linux), <code>%APPDATA%\\aletheia\\models</code> (Windows) or Application Support (macOS). Auto-detected by both GUI and CLI.") },
            { TR("How to batch-process a folder?"),
              TR("Open the <b>Batch</b> tab, pick input/output folders, and process. Or use the CLI: <code>aletheia_cli input_folder -o output_folder -j 4</code>.") },
            { TR("Transparent background — can't detect color?"),
              TR("The <b>Detect background</b> button ignores transparent pixels and finds the dominant opaque color. If the image is 100% transparent, the default is magenta (#FF00FF).") },
        };
        QString rows;
        for (int i = 0; i < 5; ++i) {
            if (i > 0) rows += vgap(1, 6);
            rows += faqCard(items[i].first, items[i].second);
        }
        html += QString(
            "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">%1"
            "</table>").arg(rows);
    }

    // ===== Rodape: links do projeto =====
    {
        const auto footerLink = [&](const QString& url,
                                    const QString& label) {
            return QString(
                       "<td bgcolor=\"%1\" align=\"center\""
                       " style=\"padding:9px 13px;\">"
                       "<a href=\"%2\" style=\"color:%3; text-decoration:none;\">"
                       "<b>%4</b></a></td>")
                .arg(card, url, link, label);
        };
        const QString author = QString(
            "<span style=\"color:%1;\">%2 "
            "<a href=\"%3\" style=\"color:%1;\"><b>Mariel Carlos Frias</b></a></span>")
            .arg(muted, TR("by"), profile);
        html += vspace(18);
        const QString repoLink = footerLink(repo, TR("GitHub Repository"));
        const QString issuesLink = footerLink(issues, TR("Report an Issue"));
        const QString releasesLink = footerLink(releases, TR("Releases / What's New"));
        if (narrow) {
            html += QString(
                "<table cellpadding=\"0\" cellspacing=\"0\"><tr>"
                "%1%2%3%4%5</tr></table>"
                "<p style=\"margin:8px 2px 0 2px;\">%6</p>")
                .arg(repoLink, hgap(QStringLiteral("6")), issuesLink,
                     hgap(QStringLiteral("6")), releasesLink, author);
        } else {
            html += QString(
                "<table cellpadding=\"0\" cellspacing=\"0\"><tr>"
                "%1%2%3%4%5<td style=\"padding-left:8px;\">%6</td>"
                "</tr></table>")
                .arg(repoLink, hgap(QStringLiteral("8")), issuesLink,
                     hgap(QStringLiteral("8")), releasesLink, author);
        }
        html += QString(
            "<p style=\"margin:12px 2px 18px 2px;\">"
            "<span style=\"color:%1; font-size:11px;\">"
            "%2 <a href=\"https://github.com/danielgatis/rembg\""
            " style=\"color:%1;\">rembg</a> · ONNX Runtime · Qt 6 · Licença MIT"
            "</span></p>")
            .arg(muted,
                 TR("U²-Net / IS-Net / BiRefNet models · ONNX files by "));
    }

    // Conteudo com margem lateral no largo: a medida de leitura fica
    // confortavel em ecras grandes sem esticar os cartoes de bordo a bordo.
    QString content;
    if (narrow) {
        content = QStringLiteral(
                      "<div style=\"font-size:13px; color:%1;\">%2</div>")
                      .arg(text, html);
    } else {
        content = QStringLiteral(
                      "<table width=\"100%\" cellpadding=\"0\" cellspacing=\"0\">"
                      "<tr><td width=\"8%\"></td>"
                      "<td style=\"font-size:13px; color:%1;\">%2</td>"
                      "<td width=\"8%\"></td></tr></table>")
                      .arg(text, html);
    }

    // Preserva a posicao de scroll ao reconstruir (tema/resize).
    const int scrollPos = verticalScrollBar()->value();
    setHtml(content);
    verticalScrollBar()->setValue(scrollPos);
}
