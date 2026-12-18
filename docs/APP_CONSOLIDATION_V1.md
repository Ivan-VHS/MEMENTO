# MEMENTO — application consolidation standard v1

**Status:** repository-specific integration contract and implementation gate. This file records the current application shape and defines how existing working parts become one coherent product without inventing backend parity.

## Product boundary

MEMENTO is a local-first attention workspace built around RIFT task, memo and alert records, deterministic projections, Capsule snapshots and stale-safe recovery.

Consolidation means one user journey, shared contracts and clear module ownership. It does not mean merging unrelated repositories, rewriting working subsystems, or creating a generic `utils` layer.

## Unified application model

- **RIFT domain core:** Owns typed sticker validation, task/memo/alert lifecycle, relations and revision semantics.
- **Workspace state:** Owns sticker collection, links, bounded history, local outbox and workspace revision.
- **Projection layer:** Derives notifications from explicit now/horizon inputs and returns deterministic records.
- **Capsule persistence:** Owns atomic snapshots, schema/version checks and recovery semantics.
- **Workbench UI:** Qt desktop invokes the native C11 RIFT API; UI state is separate from durable domain state.
- **Reaper reference examples:** Remain conformance/contract examples, not an assumed native backend replacement.

## Canonical user workflows

1. Create or import a typed sticker and validate every field/relationship.
2. Apply a lifecycle transition through the domain API and increment revision exactly once.
3. Update relationships and local outbox within bounded capacity and idempotency rules.
4. Project upcoming due records from explicitly supplied time and horizon.
5. Save a Capsule snapshot, inspect history and restore only under stale-state checks.

## Shared contracts

- All domain mutations flow through one RIFT state API; UI widgets do not mutate serialized fields directly.
- Versioned sticker/state/history/layout and notification schemas remain canonical.
- Undo restores complete before/after state and rejects stale snapshots.
- Notification projection is pure: no hidden wall clock, background polling, OS notification or network delivery.
- Local outbox means queued local intent, not successful remote synchronization.

## Entry points

- Qt 6 desktop build under `apps/desktop`.
- Native RIFT C11 library and tests under `native/rift`.
- Reaper conformance examples under `rift/main.rpr` and `tests/*_checks.rpr`.

## State and lifecycle

Workspace revision is monotonic. Domain history is bounded and distinct from immutable Capsule snapshot history. A restored snapshot must match the recorded after-state before undo/redo proceeds. UI expansion, selection and focus never alter domain lifecycle.

## Error and diagnostic contract

Use explicit typed outcomes for invalid sticker, illegal transition, duplicate/stale revision, capacity full, schema mismatch, corrupt snapshot and failed atomic persistence. Preserve the last valid snapshot after any failed write.

## Security and side-effect boundary

Local-first only. No background polling, push delivery, implicit network sync or remote peer action. Persistence must be atomic and path-confined. Unknown schema versions and malformed records fail closed.

## Verification baseline

- `python -m reaper --check rift/main.rpr`
- `python -m reaper tests/rift_contract_checks.rpr`
- `python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr`
- `cmake -S native/rift -B build/rift -DBUILD_TESTING=ON`
- `cmake --build build/rift --parallel`
- `ctest --test-dir build/rift --output-on-failure`

## Explicit non-goals and unqualified capabilities

- Cloud sync or peer mesh delivery.
- Unbounded notification background service.
- A second workspace database hidden in the UI.
- Claiming complete parity between native C11 and Reaper reference execution without differential tests.

## Implementation sequence

1. Make the native RIFT API the only UI mutation boundary and remove duplicate screen-local rules.
2. Group UI actions by the task lifecycle: capture, triage, plan, notify, archive and recover.
3. Consolidate persistence, history and outbox updates into failure-atomic workspace commands.
4. Add deterministic full-workflow fixtures, crash/recovery tests and stale/duplicate operation tests.
5. Enable MORA panel integration only after schema and lifecycle parity are verified.

## Acceptance gate

The application is consolidated only when every advertised operation has one owner, one versioned request/result contract, deterministic error behavior, an explicit state/side-effect policy, tests at module and end-to-end workflow boundaries, and documentation tied to actual supported entry points. A manifest or architecture document alone is not evidence that a runtime feature has been implemented.
