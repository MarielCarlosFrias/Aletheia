# GitHub Page Refresh Implementation Plan (README atualizado + capturas EN/PT)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Refresh the repository's GitHub page: new real screenshots of the 1.5.0 UI in two languages (EN for `README.md`, PT for `README.pt.md`) and README text audited against the current code.

**Architecture:** Reuse the existing offscreen capture mechanism `tests/test_ui_visuals.cpp` (already supports `ALETHEIA_SCREENSHOT_DIR`, `ALETHEIA_TEST_IMAGE` demo mode, `ALETHEIA_BATCH_IN/OUT`, `ALETHEIA_DATA_HOME`) with a minimal language-neutral tweak; generate a demo photo outside the repo; run the test twice (en/pt); select frames into `docs/images/{en,pt}/`; audit and update both READMEs; commit and push.

**Tech Stack:** C++17/Qt 6 Widgets (offscreen capture), CMake/CTest, bash, `generate_image` (Code Mode tool) for the demo photo.

**Spec:** `docs/superpowers/specs/2026-12-16-github-page-refresh-design.md`

## Global Constraints

- No new dependencies; program behavior unchanged (only test tweak + docs).
- `ALETHEIA_LANG` defaults to `pt` only when the env var is unset (CI matrix stays deterministic).
- Demo assets live in `/tmp/aletheia-demo/` (readable paths visible in captures, same convention as current screenshots); screenshots dir in `/tmp/opencode/`.
- Commit messages follow repo style: conventional prefix + PT description (e.g. `test:`, `docs:`, `chore:`).
- Capture size 1320×860, dark theme base for editor/models/batch/help; preferences may use `midnight`.

## Review Focus

- EN captures that still render PT strings (i18n env read happens at window construction; the test's hardcoded `qputenv` would win) — pinned by Task 3 visual check of one EN capture.
- AI demo run silently failing (model not pre-seeded → error dialog in capture) — pinned by Task 3: `jobFinished` reached + visual check.
- Broken image links after moving PNGs to `docs/images/{en,pt}/` — pinned by Task 4 grep that every `![...]` path in both READMEs exists on disk.
- Stale factual claims left in READMEs (zoom "400%", 7-model catalog missing Human Seg) — pinned by Task 4 grep for `400%` and catalog names.
- `ui_visuals_test` still green for the non-demo (CI) path after the test rewrite — pinned by Task 1 ctest run.

---

### Task 1: Language-neutral capture in `test_ui_visuals`

**Files:**
- Modify: `src/gui/optionspanel.cpp` (add one objectName)
- Modify: `tests/test_ui_visuals.cpp` (env default + objectName-based lookup + demo mode uses AI)
- Test: `tests/test_ui_visuals.cpp` (run via ctest and direct invocation)

**Interfaces:**
- Produces: objectName `detectKeyColorButton` on `w.btnAutoDetectKeyColor`; test binary `build/test_ui_visuals` accepting `ALETHEIA_LANG` from the environment; demo mode (`ALETHEIA_TEST_IMAGE` set) runs **AI** removal in editor and batch (model pre-seeded by Task 2), non-demo keeps color mode.

- [ ] **Step 1: Add objectName in `src/gui/optionspanel.cpp`**

After `w.btnAutoDetectKeyColor->setToolTip(...)` (≈line 146) add:
`w.btnAutoDetectKeyColor->setObjectName("detectKeyColorButton");`
(`btnRemoveByColor` keeps `"primaryAction"`; disambiguation by visibility below.)

- [ ] **Step 2: Rework `runColorRemoval` in `tests/test_ui_visuals.cpp` (≈lines 161-210)**

Replace the text-based lookup with:
- demo mode: leave `removalMethod` combo at 0 (AI), click the **visible** `QPushButton` with objectName `primaryAction`, wait `jobFinished` (keep existing guard/event-loop code).
- non-demo: `combo->setCurrentIndex(1)` + `spin()`, then click the visible `primaryAction` (the color one), wait `jobFinished`.
- `detectFirst`/tolerance code is no longer needed (AI mode does not use it): delete it and the `detect` lookup; keep the `detectKeyColorButton` objectName added in Step 1 (harmless, improves future tests).
- Keep the 60 s guard and `CHECK(done, ...)`.

- [ ] **Step 3: Make the batch section language/AI-aware (≈lines 300-303)**

Change `if (auto* method = window->findChild<QComboBox*>("removalMethod")) method->setCurrentIndex(1);` to only run when `!g_demoMode` (batch uses AI in demo, color in CI matrix).

- [ ] **Step 4: Default `ALETHEIA_LANG` only when unset (≈line 360)**

Replace `qputenv("ALETHEIA_LANG", "pt");` with:
```cpp
if (qgetenv("ALETHEIA_LANG").isEmpty())
    qputenv("ALETHEIA_LANG", "pt");
```

- [ ] **Step 5: Build and run the CI (non-demo) path**

Run: `cmake --build build -j --target test_ui_visuals && ctest --test-dir build -R ui_visuals --output-on-failure`
Expected: PASS ("TODOS OS TESTES VISUAIS DA UI PASSARAM"), captures written to temp dir, UI in PT.

- [ ] **Step 6: Commit**

```bash
git add src/gui/optionspanel.cpp tests/test_ui_visuals.cpp
git commit -m "test: capturas de docs neutras quanto a idioma (objectNames + modo demo IA)"
```

---

### Task 2: Demo assets (photo, batch folder, seeded model)

**Files:**
- Create (outside repo): `/tmp/aletheia-demo/demo.png`, `/tmp/aletheia-demo/Fotos/foto-{1,2,3}.png`, `/tmp/aletheia-demo/data/aletheia/models/u2netp.onnx`, `/tmp/aletheia-demo/Fotos/recortes/`

**Interfaces:**
- Consumes: env vars read by `test_ui_visuals` (`ALETHEIA_TEST_IMAGE`, `ALETHEIA_BATCH_IN`, `ALETHEIA_BATCH_OUT`, `ALETHEIA_DATA_HOME`).
- Produces: the asset layout Task 3 passes to the capture runs.

- [ ] **Step 1: Generate the demo photo**

Use `generate_image` (Code Mode): a product photo with a rich but clean background (e.g. "glossy ceramic coffee mug with saucer on a rustic wooden desk, softly blurred café background, centered subject, product photography, 1280×960"). Save as `/tmp/aletheia-demo/demo.png`. AI segmentation does not need a uniform background.

- [ ] **Step 2: Build the batch folder**

`mkdir -p /tmp/aletheia-demo/Fotos /tmp/aletheia-demo/Fotos/recortes`; copy `demo.png` to `foto-1.png`; make `foto-2.png`/`foto-3.png` variants with the built CLI (`build/aletheia_cli demo.png -o foto-2.png --flip-h` etc.) or ffmpeg. Names keep the convention visible in current screenshots (`foto-1.png`…).

- [ ] **Step 3: Seed the model dir**

`mkdir -p /tmp/aletheia-demo/data/aletheia/models && cp u2netp.onnx /tmp/aletheia-demo/data/aletheia/models/` (repo-root `u2netp.onnx`, checksum `309c8469…` matches the catalog).

- [ ] **Step 4: Commit** — none (throwaway assets outside the repo).

---

### Task 3: Capture EN + PT, select frames, place in `docs/images/{en,pt}`

**Files:**
- Create: `docs/images/en/{aletheia-editor,aletheia-models,aletheia-batch,aletheia-help,aletheia-preferences}.png`
- Create: `docs/images/pt/` (same five names)
- Delete: `docs/images/aletheia-{editor,models,batch,help}.png` (old root-level files)

**Interfaces:**
- Consumes: Task 1 binary + Task 2 assets.
- Produces: the exact image paths Task 4 references.

- [ ] **Step 1: Run captures (PT and EN)**

```bash
for L in pt en; do
  ALETHEIA_LANG=$L ALETHEIA_TEST_IMAGE=/tmp/aletheia-demo/demo.png \
  ALETHEIA_DATA_HOME=/tmp/aletheia-demo/data \
  ALETHEIA_BATCH_IN=/tmp/aletheia-demo/Fotos \
  ALETHEIA_BATCH_OUT=/tmp/aletheia-demo/Fotos/recortes \
  ALETHEIA_SCREENSHOT_DIR=/tmp/opencode/shots-$L \
  ./build/test_ui_visuals
done
```
Expected: exit 0, `editor-result-dark-1320x860.png` etc. written per language.

- [ ] **Step 2: Visually inspect and select frames**

Read `editor-result-dark-1320x860.png` (EN+PT), `models-available-dark-1320x860.png`, `batch-completed-dark-1320x860.png`, `help-dark-1320x860.png`, `preferences-midnight-1320x860.png`. Verify: EN set shows English strings; result shows a clean AI cutout (no dialog, no halo); batch log shows real `[OK]` lines. If a frame is bad (halo/dialog/cut), adjust the demo photo or tolerance and re-run — this is the visual feedback loop.

- [ ] **Step 3: Place and remove old images**

```bash
mkdir -p docs/images/en docs/images/pt
cp /tmp/opencode/shots-en/editor-result-dark-1320x860.png docs/images/en/aletheia-editor.png
# …models/batch/help/preferences same mapping…
cp /tmp/opencode/shots-pt/… docs/images/pt/…
git rm -q docs/images/aletheia-editor.png docs/images/aletheia-models.png docs/images/aletheia-batch.png docs/images/aletheia-help.png
```

- [ ] **Step 4: Commit**

```bash
git add docs/images
git commit -m "docs: novas capturas da UI 1.5.0 em EN e PT (docs/images/{en,pt})"
```

---

### Task 4: README audit + update (EN + PT)

**Files:**
- Modify: `README.md`, `README.pt.md`

**Interfaces:**
- Consumes: `docs/images/{en,pt}/*.png` from Task 3.

- [ ] **Step 1: Fix stale facts (verified in code)**

Both READMEs:
- Zoom: "50% to 400%" → **50–3200%** (`previewinspector.cpp:64` `qBound(50, percent, 3200)`).
- Editor section: replace "Split Slider" description with current controls — **Comparar** (`viewModeActive`), **Inspector** toggle (`inspectorToggleButton`), toolbar zoom `−/+`, **Ajustar**, **1:1**, **Ver** menu (mask preview `Ctrl+M`).
- Model catalog line: add **U²-Net Human Seg** (catalog has 9 entries, `modelmanager.cpp:155-202`).
- Repo tree: `apptheme` line "Dark/Light theme palette engine" → 7-theme palette engine; add new files (`preferencesdialog`, `uiicons`, `previewinspector`, `collapsiblesection`, `emptystatecard`, `elidelabel`, `batchtabcontroller`, `optionspanel`, `inferenceworker`, `updatechecker`; core: `editorlogic`, `recentfiles`, `presets.h`, `exportformat.h`).
- Shortcuts table: verify each row against `mainwindow.cpp` actions (Ctrl+M already confirmed at :2696); fix any drift.

- [ ] **Step 2: Add Preferences section + new image paths**

New short subsection "Preferences" (single dialog: Aparência / Idioma / AI runtime) with `![Preferences](docs/images/<lang>/aletheia-preferences.png)`; repoint all five image refs to `docs/images/en/…` in `README.md` and `docs/images/pt/…` in `README.pt.md`; keep alt texts localized.

- [ ] **Step 3: Verify links and claims**

Run: `grep -o 'docs/images/[^)]*' README.md README.pt.md | sort -u` and check each file exists; `grep -n '400%' README.md README.pt.md` → no match.

- [ ] **Step 4: Commit**

```bash
git add README.md README.pt.md
git commit -m "docs: READMEs atualizados para 1.5.0 (capturas EN/PT, preferências, correções de factualidade)"
```

---

### Task 5: Push

**Files:** none.

- [ ] **Step 1: Push** `git push origin main`. If SSH auth fails, stop and report to the user (do not force).
- [ ] **Step 2: Full local gate** — `ctest --test-dir build -R "ui_visuals|gui|theme" --output-on-failure` green.