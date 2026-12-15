# MEMENTO — System Core

**MEMENTO** is a local-first context engine for tasks, memos and alerts. **RIFT** is the canonical typed-record contract; **Capsule** is the local workspace, persistence and recovery boundary. MEMENTO is not a general project manager, decision archive or implicit cloud-sync service.

## One record lifecycle

```text
Intake → Validate → Schedule / Assign → Act
       → Complete / Dismiss / Archive
       ↘ Timeline projection → Nudge decision → Delivery receipt
```

## Compact domain model

| Core part | Responsibility |
|---|---|
| **RIFT Record** | Typed task, memo or alert with stable identity and version. |
| **Inbox** | Controlled intake and validation. |
| **Thread** | Context links between records without copying record contents. |
| **Timeline** | Derived ordering and due-state projection. |
| **Lens** | Deterministic query and filtered view. |
| **Nudge** | Notification decision and delivery receipt. |
| **Capsule** | Local storage, migrations, audit history, backup and restore. |
| **Workbench** | Desktop/CLI clients over the same native API. |

## Runtime and data

The native RIFT API is the single domain boundary. UI, CLI and automation adapters call the same validation and persistence functions. Lifecycle transitions are type-checked; due state is derived from canonical timestamps and timezone rules, not stored as a competing truth. RIFT schema and workspace-state versions migrate independently. Migrations are deterministic and all-or-nothing; unsafe unknown fields are rejected with diagnostics rather than guessed. Backups are explicit, integrity-checked and restorable.

Notifications are best-effort outputs. Failure to display a notification must never rewrite or lose the underlying record. Local data remains local unless the user explicitly exports it.

## Product and ownership

MEMENTO Desktop is the primary user surface over the native RIFT core. Inbox, task/timeline, memo editor, alert centre, threads and archive/recovery are views over the same records. **MEMENTO owns** task, memo, alert, reminder and personal/work context lifecycles. Ynifed owns formal decisions; SAM owns repository merge state; DAK owns native OS notification services. Reaper may compile user-authored automation without defining MEMENTO's domain semantics.

## Verification and invariants

Require schema and transition tests, restart/persistence tests, atomic migration tests, backup/restore fixtures and timezone/daylight-saving boundaries.

- Stable IDs and monotonic versions.
- Transitions validated by record type.
- Timeline/Lens are derived views, never alternate sources of truth.
- No implicit network transmission.
- Notification failure cannot destroy or mutate a record.
