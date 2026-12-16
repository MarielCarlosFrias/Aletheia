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
[![Platforms](https://img.shields.io/badge/platforms-Linux%20%7C%20Windows%20%7C%20macOS-blue.svg)](#downloads)

**Fast, private, 100% offline background removal for images.**  
Named after the ancient Greek concept **Aletheia** (*Ἀλήθεια* — the disclosure, un-veiling, or revealing of what was hidden by removing what obscures it).

Powered by modern deep learning models (U²-Net, BRIA RMBG, BiRefNet) and color-based Chroma Key / Pixel Art extraction, running natively in C++ with Qt 6 and ONNX Runtime.

No cloud uploads, no API subscriptions, no telemetry. Your photos and data never leave your device.

![Aletheia Editor: original image on the left, background removed with preview controls on the right](docs/images/en/aletheia-editor.png)

> Screenshot demo photo: "Orange tabby cat sitting on fallen leaves" by Hisashi (Japan), [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Orange_tabby_cat_sitting_on_fallen_leaves-Hisashi-01.jpg), [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0) — modified (background removed) for these captures.

---

## ⚡ Key Highlights

- 🔒 **100% Private & Local**: All inference and image processing occur strictly on your local machine.
- 🚀 **CPU-Optimized**: High-performance ONNX Runtime inference without requiring a dedicated or expensive GPU.
- 🎨 **Chroma Key & Pixel Art Mode**: Dedicated color removal tool for 2D sprites, pixel art, green screen, or solid backgrounds with configurable tolerance and contiguous flood-fill.
- 🤖 **One-Click Model Catalog**: Built-in downloader for state-of-the-art models (**U²-Netp**, **U²-Net**, **U²-Net Human Seg**, **BRIA RMBG 1.4**, **BRIA RMBG 2.0**, **BiRefNet**, **Silueta**, **ISNet**) with automatic SHA256 integrity verification.
- ✂️ **Export & Finishing Tools**:
  - **Auto-Crop**: Trim excess transparent margins around your subject automatically.
  - **Sticker Effect**: Add customizable solid outline borders (width and color).
  - **Drop Shadow**: Generate smooth, adjustable drop shadows with opacity and blur controls.
- 🖌️ **Manual Mask Refinement**: Brush tool with **Restore** and **Erase** modes for fine hair, delicate contours, or stray artifacts.
- ↩️ **Multi-Level Undo / Redo**: Freely experiment with changes using `Ctrl+Z` and `Ctrl+Y`.
- 📁 **High-Speed Batch Processing**: Convert entire folders of images in bulk via the GUI or CLI with non-blocking worker threads.
- 📋 **Seamless Desktop Workflow**: Paste images directly from clipboard (`Ctrl+V`), copy results (`Ctrl+C`), and drag-and-drop images in or out of the application.
- 🌓 **Seven Appearance Themes**: Light, Dark, System, Midnight, Ocean, Sand and High contrast — one consistent design system, switchable in **Preferences** with persistent settings.

---

<a id="downloads"></a>

## 📥 Pre-Built Downloads (No Compile Needed)

Ready-to-use binaries are automatically generated and tested for every release on GitHub:

👉 [**Download the Latest Release**](https://github.com/MarielCarlosFrias/Aletheia/releases/latest)

| Platform | Package | Description |
| :--- | :--- | :--- |
| **Windows** | `aletheia_*_win64.zip` | Portable standalone package. Extract and run `aletheia.exe` (Qt, ONNX Runtime and default model included). |
| **macOS** | `aletheia_*_macos_universal2.zip` | Universal2 `Aletheia.app` bundle for both **Apple Silicon (M1/M2/M3/M4)** and **Intel** Macs. Drag to `/Applications`. CLI included. |
| **Linux (Universal)** | `aletheia_*_amd64.AppImage` | Standalone executable for any modern Linux distro. Run `chmod +x` and execute. |
| **Ubuntu / Debian** | `aletheia_*_amd64.deb` | Native Debian package integrating desktop launchers, man page, and system icons. |

To verify the integrity of any downloaded asset against the official release checksums:
```bash
sha256sum --check SHA256SUMS
```

Releases that ship a detached signature (`SHA256SUMS.asc`) can additionally be verified with the maintainer's GPG key:
```bash
gpg --verify SHA256SUMS.asc SHA256SUMS
sha256sum --check SHA256SUMS
```

---

## 🛠️ Modes of Operation

### 1. AI Segmentation Mode
Uses trained deep learning neural networks to segment foreground objects from complex backgrounds (portraits, products, animals, nature):
- **U²-Netp (Default)**: Ultra-fast and lightweight (~4.5 MB), ideal for standard everyday tasks on low-power CPUs.
- **BRIA RMBG 1.4 & 2.0**: High-precision segmentation developed for professional product photography and portraits.
- **BiRefNet**: State-of-the-art bilateral reference network for intricate edges and fine details.
- **ISNet / U²-Net (Full)**: High-resolution segmentation for complex outlines.

### 2. Color / Chroma Key & Pixel Art Mode
For pixel art graphics, game sprites, green screens, or illustrations on solid backgrounds where AI models might blur crisp pixel borders:
- **Exact Color Matching**: Perfect 1:1 color keying preserving pixel-art boundaries.
- **Tolerance Slider**: Smooth adjustment for compressed JPEGs or subtle gradients.
- **Contiguous Mode**: Remove only background connected to the image edges, preserving inner colors of characters or objects.
- **Auto-Detect**: One-click corner color sampling.

---

## 🖼️ Application Overview

### Interactive Editor
- **Compare & Inspector**: `Compare` toggles original-vs-result viewing on the canvas; the `Inspector` button shows or hides the step-by-step task panel.
- **Zoom & Pan**: Zoom from 50% to 3200% centered on your mouse cursor (`Ctrl + Wheel`), with `−`/`+`, `Fit` and `1:1` buttons in the toolbar.
- **Background Choice**: Inspect cutouts over checkerboard transparency, solid white, dark, or custom colored backgrounds.
- **Direct Drag-Out**: Drag the finished cutout straight from the preview canvas into your file manager, Discord, browser, or photo editor.

### Model Manager Tab
Download, verify, or remove additional models with a single click. Downloaded models are stored locally (`~/.local/share/aletheia/models` on Linux, `%APPDATA%/aletheia/models` on Windows) and instantly available across both GUI and CLI (with automatic fallback to legacy directories).

![Model Manager Tab](docs/images/en/aletheia-models.png)

### Batch Processing
Select an input folder, an output destination, and process hundreds of images in sequence.
- Non-blocking background worker with progress bar, log, and **Cancel** button.
- Collision-free naming: existing output files are never overwritten (automatic numbered variations like `_rembg_1.png`).

![Batch Processing Tab](docs/images/en/aletheia-batch.png)

### Integrated Help & Shortcuts
Press `F1` or open the **Help** tab for a quickstart guide, tool explanations, and complete shortcut references.

![Help Tab](docs/images/en/aletheia-help.png)

### Preferences
A single dialog gathers appearance (7 themes), language and the AI execution provider. Changes apply immediately or after restarting, and are saved for future sessions.

![Preferences dialog showing the Midnight theme](docs/images/en/aletheia-preferences.png)

---

## ⌨️ Keyboard Shortcuts

| Shortcut | Action |
| :--- | :--- |
| `Ctrl+O` | Open image file |
| `Ctrl+V` | Paste image from clipboard |
| `Ctrl+S` | Save processed image |
| `Ctrl+C` / `Ctrl+Shift+C` | Copy cutout to clipboard |
| `Ctrl+Z` | Undo mask edit |
| `Ctrl+Y` / `Ctrl+Shift+Z` | Redo mask edit |
| `Ctrl+D` | Run background removal |
| `Ctrl + Wheel` / `Ctrl+±` | Zoom in / Zoom out |
| `Ctrl+0` | Fit image to window |
| `Ctrl+1` | Zoom 1:1 (100%) |
| `F1` | Open Help tab |

---

## 🌐 Idiomas / Languages

O programa está disponível em **Português do Brasil**, **English**, **Español**, **Français**, **Deutsch** e **Italiano**. O idioma é detetado automaticamente a partir da localidade do sistema e pode ser alterado em **Preferências** (a alteração é aplicada ao reiniciar). A variável de ambiente `ALETHEIA_LANG=pt|en|es|fr|de|it` também pode ser usada para forçar um idioma.

The app is available in **Brazilian Portuguese**, **English**, **Spanish**, **French**, **German** and **Italian**. The language is detected automatically from the system locale and can be changed in **Preferences** (applied on restart). The environment variable `ALETHEIA_LANG=pt|en|es|fr|de|it` can also be used to select a language.

Novos idiomas podem ser adicionados em `translations/`: dicionários JSON embutidos para idiomas extra (ex.: `aletheia_es.json`) e ficheiros `.ts` gerados para o Qt Linguist (veja `translations/README.md`).

New languages can be added in `translations/`: embedded JSON dictionaries for extra languages (e.g. `aletheia_fr.json`) and generated `.ts` files for Qt Linguist (see `translations/README.md`).

## 🔧 Environment Variables

| Variable | Values | Description |
|---|---|---|
| `ALETHEIA_LANG` | `pt`, `en`, `es`, `fr`, `de`, `it` | Interface language |
| `ALETHEIA_PROVIDER` | `auto`, `cpu`, `cuda`, `dml`, `coreml` | ONNX execution provider (GPU if available) |
| `ALETHEIA_THEME` | `light`, `dark`, `system`, `midnight`, `ocean`, `sand`, `contrast` | GUI theme |
| `ALETHEIA_NO_UPDATE_CHECK` | any | Disable update check (GUI) |
| `ALETHEIA_ONNX_DIR` | path | Custom ONNX Runtime directory (build) |
| `BG_REMOVER_LANG` / `BG_REMOVER_THEME` | (legacy) | Old aliases, still work |

See [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) for common issues and [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the internal pipeline.

The execution provider can also be selected in **Preferences** (AI runtime).
The choice is saved for future sessions and takes effect when the model is next
loaded; `ALETHEIA_PROVIDER` remains available as an environment override.

While editing a mask, use `[` and `]` to decrease or increase the brush radius.
The View menu also provides an alpha-only mask preview (`Ctrl+M`).

---

## 💻 Command Line Interface (CLI)

The package includes a standalone CLI binary (`aletheia_cli`) suitable for headless servers, build scripts, and automation:

```bash
# Basic batch folder processing
aletheia_cli /path/to/input_folder -o /path/to/output_folder

# Process a single image
aletheia_cli photo.png -o photo_rembg.png

# Use a specific ONNX model and export to WebP
aletheia_cli /path/to/input_folder -o /path/to/output -m path/to/model.onnx -f webp

# Process 4 images in parallel (1 = sequential, the default)
aletheia_cli /path/to/input_folder -o /path/to/output -j 4

# JPEG export with quality 92
aletheia_cli /path/to/input_folder -o /path/to/output -f jpg --quality 92

# PNG with maximum compression
aletheia_cli /path/to/input_folder -o /path/to/output -f png --png-compression 9

# Resize and rotate
aletheia_cli photo.png -o out.png --resize 1000x1000 --rotate 90

# Normalized crop (x,y,width,height in 0..1)
aletheia_cli photo.png -o out.png --crop 0.1,0.1,0.8,0.8

# Chroma key with despill and feather
aletheia_cli sprite.png --chroma-key '#00ff00' --despill 80 --feather 1

# Positional legacy syntax
aletheia_cli <input_folder> [output_folder] [model.onnx]

# Check help and version
aletheia_cli --help
aletheia_cli --version
```
Full CLI options:
- `-o, --output` — output directory/file
- `-m, --model` — ONNX model path
- `--max-megapixels N` — maximum input image size in MP (default 100; 0 = no limit)
- `-f, --format` — png, jpg or webp
- `-j, --jobs` — parallel images (1 = sequential)
- `--quality N` — JPEG/WebP quality (1-100)
- `--png-compression N` — PNG compression (0-9)
- `--threshold N` — alpha threshold (0-255)
- `--clean-noise` — make pixels below alpha threshold transparent
- `--refine-intensity N` — edge refinement intensity (0-100)
- `--sticker` / `--sticker-width N` / `--sticker-color #RRGGBB` — sticker outline
- `--shadow` / `--shadow-blur` / `--shadow-offset-x` / `--shadow-offset-y` / `--shadow-opacity` — drop shadow
- `--background #RRGGBB` — solid output background
- `--resize W[×H]` — final size
- `--rotate N` — 0, 90, 180 or 270 degrees
- `--crop x,y,w,h` — normalized crop (0..1)
- `--chroma-key #RRGGBB` — color removal instead of AI
- `--chroma-tolerance N` — chroma key tolerance (0-100)
- `--chroma-contiguous` — remove only border-connected color
- `--chroma-soft-edges` — disable hard Pixel Art edges
- `--despill N` — chroma key despill (0-100)
- `--feather N` — mask feather radius (0-5)
- `--no-metadata` — do not copy EXIF/GPS/text metadata
- `--flip-h` / `--flip-v` — mirror horizontally / vertically
- `--autocrop` — crop transparent margins around the subject
- `--background-image <file>` — output background from an image file
- `--background-blur N` — blurred original as background (radius 0-80)
- `--preset <name>` — `standard`, `ecommerce`, `sticker` or `portrait` (explicit flags override)
- `--edge-offset N` — expand (+) or shrink (-) the alpha mask edge (-20 to 20 px)

---

## 🔨 Building from Source

### Prerequisites
- Modern C++17 compiler (GCC 11+, Clang 14+, or MSVC 2022)
- **CMake 3.16+**
- **Qt 6** (`QtCore`, `QtGui`, `QtWidgets`, `QtNetwork`, `QtConcurrent`)
- Optional: `qt6-image-formats-plugins` for WebP read/write support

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

> The `BG_REMOVER_*` CMake options keep the old prefix so existing build
> scripts continue to work.

---

## 📁 Repository Structure

The project follows a clean, modular C++/Qt layout:

```text
aletheia/
├── src/
│   ├── core/                        # UI-independent engine
│   │   ├── backgroundremover.cpp/.h # ONNX inference & tensor processing
│   │   ├── imagepostprocessor.cpp/.h# Chroma Key, Alpha filters & composition
│   │   ├── batchprocessor.cpp/.h    # Multithreaded batch pipeline
│   │   ├── batchplan.h              # Batch file validation & safety
│   │   ├── modelmanager.cpp/.h      # Model catalog & download management
│   │   ├── modelvalidator.cpp/.h    # Checksum & file integrity validation
│   │   ├── modelpathresolver.cpp/.h # Cross-platform model path resolution
│   │   ├── editorlogic.cpp/.h       # Widget-free editor logic (export, backgrounds, save plan)
│   │   ├── recentfiles.cpp/.h       # Recent-files list persisted in settings
│   │   ├── savepath.h               # Output formatting & collision avoidance
│   │   ├── processingoptions.h      # Unified processing options struct
│   │   ├── presets.h                # Named option-panel presets
│   │   ├── exportformat.h           # Export format <-> combo mapping
│   │   └── i18n.h                   # Lightweight multilingual translation
│   ├── gui/                         # Qt 6 Widgets GUI
│   │   ├── main.cpp                 # GUI entry point
│   │   ├── mainwindow.cpp/.h        # Main application window & tabs
│   │   ├── optionspanel.cpp/.h      # Inspector widgets grouped per task step
│   │   ├── previewinspector.cpp/.h  # Result preview & zoom controls
│   │   ├── batchtabcontroller.cpp/.h# Batch tab folders, plan & progress
│   │   ├── inferenceworker.cpp/.h   # Background ONNX inference worker
│   │   ├── maskeditcanvas.cpp/.h    # Interactive mask brush canvas
│   │   ├── preferencesdialog.cpp/.h # Appearance, language & runtime dialog
│   │   ├── helpwidget.cpp/.h        # Embedded help & documentation tab
│   │   ├── uiicons.cpp/.h           # Palette-aware vector icon set
│   │   ├── collapsiblesection.cpp/.h# Collapsible inspector sections
│   │   ├── emptystatecard.cpp/.h    # Drag-and-drop empty-state card
│   │   ├── elidelabel.cpp/.h        # Width-aware eliding label
│   │   ├── updatechecker.cpp/.h     # Silent GitHub Releases update check
│   │   └── apptheme.cpp/.h          # 7-theme palette engine (System, Light, Dark, Midnight, Ocean, Sand, High Contrast)
│   └── cli/                         # Command Line Interface
│       └── main_cli.cpp             # CLI entry point
├── tests/                           # Automated CTest test suite
│   ├── test_postprocessing.cpp      # Color removal & post-processing tests
│   ├── test_batchprocessor.cpp      # Batch engine test
│   ├── test_batchplan.cpp           # Plan & collision test
│   ├── test_modelpath.cpp           # Path resolution test
│   ├── test_modelvalidator.cpp      # SHA256 integrity test
│   ├── test_savepath.cpp            # Output extension test
│   ├── test_imageformats.cpp        # Image format & WebP test
│   ├── test_inference.cpp           # ONNX inference smoke test
│   ├── test_theme.cpp               # Theme palette & stylesheet tests
│   ├── test_ui_visuals.cpp          # Offscreen documentation captures & UI checks
│   └── test_gui.cpp                 # Headless offscreen GUI smoke tests
├── assets/                          # OS integration assets
│   ├── aletheia.svg                 # Application vector icon
│   ├── aletheia.png                 # Raster icon for windows/taskbars
│   ├── aletheia.icns                # macOS application bundle icon
│   ├── aletheia.desktop             # Linux desktop launcher entry
│   ├── aletheia_cli.1               # UNIX man page documentation
│   └── io.github.MarielCarlosFrias.Aletheia.metainfo.xml # AppStream metadata
├── docs/                            # Screenshots & documentation media
├── .github/                         # Workflows for CI & automated multiplatform releases
├── CMakeLists.txt                   # Root CMake build configuration
├── README.md                        # English documentation (default)
└── README.pt.md                     # Documentação em Português
```

---

## 🧪 Running Tests

Run the full automated test suite using `ctest`:
```bash
ctest --test-dir build --output-on-failure
```

---

## 📄 License & Credits

- **License**: Released under the permissive [MIT License](LICENSE).
- **Core AI Models**:
  - [U²-Net](https://github.com/xuebinqin/U-2-Net) by Xuebin Qin et al.
  - ONNX distribution models by [rembg](https://github.com/danielgatis/rembg).
  - [BRIA RMBG-1.4 / 2.0](https://bria.ai/) by BRIA AI.
  - [BiRefNet](https://github.com/ZhengPeng7/BiRefNet) by Peng Zheng et al.

---

⭐ **Found Aletheia useful?** Consider giving it a [star on GitHub](https://github.com/MarielCarlosFrias/Aletheia) — it helps others discover the project!
