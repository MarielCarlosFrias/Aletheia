<p align="center">
  <img src="assets/aletheia.svg" width="140" alt="Aletheia logo"/>
</p>

# Aletheia

[![CI](https://github.com/MarielCarlosFrias/Aletheia/actions/workflows/ci.yml/badge.svg)](https://github.com/MarielCarlosFrias/Aletheia/actions/workflows/ci.yml)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599c.svg)](https://isocpp.org/)
[![ONNX Runtime](https://img.shields.io/badge/ONNX%20Runtime-1.19-005ced.svg)](https://onnxruntime.ai/)
[![English](https://img.shields.io/badge/Language-English-blue.svg)](README.md)
[![Português](https://img.shields.io/badge/Idioma-Portugu%C3%AAs-green.svg)](README.pt.md)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Qt 6](https://img.shields.io/badge/Qt-6-41cd52.svg)](https://www.qt.io/)
[![Plataformas](https://img.shields.io/badge/plataformas-Linux%20%7C%20Windows%20%7C%20macOS-blue.svg)](#downloads)

**Remoção de fundo de imagens rápida, privada e 100% offline.**  
Inspirado no conceito da Grécia Antiga **Aletheia** (*Ἀλήθεια* — o des-velamento, revelação ou descoberta da verdadeira forma ao retirar o que a encobre).

O Aletheia é um aplicativo desktop nativo em C++17 e Qt 6 que executa redes neurais profundas (U²-Net, BRIA RMBG, BiRefNet) via ONNX Runtime e algoritmos de remoção por cor (Chroma Key / Pixel Art) diretamente no seu computador.

Sem envio de fotos para a nuvem, sem assinaturas ou APIs pagas, sem necessidade de cadastro.

![Editor do Aletheia: original à esquerda, resultado com fundo removido à direita](docs/images/pt/aletheia-editor.png)

> Foto de demonstração das capturas: "Orange tabby cat sitting on fallen leaves", por Hisashi (Japão), [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Orange_tabby_cat_sitting_on_fallen_leaves-Hisashi-01.jpg), [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0) — modificada (fundo removido) nestas capturas.

---

## ⚡ Destaques

- 🔒 **100% Privado e Local**: Nenhuma foto ou dado sai do seu computador.
- 🚀 **Otimizado para CPU**: Execução veloz em processadores modernos sem exigir GPU dedicada ou cara.
- 🎨 **Modo Chroma Key & Pixel Art**: Remoção cirúrgica por cor com tolerância ajustável e modo contíguo, ideal para sprites 2D e ilustrações sem borrar pixels.
- 🤖 **Catálogo Integrado de Modelos**: Download com 1 clique de modelos de ponta (**U²-Netp**, **U²-Net**, **U²-Net Human Seg**, **BRIA RMBG 1.4/2.0**, **BiRefNet**, **Silueta**, **ISNet**) com verificação automática de integridade SHA256.
- ✂️ **Efeitos de Finalização**:
  - **Recorte Automático (Auto-Crop)**: Remove margens transparentes vazias automaticamente.
  - **Efeito Adesivo (Sticker)**: Adiciona borda sólida ao redor do recorte com espessura e cor configuráveis.
  - **Sombra Projetada (Drop Shadow)**: Cria sombras suaves com controles de desfoque e opacidade.
- 🖌️ **Retoque Manual da Máscara**: Pincel interativo com modos **Restaurar** e **Apagar** para cabelos, arestas finas e reflexos.
- ↩️ **Desfazer / Refazer Multi-nível**: Teste alterações com segurança via `Ctrl+Z` e `Ctrl+Y`.
- 📁 **Processamento em Lote de Alto Desempenho**: Converta pastas completas em lote pela interface ou via linha de comando em threads em segundo plano.
- 📋 **Fluxo Ágil de Trabalho**: Cole imagens da área de transferência (`Ctrl+V`), copie o resultado (`Ctrl+C`) e arraste arquivos para dentro e para fora do programa.
- 🌓 **Sete Temas de Aparência**: Claro, Escuro, Sistema, Meia-noite, Oceano, Areia e Alto contraste — um design system consistente, alternável em **Preferências** com persistência automática.

---

<a id="downloads"></a>

## 📥 Download Pronto (Sem Compilar)

Binários prontos para uso são gerados e testados automaticamente em cada versão:

👉 [**Baixar a Versão Mais Recente**](https://github.com/MarielCarlosFrias/Aletheia/releases/latest)

| Plataforma | Pacote | Descrição |
| :--- | :--- | :--- |
| **Windows** | `aletheia_*_win64.zip` | Pacote portátil standalone. Extraia e execute `aletheia.exe` (Qt, ONNX Runtime e modelo padrão inclusos). |
| **macOS** | `aletheia_*_macos_universal2.zip` | Pacote universal2 `Aletheia.app` para **Apple Silicon (M1/M2/M3/M4)** e Macs **Intel**. Arraste para `/Applications`. CLI incluso. |
| **Linux (Universal)** | `aletheia_*_amd64.AppImage` | Executável único compatível com as principais distribuições Linux. Dê `chmod +x` e execute. |
| **Ubuntu / Debian** | `aletheia_*_amd64.deb` | Pacote nativo Debian com integração no menu de aplicativos, ícones e manual man. |

Para verificar a integridade de qualquer download usando as somas SHA256 oficiais:
```bash
sha256sum --check SHA256SUMS
```

Releases que incluam a assinatura destacada (`SHA256SUMS.asc`) podem ser verificadas adicionalmente com a chave GPG do mantenedor:
```bash
gpg --verify SHA256SUMS.asc SHA256SUMS
sha256sum --check SHA256SUMS
```

---

## 🛠️ Modos de Operação

### 1. Segmentação por Inteligência Artificial
Usa redes neurais profundas pré-treinadas para segmentar o primeiro plano em fotos com fundos complexos (retratos, produtos, animais):
- **U²-Netp (Padrão)**: Ultra-rápido e leve (~4.5 MB), ideal para o dia a dia mesmo em computadores modestos.
- **BRIA RMBG 1.4 e 2.0**: Alta precisão voltada para fotografia de estúdio e e-commerce.
- **BiRefNet**: Rede de referência bilateral de última geração para arestas detalhadas e cabelos.
- **ISNet / U²-Net Completo**: Segmentação em alta resolução para contornos refinados.

### 2. Remoção por Cor / Chroma Key e Pixel Art
Ideal para gráficos 2D, sprites de jogos, telas verdes ou ilustrações com fundo sólido:
- **Casamento de Cor 1:1**: Preserva bordas pixel-perfect sem a suavização das IAs.
- **Controle de Tolerância**: Ajuste suave para imagens comprimidas ou leves gradientes.
- **Modo Contíguo (Flood-fill)**: Remove apenas o fundo conectado às bordas, mantendo intactas as cores internas do personagem.
- **Auto-Detecção**: Seleção de cor automática baseada nos cantos da imagem.

---

## 🖼️ Visão Geral da Aplicação

### Editor Interativo
- **Comparar & Inspector**: `Comparar` alterna a visualização original × resultado na tela; o botão `Inspector` mostra ou oculta o painel de etapas da tarefa.
- **Zoom & Pan**: De 50% a 3200% centrado na posição do cursor do mouse (`Ctrl + Roda do mouse`), com botões `−`/`+`, `Ajustar` e `1:1` na barra de ferramentas.
- **Fundo de Pré-visualização**: Alterne entre xadrez de transparência, branco, escuro ou cor personalizada.
- **Arraste Direto para Fora**: Arraste a imagem recortada diretamente da tela para o Discord, navegador ou explorador de arquivos.

### Aba Modelos
Baixe, verifique ou apague modelos com um clique. Os arquivos são armazenados localmente (`~/.local/share/aletheia/models` no Linux, `%APPDATA%/aletheia/models` no Windows) e ficam imediatamente disponíveis tanto na interface gráfica quanto no CLI (com suporte retrocompatível aos caminhos antigos).

![Aba Modelos](docs/images/pt/aletheia-models.png)

### Processamento em Lote
Indique a pasta de entrada e a pasta de saída para processar centenas de imagens em fila.
- Operação assíncrona em segundo plano com barra de progresso e botão **Cancelar**.
- Nomenclatura sem colisões: arquivos existentes nunca são sobrescritos (sufixos automáticos `_rembg_1.png`).

![Aba de Processamento em Lote](docs/images/pt/aletheia-batch.png)

### Ajuda e Atalhos Integrados
Pressione `F1` ou abra a aba **Ajuda** para acessar o manual rápido, explicação de ferramentas e tabela de atalhos.

![Aba Ajuda](docs/images/pt/aletheia-help.png)

### Preferências
Um único diálogo reúne a aparência (7 temas), o idioma e o provedor de execução de IA. As alterações aplicam de imediato ou após reiniciar, e ficam guardadas para as sessões futuras.

![Diálogo de Preferências com o tema meia-noite](docs/images/pt/aletheia-preferences.png)

---

## ⌨️ Atalhos de Teclado

| Atalho | Ação |
| :--- | :--- |
| `Ctrl+O` | Abrir arquivo de imagem |
| `Ctrl+V` | Colar imagem da área de transferência |
| `Ctrl+S` | Salvar imagem processada |
| `Ctrl+C` / `Ctrl+Shift+C` | Copiar recorte para a área de transferência |
| `Ctrl+Z` | Desfazer retoque da máscara |
| `Ctrl+Y` / `Ctrl+Shift+Z` | Refazer retoque da máscara |
| `Ctrl+D` | Processar / Recalcular recorte |
| `Ctrl + Roda` / `Ctrl+±` | Aumentar / Diminuir zoom |
| `Ctrl+0` | Ajustar imagem à janela |
| `Ctrl+1` | Zoom 1:1 (100%) |
| `F1` | Abrir aba de Ajuda |

---

## 🌐 Idiomas / Languages

O programa está disponível em **Português do Brasil**, **English**, **Español**, **Français**, **Deutsch** e **Italiano**. O idioma é detetado automaticamente a partir da localidade do sistema e pode ser alterado em **Preferências** (a alteração é aplicada ao reiniciar). A variável de ambiente `ALETHEIA_LANG=pt|en|es|fr|de|it` também pode ser usada para forçar um idioma.

The app is available in **Brazilian Portuguese**, **English**, **Spanish**, **French**, **German** and **Italian**. The language is detected automatically from the system locale and can be changed in **Preferences** (applied on restart). The environment variable `ALETHEIA_LANG=pt|en|es|fr|de|it` can also be used to select a language.

Novos idiomas podem ser adicionados em `translations/`: dicionários JSON embutidos para idiomas extra (ex.: `aletheia_es.json`) e ficheiros `.ts` gerados para o Qt Linguist (veja `translations/README.md`).

New languages can be added in `translations/`: embedded JSON dictionaries for extra languages (e.g. `aletheia_fr.json`) and generated `.ts` files for Qt Linguist (see `translations/README.md`).

## 🔧 Variáveis de Ambiente

| Variável | Valores | Descrição |
|---|---|---|
| `ALETHEIA_LANG` | `pt`, `en`, `es`, `fr`, `de`, `it` | Idioma da interface |
| `ALETHEIA_PROVIDER` | `auto`, `cpu`, `cuda`, `dml`, `coreml` | Provider de execução ONNX (GPU se disponível) |
| `ALETHEIA_THEME` | `light`, `dark`, `system`, `midnight`, `ocean`, `sand`, `contrast` | Tema da GUI |
| `ALETHEIA_NO_UPDATE_CHECK` | qualquer | Desativa verificação de atualizações (GUI) |
| `ALETHEIA_ONNX_DIR` | caminho | Diretório personalizado do ONNX Runtime (build) |
| `BG_REMOVER_LANG` / `BG_REMOVER_THEME` | (legacy) | Aliases antigos, ainda funcionam |

Veja [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) para problemas comuns e [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) para o pipeline interno.

---

## 💻 Linha de Comando (CLI)

O executável standalone `aletheia_cli` permite automação em scripts, servidores sem tela e pipelines de processamento:

```bash
# Processar uma pasta em lote
aletheia_cli /caminho/para/fotos -o /caminho/para/saida

# Processar uma única imagem
aletheia_cli foto.png -o foto_rembg.png

# Especificar modelo ONNX e formato WebP
aletheia_cli /caminho/para/fotos -o /caminho/para/saida -m modelo.onnx -f webp

# Processar 4 imagens em paralelo (1 = sequencial, o padrão)
aletheia_cli /caminho/para/fotos -o /caminho/para/saida -j 4

# Exportar JPEG com qualidade 92
aletheia_cli /caminho/para/fotos -o /caminho/para/saida -f jpg --quality 92

# PNG com compressão máxima
aletheia_cli /caminho/para/fotos -o /caminho/para/saida -f png --png-compression 9

# Redimensionar e rotacionar
aletheia_cli foto.png -o saida.png --resize 1000x1000 --rotate 90

# Recorte normalizado (x,y,largura,altura em 0..1)
aletheia_cli foto.png -o saida.png --crop 0.1,0.1,0.8,0.8

# Chroma key com descontaminação e suavização
aletheia_cli sprite.png --chroma-key '#00ff00' --despill 80 --feather 1

# Sintaxe posicional clássica
aletheia_cli <pasta_entrada> [pasta_saida] [modelo.onnx]

# Consultar versão e opções disponíveis
aletheia_cli --help
aletheia_cli --version
```
Opções completas da CLI:
- `-o, --output` — diretório/arquivo de saída
- `-m, --model` — caminho do modelo ONNX
- `--max-megapixels N` — tamanho máximo da imagem de entrada em MP (padrão 100; 0 = sem limite)
- `-f, --format` — png, jpg ou webp
- `-j, --jobs` — imagens em paralelo (1 = sequencial)
- `--quality N` — qualidade JPEG/WebP (1-100)
- `--png-compression N` — compressão PNG (0-9)
- `--threshold N` — limiar alfa (0-255)
- `--clean-noise` — tornar transparentes pixels abaixo do limiar alfa
- `--refine-intensity N` — intensidade do refinamento de bordas (0-100)
- `--sticker` / `--sticker-width N` / `--sticker-color #RRGGBB` — contorno de sticker
- `--shadow` / `--shadow-blur` / `--shadow-offset-x` / `--shadow-offset-y` / `--shadow-opacity` — sombra projetada
- `--background #RRGGBB` — fundo sólido de saída
- `--resize W[×H]` — tamanho final
- `--rotate N` — 0, 90, 180 ou 270 graus
- `--crop x,y,l,h` — recorte normalizado (0..1)
- `--chroma-key #RRGGBB` — remoção por cor em vez de IA
- `--chroma-tolerance N` — tolerância da cor-chave (0-100)
- `--chroma-contiguous` — remove apenas cor conectada às bordas
- `--chroma-soft-edges` — desativa bordas rígidas de Pixel Art
- `--despill N` — descontaminação da cor-chave (0-100)
- `--feather N` — raio de suavização da máscara (0-5)
- `--no-metadata` — não copia EXIF/GPS/texto dos metadados
- `--flip-h` / `--flip-v` — espelhar horizontal / vertical
- `--autocrop` — recortar margens transparentes à volta do assunto
- `--background-image <ficheiro>` — fundo de saída a partir de uma imagem
- `--background-blur N` — original desfocado como fundo (raio 0-80)
- `--preset <nome>` — `standard`, `ecommerce`, `sticker` ou `portrait` (flags explícitas têm prioridade)
- `--edge-offset N` — expandir (+) ou contrair (-) a borda da máscara alfa (-20 a 20 px)

---

## 🔨 Compilar a Partir do Código-Fonte

### Pré-requisitos
- Compilador C++17 (GCC 11+, Clang 14+ ou MSVC 2022)
- **CMake 3.16+**
- **Qt 6** (`QtCore`, `QtGui`, `QtWidgets`, `QtNetwork`, `QtConcurrent`)
- Opcional: `qt6-image-formats-plugins` para suporte ao formato WebP

### Linux (Ubuntu / Debian)
```bash
sudo apt update && sudo apt install -y build-essential cmake qt6-base-dev qt6-image-formats-plugins
git clone https://github.com/MarielCarlosFrias/Aletheia.git
cd aletheia
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBG_REMOVER_FETCH_ONNX_RUNTIME=ON
cmake --build build -j 2
./build/aletheia
```

### Windows (Visual Studio 2022)
```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DINSTALLED=ON -DBG_REMOVER_FETCH_ONNX_RUNTIME=ON
cmake --build build --config Release --parallel
```

### macOS (Universal2)
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DINSTALLED=ON \
  -DBG_REMOVER_FETCH_ONNX_RUNTIME=ON \
  -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"
cmake --build build --parallel
open build/Aletheia.app
```

> As opções `BG_REMOVER_*` mantêm o prefixo antigo para não quebrar scripts
> de compilação existentes.

---

## 📁 Estrutura do Repositório

```text
aletheia/
├── src/
│   ├── core/                        # Motor independente de UI
│   │   ├── backgroundremover.cpp/.h # Inferência ONNX e geração da máscara
│   │   ├── imagepostprocessor.cpp/.h# Filtros alpha, Chroma Key e composição
│   │   ├── batchprocessor.cpp/.h    # Processamento em lote assíncrono
│   │   ├── batchplan.h              # Plano de arquivos e validações
│   │   ├── modelmanager.cpp/.h      # Catálogo e download de modelos
│   │   ├── modelvalidator.cpp/.h    # Verificação de integridade/SHA256
│   │   ├── modelpathresolver.cpp/.h # Resolução de caminhos nos vários SOs
│   │   ├── editorlogic.cpp/.h       # Lógica do editor sem widgets (export, fundos, save)
│   │   ├── recentfiles.cpp/.h       # Lista de ficheiros recentes persistida
│   │   ├── savepath.h               # Extensão coerente com formato de saída
│   │   ├── processingoptions.h      # Opções unificadas de processamento
│   │   ├── presets.h                # Predefinições do painel de opções
│   │   ├── exportformat.h           # Mapeamento formato ↔ combo da GUI
│   │   └── i18n.h                   # Deteção e mensagens multilíngue
│   ├── gui/                         # Interface gráfica (Qt6 Widgets)
│   │   ├── main.cpp                 # Ponto de entrada da GUI
│   │   ├── mainwindow.cpp/.h        # Janela principal, abas e controlos
│   │   ├── optionspanel.cpp/.h      # Widgets do inspector por etapa da tarefa
│   │   ├── previewinspector.cpp/.h  # Pré-visualização do resultado e zoom
│   │   ├── batchtabcontroller.cpp/.h# Pasta, plano e progresso da aba Lote
│   │   ├── inferenceworker.cpp/.h   # Worker de inferência ONNX em segundo plano
│   │   ├── maskeditcanvas.cpp/.h    # Tela de retoque manual com pincel
│   │   ├── preferencesdialog.cpp/.h # Diálogo de aparência, idioma e runtime
│   │   ├── helpwidget.cpp/.h        # Aba Ajuda integrada
│   │   ├── uiicons.cpp/.h           # Conjunto de ícones vetoriais por paleta
│   │   ├── collapsiblesection.cpp/.h# Secções colapsáveis do inspector
│   │   ├── emptystatecard.cpp/.h    # Cartão de estado vazio (arrastar/soltar)
│   │   ├── elidelabel.cpp/.h        # Rótulo que elide conforme a largura
│   │   ├── updatechecker.cpp/.h     # Verificação silenciosa de atualizações
│   │   └── apptheme.cpp/.h          # Motor de paleta com 7 temas (Sistema, Claro, Escuro, Meia-noite, Oceano, Areia, Alto Contraste)
│   └── cli/                         # Linha de comandos (CLI)
│       └── main_cli.cpp             # Ponto de entrada do executável CLI
├── tests/                           # Testes unitários automatizados (CTest)
│   ├── test_postprocessing.cpp      # Testes de filtros e remoção por cor
│   ├── test_batchprocessor.cpp      # Teste do processamento em lote
│   ├── test_batchplan.cpp           # Teste de planeamento de ficheiros
│   ├── test_modelpath.cpp           # Teste de resolução de caminhos
│   ├── test_modelvalidator.cpp      # Teste de validação de modelos
│   ├── test_savepath.cpp            # Teste de caminhos de salvamento
│   ├── test_imageformats.cpp        # Teste de formatos de imagem
│   ├── test_inference.cpp           # Teste de inferência do modelo leve
│   ├── test_theme.cpp               # Testes de paleta e estilos dos temas
│   ├── test_ui_visuals.cpp          # Capturas de docs offscreen e checks de UI
│   └── test_gui.cpp                 # Teste de fumo da interface offscreen
├── assets/                          # Ficheiros de integração com o sistema
│   ├── aletheia.svg                 # Ícone vetorial da aplicação
│   ├── aletheia.png                 # Ícone raster para janelas/taskbar
│   ├── aletheia.icns                # Ícone do bundle macOS
│   ├── aletheia.desktop             # Atalho de lançador Linux
│   ├── aletheia_cli.1               # Manual UNIX (man page)
│   └── io.github.MarielCarlosFrias.Aletheia.metainfo.xml # Metadados AppStream
├── docs/                            # Documentação e capturas de ecrã
├── .github/                         # Workflows de CI/CD e Releases
├── CMakeLists.txt                   # Configuração e regras de compilação
├── README.md                        # Documentação em Inglês
└── README.pt.md                     # Documentação em Português
```

---

## 🧪 Executar Testes

Execute a suíte de testes completa com o `ctest`:
```bash
ctest --test-dir build --output-on-failure
```

---

## 📄 Licença e Créditos

- **Licença**: Distribuído sob a licença permissiva [MIT](LICENSE).
- **Modelos de IA**:
  - [U²-Net](https://github.com/xuebinqin/U-2-Net) por Xuebin Qin et al.
  - Distribuição ONNX via [rembg](https://github.com/danielgatis/rembg).
  - [BRIA RMBG-1.4 / 2.0](https://bria.ai/) por BRIA AI.
  - [BiRefNet](https://github.com/ZhengPeng7/BiRefNet) por Peng Zheng et al.

---

⭐ **Achou o Aletheia útil?** Considere dar uma [estrela no GitHub](https://github.com/MarielCarlosFrias/Aletheia) — ajuda outras pessoas a descobrirem o projeto!
