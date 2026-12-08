# MEMENTO

<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS — MEMENTO" width="100%"></p>

[Ivan-VHS brand standard](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_BRAND_STANDARD_V1.md)

**MEMENTO** is a local-first attention workspace. Its first functional slice is **RIFT — Stickers as Living Contracts**: typed and versioned sticker records, bounded change history, deterministic reminder projections, exact queries, atomic Capsule snapshots, stale-safe undo/redo, a durable idempotency-preserving outbox, and a shared MORA layout policy.

## Workspace visual preview

<p align="center"><img src="assets/readme/screenshots/workbench-preview.jpg" alt="MEMENTO local-first attention workspace concept with Today view, focus cards, timeline and connections" width="100%"></p>

<sub>Visual design concept only. Task content, cards, reminders and status examples shown in the mockup are illustrative, not live personal records or measured activity.</sub>

## RIFT v2

- Stickers retain the `memento.rift.sticker.v1` contract; the workspace aggregate is `memento.rift.state.v2`.
- Each sticker create/replacement appends a complete before/after history event. The domain history is bounded to 32 entries and is separate from Capsule snapshot history.
- State v1 snapshots migrate without dropping stickers, links or outbox records. Unknown or corrupt state fails closed.
- Notifications are pure projections over explicit `now_ms` and `horizon_ms`; upcoming and overdue events are deterministic and do not hide a clock, polling loop, push operation or network call.
- Queries support exact tag membership, case-insensitive title/body search, type/status filters and priority ranges.
- Undo entries retain complete state snapshots; stale undo is rejected. The four-second toast lifetime does not expire the recovery record.
- The local outbox preserves sent receipts and idempotency keys after acknowledgement. It is bounded and fails closed at capacity rather than dropping queued work.
- MORA provides one adaptive layout policy for desktop, tablet, mobile and web shells.

## Run

Install the Reaper reference runtime from the [Reaper repository](https://github.com/Ivan-VHS/Reaper), then run:

```sh
python -m reaper --check rift/main.rpr
python -m reaper --capsule-root .memento/capsules rift/main.rpr
```

The checked-in entry point uses a fixed timestamp fixture so the demo is deterministic. A production shell must inject a trusted current epoch in milliseconds into `run_demo(now_ms, capsule_id)`; Reaper does not silently grant wall-clock access to a program.

## Verify

```sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
```

The GitHub Actions workflow pins the Reaper source dependency to a specific commit and runs these reference-runtime checks.

## Native path

The Reaper CLI exposes `--emit-c` and `--native`, but its C17 backend is a partial compiler slice. Capsule persistence and the complete RIFT value model are not currently certified for native execution. The native command is therefore an eligibility probe, not a release guarantee:

```sh
python -m reaper --native build/memento-rift rift/main.rpr --cc gcc --optimization 2 --cache-dir .rift_cache
```

See [RIFT v2 architecture](docs/RIFT_V2.md) before treating a native artifact as shippable. The earlier [RIFT v1 contract](docs/RIFT_V1.md) is retained as a historical reference.

## Mora workbench

MEMENTO now publishes a specified, panel-only Mora integration contract for the RIFT workspace. It reuses the adaptive layout policy in `rift/mora_policy.rpr` and preserves explicit time injection, local Capsule persistence, deterministic reminder projections, complete recovery snapshots and the idempotent outbox. No executable launcher or network service is claimed.

See [Mora integration](integrations/mora/README.md) and the [machine-readable workbench contract](integrations/mora/workbench.v1.json).

## Ecosystem mesh

This repository participates in the reciprocal [Ivan-VHS eight-repository mesh](docs/IVAN_VHS_EIGHT_REPOSITORY_MESH_V1.md). The local peer profile defines its exports, imports and boundaries; runtime integration is claimed only after pair-level verification.
