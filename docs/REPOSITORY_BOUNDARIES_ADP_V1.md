# MEMENTO — ADP repository boundary

**Canonical domain:** RIFT local-first task, memo and alert records; deterministic attention-workspace state and recovery.

## Owns
- RIFT sticker schemas, task/memo/alert lifecycle and validation.
- Deterministic notification projections with explicit time inputs.
- Capsule persistence, revision history, undo/redo, recovery and local outbox semantics.
- MEMENTO's own host UI and the MORA panel contract when activated.

## Does not own
- Repository identities, directed federation edges or impact traces (Ynifed).
- General engineering-decision archive and topology decisions (Ynifed).
- Fleet GitHub auto-merge operations (SAM).
- Kernel, desktop shell or OS notification delivery authority (Duck OS).
- Reaper syntax or runtime semantics (Reaper).

## Permitted collaboration
- Use a pinned Reaper reference runtime for documented RIFT examples.
- Expose a versioned panel contract to Duck OS; the panel must not become a second MORA shell.
- Export immutable task/context snapshots only through a named versioned interchange contract. No peer writes directly into MEMENTO storage.

## Prohibitions
- No hidden wall-clock, network, push, background polling or external delivery side effects in pure projections.
- No duplicate task/alert store in Ynifed or another repository.
- A local outbox is not a federation transport or proof of remote delivery.
- No copied runtime, UI framework or generic automation engine from peer repositories.

**Default:** isolated local-first state; explicit adapters only.

Canonical policy: https://github.com/Ivan-VHS/Reaper/blob/main/docs/ADAPTIVE_DISTILLATION_AND_DOMAIN_OWNERSHIP_V1.md
