# NEXT-10 — MEMENTO RIFT view model v1

## Known / Inferred / Unknown

**Known**
- MEMENTO has domain, persistence, notifications, query and reversible interaction contracts, plus MORA adaptive layout policy.

**Boundary**
- Visible panels, focus, search text and transient notifications are UI presentation state. Sticker and capsule writes continue through domain/persistence services; the view does not own storage.

**Unknown**
- The native toolkit and exact renderer path exercised in every supported deployment.
- Whether platform accessibility APIs and full input routing are available on all targets.
- No pixel-level or end-to-end host integration is claimed by a semantic Reaper view model.

## Ten-stage rolling forecast

| # | Stage / outcome | Reason and dependency | Acceptance evidence | Risk / contingency | Confidence | Status |
|---|---|---|---|---|---|---|
| 1 | Inspect state, persistence and adaptive layout ownership | Identify durable versus transient data | Existing RIFT domain and persistence contracts | Do not mix UI state into capsule state | High | Verified |
| 2 | Add MEMENTO semantic view tree | Expose capture, inbox, timeline, graph, inspector and notifications | Eleven nodes and nine navigation areas | Do not duplicate domain operations | High | Implemented |
| 3 | Add presentation-versus-domain command routing | Ensure UI toggles never write durable records | Positive/negative action disposition tests | Route data changes through RIFT services | High | Implemented |
| 4 | Verify responsive MORA policies | Keep state during desktop/tablet/mobile reflow | Breakpoints and state-preservation test vectors | Native rendering not verified | Medium | Written; not run |
| 5 | Connect capture and sticker panels | Use existing make/add/transition contracts | Domain revision and history assertions | Preserve atomic state transitions | Medium | Predicted |
| 6 | Connect timeline, graph and notifications | Use projections from authoritative RIFT state | Deterministic notification and relation tests | Time must be passed in explicitly | High | Predicted |
| 7 | Connect undo/redo and local outbox views | Expose existing idempotency and stale-state checks | Replay, duplicate-delta and stale-undo tests | Never make undo delete newer state | High | Predicted |
| 8 | Add keyboard and screen-reader behavior | Focus restoration and announcement of reminder changes | Accessibility interaction suite | Host toolkit unknown | Medium | Predicted |
| 9 | Run persistence/recovery integration suite | Verify view does not weaken capsule guarantees | Interrupted save/restore and migration tests | No storage deletion claim without adapter receipt | High | Predicted |
| 10 | Publish host maturity matrix | Record native renderer separately from semantic contract | Reproducible build/test evidence | Do not claim complete cross-platform UI without host CI | Medium | Predicted |

## Current milestone

The local semantic view source and regression fixtures have been added to the task branch. A Reaper executable was not present in the current execution environment, so runtime checks are still pending; no test pass is claimed here. Native rendering and host event dispatch remain later integration stages.
