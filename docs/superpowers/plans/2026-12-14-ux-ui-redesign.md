# Aletheia Product-wide UX/UI Redesign Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Reorganize and polish every Aletheia desktop screen so the complete open → remove → refine → export experience is clearer, more accessible and visually coherent without changing processing behavior.

**Architecture:** Keep the C++17/Qt Widgets application and core engine intact. Build a shared semantic theme/icon foundation first, then adapt the existing MainWindow, controllers and catalog in vertical, independently testable UI slices; finish with rendered state-matrix verification.

**Tech Stack:** C++17, Qt 6 Widgets, Qt Test/QTest, QSS, SVG/Qt resources, CMake/CTest.

**Spec:** `docs/superpowers/specs/2026-12-14-ux-ui-redesign-design.md`

## Global Constraints

- Preserve the existing local/private processing model, CLI, ONNX behavior, output correctness and file-collision safety.
- Keep C++17 and Qt Widgets; add no runtime dependency or toolkit migration.
- Keep existing QSettings keys, shortcuts, translations and test-facing object names unless a test is deliberately updated for a behavior-preserving move.
- Route every new visible string through `TR()`; do not invent performance measurements or product claims.
- Use shared `AppTheme` tokens and the new icon helper rather than ad-hoc colors or emoji toolbar icons.
- Support stable appearance IDs `system`, `light`, `dark`, `midnight`, `ocean`, `sand` and `contrast`; preserve legacy settings and validate every theme's semantic colors.
- No horizontal scrolling in the inspector; primary actions must remain usable at 900×600 and 1320×860.
- Existing engine and GUI tests must pass after every task. Run focused tests before the complete suite.

## Review Focus

1. A missing model or invalid folder must not leave Batch busy/progress visible after an early return — pinned by `test_batch_tab.cpp` in Task 5.
2. Long PT-BR labels and paths must elide/wrap instead of clipping primary controls at 900×600 — pinned by GUI geometry checks in Tasks 2–4 and the rendered matrix in Task 8.
3. An unverified, interrupted or corrupt model download must never display “integrity verified” — preserve validation assertions and pin status semantics in `test_models.cpp` in Task 6.
4. No-image, processing and result-ready states must expose only compatible actions — extend `test_gui.cpp` in Tasks 3–4 and exercise real color removal in Task 8.
5. System/native appearance must remain legible and opaque after repeated theme changes — retain the existing runtime theme regression in Task 2 and check token contrast in Task 1.

---

### Task 1: Semantic theme and coherent icon foundation

**Files:**
- Modify: `src/gui/apptheme.h`, `src/gui/apptheme.cpp`
- Create: `src/gui/uiicons.h`, `src/gui/uiicons.cpp`
- Create: `assets/icons/{open,settings,compare,panel-right,zoom-in,zoom-out,fit,more,copy,save,undo,redo,crop,folder,play,cancel,download,refresh,trash,check,info}.svg`
- Modify: `CMakeLists.txt`
- Test: `tests/test_theme.cpp`

**Interfaces:**
- Produces: `enum class UIIcons::Name { Open, Settings, Compare, PanelRight, ZoomIn, ZoomOut, Fit, More, Copy, Save, Undo, Redo, Crop, Folder, Play, Cancel, Download, Refresh, Trash, Check, Info };`
- Produces: `QIcon UIIcons::get(UIIcons::Name name);` returning a theme-aware 24 px SVG icon from `:/icons/`.
- Produces: additional `AppTheme::Palette` roles `surfaceSubtle`, `textDisabled`, `borderStrong`, `focus`, `warning`, `info`, `onSuccess`, `onWarning`, `onDanger`, `onInfo`, plus readable existing roles in every theme.
- Produces: `enum class ThemeMode { Dark, Light, System, Midnight, Ocean, Sand, HighContrast }`, `Palette palette(ThemeMode)`, `QString stylesheet(ThemeMode)`, `QString themeId(ThemeMode)`, `ThemeMode themeFromId(const QString&)` and `QList<ThemeMode> themeModes()`; existing bool palette/stylesheet/apply APIs remain compatibility wrappers.

- [ ] **Step 1: Write failing theme/icon tests**

Create a QApplication-based test that computes WCAG relative luminance and asserts, for every non-System theme: `text`/`bg`, `text`/`surface`, `textMuted`/`surface`, and `accentText`/`accent` are at least 4.5:1; `focus`/`bg` is at least 3:1. Assert `themeModes()` contains exactly Light, Dark, Midnight, Ocean, Sand and HighContrast, IDs round-trip through `themeFromId`, and legacy `theme/dark` settings still resolve correctly. Iterate every `UIIcons::Name` and assert `!UIIcons::get(name).isNull()` and a non-null 24 px pixmap. Add `theme_test` to CTest with `QT_QPA_PLATFORM=offscreen`.

- [ ] **Step 2: Verify the test fails before implementation**

Run: `cmake --build build-release --target test_theme -j2 && QT_QPA_PLATFORM=offscreen ./build-release/test_theme`
Expected: compilation fails because the new palette roles/icon API do not exist, or icon assertions fail before resources are installed.

- [ ] **Step 3: Implement seven appearance modes, tokens, SVG resources and icon lookup**

Use one 24×24 viewBox, rounded 1.8 px strokes and no embedded text/emoji. Keep the existing green identity in Light/Dark; implement Midnight navy/cyan, Ocean cool-light/teal, Sand warm-light/terracotta and High-contrast black/white/yellow with complete semantic roles. Extend the theme-aware stylesheet with button variants (`primaryAction`, `secondaryAction`, `dangerAction`), navigation, inputs, status chips, tables, menus and focus states. Persist/parse all IDs in QSettings and `ALETHEIA_THEME`, retaining legacy boolean migration and System mode’s native palette behavior. Register the icon directory in both the app and relevant test resource targets.

- [ ] **Step 4: Verify foundation and existing GUI behavior**

Run: `QT_QPA_PLATFORM=offscreen ./build-release/test_theme && ctest --test-dir build-release --output-on-failure -R 'theme_test|gui_test' -j2`
Expected: all selected tests pass.

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt src/gui/apptheme.* src/gui/uiicons.* assets/icons tests/test_theme.cpp
git commit -m "feat: estabelecer tokens e icones coerentes da interface"
```

### Task 2: Quiet header and native Preferences dialog

**Files:**
- Create: `src/gui/preferencesdialog.h`, `src/gui/preferencesdialog.cpp`
- Modify: `src/gui/mainwindow.h`, `src/gui/mainwindow.cpp`, `src/gui/apptheme.cpp`, `CMakeLists.txt`
- Test: `tests/test_gui.cpp`

**Interfaces:**
- Consumes: existing `langCombo_`, `themeModeCombo_`, `providerCombo_` and their settings/signals.
- Produces: `PreferencesDialog::PreferencesDialog(QComboBox* language, QComboBox* theme, QComboBox* provider, QWidget* parent = nullptr)`.
- Produces: `MainWindow::preferencesDialog_` and visible `QPushButton` objectName `preferencesButton`; the three combos remain descendants of MainWindow for existing tests/settings code.

- [ ] **Step 1: Add failing header/dialog assertions**

In `test_gui.cpp`, assert `preferencesButton` is visible; `titleBar` no longer contains `langCombo`, `themeModeCombo` or `providerCombo`; the dialog initially keeps them hidden; after `preferencesDialog_->show()` equivalent via `findChild<QDialog*>("preferencesDialog")`, all three are visible with accessible labels. Retain the existing language, provider and repeated System-theme behavior checks.

- [ ] **Step 2: Run the focused test and observe failure**

Run: `cmake --build build-release --target test_gui -j2 && QT_QPA_PLATFORM=offscreen ALETHEIA_NO_UPDATE_CHECK=1 ./build-release/test_gui u2netp.onnx`
Expected: FAIL because `preferencesButton`/`preferencesDialog` do not exist.

- [ ] **Step 3: Implement the dialog and simplified header**

The dialog reparents the existing combos into labeled Appearance, Language and Runtime sections; do not duplicate settings logic. Add a Close button, sensible tab order and a modal `exec()` connection from `preferencesButton`. Keep logo/name and Open image in the header, using Task 1 icons with text labels. Style the four main tabs as a coherent navigation control.

- [ ] **Step 4: Verify preferences and translation behavior**

Run: `ctest --test-dir build-release --output-on-failure -R 'gui_test|theme_test' -j2`
Expected: PASS in PT and EN, including language restart notice and System-theme opacity regression.

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt src/gui/preferencesdialog.* src/gui/mainwindow.* src/gui/apptheme.cpp tests/test_gui.cpp
git commit -m "feat: simplificar cabecalho e reunir preferencias"
```

### Task 3: Canvas-first Editor and actionable empty state

**Files:**
- Modify: `src/gui/mainwindow.cpp`, `src/gui/emptystatecard.cpp`, `src/gui/apptheme.cpp`
- Test: `tests/test_gui.cpp`

**Interfaces:**
- Consumes: `UIIcons::get`, existing canvas/preview APIs and existing zoom/compare/inspector controls.
- Produces: one `QHBoxLayout` objectName `workspacePrimaryToolbar`; `viewOptionsButton` with a menu containing checkable `pixelatedAction` and `pixelGridAction`; stable existing names for zoom, compare, inspector, save and copy controls.

- [ ] **Step 1: Add failing toolbar and empty-state tests**

Assert exactly one primary workspace toolbar exists; zoom Out/percentage/In/Fit/1:1, Compare and Inspector are in that toolbar; Pixelated and Grid are checkable actions in the view menu. Assert the empty state has Open as primary, Paste as secondary and Manage models with link/tertiary hierarchy. Assert no image means Save/Copy are disabled and opening an image does not incorrectly enable Save before a result.

- [ ] **Step 2: Verify the new assertions fail**

Run: `cmake --build build-release --target test_gui -j2 && QT_QPA_PLATFORM=offscreen ALETHEIA_LANG=pt ALETHEIA_NO_UPDATE_CHECK=1 ./build-release/test_gui u2netp.onnx`
Expected: FAIL on toolbar/actions/state hierarchy.

- [ ] **Step 3: Implement the consolidated Editor chrome**

Merge the two workspace toolbars without changing zoom math or canvas behavior. Connect menu actions to the existing `setSmoothScaling` and `setPixelGrid` slots. Elide long image names and retain tooltips/full paths. Make Save the strongest footer action only when a result is ready; Copy remains secondary. Reduce the empty state to a clear drop/open target, Paste and restrained format/privacy guidance, with Manage models tertiary.

- [ ] **Step 4: Verify Editor regressions**

Run: `ctest --test-dir build-release --output-on-failure -R 'gui_test|visual_regression_test' -j2`
Expected: all selected tests pass; image alpha/hash behavior is unchanged.

- [ ] **Step 5: Commit**

```bash
git add src/gui/mainwindow.cpp src/gui/emptystatecard.cpp src/gui/apptheme.cpp tests/test_gui.cpp
git commit -m "feat: dar prioridade ao canvas e simplificar o editor"
```

### Task 4: Task-oriented inspector with progressive disclosure

**Files:**
- Modify: `src/gui/optionspanel.cpp`, `src/gui/optionspanel.h`, `src/gui/collapsiblesection.cpp`, `src/gui/apptheme.cpp`
- Test: `tests/test_gui.cpp`

**Interfaces:**
- Consumes: the existing `OptionWidgets` struct and processing-option signals.
- Produces: section objectNames `removeSection`, `refineSection`, `exportSection`, `customModelSection`; effect containers `edgeOptions`, `noiseOptions`, `stickerOptions`, `shadowOptions`.
- Preserves: existing settings keys `inspector/section/remove/expanded`, `.../manual/expanded` for Refine and `.../output/expanded` for Export.

- [ ] **Step 1: Add failing inspector state tests**

Assert section order Remove → Refine → Export. Assert model path/browse are inside collapsed `customModelSection` initially and choosing the custom model expands it. Toggle Refine edges, Clean noise, Sticker and Drop shadow and assert only each corresponding options container changes visibility; values/signals remain unchanged. Assert format switching still enables only relevant quality/compression controls and the inspector has no horizontal scrollbar.

- [ ] **Step 2: Verify the inspector tests fail**

Run: `cmake --build build-release --target test_gui -j2 && QT_QPA_PLATFORM=offscreen ALETHEIA_LANG=pt ALETHEIA_NO_UPDATE_CHECK=1 ./build-release/test_gui u2netp.onnx`
Expected: FAIL because named sections/containers and conditional visibility do not exist.

- [ ] **Step 3: Reorganize the existing controls**

Build Remove with method/model and dominant removal CTA; nest custom ONNX path in its own disclosure and auto-expand for the custom-model combo item. Move brush/crop/effects into Refine and export/geometry/format controls into Export. Wrap dependent fields in the named containers and connect them to their enabling checkbox without changing values. Keep `makeShrinkable`, long-label wrapping, persisted section states and all existing widget objectNames.

- [ ] **Step 4: Verify interactions and processing**

Run: `ctest --test-dir build-release --output-on-failure -R 'gui_test|postprocessing_test|visual_regression_test' -j2`
Expected: PASS, including real inference/color removal, brush undo/redo and format switching.

- [ ] **Step 5: Commit**

```bash
git add src/gui/optionspanel.* src/gui/collapsiblesection.cpp src/gui/apptheme.cpp tests/test_gui.cpp
git commit -m "feat: organizar inspector por etapas da tarefa"
```

### Task 5: Guided Batch setup, in-tab progress and results

**Files:**
- Modify: `src/gui/batchtabcontroller.h`, `src/gui/batchtabcontroller.cpp`, `src/gui/mainwindow.cpp`, `src/gui/apptheme.cpp`, `CMakeLists.txt`
- Test: `tests/test_batch_tab.cpp`

**Interfaces:**
- Produces: `BatchTabController::refreshReadySummary()`, `updateProgressUi()` and `openOutputFolder()` private helpers.
- Produces: owned `progress_`, `readySummaryLabel_`, `currentFileLabel_`, `countsLabel_`, `btnOpenOutput_`; Config gains `std::function<void(const QString&)> outputFolderOpener` and no longer owns the Editor progress bar.
- Uses: `BatchPlan::build()` for a non-writing preflight count and `QDesktopServices::openUrl()` only as the production opener fallback.

- [ ] **Step 1: Write failing Batch controller tests**

With temporary input/output folders and two tiny images plus one text file, assert the ready summary reports two images and selected output format. Assert progress is inside the Batch tab and hidden before running. Simulate completion through the real one-image color-mode run and assert persistent success counts/output action. Inject `outputFolderOpener` to capture the path without opening a desktop window. Add missing-model/invalid-folder cases proving busy/progress reset and no output-folder action is enabled prematurely.

- [ ] **Step 2: Verify the Batch tests fail**

Run: `cmake --build build-release --target test_batch_tab -j2 && QT_QPA_PLATFORM=offscreen ./build-release/test_batch_tab`
Expected: compilation or assertions fail because preflight/progress/result APIs are absent.

- [ ] **Step 3: Implement the three-stage Batch screen**

Create Source/destination, Ready and Run/results cards using the existing controller/worker. Update the summary on folder/format/method changes; show method/model without exposing a long raw path. During processing show current filename, completed/total, success/error counts and Cancel. At completion retain the summary, reveal log details and enable Open output folder only when the directory exists. Ensure every early return after `busyChanged(true)` restores the UI.

- [ ] **Step 4: Verify Batch and shared-window behavior**

Run: `ctest --test-dir build-release --output-on-failure -R 'batch|gui_test' -j2`
Expected: all batch plan/processor/controller tests and GUI PT/EN tests pass.

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt src/gui/batchtabcontroller.* src/gui/mainwindow.cpp src/gui/apptheme.cpp tests/test_batch_tab.cpp
git commit -m "feat: tornar lote orientado e transparente"
```

### Task 6: Decision-oriented Model catalog

**Files:**
- Modify: `src/core/modelmanager.h`, `src/core/modelmanager.cpp`, `src/gui/apptheme.cpp`, `CMakeLists.txt`
- Test: `tests/test_models.cpp`

**Interfaces:**
- Extends: private `CatalogEntry` with `QString useCase` and `bool recommended` populated only from existing catalog facts.
- Produces: tree objectName `modelCatalog`, four columns Model/Use case/Size/Status; detail `modelDetail`; actions `downloadModel`, `cancelDownload`, `refreshModels`, `deleteModel`; progress `modelDownloadProgress`.
- Preserves: `downloadSelected`, validation queue, SHA256 logic and `modelsChanged` semantics.

- [ ] **Step 1: Write failing catalog presentation/state tests**

Use isolated/test standard paths. Assert nine existing entries, U²-Netp is identified Recommended by text, every row has size and non-empty use case, and selection updates the detail/action state. Assert download is primary only for a selectable item, Cancel is disabled outside a download, Delete is visually danger/secondary, and progress begins hidden. Assert status strings distinguish Available, Installed/verified, Verifying, Incomplete and Corrupt; color is never the sole carrier.

- [ ] **Step 2: Verify catalog tests fail**

Run: `cmake --build build-release --target test_models -j2 && QT_QPA_PLATFORM=offscreen ./build-release/test_models`
Expected: FAIL on named presentation elements/recommendation metadata.

- [ ] **Step 3: Implement the catalog hierarchy without changing downloads**

Present model, use case, size and explicit state in the tree; add text recommendation to the default lightweight model and theme-aware icons where useful. Put selected-model guidance and its action/progress together, with destructive Delete separated. Keep the full description and existing URL/size/hash data unchanged. Do not label a model verified until the existing validation completes.

- [ ] **Step 4: Verify model integrity and GUI integration**

Run: `ctest --test-dir build-release --output-on-failure -R 'model|gui_test' -j2`
Expected: model path/validator/catalog tests and GUI tests pass without network access.

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt src/core/modelmanager.* src/gui/apptheme.cpp tests/test_models.cpp
git commit -m "feat: facilitar escolha e gestao de modelos"
```

### Task 7: Scannable, responsive Help

**Files:**
- Modify: `src/gui/helpwidget.h`, `src/gui/helpwidget.cpp`, `src/gui/apptheme.cpp`
- Test: `tests/test_gui.cpp`

**Interfaces:**
- Produces: local anchors `quick-start`, `removal-modes`, `refine-export`, `batch-models`, `shortcuts`, `formats`, `faq` and a linked local index.
- Produces: `HelpWidget::resizeEvent(QResizeEvent*) override` and a narrow-layout threshold of 720 logical px; rebuild only when crossing the threshold.

- [ ] **Step 1: Add failing Help structure/responsive tests**

Find `helpView`; assert its HTML contains links to every local anchor and preserves repository/issues/releases URLs and current `ALETHEIA_VERSION`. At a viewport wider than 720 assert multi-column quick resources are present; below 720 assert no `width="33%"` or two-column quick-step rows remain and the document still contains all shortcut entries.

- [ ] **Step 2: Verify Help tests fail**

Run: `cmake --build build-release --target test_gui -j2 && QT_QPA_PLATFORM=offscreen ALETHEIA_LANG=pt ALETHEIA_NO_UPDATE_CHECK=1 ./build-release/test_gui u2netp.onnx`
Expected: FAIL on local navigation/narrow layout.

- [ ] **Step 3: Implement task-based Help navigation and layout**

Add the local index, reorganize existing factual content under the anchors, standardize headings/cards/shortcut chips and remove decorative repetition. Use one-column sections below 720 px, preserve scroll position when rebuilding and keep F1/external-link behavior. Derive every color from active theme tokens.

- [ ] **Step 4: Verify Help, translations and theme changes**

Run: `ctest --test-dir build-release --output-on-failure -R 'gui_test|i18n' -j2`
Expected: PASS in PT/EN and all configured i18n tests.

- [ ] **Step 5: Commit**

```bash
git add src/gui/helpwidget.* src/gui/apptheme.cpp tests/test_gui.cpp
git commit -m "feat: tornar ajuda navegavel e responsiva"
```

### Task 8: Rendered state matrix, accessibility and final integration

**Files:**
- Create: `tests/test_ui_visuals.cpp`
- Modify: `CMakeLists.txt`, affected GUI files only for issues proven by the matrix
- Update: `docs/images/aletheia-editor.png`, `docs/images/aletheia-batch.png`, `docs/images/aletheia-models.png`, `docs/images/aletheia-help.png`
- Update: `README.md`, `README.pt.md` only if control descriptions changed

**Interfaces:**
- Consumes: all previous public/stable objectNames and real MainWindow workflows.
- Produces: `ui_visuals_test`, which writes PNGs to `ALETHEIA_SCREENSHOT_DIR` when set or a temporary directory otherwise and fails on null images/save errors/primary-control overflow.

- [ ] **Step 1: Write the failing rendered-state harness**

Use deterministic settings, disabled update checks and a generated magenta-background test image. Render the complete Editor/Batch/Models/Help state set in Light and Dark at 900×600 and 1320×860: Editor empty, Editor real color-removal result, Batch ready/running/completed, Models available/downloading, and Help. Also render the Editor result and Preferences in Midnight, Ocean, Sand and High contrast at 1320×860, and assert all theme IDs apply and persist. Representative busy/download states may be composed through visible child widgets for screenshots; their behavior is already covered by Tasks 5–6. Assert the window/tab geometry fits, inspector never enables horizontal scrolling and primary buttons have positive visible size.

- [ ] **Step 2: Verify the harness fails before its implementation**

Run: `cmake --build build-release --target test_ui_visuals -j2`
Expected: target does not exist before CMake registration, then any missing named state widget produces a clear failure.

- [ ] **Step 3: Implement and run the complete visual matrix**

Run:

```bash
cmake --build build-release --target test_ui_visuals -j2
mkdir -p build-release/ux-screenshots
QT_QPA_PLATFORM=offscreen ALETHEIA_LANG=pt ALETHEIA_NO_UPDATE_CHECK=1 ALETHEIA_SCREENSHOT_DIR="$PWD/build-release/ux-screenshots" ./build-release/test_ui_visuals
```

Expected: PASS and a complete non-null PNG matrix. Inspect the images in batches with the image reader; fix clipping, weak hierarchy, low contrast, empty-space imbalance and inconsistent states before looking again.

- [ ] **Step 4: Run all functional and static verification**

Run: `cmake --build build-release -j2 && ctest --test-dir build-release --output-on-failure -j2`
Expected: 100% tests pass, including all previous engine/inference/visual-regression tests and the new UI tests. Run `impeccable detect --json --changed` once after web-UI detection only if applicable; for this Qt project record that web detection is not applicable and use the captured Qt matrix instead.

- [ ] **Step 5: Refresh canonical screenshots and documentation**

Capture the four verified default-size dark-theme screens from the final build, replacing the existing documentation images without altering their dimensions unnecessarily. Update only README instructions whose visible location changed (for example Preferences). Confirm no outdated version string or old toolbar remains in the screenshots.

- [ ] **Step 6: Perform final independent review and address findings**

Request a whole-diff C++/Qt review focused on behavior preservation, state cleanup, localization, accessibility and cross-platform resource usage. Run the focused and complete suites again after any correction.

- [ ] **Step 7: Commit**

```bash
git add CMakeLists.txt tests/test_ui_visuals.cpp docs/images README.md README.pt.md src/gui src/core/modelmanager.*
git commit -m "test: validar e documentar o redesign global da interface"
```
