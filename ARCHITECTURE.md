# MEMENTO — RIFT Capsule Architecture

## Product identity

**MEMENTO is a local-first personal/work context engine for tasks, memos and alerts.** It turns short-lived inputs into typed records with explicit ownership, time, lifecycle and recovery behavior. It is not a general project-management suite, decision archive, cloud-sync service or operating-system service.

The new organizing idea is **RIFT Capsule**: RIFT is the stable record contract; Capsule is the local workspace and persistence boundary.

## Domain vocabulary

| Canonical name | Responsibility |
|---|---|
| **RIFT Record** | Typed task, memo or alert with stable identity and version. |
| **Inbox** | Controlled intake and validation of new records. |
| **Thread** | Context links between related records without copying their contents. |
| **Timeline** | Ordered lifecycle changes and due-state projections. |
| **Nudge** | Notification decision and delivery receipt. |
| **Capsule** | Local workspace, storage, backups and restore points. |
| **Lens** | Deterministic query and filtered views. |
| **Workbench** | User-facing editor and overview over the same native API. |

## Record lifecycle

A record is created, validated, scheduled or assigned, acted upon, completed, dismissed or archived. State transitions are explicit and checked against the record type. A due-time projection is derived from canonical timestamps and timezone rules; it is not a separate source of truth. The audit history records meaningful changes without forcing every screen refresh into an event stream.

RIFT schema versions and workspace-state versions are independently migrated. A migration is deterministic, testable and either completes fully or leaves the prior workspace intact. Unknown fields are preserved when safe; unsupported schema versions are rejected with a useful diagnostic rather than guessed.

## Ownership boundaries

- MEMENTO owns task, memo, alert, reminder and personal/work context lifecycle.
- Ynifed owns formal decisions and alternatives. MEMENTO may link to a Decision Record but does not mirror its rationale.
- SAM owns repository merge queues and PR state; MEMENTO may hold a follow-up reminder but never polls GitHub as a hidden responsibility.
- Duck owns system notification services when running as a native app. A host desktop remains a host app until native Duck session services exist.
- Reaper may compile user-authored automation, but the MEMENTO domain remains independent of a specific scripting runtime.

## Runtime design

Keep the native RIFT API as the single domain boundary. Qt UI, CLI and automation adapters call the same validation and persistence functions. Local persistence is the default. Backup/export is explicit, integrity-checked and restorable. Notifications are best-effort outputs with delivery status; they must never alter a record's canonical lifecycle merely because an OS notification could not be shown.

## First vertical slice

1. Freeze RIFT Record v1 and workspace-state migration rules.
2. Implement one complete task lifecycle through native API and desktop UI.
3. Add a recoverable Capsule backup/restore test.
4. Add deterministic due-time tests across timezone and daylight-saving boundaries.
5. Make notifications consume Timeline projections and emit Nudge receipts.

## Invariants

- Records have stable IDs and monotonic versions.
- Lifecycle transitions are validated by type.
- Local data is not synchronized without explicit user action.
- Notification failure does not lose or rewrite the record.
- Restore is tested against real workspace fixtures.


## Ivan-VHS portfolio architecture

This repository follows the [Ivan-VHS System Architecture v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md). Its local layer and ownership map is recorded in [docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md](docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md), with the machine-readable profile at [.vhs/repository-architecture.v1.json](.vhs/repository-architecture.v1.json). These are architecture and path maps, not claims that every planned capability is already implemented.
