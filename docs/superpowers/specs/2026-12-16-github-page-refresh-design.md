# Design: refresh da página GitHub (README atualizado + novos screenshots)

Data: 2026-12-16
Estado: aprovado pelo parceiro humano na conversa (escolha: **dois conjuntos de
screenshots**, inglês e português).

## Intent e porquê

A página principal do repositório (README.md / README.pt.md renderizados pelo
GitHub) tem de refletir o estado atual do projeto (v1.5.0: redesign, 7 temas,
diálogo de Preferências, retomada de downloads) e os screenshots atuais do
README são placeholders (esferas de teste) em português nos dois READMEs.
Objetivo: página profissional e coerente em cada idioma.

## Goals

- Screenshots reais da UI 1.5.0 em **dois idiomas**: conjunto EN para
  `README.md`, conjunto PT para `README.pt.md`.
- Imagem de demonstração credível (sujeito com recorte limpo), não esferas
  placeholder.
- Texto dos READMEs auditado contra a UI/código atual (afirmações obsoletas
  corrigidas, novas funcionalidades da 1.5.0 mencionadas onde falta).
- Imagens novas em `docs/images/en/` e `docs/images/pt/`; remover os PNG antigos
  da raiz de `docs/images/` (evitar duplicados desatualizados).
- Commit + push para `origin` (ramo `main`).

## Non-goals

- Não alterar comportamento do programa (apenas conteúdo/documentação e um
  ajuste mínimo de robustez no teste de capturas para suportar idioma).
- Não mudar metadados do repo no GitHub (About/topics) — sem autenticação
  disponível nesta máquina; fica para o humano se quiser.
- Não comprometer um harness de capturas novo: reutilizar o mecanismo
  existente `tests/test_ui_visuals.cpp`.

## Constraints

- Capturas offscreen via `test_ui_visuals` (já existe no CI/testes; determinístico,
  sem ratos nem display).
- O editor dos captures usa **remoção por cor** (sem ONNX): a imagem de demo
  precisa de fundo suficientemente uniforme para o keying funcionar com a
  tolerância do modo demo.
- O teste fixa `ALETHEIA_LANG=pt` (linha ~360) e procura botões pelo texto
  português ("Remover cor de fundo", "Detetar fundo") — ambos precisam de um
  tweak mínimo para permitsir capturas EN.

## Approaches

1. **Reutilizar `test_ui_visuals` com tweaks mínimos (escolhido).** O teste já
   suporta `ALETHEIA_SCREENSHOT_DIR`, `ALETHEIA_TEST_IMAGE` (modo demo),
   `ALETHEIA_BATCH_IN/OUT`, `ALETHEIA_DATA_HOME` e salva editor/lote/modelos/
   ajuda/preferências em vários temas e tamanhos. Tweaks: (a) só defaults
   `ALETHEIA_LANG=pt` quando a env não estiver definida; (b) lookup dos botões
   de remoção por objectName (neutral em idioma) em vez de texto PT.
   Trade-off: mexer num teste de CI (mínimo, melhora robustez).
2. **Janela real no display `:0` + `ffmpeg x11grab`/`xdotool`.** Rejeitado:
   frágil (cliques, decorações de janela, timing) e redundante.
3. **Harness Qt throwaway novo.** Rejeitado: duplica o que `test_ui_visuals`
   já faz e não fica reutilizável para regenerações futuras.

## How (decidido na conversa)

- Dois conjuntos de imagens; escolha dos frames (editor-result, models-available,
  batch ready/completed, help, preferences) por inspeção visual após captura;
  tema escuro 1320×860 como base (estética atual do README), preferences pode
  usar um tema distinto (ex.: midnight/ocean) para expor os temas.
- Imagem de demo **gerada** (não usar frame do vídeo `teste.png`): produto com
  fundo de estúdio uniforme para o keying limpar; variantes para a pasta de
  lote (espelhar/variantes via CLI ou ffmpeg).
- Pasta de modelos pré-populada com `u2netp.onnx` (raiz do repo) via
  `ALETHEIA_DATA_HOME` para a aba Modelos mostrar linha "instalado" real.
- Auditoria de texto (EN+PT): substituir descrição "Split Slider" pelos
  controlos atuais (Comparar/Inspector/toolbar), range de zoom verificado no
  código, linha `apptheme` ("Dark/Light" → 7 temas), árvore do repositório
  atualizada com ficheiros novos (preferencesdialog, uiicons, previewinspector,
  etc.), tabela de shortcuts verificada, secção/linha para Preferências,
  nomes do catálogo de modelos verificados em `modelmanager.cpp`.

## Em aberto (para quem planeia/executa)

- objectNames reais dos botões de remoção por cor/detetar (ver
  `optionspanel.cpp`/`mainwindow.cpp`); se não existirem, adicioná-los.
- Verificar em código: range de zoom, atalhos (Ctrl+M etc.), ids de tema,
  nomes do catálogo de modelos, diretório de modelos esperado por
  `modelpathresolver`.
- Tolerância do modo demo pode precisar de ajuste (env) se o fundo gerado não
  for perfeitamente plano; alternativa: normalizar o fundo da imagem de demo.