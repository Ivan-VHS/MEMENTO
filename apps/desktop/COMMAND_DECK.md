# MEMENTO RIFT Workbench — Folder Command Deck

**Purpose:** create, revise, query and recover local-first task, memo and alert records through the native Qt 6 UI and C11 RIFT API.

**Maturity:** native Qt host application and local C11 persistence API. It is not a cloud-sync client or operating-system session.

## Three-region layout

| Region | Responsibility | Contents |
|---|---|---|
| **Left — Capability Index** | Browse typed records and workspace views | Tasks, memos, alerts, upcoming due records, archive and lifecycle filters |
| **Center — Context Workbench** | Create/edit one typed record or inspect a selected record | Title/body, type, priority, due time, tags, status and validated replacement |
| **Right — Live State, Schema & Execution Log** | Explain stored state, history and recovery outcome | RIFT sticker/state schema, revision, timestamps, lifecycle, Capsule persistence and validation diagnostics |

## Capability Index

- **Typed records:** task, memo and alert stickers with bounded UTF-8 text, priority 0–10, up to 32 unique tags and explicit timestamps.
- **Record lifecycle:** active ↔ archived; active/archived → crystallized. Crystallized is terminal in the normal lifecycle API.
- **Query:** type/status/tag/priority filtering and case-insensitive title/body search without mutating source records.
- **Upcoming projection:** host supplies `now_ms` and a non-negative horizon; projection is deterministic and does not silently acquire a wall clock.
- **Persistence/recovery:** local workspace save/load through RIFT; Capsule snapshots and stale-safe undo/redo preserve complete before/after state.
- **Audit/outbox:** bounded append-only domain history and idempotent outbox contract; no server synchronization is implied.

## Context Workbench

Before saving a replacement, show the record identity, previous revision, new fields and validation result. Keep `created_ms` stable and reject an `updated_ms` value earlier than the stored value. For load failures, preserve the existing file and report why it was rejected rather than silently overwriting it.

## Live State, Schema & Execution Log

- **Observed:** local record contents, revision, saved workspace, provider result and explicit host-injected timestamp.
- **Derived:** upcoming projection, query matches, lifecycle availability and stale-safe undo decision.
- **Pending:** MORA shell adapter activation, background notification scheduler, notification delivery, sync transport and multi-device conflict resolution.
- **Unknown:** remote state, unsupplied wall-clock time, notification delivery and any synchronization not returned by a future authenticated host adapter.

## Safety and data boundary

The workspace is local-first. No network or push notification access occurs in the deterministic projection. Unknown schemas, malformed records and invalid graph relationships are rejected. Crystallization and restore retain their defined lifecycle and lineage; undo rejects stale restoration.

## Verification status

Use native RIFT CTest, desktop build/smoke tests and Reaper reference checks as separate evidence. Native C tests do not prove complete parity with the Reaper reference model. Report exact test outcomes; do not infer successful persistence from a visible editor state.
