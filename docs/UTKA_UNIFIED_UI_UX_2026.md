# UTKA Unified UI/UX 2026 — MEMENTO RIFT Workbench

**Product:** MEMENTO RIFT Workbench  
**Purpose:** Local-first task, memo and alert records with deterministic recovery.  
**Status:** canonical design contract and 50-pattern product UX inventory; this file is not proof that every listed surface is implemented.

## 1. Unified direction

Use the unified shell with calm neutral surfaces. Preserve local-first semantics, explicit time injection, bounded state and the distinction between a computed notification record and actual delivery.

All products share one interaction grammar: task-first hierarchy, visible state, predictable navigation, honest progress, progressive disclosure, reusable components, keyboard access, high-DPI behavior and restrained motion. The common language is modern technical editorial design: precise grids, quiet surfaces, sharp typographic hierarchy, fine borders, purposeful density and one focused accent rather than decorative noise.

The shared system does not force the same screen layout onto every product. An editor remains an editor, an evidence inspector remains read-only, a mathematical reader remains editorial, an audio workstation remains a production surface, and KUNGEN remains a learning system.

## 2. Consolidated source documents

- docs/EDITORIAL_SHELL_UX_STANDARD_V1.md
- README.md (RIFT records, lifecycle, deterministic notifications and local persistence)
- design-system/typography-v1.json
- shared IVHS visual and motion standards

When documents disagree, preserve product semantics, safety/privacy boundaries and actual implementation evidence first; then apply the common interaction/accessibility contract; then the repository's canonical semantic tokens; then product-owned visual identity; and only then optional decorative profiles. Older visual systems are retained as adapters or references, not as competing button, navigation, spacing, focus or motion standards.

## 3. Shared visual foundation

- **Palette:** use the repository's canonical semantic token source. UTKA technical shells use IVHS Triad 22 black/white/yellow; explicitly owned identities such as Kaskad and KUNGEN retain their own brand accents.
- **Typography:** follow UTS-30 where adopted. Inter for interface; IBM Plex Sans for technical hierarchy; JetBrains Mono / IBM Plex Mono for code, IDs and measurements; Literata/PT Serif for sustained research reading. Decorative faces are restricted to short identity artwork.
- **Geometry:** 4 px base scale; preferred steps 4, 8, 12, 16, 24, 32 and 48 px; 8 px is the common layout rhythm.
- **Targets:** 40–44 logical px for frequent desktop actions; 44 px minimum where practical for touch and 48 dp for touch-first surfaces.
- **Surfaces:** stable opaque panels for code, logs, measurements, formulas, waveforms, evidence and tables. Translucency is optional shell chrome only, with an opaque fallback.
- **Composition:** one primary task surface, one contextual inspector and secondary navigation/tools that can collapse.

Semantic roles are named: `page`, `surface`, `raised`, `text`, `secondary`, `muted`, `border`, `brand`, `onBrand`, `focus`, `selection`, `success`, `warning`, `error` and `info`. Status always has text/icon/shape alongside colour; yellow is a focused action signal, not long-form body text; text on yellow is dark ink.

## 4. Shared interaction grammar

- Persistent context: product identity, current workspace/object, scoped search or command entry and genuine session state.
- Primary work surface owns the largest area; contextual inspector shows selected-object facts, provenance, units, status and help.
- Contextual action rows keep a small set of labeled actions next to the object they affect.
- Filters show scope and selected state; queries survive navigation.
- Dialogs explain consequences, provide primary/cancel actions, safe Escape handling and focus restoration.
- Feedback acknowledges local actions immediately and announces completion only after the operation completes.
- Empty, loading, stale, partial, failed and successful states are distinct; never simulate telemetry, progress or backend state.
- Destructive actions state scope/consequence and provide undo/recovery where the data model supports it.

## 5. Accessibility, motion and performance

- Meet WCAG 2.2 AA: 4.5:1 normal text and 3:1 large text and essential non-text control boundaries; aim higher for sustained reading.
- Full keyboard operation, visible focus distinct from hover/selection, meaningful accessible names, label/control associations and logical focus restoration are mandatory.
- Test 100%, 125%, 150% and 200% scaling, narrow layouts, localization expansion and keyboard-only operation.
- Respect high contrast, text scaling and OS reduced-motion preferences. Colour, motion and hover are never the only state cue.
- Motion budgets: acknowledgement 0–40 ms; hover/focus 80–140 ms; pane transition 160–240 ms; context transition 260–380 ms. Reduced Motion removes spatial movement and caps retained fades at 80 ms.
- Eco mode suppresses nonessential refresh, particles, blur and ambient effects. No perpetual animation, flashing or decorative parallax in precision workflows.
- Presentation code never enters DSP, benchmark, hardware inspection, kernel, compiler, queue-policy, proof-validation or other domain-critical worker paths.
- Never recolour measurements, waveforms, syntax meaning, mathematical proof status or security severity as brand decoration.

## 6. Product UX inventory — exactly 50 patterns

This is the product-specific design backlog and acceptance map. Each item is a UX contract to implement or verify against the real product; it does not assert current runtime availability.

### 1. Workspace and creation

01. **Workspace overview.** Show active task/memo/alert counts derived from the current local snapshot.
02. **Record inbox.** List active records with type, priority, due date and stable identity.
03. **Task composer.** Create a typed task with required title and validated fields.
04. **Memo composer.** Create a memo with bounded body text and optional tags.
05. **Alert composer.** Create an alert with explicit trigger metadata and lifecycle.

### 2. RIFT records and relationships

06. **RIFT record card.** Display type, title, status, priority and revision without hiding schema identity.
07. **Record detail view.** Show fields, timestamps, tags, links and validation status in structured sections.
08. **Record editor.** Edit with dirty-state indication and optimistic revision checks.
09. **Priority control.** Use a labeled 0–10 scale with keyboard entry and explanation.
10. **Tag editor.** Add/remove/search bounded unique tags with duplicate feedback.

### 3. Query and navigation

11. **Record type filter.** Filter task/memo/alert without altering underlying records.
12. **Status filter.** Separate active, archived and crystallized records with explicit lifecycle names.
13. **Full-text search.** Search title/body without mutating records or hiding source scope.
14. **Advanced filters.** Combine type, priority, tag and status with a one-action reset.
15. **Relationship graph.** Show declared links and identify missing or invalid endpoints.

### 4. Time and lifecycle

16. **Relationship editor.** Create/remove graph links with validation before commit.
17. **Timeline view.** Order records/events using stored timestamps, not a hidden wall clock.
18. **Upcoming projection.** Compute due projections only from explicit now_ms and horizon.
19. **Projection explanation.** Show input time, horizon and why a record appears.
20. **Notification preview.** Preview deterministic notification records without claiming delivery.

### 5. Local state and storage

21. **Outbox inspector.** Show local outbox records, idempotency identity and bounded capacity.
22. **Outbox capacity warning.** Explain full-capacity fail-closed behavior before another item is accepted.
23. **Lifecycle action bar.** Offer only valid active/archive/crystallize transitions.
24. **Crystallization confirmation.** Explain terminal state and affected record identity.
25. **Undo/redo panel.** Offer snapshot recovery and reject stale restoration when state diverges.

### 6. History and recovery

26. **Revision history.** Show revision numbers, before/after snapshots and transitions.
27. **Snapshot browser.** List local Capsule snapshots with revision and creation metadata.
28. **Restore preview.** Compare current and target state before restoring a complete snapshot.
29. **Conflict resolution.** Explain stale versions or invalid snapshot state; never overwrite silently.
30. **Workspace state inspector.** Show record count, links, outbox, revision and schema version.

### 7. Schema and data exchange

31. **Schema compatibility view.** Identify known, unknown and unsupported schema versions.
32. **Validation report.** Show field-level contract violations before record admission.
33. **Import preview.** Validate record shape, IDs and graph references before accepting.
34. **Export selection.** Choose records/formats with exact count and schema labels.
35. **Local storage status.** Show Capsule path and last successful local snapshot operation.

### 8. Trust and time semantics

36. **Offline-first indicator.** State that records remain local unless a host adapter is configured.
37. **Time source disclosure.** Show injected clock value; contract layer never reads a hidden clock.
38. **Search empty state.** Show scope and preserve query with a one-step clear action.
39. **Loading/recovery state.** Differentiate snapshot loading, corruption, schema mismatch and recovery.
40. **Reminder host boundary.** Distinguish computed notification records from OS push/background delivery.

### 9. Accessibility and privacy

41. **Keyboard navigation.** Reach lists, editors, filters, graph nodes and dialogs without pointer.
42. **Accessible names.** Pair record fields, priority controls and graph links with meaningful labels.
43. **Text scale/high contrast.** Support scaling, visible focus and readable status labels.
44. **Reduced motion.** Remove animated graph travel and use static relationship updates.
45. **Density control.** Offer comfortable/compact lists without removing labels or hit targets.

### 10. Reliability and support

46. **Privacy/deletion notice.** Explain local scope and data impact before deletion or export.
47. **Error recovery actions.** Offer retry, reopen or restore only when supported.
48. **Session resume.** Restore last view and filter without mutating record state.
49. **Audit-friendly copy.** Copy record ID, schema, revision and selected values in stable form.
50. **RIFT glossary.** Explain sticker, capsule, outbox and lifecycle terms with canonical links.

## 7. Architecture and capability truth

The shared design system owns presentation tokens, layout, navigation, interaction states, accessibility and motion. Product code owns domain state, validation, execution, data provenance, permissions and persistence. Theme changes never alter application behavior or protocol meaning.

If a feature needs a native compositor, device provider, background service, remote API, audio engine, compiler, privileged broker or another unavailable dependency, the UI must label that maturity boundary. Use explicit labels such as **Implemented**, **UI preview**, **Backend**, **Policy only**, **Native gate**, **Planned** and **Unsupported**; update them only with evidence.

## 8. Definition of Done

A UI/UX change is ready only when it uses semantic tokens and shared geometry; defines normal, hover, pressed, selected, disabled, focus, error and warning states; passes keyboard and accessible-name review; meets contrast targets in supported themes; survives 200% scaling, narrow layout and localization; honors Reduced Motion and Eco; represents empty/loading/partial/stale/failure states truthfully; preserves domain behavior and permissions; and records automated tests separately from manual platform checks.

A design document alone does not mark a feature complete.

## 9. Maintenance

This file is the repository's single entry point for the 2026 unified UI/UX contract and its 50-pattern product inventory. Preserve linked source documents for detailed requirements and historical traceability. Do not add another competing palette or component canon without updating the shared source and validating affected adapters.
