# Arquitetura — Aletheia

```
┌─────────────┐     ┌──────────────┐     ┌─────────────────────────┐
│   GUI       │────▶│  aletheia_gui │────▶│  InferenceWorker        │
│  (Qt6)      │     │  (static lib) │     │  (QtConcurrent thread)  │
└─────────────┘     └──────────────┘     └──────────┬──────────────┘
       │                                            │
       │              ┌──────────────┐              ▼
       └─────────────▶│  aletheia_core│◀────────▶┌──────────────────┐
                      │  (static lib) │           │ BackgroundRemover │
┌─────────────┐      └──────┬───────┘           │ (ONNX Runtime)    │
│   CLI       │─────────────┘                   └──────────────────┘
│ (aletheia_  │────▶ BatchProcessor ──▶ ImagePostProcessor
│   cli)      │      (thread pool)      (efeitos, geometria, save)
└─────────────┘
```

## Fluxo de processamento

1. **Load**: `ImagePostProcessor::loadImageExif()` — lê com correção EXIF orientation
2. **Inference**: `BackgroundRemover::removeBackground()` — U²-Net/ISNet via ONNX Runtime
   - A máscara alfa crua é devolvida sem efeitos
3. **Mask effects** (preview e export): `ImagePostProcessor::applyMaskEffects()`
   - limiar alfa, refinamento de bordas, sticker, sombra, fundo
4. **Geometry** (só no export): `ImagePostProcessor::applyGeometry()`
   - crop, rotação, redimensionamento
5. **Save**: `ImagePostProcessor::saveImage()` — escrita atómica (QSaveFile),
   qualidade/compressão, metadados EXIF/ICC

## Separação preview vs export

| Fase | Preview | Export |
|---|---|---|
| Efeitos de máscara (sticker/sombra/limiar) | ✅ sim | ✅ sim |
| Geometria (crop/rotate/resize) | ❌ não | ✅ sim |

Isto evita aplicar a geometria duas vezes e permite o live preview:
mudar as opções de efeitos reaplica `applyMaskEffects()` sobre a máscara
base guardada, sem re-executar a inferência.

## Threads

- **GUI**: toda a UI na thread principal; inferência, flood-fill, save,
  auto-crop e lote correm em `QtConcurrent` com `QFutureWatcher`; o lote
  usa o mesmo `BatchProcessor::processImageFile()` do CLI
- **CLI lote**: pool fixo de threads (`-j N`, limitado ao número de CPUs).
  `BatchProcessor` monitoriza a flag de cancelamento externa e chama
  `BackgroundRemover::requestCancel()`, interrompendo também a inferência
  em curso (imagem única incluída); saída 130 no Ctrl+C
- **Modelo**: cache partilhada (`BackgroundRemover::get()`) protegida por mutex;
  cada inferência captura uma geração de cancelamento e só é cancelada se
  `requestCancel()` for chamado durante o seu `Run()` (sem estado fantasma
  entre chamadas/workers); `ModelCache` na GUI tem epoch próprio para não
  reinstalar um modelo carregado antes de `resetModel()`

## i18n

- EN é a língua de origem: `TR("texto em inglês")` nos call sites
- PT-BR, ES, FR, DE, IT: dicionário JSON embutido (`translations/aletheia_<lang>.json`, chave = string EN)
- `scripts/extract_tr.py` gera os seis `.ts` (PT-BR/EN/ES/FR/DE/IT) a partir
  do código e dos JSON; `--check` no CI garante que estão em dia
- Seleção: `ALETHEIA_LANG` env → QSettings → locale do sistema

## Módulos do core (testados unitariamente)

Lógica que vive em `aletheia_core` e tem testes próprios:

| Módulo | Responsabilidade |
|---|---|
| `savepath.h` | Extensão do ficheiro coerente com o formato pedido |
| `exportformat.h` | Índice do combo ⇄ formato/filtro/alfa; fallback JPEG→branco |
| `batchplan.h` | Plano de lote: filtro de imagens e nomes sem colisões |
| `recentfiles.h` | Ficheiros recentes: dedupe, limite, persistência |
| `presets.h` | Tabela declarativa de predefinições de efeitos |
| `modelvalidator.*` | Verificação de integridade (tamanho + SHA256) dos modelos |
| `modelpathresolver.*` | Resolução de caminhos dos modelos nativos |
| `imagepostprocessor.*` | Pós-processamento (efeitos, geometria, chroma key, I/O) + leitura do cabeçalho para limite de MP |
| `batchprocessor.*` | Pipeline de imagem única/lote partilhado CLI+GUI, cancelamento e limite de megapixels |
| `editorlogic.*` | Lógica testável do Editor: fundo de saída, geometria, merge de pincel, plano de save, estado/avisos |
| `backgroundremover.*` | Sessão ONNX: inferência, máscara e cancelamento por geração |
| `modelmanager.*` | Catálogo de modelos, download com retoma/checagem de espaço, validação SHA256 |
| `i18n.*` | Idiomas EN (origem)/PT-BR/ES/FR/DE/IT (JSON embutido) |

A GUI (`aletheia_gui`) compõe estes módulos; a regra é: **lógica
testável vive no core**, a GUI fica com wiring e apresentação.
