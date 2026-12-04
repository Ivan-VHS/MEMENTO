# MEMENTO

**MEMENTO** is a local-first attention workspace. Its first functional slice is **RIFT — Stickers as Living Contracts**: typed, verifiable sticker records; deterministic flow-based notifications; atomic Capsule snapshots; reversible state transitions; a durable local outbox; and a shared MORA layout policy.

## RIFT v1

- A sticker is a versioned contract (task, memo, or alert) with validated priority, timestamps, tags, trigger, position, mass, half-life and lifecycle state.
- Notifications are pure projections: stickers :: keep(is_overdue) :: map(to_notification). They are computed from the graph and an explicit now_ms; no hidden clock or push side effect is used.
- State is persisted with Reaper's capsule_save / capsule_restore API. The host must explicitly enable Capsule storage.
- Undo entries retain complete before/after state snapshots. The toast visibility window is 4 seconds; the recovery record is not discarded when the toast disappears.
- The local outbox is modeled as durable, idempotency-keyed deltas. A transport adapter is still required for real peer discovery and mesh handshakes.
- MORA provides one adaptive layout policy for desktop, tablet, mobile and web shells.

## Run

Install the Reaper reference runtime from the [Reaper repository](https://github.com/Ivan-VHS/Reaper), then run:

~~~~sh
python -m reaper --check rift/main.rpr
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~~

The checked-in entry point uses a fixed timestamp fixture so the demo is deterministic. A production shell must inject a trusted current epoch in milliseconds into run_demo(now_ms, capsule_id); Reaper does not silently grant wall-clock access to a program.

## Verify

~~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~~

## Native path

The Reaper CLI exposes --emit-c and --native, but its C17 backend is a partial compiler slice. Capsule persistence and the complete RIFT value model are not currently certified for native execution. The native command is therefore an eligibility probe, not a release guarantee:

~~~~sh
python -m reaper --native build/memento-rift rift/main.rpr --cc gcc --optimization 2 --cache-dir .rift_cache
~~~~

See docs/RIFT_V1.md before treating a native artifact as shippable.
