# MEMENTO / RIFT — Native UI/UX Standard 2026

## Product surface
MEMENTO is a local-first attention workspace; RIFT is its first functional slice for tasks, memos and alerts. The canonical desktop is the existing Qt Widgets application backed by native C11 storage. Preserve the RIFT lifecycle, local persistence, undo/recovery semantics and deterministic projections.

## Visual system — IVHS Triad 22
Use Bright Ivory (#FCFBF7) page, Pure Chalk (#FFFFFF) record surfaces, Alabaster (#F2F2F0) secondary panels, Pitch Black (#0A0A0A) text, Iron Fog (#4A4A4A) muted text, Silver Hairline (#D4D4D4) borders, Solar Punch (#FFE600) for create/save/selected emphasis and Lemon Mist (#FFF9B0) for selected items. All yellow backgrounds use black text.

## Information architecture
- Searchable list of stickers/records.
- Typed task, memo and alert form.
- Explicit lifecycle state: Active, Archived, Crystallized.
- Create/save, archive/restore and crystallize actions.
- Local storage status and recovery/error feedback.

## Interaction contract
- Domain state stays separate from visibility and transient presentation.
- Every undoable action retains before/after state and relevant relationships.
- Date/time and status are explicitly labelled; no colour-only state.
- Save errors and malformed/oversized fields are shown inline with actionable detail.
- Responsive layout changes must not mutate or lose domain state.
- Keyboard, pointer, screen reader, focus and reduced-motion support are required.

## Native implementation
Continue with Qt Widgets and native RIFT C11 API. Maintain local-first storage; a local outbox is not proof of peer discovery or delivery. Do not introduce a network or cloud service as an assumed capability.

## Acceptance checks
Build the native desktop target, run RIFT lifecycle and persistence tests, test save/restore equivalence and interruption recovery, malformed input and long text, and verify AA contrast and keyboard navigation.
