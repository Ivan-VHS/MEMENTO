# Mobile Platform Profile v1

## Product boundary

MEMENTO is a local-first workspace. Its mobile surface should be a touch-first client for the existing RIFT domain and MORA layout policy, with local persistence and explicit capability boundaries. The current repository has mobile interaction rules and adaptive layout policy, but no verified Android/iOS application package.

## Verified implementation baseline

- RIFT domain, query, notification, interaction, persistence and MORA layout policy are implemented in Reaper source.
- README documents a shared desktop/tablet/mobile/web layout policy.
- Contract tests include mobile swipe action semantics.
- The existing RIFT CI is currently blocked: the latest contract-check job exceeded the Reaper execution budget at the history-boundary fixture.
- There is no current mobile release or binary artifact.

## Strengthening priorities

1. Keep the domain layer UI-framework independent and inject time explicitly.
2. Map swipe gestures to accessible buttons/context actions; gestures must never be the only route.
3. Preserve undo-first semantics, complete before/after snapshots, bounded history and stale-state rejection on narrow screens.
4. Keep reminders as deterministic projections; mobile notifications require an explicit platform adapter and user consent.
5. Protect local Capsule data with atomic writes, clear export/import and recovery behavior.
6. Keep outbox records local-only until an authenticated transport is designed and reviewed.
7. Test dynamic text, one-hand reachability, screen readers, keyboard navigation and rotation.

## Build and release gates

- First: resolve RIFT contract CI execution-budget failure and prove Capsule save/restore.
- Then: add a native Android/iOS shell only around the stable RIFT contract.
- Candidate: persistence migration, offline, interruption/resume and undo recovery tests on emulator/device.
- Release: signed packages, protected-data review, export/restore validation and explicit notification permissions.

## Not claimed

The current MORA policy does not ship a native mobile launcher, notification service, cloud sync or background worker. Do not label a UI mock or responsive policy as a mobile release.
