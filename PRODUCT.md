# Product

<!-- impeccable:product-schema 1 -->

## Platform

adaptive

## Users

Aletheia serves people who need to remove image backgrounds on their own computer, including users working with photographs, products, portraits, illustrations, sprites and pixel art. The repository does not establish a single primary audience or a formal accessibility requirement.

For the approved UX/UI work, the priority is a balance: a first-time user should be able to complete the basic flow without understanding the underlying technology, while returning and advanced users retain fast access to precise controls.

## Product Purpose

Aletheia is a fast, private, offline background-removal and image-cutout application. It exists to make AI segmentation, color-based extraction, manual mask correction, finishing and export available without uploads, accounts, subscriptions or cloud processing.

Success for this UX/UI initiative means that users can understand the next action, complete the main single-image and batch workflows with less hesitation, choose an appropriate model with confidence, and recognize processing, success and error states without learning a new technical vocabulary.

## Positioning

The application runs natively and locally with C++17, Qt 6 and ONNX Runtime. Its meaningful distinction is the combination of offline privacy, multiple local segmentation models, chroma-key/pixel-art extraction, manual mask refinement, finishing tools and desktop interoperability in one open-source application.

## Operating Context

Aletheia is a desktop application for Linux, Windows and macOS. Users can open images through file dialogs, drag and drop, clipboard paste and recent files; they can export through save dialogs, clipboard copy and direct drag-out to other applications. Batch processing works with local input and output folders. A standalone CLI shares the same core engine.

The interface is available in Brazilian Portuguese, English and other bundled dictionaries. System, Light and Dark appearance modes are established; the user also approved Midnight, Ocean, Sand and High contrast themes for this redesign. Users may work with large images, large model downloads, long-running CPU inference and displays with different sizes and pixel densities.

## Capabilities and Constraints

- AI segmentation through locally installed ONNX models.
- Color/chroma-key removal with pixel-art-oriented controls.
- Original/result preview, before/after comparison, zoom, pan and editable masks.
- Edge refinement, cleanup, crop, sticker, shadow, geometry and export controls.
- Folder-based batch processing with progress, cancellation, logging and a final summary.
- Model catalog with download, validation, refresh and deletion.
- Integrated help and keyboard shortcuts.
- The existing product features, processing behavior, file safety guarantees and CLI contract must remain intact during this UX/UI initiative.
- The implementation remains in C++17 and Qt Widgets; no toolkit migration is part of the approved work.
- Existing translations must remain valid, and new user-facing strings must use the existing i18n mechanism.
- No telemetry, accounts, cloud image processing or network requirement may be introduced into the core editing flow. Existing update checks and explicit model downloads remain as they are.

## Brand Commitments

- Name: Aletheia.
- Existing logo assets in `assets/` remain the brand anchor.
- Privacy, local processing and user control are central product promises and must remain factual and visible without dominating every workflow.
- The established green accent may evolve in tone and contrast, but the redesign should remain recognizably Aletheia rather than adopt a unrelated brand.

## Evidence on Hand

- Product and workflow documentation: `README.md`, `README.pt.md` and `docs/ARCHITECTURE.md`.
- Current visual references: `docs/images/en/aletheia-editor.png`, `docs/images/en/aletheia-batch.png`, `docs/images/en/aletheia-models.png`, `docs/images/en/aletheia-help.png` and `docs/images/en/aletheia-preferences.png` (PT set under `docs/images/pt/`).
- Brand assets: `assets/aletheia.svg`, `assets/aletheia.png` and platform icon variants.
- Existing Qt implementation: `src/gui/` and `src/core/modelmanager.cpp`.
- Headless GUI and core tests: `tests/` and the CTest configuration in `CMakeLists.txt`.
- No user research, usability metrics, testimonials or measured task-completion data are present; none should be invented.

## Product Principles

1. The image and the user's current task receive more attention than implementation details.
2. The default path is simple; advanced precision remains available through progressive disclosure.
3. Privacy and local control are communicated through useful, restrained feedback rather than repeated promotional copy.
4. Every long-running operation exposes its state, outcome and available next action.
5. Appearance never comes at the cost of keyboard access, localization, responsiveness or existing behavior.
