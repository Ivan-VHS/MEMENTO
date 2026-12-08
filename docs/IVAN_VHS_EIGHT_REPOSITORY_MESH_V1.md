# Eight-repository mesh participation: MEMENTO

**Local owner:** RIFT local-first attention workspace, typed stickers, reminders and recovery.  
**Canonical mesh index:** [DAK federation registry](https://github.com/Ivan-VHS/DAK/blob/main/federation/ivan-vhs-ecosystem-mesh.v1.json).  
**Local machine-readable profile:** `federation/ivan-vhs-ecosystem-mesh-peer.v1.json`.

## Ownership

MEMENTO owns sticker state, history, deterministic reminder projections, Capsule recovery and its idempotent outbox.

## Exported capabilities

- `memento.rift-state-v2` — Typed sticker/workspace state, bounded history and recovery state (owner reference: `docs/RIFT_V2.md`).
- `memento.reminder-projection` — Pure time-injected upcoming/overdue projections (owner reference: `docs/RIFT_V2.md`).
- `memento.recovery-outbox` — Stale-safe undo/redo, Capsule snapshots and idempotent outbox receipts (owner reference: `docs/RIFT_V2.md`).

## Reciprocal peer links

| Peer | This repository may provide | This repository may receive | Channel | Status |
|---|---|---|---|---|
| dak | Sticker/task projections, reminder views and recovery status | User-selected work-item references and explicit time input | Mora panel / local artifact exchange | Specified; runtime not certified |
| reaper | User-created reminder/task projections and status references | Source-linked task references and validation outcomes | Local artifact/panel handoff | Specified; runtime not certified |
| pytyliki | User-managed reminder and task state | Measurement result references and optional follow-up context | Local artifact/panel handoff | Specified; runtime not certified |
| oplague | Task/sticker references and reminder projections | User-selected inspection findings as attention items | Local artifact/panel handoff | Specified; runtime not certified |
| ventusample | User-managed task, reminder and recovery projections | Pack/render task references and completion receipts | Local artifact/panel handoff | Specified; runtime not certified |
| kaskad | Reminder/task projections linked to claim IDs | Research follow-up references and explicit review dates | Local reference handoff | Specified; runtime not certified |
| ynifed | Task/sticker links and user-managed reminder references | Decision snapshot IDs and typed temporal relationships | Local artifact/panel handoff | Specified; runtime not certified |

## Required boundaries

- This repository remains authoritative for its own source code, schemas, tests, data and release.
- A peer may consume only the published contract/artifact, not private implementation state.
- Every runtime connection requires an owner-side adapter, a consumer-side adapter and exact-revision conformance evidence.
- No peer code is loaded or executed implicitly. Local tools are invoked only through their documented user-space boundary.
- Hardware/device operations remain read-only unless a separate owner-reviewed contract explicitly states otherwise.
- Audio generation and DSP implementation are owned only by VentuSample.
- Kaskad retains exclusive authority over mathematical definitions, proofs, claim identifiers and evidence classifications.
- User-owned state changes require an explicit gesture, validation and a recovery receipt.

## Verification status

This page and its JSON profile describe the intended exchange surface. They do not prove that all seven peer adapters or the corresponding runtime paths are implemented. The machine-readable profile deliberately records `specified_not_runtime_certified`. Do not advertise a link as operational until producer and consumer tests pass on exact pinned revisions.

**Integration principle:** exchange useful capabilities; never exchange ownership or implicit authority.
