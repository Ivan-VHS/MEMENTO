# MEMENTO — local-first RIFT task and context contracts

<p align="center">
  <img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS brand identity" width="100%">
</p>

## Ivan-VHS brand standard

This repository follows the canonical Ivan-VHS portfolio identity. Preserve the exact `Ivan-VHS` wordmark and the black, white and yellow visual system in project documentation and first-party assets.

The optional Imperial Noir & Glass material layer is documented in [the Editorial Shell UX Standard](docs/EDITORIAL_SHELL_UX_STANDARD_V1.md). It is a future-host presentation contract only; MEMENTO does not currently ship a production desktop shell. Typed RIFT records, local-first persistence, notification projections and undo state remain the source of truth.



MEMENTO is a local-first attention and context model built around RIFT — typed, versioned records for tasks, memos and alerts. Its current implementation defines bounded history, exact queries, deterministic notification projections, Capsule snapshots, stale-safe recovery and an idempotent local outbox; the repository does not yet provide a production desktop interface.

[![RIFT verification](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml)
[![Native C function access](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml)

## RIFT data model

A RIFT sticker is a typed data contract, not an unstructured note card. The sticker schema is `memento.rift.sticker.v1`; workspace state uses `memento.rift.state.v2`.

| Field | Contract |
|---|---|
| `id` | Stable, non-empty identity, up to 128 characters |
| `type` | `task`, `memo` or `alert` |
| `title`, `body` | Bounded text; title cannot be empty |
| `priority` | Integer from 0 through 10 |
| `created_ms`, `updated_ms` | Finite, non-negative epoch milliseconds; update cannot precede creation |
| `due_epoch_ms` | Non-negative epoch milliseconds; zero means no due date |
| `tags` | Up to 32 unique, non-empty text values |
| `status` | `active`, `archived` or `crystallized` |
| `revision` | Positive integer, incremented once per sticker replacement |

Advanced records can also contain a typed trigger, finite position coordinates, mass, half-life and explicit lifecycle timestamps. Construction and state boundaries validate their fields and relationships.

## Workspace state and lifecycle

A workspace snapshot contains:

- `stickers`, graph `links` and the local `outbox`;
- a monotonically increasing workspace revision and explicit `last_sync_ms`;
- bounded `memento.rift.history.v1` before/after events;
- Capsule snapshot metadata for durable state recovery.

Domain history retains at most 32 events. It is distinct from the Capsule Store's immutable snapshot history. Unknown schema versions, malformed records and invalid graph relationships are rejected rather than silently normalized into trusted state.

Sticker lifecycle transitions are explicit:

- `active → archived`
- `archived → active`
- `active → crystallized`
- `archived → crystallized`

Crystallization is terminal in the normal lifecycle API. Undo uses a full-state recovery snapshot and rejects stale restoration if the current state no longer matches the recorded after-state.

## Deterministic notifications

Notifications are pure projections over an explicit time input:

```text
stickers + now_ms + horizon_ms
                │
                ▼
       deterministic projection
                │
                ▼
       rift.notification.v1 records
```

The host supplies `now_ms` and a non-negative `horizon_ms`. The notification engine does not read a hidden wall clock, poll in the background, access the network, send push notifications or call a platform notification API. A future host adapter is responsible for deduplication and delivery.

## Queries, persistence and recovery

- Exact tag membership, type, status and priority-range filters.
- Case-insensitive title/body search without mutating source records.
- Atomic Capsule snapshots with revision metadata.
- Stale-safe undo/redo using complete snapshots.
- Bounded, idempotent outbox records with fail-closed capacity behavior.
- Explicit layout contract `memento.mora.layout.v1` for a future host surface.

The MORA panel integration is specified but not activated. It is an adapter contract, not a running desktop shell or native launcher.

## Run the Reaper reference-runtime example

**Requirements:** Python 3.10 or newer and the Reaper reference runtime.

Install Reaper from its repository:

```sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
```

Check the RIFT entry point:

```sh
python -m reaper --check rift/main.rpr
```

Run the deterministic demonstration with an explicit local Capsule directory:

```sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
```

The checked-in demonstration uses a fixed timestamp fixture so its output is deterministic. A production host must inject a trusted current epoch in milliseconds; the source does not silently acquire wall-clock access.

## Verify RIFT contracts

Run the reference-runtime checks:

```sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
```

## Build the native C11 contract library

The native RIFT library and its tests are a separate implementation surface.

**Requirements:** CMake 3.16 or newer and a C11 compiler.

```sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
```

The native library tests cover the C API and Capsule contract implementation. They do not establish native Reaper backend parity for the complete RIFT value model.

## Schemas and architecture

| Schema | Purpose |
|---|---|
| `memento.rift.sticker.v1` | Typed sticker record |
| `memento.rift.state.v2` | Workspace state |
| `memento.rift.history.v1` | Bounded sticker before/after history |
| `rift.notification.v1` | Deterministic notification projection |
| `memento.mora.layout.v1` | Responsive MORA layout contract |

```text
sticker schemas → validated workspace state
                         │
          ┌──────────────┼───────────────┐
          ▼              ▼               ▼
       queries       notifications    history
          │              │               │
          └──────────────┼───────────────┘
                         ▼
                Capsule snapshots
                         │
                stale-safe recovery
```

## Documentation

- [RIFT v2 architecture](docs/RIFT_V2.md)
- [RIFT v1 contract](docs/RIFT_V1.md)
- [MORA integration contract](integrations/mora/README.md)
- [Machine-readable workbench contract](integrations/mora/workbench.v1.json)
- [RIFT source entry point](rift/main.rpr)

## Contributing and license

Preserve the RIFT architecture when changing persistence, notification semantics, recovery or data schemas. Keep explicit time injection, bounded state and fail-closed behavior. See [LICENSE](LICENSE) for redistribution terms.
