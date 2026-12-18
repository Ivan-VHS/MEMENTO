# Reaper integration boundary v1 — MEMENTO

**Relationship:** `source_contracts` · **Maturity:** `source_only`  
**Machine-readable profile:** `.architecture/reaper-integration-profile.v1.json`  
**Portfolio registry:** [Reaper ecosystem registry](https://github.com/Ivan-VHS/Reaper/blob/main/.architecture/ecosystem-repository-registry.v1.json)  
**Shared code baseline:** [Ivan-VHS Code Style v1.1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_CODE_STYLE.md)

## Ownership

Reaper owns .rpr language semantics and shared policy contracts. MEMENTO owns the RIFT domain: record types, lifecycle, deterministic notifications, Capsule persistence, Undo, local outbox semantics and MORA presentation. The current C/C++ and Qt application remains the product runtime.

## Runtime status

The checked-in `.github/workflows/reaper-ci.rpr` is a layout/documentation gate source file. GitHub Actions does not execute Reaper source natively; this file is not evidence that the production desktop requires a Reaper runtime. Keep the relationship source-only until an actual pinned runtime adapter is added and executed in CI.

## Shared engineering rules

Follow the shared [Ivan-VHS Code Style](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_CODE_STYLE.md) and local `AGENTS.md`. Keep notification projections pure with explicit time inputs, preserve full Undo snapshots, local-first persistence and failure atomicity, and version serialized formats before changing them. Preserve the public C ABI and Qt behavior.
