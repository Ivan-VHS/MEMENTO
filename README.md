# MEMENTO — local-first attention workspace and RIFT sticker contracts

> A privacy-first desktop attention workspace that turns tasks, reminders and contextual notes into typed, versioned records with deterministic projections and recoverable state.

[![RIFT verification](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml)
[![Native C function access](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml)

MEMENTO is a local-first attention and context workspace. Its first functional product slice is **RIFT — Stickers as Living Contracts**: typed task, memo and alert records with bounded history, explicit links, deterministic reminder projections, atomic Capsule snapshots and stale-safe recovery operations.

<p align="center"><img src="assets/readme/screenshots/workbench-preview.svg" alt="MEMENTO RIFT workspace design concept showing Today cards, focus items, timeline and local connections" width="100%"></p>

<sub>Interface concept only. Cards, reminders, timeline events and values are illustrative; they are not live personal records or measured activity.</sub>

## Quick Start

**Requirements:** Python 3.10+ and Git. Install the Reaper reference runtime, then run the deterministic RIFT fixture from the MEMENTO repository root:

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
python -m reaper --check rift/main.rpr
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

The checked-in entry point uses a fixed timestamp fixture. A production shell must inject a trusted current epoch in milliseconds; programs do not silently receive wall-clock access.

## Core capabilities

- **Typed sticker records:** tasks, memos and alerts use versioned schemas.
- **Bounded history:** each create or replacement records before/after state; domain history is capped.
- **Deterministic reminders:** notification feeds are pure projections over explicit now_ms and horizon_ms.
- **Exact local queries:** search and filters cover tags, text, type, status and priority.
- **Capsule snapshots:** state is persisted atomically with revision metadata.
- **Safe recovery:** stale undo is rejected and recovery records remain separate from toast lifetimes.
- **Durable outbox:** sent receipts and idempotency keys are retained; capacity overflow fails closed.
- **Language bridge:** Reaper runs the RIFT domain; OPL/YNI evidence and K3 mathematical artifacts use bounded, provenance-linked imports.
- **MORA layout policy:** one adaptive layout contract spans desktop, tablet, mobile and web shells.

## RIFT usage and verification

Run the reference contract checks:

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

The GitHub Actions RIFT verification workflow pins the Reaper source dependency and runs the contract checks. Its latest checked mainline run on 2026-12-08 passed. The native C Function Access workflow also passed in its latest checked run.

## Architecture and safety boundaries

~~~text
Sticker schema → domain state → queries and reminder projections
                         │
                         ├─ bounded change history
                         ├─ Capsule snapshot persistence
                         ├─ stale-safe undo/redo
                         └─ idempotent local outbox
~~~

RIFT is local-first. Reminder calculations use an injected time value; no hidden polling loop, background network service or push delivery is implied. The Reaper C17 backend is a partial compiler slice: Capsule persistence and the complete RIFT value model are not certified for native execution. A native command is an eligibility probe, not a release guarantee.

## Roadmap

- [x] Versioned sticker and workspace state contracts.
- [x] Deterministic notification projections and exact queries.
- [x] Bounded history, snapshots, stale-safe recovery and idempotent outbox.
- [x] Reaper reference-runtime verification workflow.
- [ ] Native parity for the complete RIFT value model and Capsule persistence.
- [ ] Production desktop shell and explicit platform integrations.
- [ ] Optional synchronization only with a separately reviewed privacy and security contract.

## Explore MEMENTO

- [RIFT v2 architecture](docs/RIFT_V2.md) · [RIFT v1 historical contract](docs/RIFT_V1.md)
- [Multi-language bridge v1](docs/MULTI_LANGUAGE_BRIDGE_V1.md) · [Language registry](integrations/languages/registry.v1.json)
- [MORA integration](integrations/mora/README.md)
- [Machine-readable workbench contract](integrations/mora/workbench.v1.json)

## Contributing

Read [CONTRIBUTING.md](CONTRIBUTING.md) and the RIFT architecture before changing persistence, notification semantics, recovery or data contracts. Preserve explicit time injection and fail-closed behavior.

## License

See [LICENSE](LICENSE) for the project license and redistribution terms.