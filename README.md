# MEMENTO

> **Product system:** [PRODUCT_SYSTEM.md](PRODUCT_SYSTEM.md)

**Главный центр приложения:** [Control Center](control-center/) · [Карта системы](CONTROL_CENTER.md).


![MEMENTO unified UI/UX hero](docs/uiux/hero.svg)

**Unified UI/UX 2026:** shared components, accessibility and motion contract; [50-pattern product UX specification](docs/UTKA_UNIFIED_UI_UX_2026.md) (design inventory, not an implementation-status claim).


![Ivan-VHS](assets/ivan-vhs-brand.svg)

**Local-first task and context contracts built around RIFT.**

MEMENTO models tasks, memos and alerts as typed, versioned records. Its implementation focuses on bounded state, deterministic projections, explicit persistence and safe recovery. The repository provides data contracts, reference-runtime examples, native C11 libraries and a Qt 6 desktop application target. The desktop is a local host application, not a kernel session or cloud-sync client; no versioned desktop release is currently published.

[![RIFT verification](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml)
[![Native function access](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml)
[![Desktop build](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/desktop-build.yml)

## Desktop application

[**Desktop build and versioned release workflow**](.github/workflows/desktop-build.yml) · [GitHub Releases](https://github.com/Ivan-VHS/MEMENTO/releases)

The Qt 6 desktop target creates and edits task, memo and alert records through the native C11 RIFT API, saves a local Capsule/RIFT workspace, supports lifecycle transitions and projects upcoming due records. The Windows workflow runs native and desktop persistence tests, uploads a temporary Actions artifact, and publishes MEMENTO-Desktop-windows-x64.zip to GitHub Releases for version tags (v*). As of 2026-12-09, no versioned release is listed.

Build locally with CMake 3.21+, Qt 6 Widgets and a C11/C++17 toolchain: `cmake -S apps/desktop -B build/desktop`, then `cmake --build build/desktop --config Release`.


## RIFT record model

A RIFT sticker is a typed data contract, not an unstructured note. The current sticker schema is memento.rift.sticker.v1; workspace state uses memento.rift.state.v2.

| Field | Contract |
|---|---|
| id | Stable non-empty identity, up to 128 characters |
| type | task, memo or alert |
| title, body | Bounded text; title is required |
| priority | Integer from 0 through 10 |
| created_ms, updated_ms | Finite non-negative epoch milliseconds; update cannot precede creation |
| due_epoch_ms | Non-negative epoch milliseconds; zero means no due date |
| tags | Up to 32 unique, non-empty values |
| status | active, archived or crystallized |
| revision | Positive integer, incremented once per replacement |

Advanced records may contain typed triggers, finite layout coordinates, mass, half-life and lifecycle timestamps. Constructors and state boundaries validate field types and relationships.

## Workspace state and lifecycle

A workspace snapshot contains sticker records, graph links, a local outbox, a monotonically increasing revision, explicit synchronization time, bounded domain history and Capsule snapshot metadata.

Domain history retains at most 32 events. It is distinct from the Capsule Store's immutable snapshot history. Unknown schema versions, malformed records and invalid graph relationships are rejected rather than silently normalized.

Supported normal lifecycle transitions:

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

Crystallization is terminal in the normal lifecycle API. Undo restores a complete snapshot and rejects stale restoration when the current state no longer matches the recorded after-state.

## Deterministic notification projection

~~~text
stickers + now_ms + horizon_ms
                |
                v
        deterministic projection
                |
                v
       rift.notification.v1 records
~~~

The host supplies now_ms and a non-negative horizon_ms. The projection does not read a hidden wall clock, poll in the background, access a network, send push notifications or call a platform notification API. A future host adapter owns deduplication and delivery.

## Query, persistence and recovery

The current contract includes:

- Exact tag, type, status and priority-range filters.
- Case-insensitive title/body search without mutating source records.
- Atomic Capsule snapshots with revision metadata.
- Stale-safe undo/redo using complete snapshots.
- Bounded, idempotent outbox records with fail-closed capacity behavior.
- The memento.mora.layout.v1 layout contract for a future host surface.

The MORA panel integration is specified but not activated. It is an adapter contract, not a running desktop shell or native launcher.

## Run the Reaper reference-runtime example

**Requirements:** Python 3.10 or newer and the Reaper reference runtime.

Install Reaper from its repository:

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
~~~

Check the entry point:

~~~sh
python -m reaper --check rift/main.rpr
~~~

Run the deterministic example with an explicit local Capsule directory:

~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

The checked-in example uses a fixed timestamp fixture. A production host must inject a trusted current epoch in milliseconds; the source does not acquire wall-clock access implicitly.

## Verify the reference contracts

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

## Build the native C11 libraries

The native RIFT library and its tests are a separate implementation surface. Requirements: CMake 3.16 or newer and a C11 compiler.

~~~sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
~~~

Native C tests do not establish parity with the complete Reaper reference-runtime value model.

## Schemas and architecture

| Schema | Purpose |
|---|---|
| memento.rift.sticker.v1 | Typed sticker |
| memento.rift.state.v2 | Workspace state |
| memento.rift.history.v1 | Bounded before/after history |
| rift.notification.v1 | Deterministic notification projection |
| memento.mora.layout.v1 | Future MORA layout contract |

~~~text
typed sticker records
        |
        v
validated workspace state
   |        |        |
 queries notifications history
   |        |        |
   +--------+--------+
            v
     Capsule snapshots
            |
            v
     stale-safe recovery
~~~

## Documentation and license

- [Documentation index](docs/README.md)
- [Unified documentation standard](docs/UNIFIED_DOCUMENTATION_STANDARD.md)
- [Documentation control](docs/DOCUMENTATION_CONTROL.md) — topic catalog, implementation status and contracts.
- [Documentation compression and integrity standard](docs/DOCUMENTATION_COMPRESSION_STANDARD.md) — lossless documentation maintenance rules.

- [RIFT v2 architecture](docs/RIFT_V2.md)
- [RIFT v1 contract](docs/RIFT_V1.md)
- [MORA integration contract](integrations/mora/README.md)
- [RIFT source entry point](rift/main.rpr)

Preserve explicit time injection, bounded state and fail-closed behavior. See [LICENSE](LICENSE) for redistribution terms.

## Shared visual system

This repository follows the [IVHS Triad 22 color system](design-system/IVHS_COLOR_SYSTEM_V1.md). Validate the canonical 22-color token contract with `python design-system/validate_palette.py`.


## Ivan-VHS brand standard

This repository follows the [Ivan-VHS brand standard](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_BRAND_STANDARD_V1.md) for the parent publisher lockup. The product identity, scope and technical maturity remain primary.


## New contributor resources

- [Getting started](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [FAQ](FAQ.md) — answers to common beginner questions and project boundaries.
