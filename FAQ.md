# MEMENTO — FAQ

## What is a RIFT sticker?
A typed, versioned record for a task, memo, or alert. It has a stable identity, required title, bounded fields, lifecycle status, timestamps, and revision metadata.

## Does MEMENTO send push notifications?
Not by itself. The notification projection is deterministic and returns records from explicitly supplied time and horizon values. A host adapter would own deduplication and delivery.

## Does MEMENTO read the current clock automatically?
No. The Reaper example uses a fixed timestamp fixture. A host must inject a trusted current epoch in milliseconds explicitly.

## Does it synchronize to a cloud service?
The documented workspace is local-first. The repository does not claim a cloud-sync client or background network synchronization.

## What happens when a record uses an unknown schema version?
It is rejected rather than silently normalized. Preserve schema-version and validation behavior when changing serialization.

## Can a crystallized sticker be reopened?
Not through the normal lifecycle API. Crystallization is terminal; undo/recovery follows the documented complete-snapshot and stale-state checks.

## Is the native C11 implementation identical to the Reaper reference runtime?
Do not assume complete parity. Native tests validate the native RIFT library and its contracts; the reference-runtime example is a separate implementation surface.

## What does the Capsule history provide?
It stores snapshots and supports recovery according to the documented revision and stale-state rules. It is local persistence, not a cloud backup.
