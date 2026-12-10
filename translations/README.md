# Traduções (i18n)

O programa usa o macro `TR("texto em inglês")` (ver `src/core/i18n.h`): a
string no código é sempre a versão **inglesa**, a língua de origem. PT-BR, ES e FR
carregam dicionários JSON embutidos nos binários:

- `translations/aletheia_pt_BR.json` — PT-BR (`{"Save image": "Salvar imagem"}`)
- `translations/aletheia_es.json` — ES
- `translations/aletheia_fr.json` — FR

DE e IT ainda **não** têm dicionário: a infraestrutura (enum, `fromCode`,
`i18n_test_de`/`i18n_test_it`) já está no código, mas sem
`translations/aletheia_de.json` / `aletheia_it.json` esses testes ficam
marcados como *skipped* e o seletor de idioma não mostra DE/IT. Para ativá-los
basta adicionar os dicionários (ver "Adicionar um novo idioma" abaixo).

Chave não encontrada (ou dicionário em falta) cai para EN — nunca aparece
uma chave crua na interface. EN não precisa de dicionário.

Os ficheiros `.ts` nesta pasta são **gerados** a partir dos `TR()` do código
(para quem quiser o Qt Linguist) com **fonte em EN**:

```bash
# Extrair as strings TR() do código para .ts
python3 scripts/extract_tr.py

# Verificar no CI (ou antes de um commit) que os .ts estão em dia:
python3 scripts/extract_tr.py --check   # sai com erro se desatualizado

# Editar no Qt Linguist (opcional)
linguist translations/aletheia_*.ts

# Compilar para .qm durante o build (Ubuntu/Debian):
#   sudo apt install qt6-l10n-tools qt6-tools-dev qt6-tools-dev-tools
cmake -S . -B build -DALETHEIA_BUILD_TRANSLATIONS=ON
cmake --build build
```

Os dicionários JSON são embutidos automaticamente nos binários via Qt
Resource (`qt_add_resources` em `CMakeLists.txt`), pelo que não é necessário
instalar ficheiros de tradução ao lado do executável.

## Seleção de idioma

O idioma ativo vem, nesta ordem, de:

1. variável de ambiente `ALETHEIA_LANG=pt|en|es|fr|de|it` (`BG_REMOVER_LANG` ainda
   funciona por compatibilidade)
2. `QSettings` (seletor de idioma na interface)
3. localidade do sistema (português → PT-BR, espanhol → ES, francês → FR,
   alemão → DE, italiano → IT, senão EN). Como ainda não há dicionários DE/IT,
   esses dois idiomas usam inglês até que as traduções sejam adicionadas.

A mudança só é aplicada após reiniciar a aplicação.

## Adicionar um novo idioma

1. Crie `translations/aletheia_<codigo>.json` com os pares
   `{"texto em EN": "tradução"}`. Reutilize `aletheia_pt_BR.json` como
   gabarito de chaves (as chaves são as strings EN do código).
2. Garanta que o código do idioma é reconhecido por `I18n::fromCode` e por
   `dictionaryFileName()`/`code()` em `src/core/i18n.cpp` (ex.: `fr` →
   `aletheia_fr.json`).
3. O seletor da GUI mostra o idioma automaticamente quando
   `I18n::dictionaryAvailable()` devolve `true` para o código.
4. Não é necessário editar `CMakeLists.txt`: o dicionário JSON é apanhado
   pelo `GLOB` de `translations/*.json` no build.
