# MEMENTO — Getting Started

A first guide to local-first tasks, memos, alerts, and the RIFT contracts.

## 1. What MEMENTO models

MEMENTO represents tasks, memos, and alerts as typed, versioned records called stickers. The repository includes a Reaper reference-runtime example, native C11 RIFT libraries, and a Qt desktop application. Persistence and recovery are explicit and bounded; do not assume cloud synchronization or background notification delivery.

The core sticker schema is `memento.rift.sticker.v1`; workspace state uses `memento.rift.state.v2`.

## 2. Understand a sticker

A sticker includes a stable ID, type, title/body, priority, timestamps, tags, status, and revision. Valid statuses are `active`, `archived`, and `crystallized`. Normal lifecycle transitions are:

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

Crystallization is terminal in the normal lifecycle API. Invalid or unknown schema versions are rejected rather than silently normalized.

## 3. Install the Reaper reference runtime

Requirements: Python 3.10+ and the Reaper reference runtime.

```sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
```

Check the example without execution:

```sh
python -m reaper --check rift/main.rpr
```

Run it with an explicit local Capsule directory:

```sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
```

The checked-in example uses a fixed timestamp fixture. A host application must inject trusted current time explicitly; the source does not silently read the wall clock.

## 4. Verify the reference contracts

```sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
```

## 5. Build native RIFT libraries

Requirements: CMake 3.16+ and a C11 compiler.

```sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
```

The native C tests validate that implementation surface; they do not establish complete parity with the Reaper reference runtime.

## 6. Open the desktop application

The Qt 6 desktop build instructions are in the root README. The documented local build uses:

```sh
cmake -S apps/desktop -B build/desktop
cmake --build build/desktop --config Release
```

See [RIFT v2 architecture](docs/RIFT_V2.md), [RIFT v1 contract](docs/RIFT_V1.md), [Documentation index](docs/README.md), and [MORA integration contract](integrations/mora/README.md).

## First contribution checklist

Preserve explicit time injection, bounded records, revision semantics, and fail-closed recovery. Add tests for invalid schemas and stale-state handling before changing persistence or lifecycle behavior.
