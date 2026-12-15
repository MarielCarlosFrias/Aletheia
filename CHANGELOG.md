# Changelog

Todas as alterações relevantes são documentadas aqui. O formato segue
[Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e o projeto usa
[Versionamento Semântico](https://semver.org/lang/pt-BR/).

## [Unreleased]

## [1.5.0] - 2026-12-15

### Adicionado

- **Redesign global de UX/UI**: cabeçalho mais silencioso, canvas com
  prioridade, inspector organizado pelas etapas da tarefa
  (Remover → Refinar → Exportar), Lote em três cartões (origem/destino,
  pronto, executar/resultados) e Ajuda com índice ancorado e layout
  responsável. Um só design system em todas as abas, sem mudar o motor de
  processamento nem as dependências.
- **Sete temas de aparência** (`light`, `dark`, `system`, `midnight`,
  `ocean`, `sand`, `contrast`) com papéis semânticos completos e contraste
  verificado por teste (`test_theme`); `ALETHEIA_THEME` aceita todos os IDs
  e as definições antigas de claro/escuro continuam a migrar.
- **Conjunto de ícones SVG próprio** (`UIIcons`, 23 ícones) recolridos pela
  palette ativa; emoji de interface eliminados (combo de modo de remoção).
- **Preferências**: diálogo único com Aparência, Idioma e Tempo de
  execução de IA, reutilizando os combos e as chaves de QSettings
  existentes.
- **Matriz visual da UI** (`test_ui_visuals`): captura renderizada de todos
  os estados (Editor vazio/resultado, Lote pronto/a executar/concluído,
  Modelos disponível/a descarregar, Ajuda) em Light/Dark a 900×600 e
  1320×860 mais Editor/Preferências em Midnight/Ocean/Sand/Alto contraste,
  com verificações de geometria (sem scroll horizontal no inspector, botões
  nunca comprimidos abaixo do mínimo, rótulos nunca esmagados).
- **Traduções completas**: temas adicionais, preferências, tooltips e
  resumos do lote agora traduzidos em PT/ES/FR/DE/IT (0 chaves em falta).
- **Limite de imagem configurável**: `ProcessingOptions::maxImageMegapixels`
  (0 = sem limite) verificado pelo cabeçalho antes de descodificar; CLI e
  lote usam 100 MP por omissão via `--max-megapixels N`.
- **Download de modelos**: verificação de espaço livre antes de começar,
  retoma de downloads interrompidos (`.part` + HTTP Range, com fallback se o
  servidor responder 200) e validação SHA256 sobre o ficheiro completo.
- **`EditorLogic`**: lógica pura do Editor extraída para o core e coberta por
  testes (fundo de saída, geometria, merge de edições de pincel, plano de
  save, aviso de >50 MP, formatação de estado e nomes temporários).

### Alterado

- **Editor**: barra de ferramentas única (Comparar, Inspector, zoom
  −/100%/+ /Ajustar/1:1, menu Ver com Pixelado e Grelha); estado vazio com
  uma ação principal (Abrir), Colar secundário e Gerir modelos terciário;
  Salvar é a ação mais forte só quando há resultado.
- **Rodapé do editor**: elisão dinâmica com reticências (novo `ElideLabel`)
  em vez de cortar texto a meio em janelas estreitas; os botões de copiar
  deixam de ser comprimidos a 900×600.
- **Lote**: a aba passa a rolar verticalmente (scroll area) com o log aberto
  no fim, sem esmagar os cartões; altura do log limitada; resumo "pronto"
  com pré-contagem sem escrita.
- **Modelos**: catálogo com colunas Modelo/Caso de uso/Tamanho/Estado,
  "★ Recomendado" no U²-Netp, ações Download/Cancelar/Atualizar/Apagar com
  hierarquia clara; validação SHA256 inalterada.
- **Ajuda**: cabeçalho de identidade com selo "100% local", índice
  "Nesta página" com ligações locais, secções com barra de acento e
  cartões separados (sem regras de 1 px), atalhos em chips alinhados e
  colunas únicas abaixo de 920 px; posição de scroll preservada e
  contraste dos textos sobre painéis tingidos reforçado.
- **Primeiro arranque**: sem preferência guardada, o Editor seleciona o
  primeiro modelo instalado em vez do caminho personalizado vazio (a
  primeira remoção por IA deixava de falhar com "modelo indisponível").
- **Imagens da documentação** (`docs/images/`) substituídas pelas capturas
  verificadas da nova interface; READMEs ajustados (Preferências, temas,
  provedor).
- **Pipeline único de lote/imagem**: `BatchProcessor::processImageFile()` é
  usado pelo CLI e pela aba Lote da GUI (mesmas verificações de tamanho,
  EXIF, efeitos e escrita atómica).
- **CLI**: ajuda de `-o/--output` esclarece o destino por omissão de um único
  ficheiro; nova opção `--max-megapixels`.
- **Traduções**: `scripts/extract_tr.py` gera agora os seis `.ts`
  (PT-BR/EN/ES/FR/DE/IT) e o `--check` do CI valida todos.

### Corrigido

- **Copiar para a área de transferência**: Ctrl+C/Ctrl+Shift+C com foco num
  campo de texto (incl. spinboxes e log) era descartado em silêncio e não
  copiava nem o texto nem a imagem; agora os atalhos usam contexto de
  aplicação e copiam o texto selecionado ou a imagem processada, os botões
  Copiar/Copiar PNG transparente mantêm-se diretos e um resultado nulo de
  pós-processamento é reportado em vez de registado como sucesso falso.
  Ctrl+V dentro de campos de texto volta a colar texto via delegação ao
  campo focado.
- **Cancelamento**: substituído o flag partilhado por uma geração de
  cancelamento capturada no início de cada inferência; elimina o erro
  fantasma de "Inferência cancelada" após `Run()`/exceção e a corrida entre
  workers do lote. Ctrl+C no CLI interrompe também a inferência em curso
  (lote e ficheiro único). Cancelar durante o carregamento do modelo na GUI
  já não envenena o modelo em cache; `ModelCache` usa epoch para ignorar
  carregamentos obsoletos após `resetModel()`.
- **Download de modelos**: falha de escrita no disco (disco cheio / permissões)
  é detetada durante o download e reportada como erro de escrita, em vez de
  "SHA256 inválido"; falhas de rede/cancelamento preservam o `.part` para
  retomar.
- **Batch GUI**: pré-verificação do modelo antes de iniciar o lote; modo
  Cor/Chroma Key continua sem precisar de modelo.
- **CLI**: `-o` a apontar para um ficheiro existente é reportado como erro
  ("não é um diretório") em vez de "Nenhuma imagem encontrada".
- **EXIF/JPEG**: o segmento APP1 (EXIF) passa a ser inserido depois do APP0
  (JFIF), respeitando a ordem do formato; falha na preservação de metadados é
  agora logada e mostrada na GUI (antes era silenciosa).
- **Fundo personalizado ilegível**: mantém-se transparente mas agora avisa o
  utilizador (GUI, CLI e batch) em vez de falhar silenciosamente.
- **Drag-out**: ficheiros temporários são únicos e os antigos (>24h) são
  removidos; falha ao escrever o PNG gera aviso em vez de arrasto inválido.
- **Modelo**: o pool do lote fica limitado ao nº de CPUs (antes podia
  exceder-se ~2x, competindo com intra-op do ONNX Runtime).
- **Geometria**: `QImage::mirrored` substituído por
  `flipped(Qt::Orientations)` no flip H/V (deprecated no Qt 6.9+).

### Corrigido (empacotamento/CI/docs)

- **CI verde**: `translations/*.ts` regenerados; `extract_tr.py --check` passa.
- **`.deb`**: `Depends` inclui `libqt6concurrent6` (o binário linka
  `Qt6::Concurrent`); novo `/etc/ld.so.conf.d/aletheia.conf` para o `ldconfig`
  do postinst deixar de ser no-op; comentários do `postinst` corrigidos.
- **CHANGELOG**: secção `[1.4.4]` reconstituída e bullets movidos de 1.4.5;
  secção duplicada de "Corrigido" fundida.
- **README**: AppImage real (`*_amd64.AppImage`), requisito CMake ≥ 3.16,
  shortcut `Ctrl+1` na tabela; **man page** atualizada para 1.4.5;
  **TROUBLESHOOTING.md**: caminho do modelo no Windows é `%APPDATA%` (roaming).
- **i18n**: novos dicionários `de` e `it` (antes só infra/testes-skip).

## [1.4.4] - 2026-12-07

### Adicionado

- **Tema nativo do sistema**: modo `system` que segue o tema claro/escuro do SO.
- **Provider de execução persistente**: seletor no cabeçalho da GUI (Auto, CPU,
  CUDA, DirectML e CoreML), persistido entre sessões; a variável
  `ALETHEIA_PROVIDER` continua a ter prioridade.
- **Atalhos `[` e `]`** para ajustar rapidamente o raio do pincel durante a edição.
- **Gestor de modelos no empty state**: entrada direta para a aba de modelos.

### Alterado

- **i18n: fonte EN + dicionários JSON embutidos** (`translations/*.json`): os
  `TR()` passam a usar o inglês como língua de origem; PT-BR e ES carregados como
  dicionários JSON embutidos; `.ts` regenerados por `scripts/extract_tr.py`
  (verificação `--check` no CI).
- **Refactor**: extração do núcleo testável (`core/`) e decomposição do
  `MainWindow` (Painter/Preview/Inspector/…), mantendo o comportamento.

### CI e documentação

- CI passou a verificar a sincronização das traduções (`extract_tr.py --check`)
  e as releases podem assinar o `SHA256SUMS` via GPG opcional; guia de
  verificação e assinatura de releases (`docs/RELEASING.md`).
- Windows CI: correção do `aqt --archives` (espaço em vez de vírgula — antes o
  `aqt` procurava um arquivo literal `qtbase,qttools`, instalava 0 pacotes e o
  CMake falhava com `Qt6Config.cmake not found`), agora com verificação do
  `Qt6Config.cmake` após a instalação e `-DCMAKE_PREFIX_PATH` explícito.
- **README**: badges de CI/Release que mostravam "failing" removidas; a badge de
  CI foi readicionada depois de o CI voltar a passar (todas as plataformas verdes).
- Material de divulgação (kit HN/Reddit/X/Mastodon/LinkedIn/Dev.to/Product Hunt).

## [1.4.5] - 2026-12-10

### Adicionado

- **CLI (paridade com a GUI)**: `--flip-h`/`--flip-v`, `--autocrop`,
  `--background-image <ficheiro>`, `--background-blur <0-80>`,
  `--preset standard|ecommerce|sticker|portrait` e `--edge-offset <-20..20>`
  (expandir/contrair a máscara alfa). Tudo offline, sem dependências novas.
  Ver `docs/PLANO-OFFLINE.md`.
- **Corrigido**: o lote/CLI não passava a imagem original ao pós-processamento,
  por isso o fundo "original desfocado" nunca era aplicado fora da GUI.

- **Idioma FR**: novo dicionário JSON embutido (`translations/aletheia_fr.json`) com
  tradução completa das 488 chaves; deteção automática pelo locale do sistema,
  `ALETHEIA_LANG=fr`, opção no seletor da GUI e teste `i18n_test_fr`.
  (DE/IT: infraestrutura no código — enum, `fromCode`, seletor condicional e
  testes `i18n_test_de`/`i18n_test_it` —; os dicionários foram adicionados
  posteriormente, ver [Unreleased].)

- **Fundo ao salvar aplicado no output**: Branco, Preto, Personalizado, Original
  blur, Imagem de fundo (não só no canvas), em Save / Copy / Drag-out; preset
  E-commerce restaurado. Paridade preview↔output para Blur/Custom.
- **Edição de máscara**: pincel preservado ao alterar efeitos; undo/redo não é
  reiniciado por stroke; `Restore` pode recuperar pixéis removidos a partir da
  original; `Ctrl+Z` em cadeia stroke→remoção→original; botão `Revert to original`.
- **Batch GUI**: modo Cor / Chroma Key + Pixel Art (tolerância, contíguo,
  pixel-art, despill, feather, cor alvo) reutilizando o pipeline já existente.
- **Canvas**: pan com botão do meio; zoom 1:1 + `Ctrl+1`; renderização
  suave/pixelada; pixel grid.
- **Geometria**: espelho horizontal / vertical (flip).
- **Eyedropper**: escolher cor alvo a partir da imagem original.
- **Persistência**: `output/preserveMetadata`, `output/customBgImage`,
  `output/flipH`, `output/flipV`; secções colapsáveis por secção.
- Layout: inspector espaçamento, `Original` i18n, shortcuts da Ajuda corrigida
  (inclui `[`,`]`,`Ctrl+=`,`Ctrl+1`,`Ctrl+Shift+Z`,`Ctrl+Shift+C`, correção
  `Ctrl+0` = Fit); empty-state i18n.

### Corrigido

- `preserveMetadata` nunca era gravado em QSettings.
- `editingDone()` re-renderizava o canvas e limpava histórico a cada stroke.
- `scheduleEffectsReapply()` perdia edições de pincel ao reaplicar efeitos.
- `onAutoCropFinished` / `onColorRemovalFinished`: caminhos terminados emitem
  `jobFinished`; erro em remoção por cor não fica silencioso.
- Fade `fadeTo` reescrito (0→1, easing, stop/restart, remove-if-current).

### Alterado

- Tema `system` documentado nas variáveis de ambiente.
- Versão atualizada para 1.4.5.

## [1.4.3] - 2026-11-25

### Alterado

- Versão 1.4.3 no `CMakeLists.txt`, alinhada com a tag `v1.4.3`.

## [1.4.2] - 2026-11-25

### Corrigido

- **Testes no CI do Windows**: `test_gui` usava `/tmp` hardcoded; passa a usar
  `QTemporaryDir` (caminho gravável e isolado por run no Windows).

### Alterado

- Versão 1.4.2 no `CMakeLists.txt`, alinhada com a tag `v1.4.2`.

## [1.4.1] - 2026-11-25

### Corrigido

- **Auditoria geral**: painel lateral com largura mínima correta, live preview dos
  efeitos (sticker/sombra/refinamento atualizam o preview sem reexecutar a inferência),
  race conditions em workers de lote e escrita atómica de ficheiros de saída.
- Efeitos de sticker/sombra/refinamento agora são refletidos no preview imediatamente
  após a remoção de fundo.

## [1.4.0] - 2026-11-24

### Adicionado

- **Internacionalização ES**: dicionário JSON embutido (`translations/aletheia_es.json`),
  seletor de idioma PT/EN/ES na GUI, variável `ALETHEIA_LANG` e persistência em QSettings.
- **Efeitos configuráveis**: sticker (cor + espessura), sombra projetada (blur, offset X/Y,
  opacidade), refinamento de bordas com intensidade ajustável.
- **Qualidade de exportação**: qualidade JPEG/WebP (1-100), compressão PNG (0-9),
  preservação de metadados EXIF/ICC com injeção no contentor de saída.
- **Geometria de saída**: recorte normalizado (`--crop x,y,w,h`), rotação 0/90/180/270,
  redimensionamento (`--resize WxH`).
- **Chroma key avançado**: despill (descontaminação de cor nas bordas), feather (suavização
  da máscara), modo contíguo (varinha) e preservação de pixel art.
- **CLI completa**: suporte a ficheiro isolado, `--chroma-key`, `--despill`, `--feather`,
  `--sticker*`, `--shadow*`, `--background`, `--no-metadata`, `--quality`, `--png-compression`.
- **Live preview na GUI**: mudar sticker/sombra/refinamento após remover o fundo atualiza
  o preview imediatamente (sem re-executar a inferência).
- **Testes**: `test_i18n` (PT/EN/ES), extensão do `test_postprocessing` (geometria, saveImage,
  despill).

### Corrigido

- **Painel lateral da GUI**: largura mínima de 320px (antes 280px fixo cortava controlos).
- **Efeitos aplicados duas vezes no export**: o worker aplicava `applyMaskEffects` no preview
  e o save reaplicava `apply()` completo; agora o export aplica só `applyGeometry()`.
- **Race condition no cancelamento**: `activeRunOptions_` partilhado entre threads do lote;
  agora é um vetor de RunOptions ativos, cancelados todos atomicamente.
- **Fundo sólido em modo transparente**: `backgroundColor.isValid()` forçava fundo sólido;
  removida a condição extra.
- **Dilatação do sticker O(w·h·r²)**: substituída por dilatação separável O(w·h·r).
- **Escrita não-atómica**: `saveImage()` usa `QSaveFile` (commit atómico, sem ficheiro truncado).
- **Limite superior de threads no lote CLI**: `-j N` limitado a `2×hardware_concurrency`.
- **Resultados de watchers sem generation**: `colorWatcher_` e `autoCropWatcher_` agora
  descartam resultados de imagens anteriores.
- **Botão Cancelar durante busy**: não inicia novo job; cancela o lote se ativo.
- **QDoubleSpinBox sem estilo no tema escuro** e falta de indicador de foco em botões/checkboxes.
- **HelpWidget não atualizava cores** no toggle de tema (esperava evento errado).
- **URL NuGet v2 morto** em `scripts/fetch-onnxruntime.sh` → migrado para v3-flatcontainer.
- **`extract_tr.py`**: regex agora apanha `I18n::tr()` (CLI/batchprocessor), ordem correta de
  unescape, deduplicação de pares, escape de aspas em atributos XML.

## [1.3.1] - 2026-11-22

### Corrigido

- **CI no Windows (job `windows`)**: falhava no link com `LNK1107` /
  `LNK2019` (`unresolved external OrtGetApiBase`) porque
  `scripts/fetch-onnxruntime.sh` copiava a `onnxruntime.dll` como
  `onnxruntime.lib` e a síntesis da import lib com `dumpbin.exe`/`lib.exe`
  nao e fiavel no Git Bash do runner (o MSYS converte `/exports` num
  caminho Windows). A DLL e a import library passam agora a vir do pacote
  NuGet oficial `Microsoft.ML.OnnxRuntime`, com validacao da assinatura
  COFF da `.lib` no script e no CMake.
- **CI**: o passo "Prepare ONNX Runtime" ja nao aborta com `pipefail`
  quando as ferramentas MSVC falham; os binarios Windows gerados no CI
  nao sao commitados (`.gitignore`).
- **CI**: ONNX Runtime por plataforma (vendor/npm/NuGet) e testes GUI
  headless (`QT_QPA_PLATFORM=offscreen`) — jobs linux, macOS e Windows
  todos verdes.

## [1.3.0] - 2026-11-21

### Adicionado

- **Suporte a GPU**: CUDA, DirectML e CoreML com fallback automático para
  CPU. Controlável pela variável de ambiente `ALETHEIA_PROVIDER=auto|cpu|cuda|dml|coreml`.
  O provider ativo aparece no log (`Modelo: CPU · 320×320`).
- **Menu Ficheiro** com Abrir, **Abrir recente** (últimos 10 ficheiros,
  persistidos em QSettings) e Sair.
- **Atalhos que o README documentava mas não existiam**: `Ctrl+D` (remover
  fundo), `F1` (aba Ajuda), `Ctrl+C` (copiar resultado).
- **Aba Ajuda renovada**: tabela de atalhos completa, FAQ com 5 perguntas,
  secção de formatos suportados (incl. HEIC/AVIF com plugin), 4 exemplos de
  CLI e link para Releases.
- **Avisos de UX**: imagem >50 MP gera aviso de memória; formatos sem plugin
  (HEIC/AVIF/WebP) muestran mensagem com o pacote a instalar.
- **Build offline**: o CMake procura `vendor/onnxruntime/` → `ALETHEIA_ONNX_DIR`
  → cache → download automático.
- **CLI com Ctrl+C limpo**: handler SIGINT/SIGTERM interrompe o lote entre
  imagens, guarda o que já foi processado e sai com código 130.
- **Persistência ampliada**: método de remoção (IA/Cor), preset, sticker,
  sombra, pincel, cor alvo, tolerâncias e divisores da janela.
- **Supressões ASAN** (`asan.supp`) para leaks internos da libonnxruntime;
  11/11 testes passam em build ASAN/UBSan.
- **Infraestrutura i18n**: 312 pares `TR()` extraídos para `translations/*.ts`
  via `scripts/extract_tr.py`; `.qm` compiláveis com `-DALETHEIA_BUILD_TRANSLATIONS=ON`.

### Melhorado

- **UI 100% assíncrona**: salvar, copiar, arrastar resultado e auto-recorte
  já não congelam a janela em imagens grandes (watchers dedicados).
- **Cancelamento durante o carregamento do modelo**: flag atómica no
  `ModelCache`, verificada pelo worker antes da inferência.
- **`detectCornerColor` robusta**: ignora pixels transparentes, amostra a
  borda inteira com quantização arredondada e tem fallback para grade global.
- **Detecção logit/probabilidade** com amostragem espaçada (strided) por toda
  a máscara.
- **MainWindow enxuto**: 2060 → ~2100 linhas com 5 controladores extraídos
  (`PreviewInspector`, `InferenceWorker`, `BatchTabController`,
  `UpdateChecker`, `OptionsPanel`).
- **Título da janela** mostra o ficheiro atual; barra mostra nome + tamanho.
- **Resumo visual no fim do lote** (diálogo OK/erros).
- **Lote aceita HEIC/AVIF/HEIF/JP2/JXL** (com mensagem útil se faltar plugin).

### Corrigido

- `-Wreorder` no `MainWindow` e todos os warnings de compilação eliminados
  (0 warnings com `-Wall -Wextra -Wpedantic`).

## [1.2.3] - 2026-11-10

### Corrigido

- A visualização da máscara alfa (`Ctrl+M`) escrevia 4 bytes num buffer de
  3 e corrompia a memória: a aplicação podia terminar com `SIGSEGV`.
- A janela deixava de funcionar quando o modelo ONNX não existia
  (utilizador novo, ou modelo apagado): a exceção do ONNX terminava o
  processo com `SIGABRT`. O erro passa a ser apresentado na interface.
- O CLI gravava JPEG dentro de ficheiros `.png` com `-f jpg`: a extensão
  dos ficheiros segue agora o formato pedido e o JPEG é composto sobre
  branco em vez de manter a cor original do fundo.

### Melhorado

- O modelo deixa de ser carregado na thread da interface: a janela já
  não congela durante os ~2,2 s de leitura dos 176 MB do U²-Net.
- O cancelamento da inferência já não pode usar memória libertada
  (`use-after-free` no `Ort::RunOptions`).
- O modelo deixou de ser re-calculado (SHA256) em cada imagem do lote.
- O lote usa um pool fixo de threads (antes criava uma thread por
  imagem) e ganhou a opção `-j/--jobs`.
- Os testes usam uma biblioteca partilhada com a aplicação, em vez de
  recompilar as fontes quatro vezes.
- O pacote DEB passou a ter `postinst` (a biblioteca do ONNX Runtime
  entra no cache do linker) e o teste de regressão visual deixou de
  passar quando a baseline falta.
- Todos os modelos do catálogo têm SHA256 publicado e a descarga é
  verificada criptograficamente.
- O CI passou a fixar as actions por SHA, a guardar cache do Qt e a
  verificar a versão do projeto contra a tag.

### Interface

- Novo ícone da Aletheia (SVG, PNG e `.icns` do bundle macOS) e o
  cabeçalho deixou de mostrar a letra "A" para mostrar o ícone.

### Refatoração

- A janela principal foi dividida: `PreviewInspector` (preview e zoom),
  `InferenceWorker` (inferência e cache do modelo) e
  `BatchTabController` (aba do lote).

## [1.2.2] - 2026-11-09

### Corrigido

- Workflows de CI e release passam a usar o runner `macos-15`, depois de o
  GitHub ter retirado as imagens `macos-14` em 2 de novembro de 2026.
- A release v1.2.2 repõe o pacote `aletheia_1.2.2_macos_universal2.zip`, que
  ficou em falta na v1.2.1.

## [1.2.1] - 2026-11-09

### Adicionado

- Novo nome e identidade **Aletheia**, com os binários `aletheia` e
  `aletheia_cli`, novos caminhos de instalação e compatibilidade com as
  configurações e modelos do BG Remover.
- Interface redesenhada: estado vazio com arrastar e soltar, inspector em
  accordion, aba **Lote** e rodapé com as informações da imagem.
- README em inglês e português, capturas atualizadas, man page, entrada
  desktop, metadados AppStream e ícone próprios.
- Estrutura do repositório reorganizada em `src/core`, `src/gui`, `src/cli`,
  `tests` e `assets`.
- Ícone de janela em PNG, ícone `.icns` do bundle macOS e ícone PNG nos
  pacotes Linux.

### Alterado

- CI e release atualizados para os novos nomes e para verificar o bundle
  `Aletheia.app` no macOS.
- Opções CMake e variáveis de ambiente antigas mantidas por compatibilidade.
- Capturas de ecrã regeneradas com o novo design e caminhos genéricos.

### Corrigido

- Nome do bundle e do executável macOS (`Aletheia.app` e
  `Contents/MacOS/Aletheia`), alinhado com o instalador e o CI.
- Caminhos pessoais removidos dos testes e das capturas de ecrã.

## [1.2.0] - 2026-11-03

### Adicionado

- Suporte a macOS com bundle universal2 (Intel + Apple Silicon), Qt e ONNX
  Runtime incluídos, CLI dentro do `.app` e ZIP de release.
- Testes de fumo da GUI em português e inglês, executados em modo offscreen.
- Opções `-o/--output` e `-m/--model` no CLI, mantendo os formatos posicionais
  anteriores.
- Templates de issue/PR, Dependabot, `CONTRIBUTING.md`, `SECURITY.md` e este
  changelog.
- Notas de release geradas automaticamente no GitHub.

### Alterado

- Empacotamento Linux/Windows/macOS e checksums de release num único
  `SHA256SUMS`.
- README, man page e metadados AppStream atualizados.

### Corrigido

- Vários problemas da auditoria 1.1.0: estado ocupado da GUI, resultados de
  imagens antigas, colisões de nomes no lote, validação de modelos, timeout da
  verificação de atualizações, undo/redo limitado por memória e extensão de
  salvamento coerente com o formato.

## [1.1.0] - 2026-10-31

### Adicionado

- Comparação antes/depois com divisor arrastável.
- Copiar resultado para a área de transferência (Ctrl+Shift+C).
- Exportação em PNG, JPEG e WebP; JPEG composto sobre o fundo escolhido.
- Escolha do formato no processamento em lote.
- Desfazer/refazer multi-nível com limite de memória.
- Aba **Modelos** com catálogo, download, verificação SHA256 e remoção.
- Verificação de novas versões com opt-out.
- Arrastar e soltar imagens ou pastas.
- Tema claro/escuro e preferências persistentes.
- Zoom de 50% a 400% centrado no cursor.

## [1.0.5] - 2026-10-31

### Corrigido

- Nome do pacote DEB/ZIP alinhado com a versão do CMake.
- Verificação do ZIP Windows independente do nome da versão.

## [1.0.4] - 2026-10-31

### Alterado

- AppImage gerado no `ubuntu-latest` (Qt 6.2 do Ubuntu 22.04 não configurava).

## [1.0.3] - 2026-10-31

### Corrigido

- `Categories` do `.desktop` com valor reconhecido (`2DGraphics`).

## [1.0.2] - 2026-10-31

### Adicionado

- Deteção do tamanho de entrada do modelo (ISNet 1024).
- Publicação da release mesmo quando um job isolado falha.
- Downloads do CI com novas tentativas.

### Corrigido

- Orientação EXIF ao abrir imagens.
- Lista de modelos e bloqueio da sessão ONNX durante o processamento.
- Validação de tamanho das descargas e confirmação de remoção de modelos.
- Filtros alfa e composição de imagem mais rápidos.

## [1.0.1] - 2026-10-14

### Adicionado

- Interface em português e inglês, com seletor de idioma.
- Screenshots reais no README.
- AppImage na release e RPATH portátil (`$ORIGIN`).

## [1.0.0] - 2026-10-14

### Adicionado

- Primeira versão pública: GUI Qt, CLI, remoção de fundo com U²-Netp/U²-Net,
  processamento em lote e pacotes Linux/Windows.
