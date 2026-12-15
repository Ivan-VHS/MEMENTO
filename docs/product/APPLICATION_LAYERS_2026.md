# MEMENTO Desktop — Application Layers 2026

**Scope:** finish the local-first personal/work context application over RIFT and Capsule. Typed records and persistence remain the source of truth; UI projections must not become a second database.

## User-facing layers

1. **Quick Capture.** Global capture for task, memo or alert; source/context attachment; validation; duplicate detection and inbox for incomplete items.
2. **Today and Inbox.** Due/overdue, upcoming, snoozed, recently changed and untriaged records with bulk triage and saved filters.
3. **Task Board and Timeline.** Status lanes, priorities, dependencies, calendar/timezone-aware due dates, recurring rules and a clear distinction between planned and completed.
4. **Memo and Context Editor.** Plain-text/Markdown notes, links to tasks and alerts, backlinks, tags, source references and revision history.
5. **Alert Centre.** Delivery schedule, quiet hours, snooze, retry status, permission handling, failed-delivery reason and duplicate suppression.
6. **Threads and Lenses.** Context bundles and derived views across tasks, memos and alerts. Lens results remain projections and never rewrite source records.
7. **Archive and Recovery.** Searchable archive, lifecycle transitions, backup snapshots, export/import, migration preview, integrity check and restore to a new workspace generation.
8. **Preferences and accessibility.** Local data location, notification policy, date/time formats, keyboard shortcuts, high contrast, reduced motion, localization and diagnostics.

## Record and service layers

RIFT owns identity, schema validation, lifecycle transitions and versioning. Capsule owns local persistence, migration, audit, backup and recovery. Add bounded services for capture intake, query indexing, recurrence expansion, notification dispatch, thread projection, search and export.

Versioned records include task, memo, alert, thread, tag, recurrence, notification attempt, workspace snapshot and recovery receipt. Every write is validated and transactional; notification delivery is idempotent and observable.

## End-to-end workflows

- Capture → classify → enrich context → save → surface in the correct view.
- Plan → assign due date/timezone → expand recurrence → review conflicts → schedule alert.
- Notification fails → preserve failure state → retry within policy → expose a user action.
- Restore → verify snapshot → preview migration → restore to a new generation without deleting the source.

## Completion gates

State survives restart. Tests cover clock changes, timezone/DST boundaries, recurrence limits, duplicate delivery, permission denial, storage-full, interrupted writes, malformed imports and recovery from corrupt snapshots. Local-first use, export and restore work without a cloud account.

**Definition of complete:** the app can reliably capture, organize, remind, search, preserve and recover the user's context through one consistent lifecycle.