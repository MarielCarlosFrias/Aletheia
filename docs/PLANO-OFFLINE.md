# Plano — Aletheia 100% offline, leve e fácil

Princípios (invariáveis):

1. **100% offline** — nenhuma funcionalidade pode exigir rede. Modelos novos
   só entram se forem opcionais e descarregados pelo utilizador na aba
   Modelos (como hoje). Nada de telemetria, servidor remoto ou updates
   silenciosos.
2. **Leve** — sem dependências novas pesadas (nada de ffmpeg, SAM ou
   frameworks de ML adicionais). Reutilizar o pipeline que já existe.
3. **Fácil** — poucas flags óbvias, defaults sensatos, comportamento igual
   entre GUI e CLI sempre que possível.
4. **Sem quebrar** — tudo novo é opt-in com default = comportamento atual.
   A suite (`ctest`) tem de continuar verde.

## Fase 1 — Paridade CLI + borda da máscara (implementada)

- CLI: `--flip-h` / `--flip-v`, `--autocrop`, `--background-image <ficheiro>`,
  `--background-blur <0-80>`, `--preset standard|ecommerce|sticker|portrait`,
  `--edge-offset <-20..20>`.
- Core: `ProcessingOptions::autoCrop` e `maskEdgeOffset` (+expandir /
  −contrair a máscara alfa, útil contra halo e resíduos de borda).
- Correção necessária: o `BatchProcessor` não passava a imagem original ao
  `apply()`, por isso o fundo desfoqueado nunca funcionava no CLI/lote.
- Sem dependências novas; flags explícitas têm prioridade sobre o preset.

## Fase 2 — Pequeno e útil (planeado, ainda não implementado)

- stdin/stdout (`-` como entrada/saída) e `--json` no fim do processamento,
  para uso em pipes/scripts. Exige refatorar o `BatchProcessor` para aceitar
  `QImage` em memória — fazer só com teste dedicado.
- Pasta vigiada (hot folder) na aba Lote, e lote recursivo preservando a
  estrutura de subpastas.

## Fora de âmbito (conflita com os princípios)

- **Vídeo** — exige decode/encode (ffmpeg); pesado e frágil de empacotar.
- **SAM / segmentação por clique** — modelo grande descarregado; só faria
  sentido como modelo opcional na aba Modelos, muito depois.
- **Modo servidor** — superfície de rede; contraria o espírito local.
- **DE/IT** — adiado por decisão do autor (tradução lenta); a infraestrutura
  já está pronta e os testes ficam em *skip* até existirem dicionários.
