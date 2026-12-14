# Aletheia — Product-wide UX/UI redesign

Date: 2026-12-14  
Status: direction approved by the user with “avança”; implementation details delegated to the builder within this document.

## 1. Intent and why

Improve the UX and UI of the entire Aletheia desktop application without removing its capabilities or changing its local/private processing model. The current interface already has useful foundations—brand assets, dark/light tokens, a strong preview canvas and broad functionality—but the main task competes with technical controls, secondary screens underuse their space, and feedback/navigation patterns vary between workflows.

The redesign should make Aletheia feel like a coherent, modern creative tool: easy for a first-time user, efficient for repeated use and precise for advanced editing. The image and current task must dominate; implementation details such as ONNX file paths and execution providers should be available without occupying the primary workflow.

## 2. Goals

1. Establish one visual language across Editor, Batch, Models, Help, dialogs and feedback states.
2. Make the single-image workflow readable as **open → remove → refine → export**, while allowing non-linear experimentation.
3. Give the preview canvas more visual priority and simplify its toolbars.
4. Organize controls by task and reveal advanced options only when relevant.
5. Make batch setup, execution and completion informative and actionable.
6. Help users select models through recommendations, meaningful metadata and clear states.
7. Turn Help into scannable, task-oriented documentation rather than a dense wall of cards and text.
8. Preserve keyboard operation, add clear focus/selection/disabled states and verify contrast in dark and light themes.
9. Keep layouts usable at the existing 900×600 minimum, the default 1320×860 size and larger desktops without horizontal overflow.
10. Preserve all six-language behavior and avoid layouts that depend on short English labels.

## 3. Non-goals

- No migration to Qt Quick/QML, web technology or a new application architecture.
- No changes to segmentation algorithms, ONNX integration, output correctness or CLI behavior.
- No removal of advanced controls, models, export options, shortcuts or batch functionality.
- No accounts, cloud processing, subscriptions, telemetry or new network dependency.
- No replacement of the Aletheia name or logo.
- No speculative user research claims, benchmarks or feature claims.
- No mobile/touch application redesign in this iteration.

## 4. Anti-goals

The work fails if it merely adds decoration, makes the app look like a marketing dashboard, hides common actions in ambiguous icon-only controls, reduces information without improving the workflow, breaks existing tests/translations/settings, or produces a visually polished Editor while leaving the other tabs inconsistent.

## 5. Constraints

- C++17, Qt 6 Widgets, existing CMake build and current core APIs.
- Existing object names used by tests and accessibility must remain stable unless tests are deliberately updated for a behavior-preserving structural change.
- Existing QSettings preferences and expanded/collapsed inspector state should continue to work.
- All new visible copy uses `TR()`/the existing i18n system; untranslated entries fall back safely.
- Qt Style Sheets must remain maintainable and centralized through `AppTheme`; avoid per-widget ad-hoc colors.
- Icons must be crisp on HiDPI and understandable with labels/tooltips. Prefer a small coherent SVG set or standard symbolic assets; do not use emoji as toolbar icons.
- Animation is subtle, brief and non-blocking. Do not animate heavy image surfaces continuously.
- No new runtime dependency is needed for the redesign.

## 6. Approaches considered

### A. Visual polish only

Keep every layout and interaction as-is, updating QSS colors, spacing and typography.

- **Trade-off:** lowest risk and effort, but it does not solve task hierarchy, toolbar crowding, batch guidance or model decision-making.
- **Decision:** rejected as insufficient for a product-wide UX improvement.

### B. Full interaction and visual redesign in Qt Widgets

Retain the current toolkit, processing controllers and object model, but reorganize the layouts, progressive disclosure, navigation support, feedback and design tokens across all tabs.

- **Trade-off:** moderate structural GUI work and screenshot/test updates, with much lower risk than a toolkit rewrite. It directly addresses both UX and UI.
- **Decision:** selected. The user approved the proposed direction with “avança”.

### C. Rewrite the desktop UI in Qt Quick/QML

Rebuild the interface for more flexible styling and animation while reusing the core engine.

- **Trade-off:** largest effort and regression surface, new bridge layer, unnecessary for the requested outcome and risky for existing Qt Widgets canvas behavior.
- **Decision:** rejected.

## 7. Product-wide experience structure

### 7.1 Header and primary navigation

- Keep the Aletheia logo and product name at the start of a quieter application header.
- Replace the promotional subtitle with a concise task context only where useful.
- Keep **Open image** as the primary header action in the Editor context.
- Move language, theme and execution provider into a compact **Preferences** dialog or popover triggered by a labeled Settings button. Keep the existing settings keys and provider behavior. Language changes still explain that restart is required.
- Keep Editor, Batch, Models and Help as the four familiar destinations, but style them as one deliberate navigation component with clear selected, hover and keyboard-focus states.
- Do not place the shared batch progress bar above unrelated tabs. Processing feedback belongs in its relevant context; the Editor retains its own processing indicator.

### 7.2 Design system

The user explicitly requested additional themes during execution handoff. Provide seven appearance choices through the existing Preferences control:

- **System** (`system`): native platform appearance;
- **Light** (`light`): the existing neutral light surface and Aletheia green;
- **Dark** (`dark`): the existing neutral dark surface and Aletheia green;
- **Midnight** (`midnight`): low-glare navy surfaces with a cool cyan accent;
- **Ocean** (`ocean`): cool light blue-gray surfaces with a deep teal accent;
- **Sand** (`sand`): warm light neutral surfaces with a restrained terracotta accent;
- **High contrast** (`contrast`): near-black surfaces, near-white text and a bright yellow focus/accent, with especially strong borders and focus indicators.

The default remains the existing Aletheia green identity. Alternative accents are user-selected appearance variants, not a rebrand. Each theme defines every semantic role—no theme may inherit a foreground or state color that becomes unreadable against its own surfaces. Theme IDs are stable in `ALETHEIA_THEME` and `QSettings`; legacy dark/light boolean settings continue to migrate correctly. All seven choices use the same spacing, typography, icons and component geometry.

Extend the current `AppTheme::Palette` into semantic roles rather than introducing isolated colors:

- window/background, surface, elevated/subtle surface;
- primary text, secondary text and disabled text;
- border/divider and strong focus;
- accent, accent hover/pressed and on-accent;
- success, warning, danger and informational states with readable foregrounds;
- canvas/checkerboard support colors where needed.

Visual direction:

- restrained professional creative-tool aesthetic, not glassmorphism or decorative gradients;
- preserve the green brand accent and improve contrast rather than replace the identity;
- neutral surfaces with clearer separation and fewer unnecessary nested borders;
- system UI font with a documented type scale; no external font download;
- 4/8 px spacing rhythm, consistent control heights and comfortable click targets;
- one corner-radius family for panels, controls and small status chips;
- subtle hover/pressed/checked states and short transitions only where Qt Widgets can do them reliably;
- replace emoji used as interface icons with coherent symbols/SVG assets; retain emoji only in existing documentary content if removal would require unnecessary translation churn, while new UI does not add them.

Every appearance theme receives the same hierarchy and complete semantic token set. System mode must remain functional and legible, using native styling with compatible custom components. Theme changes apply at runtime without ghosting or stale widget polishing and persist across restarts.

### 7.3 Editor — canvas and toolbar

- Make the canvas the dominant surface. Original and Result remain available, including the existing split layout and compare mode.
- Consolidate the current two workspace toolbars into one primary toolbar and one small status/footer region.
- Primary toolbar groups: file/image identity; view modes (split/compare/mask); editing tools when relevant; zoom controls; inspector visibility.
- Place zoom Out, percentage, zoom In, Fit and 1:1 in one compact cluster. Put Pixelated and Grid in a view menu or contextual group so they remain available at narrow widths without forcing another row.
- Do not make destructive or irreversible actions look like the primary CTA.
- Preserve Ctrl-based zoom, brush shortcuts, compare behavior and mask editing.

### 7.4 Editor — inspector and task flow

Organize the inspector into clear task sections while retaining the existing widgets and processing options:

1. **Remove**: method selection, recommended model selection and the dominant Remove background action. The custom ONNX path/browse controls move into an advanced/custom-model disclosure. Chroma controls remain visible only in Color mode.
2. **Refine**: brush, undo/redo, edge refinement, cleanup, crop and finishing effects. Show controls for an effect only when that effect is enabled, rather than displaying permanently active rows for disabled values.
3. **Export**: preset, background, format, relevant quality/compression, dimensions, rotation, mirror and metadata. Keep format-sensitive options disabled or hidden consistently, with explanations where necessary.

The existing persisted expand/collapse preferences may map to these sections; users should not lose their current preference data. The inspector remains scrollable vertically, with no horizontal scrolling. At narrow sizes it can be hidden with the existing inspector toggle and reopened without losing state.

Primary action rules:

- **Remove background** is the strongest action before a result exists or when input/settings require a new run.
- **Save image** is the strongest action once a result is ready.
- Copy and secondary export actions remain available but visually subordinate.
- Revert is visually destructive/secondary and must not compete with Save.

### 7.5 Editor — empty, busy, success and error states

- Empty state: one strong drop/open target, Paste as secondary and a short supported-format/privacy hint. Model management remains reachable but does not have equal prominence to opening an image.
- Busy: show the operation name near the canvas/CTA, disable incompatible actions and preserve cancellation behavior where it exists. Never communicate progress only in a hidden log.
- Success: update status text and make Save/Copy the obvious next actions; avoid modal success dialogs for single-image editing.
- Error: show concise human-readable feedback near the operation, preserve technical detail in the log and keep recovery actions available.
- Result-ready, no-result and no-image states must have correct enabled/disabled controls.

### 7.6 Batch

Use the available space for a clear three-stage workflow without adding a wizard that slows repeat users:

1. **Source and destination**: labeled folder pickers with drag/drop retained where supported and readable path elision/tooltips.
2. **Ready-to-process summary**: selected model/method, output format and destination; validate before starting and show the number of supported images found. Include an action to revisit relevant Editor settings when configuration is inherited from them.
3. **Run and results**: an in-tab progress region with current file, completed/total count, success/error counts and Cancel while running. On completion, show a persistent summary, error-log access and **Open output folder** when the platform supports it.

The log remains available through progressive disclosure. Empty and validation states replace the current large blank region with useful guidance. Existing collision-safe naming, cancellation and worker behavior remain unchanged.

### 7.7 Models

Retain the efficient list/table model rather than replacing it with oversized cards. Improve decision-making and action proximity:

- title and short explanation focused on choosing by use case, not a long technical paragraph;
- filter/group or clearly identify installed versus available models if this can be done without destabilizing validation;
- columns for model/use case, download size, relative speed/quality guidance and state;
- lightweight badges such as Recommended/Fast/High precision/Installed, using text as well as color;
- selected-model detail area that explains ideal use and trade-offs;
- Download/Install as the clear selection-dependent primary action, Cancel only while downloading, Refresh secondary and Delete visually separated/destructive;
- progress adjacent to the selected model/action, with bytes or percent where available and a clear completion/failure state;
- preserve background SHA256 validation and make its state understandable without implying unverified files are safe.

No model performance number should be invented. Qualitative guidance must come from the existing catalog descriptions.

### 7.8 Help

Keep the existing complete information but improve hierarchy and navigation:

- concise quick start for the core workflow;
- task sections for choosing a removal mode, refining, exporting, batch, models, shortcuts and troubleshooting;
- a local section index/table of contents or anchored navigation that works in QTextBrowser;
- consistent headings, spacing, cards and shortcut chips derived from theme tokens;
- remove decorative repetition and avoid dense two/three-column layouts at narrow widths;
- preserve external repository, issues and releases links and all factual instructions;
- F1 continues to open Help.

Contextual help links from Editor/Batch/Models are optional builder choices only when they can reuse existing anchors without adding a parallel documentation system.

### 7.9 Preferences and feedback

A compact native dialog contains Appearance (Dark/Light/System), Language and Runtime provider. It uses existing widgets where practical, preserves restart/provider semantics and is keyboard accessible.

Message boxes remain appropriate for destructive confirmation and fatal/unrecoverable errors. Routine progress and success should be inline. Dialog copy follows the same plain, task-oriented language.

## 8. Accessibility, localization and responsive behavior

- Maintain logical tab order and visible focus on every interactive control.
- Icon buttons require accessible names and tooltips; state is never conveyed by color alone.
- Meet WCAG AA-inspired contrast targets for normal text and interactive controls where Qt native styling permits; verify custom token pairs programmatically or with a contrast check.
- Keep body/helper text legible; avoid the current very small dense text as the default.
- All controls remain operable by keyboard and existing shortcuts continue to work.
- Test long translated labels and paths with wrapping/elision rather than clipping.
- At 900×600, secondary controls may collapse into menus, the inspector may be hidden, and Help columns may stack; primary actions and progress cannot disappear.
- Honor platform font scaling/HiDPI through Qt rather than fixed bitmap assets.

## 9. Implementation boundaries

Expected areas of change:

- `src/gui/apptheme.*`: semantic tokens and shared component styling.
- `src/gui/mainwindow.*`: header, preferences entry, workspace toolbar and Editor layout.
- `src/gui/optionspanel.*`: task-oriented inspector and conditional control presentation.
- `src/gui/batchtabcontroller.*`: setup summary, in-tab progress and completion state.
- `src/core/modelmanager.*` and its header: catalog presentation only; download/validation logic remains intact.
- `src/gui/helpwidget.*`: help hierarchy and responsive HTML.
- New small native GUI helpers/assets only when they remove duplication; no broad architectural rewrite.
- `tests/test_gui.cpp` and focused new tests for behavior/state changes.

The builder may choose exact widget composition, SVG path geometry, dialog implementation and helper extraction. The builder must not change processing behavior merely to simplify layout work.

## 10. Verification and acceptance criteria

1. The project configures and builds successfully with the existing CMake workflow.
2. The complete existing CTest suite passes; focused GUI tests cover new preferences, toolbar, inspector, batch and model states where practical.
3. Rendered screenshots are inspected for Editor empty/loaded/processing/result states, Batch empty/running/complete states, Models available/installed/downloading states and Help at minimum/default window sizes in Light and Dark. Editor result and Preferences are additionally inspected in Midnight, Ocean, Sand and High contrast; automated contrast checks cover every non-System theme.
4. No horizontal overflow or clipped primary controls at 900×600 and 1320×860; long PT-BR strings remain usable.
5. Keyboard navigation, focus, accessible names and shortcuts remain operational.
6. All existing model downloads/validation, image processing, save/copy/drag-out and batch safety behavior remains intact.
7. The final result is visibly coherent across all four tabs and does not look like four separately styled screens.
8. Documentation screenshots are refreshed only from the verified final UI, and any remaining limitations are reported explicitly.
