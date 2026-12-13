# MEMENTO — Complete Product System

## Product boundary

**MEMENTO** is a local-first personal and work context engine for tasks, memos and alerts. Its primary application is **MEMENTO Desktop**, built from `apps/desktop` with the `memento-desktop` target. The native RIFT core owns record semantics; the desktop application is a client of that core.

## Canonical application stack

```text
MEMENTO Desktop — workspace, inbox, timeline and record editor
  ├─ Inbox
  ├─ Task Board / Timeline
  ├─ Memo Editor
  ├─ Alert and Nudge Centre
  ├─ Thread / Context Viewer
  └─ Archive and Recovery
Application services — intake, scheduling, lifecycle and notifications
RIFT framework — typed records, validation, transitions and versioning
Domain modules — tasks, memos, alerts, threads, timeline and lenses
Native core — storage, migration, audit history and backup
Platform adapters — Qt desktop, filesystem, clock and notification APIs
Helper tools — workspace inspector, archive verifier and migration checker
```

## Main application and helper tools

- **MEMENTO Desktop** is the single user-facing centre.
- **Inbox** validates and normalizes new records.
- **Task Board / Timeline** projects state and due dates from canonical records.
- **Memo Editor** manages durable notes with explicit links to related records.
- **Nudge Centre** decides whether and how to deliver an alert and records delivery evidence.
- **Thread Viewer** links context without copying record contents.
- **Archive and Recovery** handles export, backup, restore points and integrity checks.
- Small utilities are command-line or desktop projections over RIFT APIs; they must not invent alternate record stores.

## Data and lifecycle framework

A record is created, validated, scheduled or assigned, acted upon, completed, dismissed or archived. Transitions depend on record type and are checked by the RIFT core. Due-time projections are derived from canonical timestamps and timezone rules. RIFT schema versions and workspace versions migrate independently. A migration is deterministic and testable; it either completes fully or leaves the previous workspace intact.

## Visual and interaction system

Use the repository's `design-system/` tokens and Ivan-VHS black / white / yellow identity. Keep task, memo and alert types recognizable through labels and iconography, not color alone. Dates and reminders must show timezone context. Provide clear empty, overdue, snoozed, completed, failed-delivery and recovery states. Support keyboard-first navigation, high-DPI layouts, accessibility, undo where safe and explicit destructive-action confirmation.

## Frameworks and ownership

RIFT owns record shape, validation, identity, transitions and migration contracts. Capsule owns workspace persistence and recovery. Timeline and Lens are derived views, not competing sources of truth. Nudge owns notification decisions and receipts. Ynifed owns formal decision records; MEMENTO may link a decision but does not mirror its rationale. SAM owns PR and merge queue state; MEMENTO may hold a follow-up reminder but must not poll GitHub as a hidden service.

## Completion gates

Every feature needs schema tests, lifecycle tests, persistence tests, migration tests and recovery tests. The desktop must use the same native API as other clients. A screen is not complete until its state survives restart and its failure path is testable. Local-first behavior, export and restore must work without a mandatory cloud account.
