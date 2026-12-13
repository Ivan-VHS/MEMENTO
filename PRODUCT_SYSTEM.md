# MEMENTO — Complete Product System

## Product identity and main application

**MEMENTO** is a local-first personal and work context engine for tasks, memos and alerts. **MEMENTO Desktop** is its primary user-facing application, built from `apps/desktop` as the `memento-desktop` CMake target.

## Complete stack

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
Capsule — storage, migrations, audit history and backup
Platform adapters — Qt desktop, filesystem, clock and notifications
Helper tools — workspace inspector, archive verifier and migration checker
```

## Visual and data lifecycle

RIFT owns record identity, schema, validation and transitions; Capsule owns persistence and recovery. Timeline and Lens are derived views, not sources of truth. Use Ivan-VHS black / white / yellow visual tokens, clear type labels, timezone-aware dates, explicit failed-delivery and recovery states, keyboard navigation and accessible tables.

## Completion gates

Every feature requires schema, lifecycle, persistence, migration and recovery tests. A screen is complete only when state survives restart and failure paths are testable. Local-first behavior, export and restore must work without a mandatory cloud account.
