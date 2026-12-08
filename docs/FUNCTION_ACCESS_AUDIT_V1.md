# MEMENTO Function Access Audit v1

**Scope:** RIFT stickers, lifecycle, history, queries, notification projections, Capsule persistence, undo/redo and local outbox.

## Current access model

MEMENTO has a Reaper reference-runtime implementation and now also has a bounded native C11 RIFT domain slice under `native/rift/`. It includes typed stickers, validation, in-memory bounded workspace operations, lifecycle transitions, tag/type/priority/text queries and caller-time notification projection. It is not yet a complete C port: graph links, trigger evaluation, before/after history, Undo/Redo, Capsule persistence and durable outbox remain host/reference-runtime work. There is no complete desktop/mobile graphical shell. The MORA file defines adaptive layout policy; it does not itself render or bind controls.

## Functions that a future shell must expose

| Function | Domain/service route |
|---|---|
| Create/edit task, memo and alert stickers | RIFT domain constructors and replacement operations |
| Type, priority, due date, tags and trigger fields | Sticker contract validation |
| Graph links | Workspace link model and endpoint validation |
| Archive, restore and crystallize | Explicit lifecycle transition API |
| Change history | Bounded before/after history (32 records) |
| Undo/redo | Full-snapshot, stale-safe recovery API |
| Search and filters | Exact tag, type/status, priority range and case-insensitive text query |
| Upcoming/overdue feed | Deterministic notification projection with host-supplied time |
| Persistence/recovery | Capsule snapshot commit, integrity verification and fail-closed recovery |
| Outbox | Bounded local queue, stable delta IDs, retry count and retained sent receipts |

## Required access reconciliation

1. Build the real C shell around the native RIFT domain API; do not make a presentation-only sticker board. The current C module is a first vertical slice and must be extended before claiming full schema parity.
2. Provide a task workspace, detail inspector, timeline/history view, query/filter controls, graph/link view and recovery/outbox panel.
3. Every create/update/lifecycle action must call the domain validation path and show rejected transitions.
4. Undo/redo must use the complete snapshot and reject stale state; a toast must not be the recovery mechanism.
5. The host must inject trusted current time for notification projection. The domain must not add hidden clock reads, polling or platform notifications.
6. Outbox state must say `local pending`, `sent receipt` or `transport unavailable`; do not show a connected/synced state until a real authenticated transport exists.
7. Keep Capsule storage and Reaper reference-runtime boundaries visible; native C17 parity is not claimed.

## Acceptance

- Every implemented RIFT operation has an explicit UI route and status/error state.
- The shell supports desktop/tablet/mobile reflow without losing selected context or data.
- Domain tests cover the actions, while UI tests cover bindings, keyboard/touch interaction, recovery and focus.
- No Wi-Fi/BLE discovery, remote synchronization or operating-system notification delivery is claimed without a real host adapter.
