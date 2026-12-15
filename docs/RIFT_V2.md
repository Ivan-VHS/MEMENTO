# RIFT v2 — Stickers as Living Contracts

**Product:** MEMENTO  
**Domain:** RIFT  
**Sticker schema:** `memento.rift.sticker.v1`  
**State schema:** `memento.rift.state.v2`  
**History schema:** `memento.rift.history.v1`  
**Notification schema:** `rift.notification.v1`  
**Layout schema:** `memento.mora.layout.v1`

## 1. Product model

RIFT is a flow-first attention system. A sticker is a typed, versioned data contract, not an unstructured text card. The sticker record retains the v1 shape so existing sticker identity and fields remain stable:

| Field | Contract |
|---|---|
| id | Stable non-empty identity, bounded to 128 characters |
| type | `task`, `memo` or `alert` |
| title, body | Bounded text; title cannot be empty |
| priority | Integer from 0 through 10 |
| created_ms, updated_ms | Finite, non-negative epoch milliseconds; update cannot precede creation |
| due_epoch_ms | Non-negative epoch milliseconds; zero means no due date |
| tags | Up to 32 unique, non-empty text values |
| status | `active`, `archived` or `crystallized` |
| mass, half_life_ms | Finite positive mass and non-negative integer half-life |
| trigger | Typed trigger map: manual, window, geofence, Wi-Fi or BLE |
| position | Finite x/y coordinates |
| archived_ms, crystallized_ms | Explicit lifecycle timestamps |
| revision | Positive integer, incremented exactly once per sticker replacement |

Domain validation is applied at construction and state boundaries. State validation also enforces unique sticker and graph-link identities, valid graph-link endpoints, bounded collections, and valid outbox records.

## 2. State v2 and bounded audit history

A workspace snapshot uses `memento.rift.state.v2` and contains:

- `stickers`, `links`, and `outbox`;
- a monotonically increasing workspace `revision`;
- explicit `last_sync_ms`;
- `history`, a bounded list of complete sticker before/after records.

Every sticker create or replacement appends one `memento.rift.history.v1` event containing the action, entity ID, workspace revision, event timestamp, and complete before/after sticker values. Creation uses `nothing` as the before-image. History is capped at 32 entries; trimming the oldest audit entries never deletes the current sticker or workspace state. History revisions must be strictly increasing and cannot be ahead of the workspace revision.

This domain history is separate from the Capsule Store's immutable snapshot history. The former explains recent sticker changes; the latter provides crash recovery for complete workspace snapshots.

### v1 migration

`normalize_state` accepts state v2 unchanged after validation and migrates state v1 by preserving stickers, links, outbox content, workspace revision and sync timestamp, then adding an empty history list. Legacy outbox records receive `acknowledged_ms = 0` where that field did not exist. Migration does not invent historical events. The next successful commit persists the normalized v2 state as a new Capsule revision.

Unknown schema versions, malformed records and invalid relationships fail closed.

## 3. Lifecycle and reversible actions

The lifecycle transitions are explicit:

- `active → archived`
- `archived → active`
- `active → crystallized`
- `archived → crystallized`

A crystallized sticker is terminal in the normal lifecycle API. Restoring it requires an explicit full-state undo snapshot. Every transition updates the sticker timestamp and revision while preserving its other contract fields.

Undo entries retain complete before/after workspace snapshots. The four-second toast is only a presentation window; it does not delete the recovery record. Applying an undo checks that the current workspace still equals the recorded after-state. A stale undo is rejected instead of erasing unrelated newer changes. Redo returns the saved after-state.

## 4. Deterministic notification feed

Notifications are pure projections. The host supplies `now_ms` and a non-negative `horizon_ms`; the engine does not read a hidden clock, poll, push, access the network, or call a platform notification API.

```text
stickers
  :: keep(active stickers due by now_ms + horizon_ms)
  :: map(to_notification)
```

The feed includes overdue and upcoming items. Events expose their phase, urgency, due time, overdue duration or remaining duration, source sticker ID, revision-derived event ID, and explicit computation time. Priority affects overdue urgency; upcoming items remain `scheduled`. `compute_notifications(stickers, now_ms)` remains as a backwards-compatible overdue-only projection.

A host notification adapter must deduplicate event IDs and decide how to present or deliver them. Re-running the pure projection does not itself produce a side effect.

## 5. Queries

The query module provides exact tag membership, lifecycle and type filters, inclusive priority ranges, and case-insensitive title/body search. Tag filtering compares list elements exactly; it does not search a joined string and therefore does not confuse `work` with `homework`. Query operations return projections and do not mutate the source collection.

## 6. Capsule persistence

MEMENTO uses the Reaper reference runtime's Capsule Store. A save writes an immutable snapshot and atomically replaces the HEAD pointer only after the snapshot write succeeds. The store verifies SHA-256 integrity and can recover the newest valid earlier revision when HEAD or its target is damaged.

The persistence adapter:
1. normalizes and validates the candidate state;
2. saves it through `capsule_save(id, payload)`;
3. restores the just-committed snapshot;
4. verifies the restored state equals the candidate before reporting `durable: true`.

The host must explicitly enable Capsule storage:

```sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
```

If the capsule is missing, MEMENTO may initialize the caller-supplied fallback. If a stored capsule exists but is corrupt, unreadable or incompatible, loading fails closed rather than silently replacing the workspace with demo data.

Capsules are bounded local filesystem snapshots. They are not a remote database or a distributed transaction manager. Reaper documents the local-process locking and integrity boundary; SHA-256 detects accidental corruption but is not encryption or an authentication signature.

## 7. Durable local outbox

Outbox entries use stable delta IDs, entity IDs, payloads, creation timestamps, retry counts and explicit `pending`/`sent` status. Acknowledgement changes a pending entry to `sent` and stores `acknowledged_ms`; it does not delete the receipt. Repeating the same acknowledgement is idempotent. Duplicate delta IDs remain rejected after acknowledgement while their receipt remains in the outbox.

The outbox is bounded at 4096 entries. At capacity, enqueue fails rather than dropping unacknowledged work or silently discarding idempotency evidence. A future transport/retention adapter must define safe receipt compaction before that limit is reached. Retry attempts increment only while a delta is pending.

The connection indicator is a projection of peer reachability and pending count. It does not discover peers or initiate a connection.

## 8. MORA and interaction boundary

MORA supplies one adaptive layout descriptor for desktop, tablet, mobile and web shells, including density, canvas columns, navigation, inspector form, theme and a 44 dp minimum touch target.

RIFT defines command-palette actions, progressive disclosure, mobile swipe intent, undo/redo semantics and the local outbox contract. A production shell must bind these contracts to real keyboard events, touch gestures, pointer interactions, toast presentation and platform notification APIs.

## 9. Local-first transport boundary

The repository models local deltas and acknowledgements but does **not** implement radio discovery, BLE scanning, Wi-Fi peer negotiation, transport encryption, mesh handshake, delta exchange or conflict resolution. Those require explicit platform permissions, authenticated peer identity and a transport adapter. No network side effect is hidden in domain, query or notification functions.

The 60–144 FPS target is an acceptance target for a future interactive shell, not a measured performance claim for the current contract modules.

## 10. Reaper runtime and native boundary

RIFT is verified against the Reaper Python reference runtime and its explicit Capsule API. Native C17 parity is not claimed for Capsule storage or the complete dynamic RIFT value model. A successful reference-runtime run does not imply native execution support.

## 11. Verification

```sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
```

These checks establish the covered parser, domain, migration, query, reminder, undo, outbox and Capsule scenarios. They do not establish renderer, notification-delivery or network-transport behavior.


## 2026-12-09 — candidate implementation sync (not yet accepted)

- PR [#32](https://github.com/Ivan-VHS/MEMENTO/pull/32) gives each Capsule save attempt a process-scoped, exclusive temporary filename with bounded collision retries, preserving the final replacement semantics.
- The desktop CI self-test now checks the spawned process exit code and the explicit `MEMENTO_SELF_TEST:PASS` marker instead of relying on stale shell state.
- **Status:** review-branch candidate. Capsule tests, Windows desktop build, persistence tests and packaging must all pass before acceptance. This does not imply C17 parity for the full RIFT runtime.
