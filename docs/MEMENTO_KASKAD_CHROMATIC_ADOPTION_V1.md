# Kaskad Chromatic Harmony adoption — MEMENTO

**Status:** repository-specific integration profile v1.0.0  
**Canonical theory:** [Kaskad Chromatic Harmony v1](https://github.com/Ivan-VHS/Kaskad/blob/main/docs/KASKAD_CHROMATIC_HARMONY_THEORY_V1.md)  
**Machine profile:** [kaskad-chromatic-adapter.v1.json](../design-system/kaskad-chromatic-adapter.v1.json)

## Scope and palette ownership

local-first desktop workspace, memory/history, event journal, recovery and synchronization status. The existing MEMENTO design-system tokens and native desktop theme remains the token authority. IVHS Triad 22 is the shared base contract; this adapter adds perceptual geometry, hue relations, contrast checks and constrained palette optimization without silently replacing local product tokens.

## Semantic role bindings

- **page:** neutral page token.
- **surface:** local-record and inspector surfaces.
- **text:** record/history text roles.
- **brand:** existing MEMENTO accent.
- **focus:** keyboard focus token.
- **status:** persisted/pending/revoked/restored/failed lifecycle roles.

## Non-recolorable domain information

- Preserve local-first state and provenance indicators.
- Preserve retention, deletion, revocation and recovery semantics.
- Preserve timestamps, hashes, source references and audit history.
- Preserve requested versus completed operations.
- Keep status meaning paired with text, icon, shape or pattern.
- Treat hue as undefined when OKLab chroma C ≤ 0.0001; do not force neutral colors onto a hue circle.
- Verify actual foreground/background contrast: 4.5:1 normal text and 3:1 large text.
- KCH's weighted score is a context-specific decision aid, not an objective proof of beauty.

## Forge Shells adaptation

CRYO_ATLAS for history/evidence cards; OBSIDIAN_MONOLITH for one selected record or recovery summary. Do not signal deletion or recovery without an event-ledger confirmation.

Selected archetypes: CRYO_ATLAS, OBSIDIAN_MONOLITH. The uploaded source marks its Reaper/.ka syntax as reconstructed; it is a design sketch until checked against the reference runtime. Fault/busy/calm states must come from the real domain provider, never from load percentage alone.

Glass budget: Records, timestamps and confirmation dialogs remain opaque; translucency only for non-critical context.

## Acceptance checks

Local-first/undo/recovery tests, status-label parity, contrast and keyboard focus.

The JSON profile is the machine-readable adapter contract. Canonical equations and model definitions remain owned by Kaskad; this repository owns its role mapping, local token source and domain-specific regression checks.
