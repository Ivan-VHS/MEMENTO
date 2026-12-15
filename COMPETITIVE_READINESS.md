# MEMENTO — Competitive Readiness and Release Qualification

**Baseline:** 2026-12-15. This plan qualifies the documented local-first RIFT/Capsule scope. A deterministic notification projection is not the same as OS notification delivery.

## Product promise

MEMENTO Desktop should let a user capture tasks, memos and alerts, manage their lifecycle, find related context, review upcoming due records, and recover the workspace after restart or failure. Local-first behavior, export and restore must work without a cloud account.

## Current documented scope

The repository describes typed RIFT records, schema validation, explicit lifecycle transitions, revision checks, Capsule snapshots, bounded domain history, deterministic notification projections and native C11 libraries with a Qt desktop application. The notification projection receives time and horizon from the host; it does not poll, schedule background work or deliver platform notifications by itself.

## P0 — Make persistence and recovery trustworthy

- Keep RIFT as the canonical typed record contract and Capsule as the persistence/recovery owner.
- Test create, update, archive, restore, crystallize, undo and invalid transitions.
- Verify that revisions increment exactly once and stale snapshot restoration is rejected.
- Test malformed records, unknown schema versions, invalid graph links and boundary timestamps.
- Make saves atomic and migrations deterministic; preserve a backup before destructive migration.
- Test backup/restore on a clean profile and verify that restored data is semantically identical.

**Acceptance:** a test workspace survives close/reopen, process interruption, supported migration and backup/restore without losing record identity, relationships or lifecycle history.

## P0 — Complete the daily workflow

Qualify: create task/memo/alert → edit fields and tags → link context → view board/timeline → transition lifecycle → close/reopen → export/restore. Make overdue, due-soon, undated, archived, crystallized and failed-delivery states distinct.

Dates must be timezone-aware at the presentation boundary. The host supplies current time for deterministic projections; the app must disclose time source and timezone. Do not label a projection as a notification that was actually sent.

## P1 — Separate domain state from platform services

- RIFT owns validation and state transitions.
- Capsule owns storage, snapshots and recovery.
- Qt Desktop owns presentation and user interaction.
- A future notification adapter owns scheduling, OS delivery, deduplication and delivery receipts.
- A future sync adapter must define conflict resolution, identity and privacy before network synchronization is advertised.

Add fault injection for file-system errors, partial writes, disk full, corrupted snapshots, failed restore and interrupted migrations.

## P1 — Improve usability and portability

Add searchable inbox views, useful filters, keyboard navigation, accessible tables, clear empty/error states and portable export. Validate high-DPI and supported platform behavior. Keep local data path and backup location visible to the user.

## Release gate

- [ ] Typed records and transitions pass positive/negative tests.
- [ ] State survives restart and atomic migration.
- [ ] Backup/restore is tested with corrupted and valid fixtures.
- [ ] Notification projection and actual delivery are clearly separated.
- [ ] Clean install and the primary workflow pass.
- [ ] Exported data can be independently validated.
- [ ] Release artifacts include source revision and checksums.

## Metrics

Track record-save success, restore success, migration success, stale-write rejection, data-loss incidents, first-record completion and notification delivery success only after a real delivery adapter exists.
