# RIFT v1 — Stickers as Living Contracts

**Product:** MEMENTO  
**Domain contract:** memento.rift  
**Notification contract:** rift.notification.v1  
**Layout contract:** memento.mora.layout.v1

## 1. Product model

RIFT is a flow-first attention system. A sticker is a versioned data contract, not an untyped text card. Its canonical record contains:

| Field | Contract |
|---|---|
| id | Stable non-empty identity |
| type | task, memo or alert |
| title, body | Text content; title cannot be empty |
| priority | Integer in the range 0–10 |
| created_ms, updated_ms | Explicit epoch milliseconds; update cannot precede creation; replacement preserves created_ms and cannot move updated_ms backwards |
| due_epoch_ms | Non-negative epoch milliseconds; zero means no due date |
| tags | List of non-empty text values |
| status | active, archived or crystallized |
| mass, half_life_ms | Finite positive mass and non-negative integer half-life |
| trigger | Typed trigger map: manual, window, geofence, Wi-Fi or BLE |
| position | Finite x/y coordinates |
| revision | Positive integer revision |

The domain module validates records at construction and at state boundaries. State validation also checks unique sticker identities and graph-link endpoints.

## 2. Deterministic notification flow

Notifications are derived, not pushed by hidden behavior. compute_notifications(stickers, now_ms) evaluates:

~~~~text
stickers
  :: keep(sticker_is_overdue)
  :: map(to_notification)
~~~~

The wall clock is an explicit input. For identical sticker data and now_ms, the result is identical. Event IDs are derived from the sticker identity and its relevant revision fields. The engine returns event records; a platform notification adapter is responsible for presentation and delivery.

## 3. Capsule persistence

MEMENTO uses the Reaper reference runtime's Capsule Store. A save creates an immutable snapshot and atomically replaces the HEAD pointer after the snapshot has been written. Payload integrity is checked with SHA-256; recovery can select the newest valid earlier snapshot.

Run with an explicit storage root:

~~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~~

The store accepts JSON-compatible values and applies its configured size/history bounds. It is a local filesystem snapshot store, not a remote database or a distributed transaction manager. If a capsule is missing, MEMENTO may initialize a supplied fallback. If stored data is corrupt or violates the RIFT schema, loading fails closed rather than silently replacing it.

## 4. Reversible actions and interaction rules

- Archive and crystallize transitions preserve the full prior sticker record, including position, mass, half-life, trigger and tags.
- Undo records preserve complete before/after state snapshots. The four-second toast is a presentation timer, not the lifetime of the undo record.
- The command palette exposes window binding, crystallization, tagged duplication, archive and undo actions.
- Mobile swipe-right pins a sticker; swipe-left defers it until the next matching context.
- Sticker creation begins with the thought/title. The advanced section is named **Триггер и физика** and contains trigger, mass, half-life, position and window binding.
- MORA layout decisions preserve state while adapting navigation and inspector presentation across desktop, tablet, mobile and web.

The source contains the executable domain and policy contracts. A production renderer must still bind these contracts to real keyboard events, touch gestures, toast presentation, pointer interactions and platform notification APIs.

## 5. Optimistic local-first protocol

The domain exposes a local outbox with stable delta IDs, entity IDs, payloads, timestamps and pending/sent status. Duplicate delta IDs are rejected. A host can persist the candidate state before marking it durable and can acknowledge deltas after a successful peer exchange.

Connection indicator contract:

| Condition | Presentation |
|---|---|
| Peer reachable and no queued deltas | Green peer state |
| One or more local deltas pending | Amber queued state |
| No reachable peer and no pending deltas | Neutral offline state |

The repository does **not** yet implement radio discovery, BLE scanning, Wi-Fi peer negotiation, transport encryption, mesh handshake, delta exchange or conflict resolution. Those require explicit platform permissions, peer identity and a transport adapter. No network side effect is hidden in the notification pipeline or domain functions.

The target UI frame budget is 60–144 FPS. This is an acceptance target for a future interactive shell, not a measured performance claim for the current reference-runtime modules.

## 6. MORA policy

rift/mora_policy.rpr returns an adaptive layout descriptor with compact/comfortable/wide density, canvas columns, navigation form, inspector form, theme and minimum touch target. It supports MORA Light and MORA Dark.

This is a layout policy contract. It does not itself render native windows or mobile controls. The same policy output is intended to be consumed by desktop, tablet, mobile and web shell adapters.

## 7. Reaper runtime and native boundary

The reference runtime supports assert, functional :: keep/map pipelines and Capsule functions. Capsule access is disabled unless the host supplies --capsule-root.

The Reaper C17 backend is currently a partial compiler slice. The repository does not claim that Capsule storage or all dynamic map/list operations used by RIFT are natively lowered. The --native command is included as a future eligibility check; a successful reference-runtime run does not imply native parity.

## 8. Verification

~~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~~

The GitHub Actions workflow pins the Reaper source dependency to a specific commit and runs these checks. A green workflow proves only the checked reference-runtime cases.
