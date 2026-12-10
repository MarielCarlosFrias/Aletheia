#ifndef I18N_H
#define I18N_H

#include <QLocale>
#include <QString>
#include <QtGlobal>

// Internacionalizacao com dicionarios JSON embutidos nos binarios.
// EN e a lingua de origem: as strings no codigo estao em ingles. As
// traducoes vivem em dicionarios em
//   :/i18n/aletheia_<codigo>.json            (recurso embutido) ou
//   <app>/translations/aletheia_<codigo>.json
// com pares {"texto em EN": "traducao"}. Sem dicionario (ou sem a chave),
// o texto cai para ingles: a interface nunca aparece com chaves cruas.
//
// O idioma ativo vem, nesta ordem, de
//   1. variavel de ambiente ALETHEIA_LANG=pt|en|es|fr|de|it
//      (BG_REMOVER_LANG ainda funciona por compatibilidade)
//   2. QSettings (seletor de idioma na interface)
//   3. localidade do sistema (portugues -> PT-BR; espanhol -> ES;
//      frances -> FR; alemao -> DE; italiano -> IT; senao EN)
namespace I18n {

enum class Lang { PtBr, En, Es, Fr, De, It };

// Codigo estavel usado em QSettings/ambiente ("pt", "en", "es", "fr", "de", "it").
QString code(Lang lang);

// Converte "pt", "pt_BR", "en-US", "es_ES", "fr_FR", "de_DE", "it_IT", ...
// no Lang correspondente.
// Idiomas desconhecidos caem para o fallback indicado.
Lang fromCode(const QString& code, Lang fallback = Lang::En);

Lang detectLang();

// O idioma e detetado uma unica vez (mudar de idioma exige reiniciar a
// interface, que avisa o utilizador), por isso nao ha leitura de
// QSettings em cada TR().
Lang lang();

// Nome do idioma na propria lingua (para o seletor): Portugues, English,
// Espanol, Francais, Deutsch, Italiano. Nao passa pelo tradutor de proposito.
QString nativeName(Lang lang);

// Verdadeiro se o idioma pode ser apresentado. EN esta sempre disponivel
// (e a lingua de origem); PT/ES/FR/DE/IT dependem do dicionario
// embutido ou instalado.
bool dictionaryAvailable(Lang lang);

// Traduz a string de origem (EN) para a lingua ativa.
QString tr(const char* en);

} // namespace I18n

// Atalho para os pontos de chamada.
#define TR(en) I18n::tr(en)

#endif
