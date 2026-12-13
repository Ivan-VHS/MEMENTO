# Controlled Implosion Standard v1

**Status:** state-model and recovery architecture policy; no RIFT schema or lifecycle behavior is changed by this documentation change.

## 1. Meaning and scope

Implosion is a physical inward collapse, also used in phonetics and as a metaphor for internal organizational failure. MEMENTO defines **controlled state implosion** as converging duplicate state representations and projections toward one validated canonical workspace state while preserving complete recovery information and lifecycle semantics.

The target is compact state ownership, never lossy deletion of history.

## 2. Canonical state path

`typed stickers + graph links + revision + bounded history + outbox → validated workspace state → deterministic projections → Capsule snapshot`

RIFT owns the canonical task/memo/alert record and lifecycle. UI visibility and transient presentation state remain separate. Notification projection remains a pure calculation from explicit `now_ms` and `horizon_ms`. Capsule snapshots remain the recoverable persistence boundary.

## 3. Invariants

1. Stable record IDs, schema versions, revisions and timestamp units remain unchanged unless a versioned migration is approved.
2. Every accepted mutation has explicit validation, error behavior and idempotency rules.
3. Undo/redo retains complete before/after state and rejects stale restoration.
4. Domain history and Capsule snapshot history remain distinct.
5. Outbox records stay bounded and idempotent; an outbox is not proof of network delivery.
6. Projection functions use explicit time inputs and never acquire hidden clock, network or push-notification side effects.
7. Unknown schema versions, malformed records and invalid graph relationships fail closed.

## 4. Application procedure

1. Map every copy of record state across native APIs, Reaper contracts, persistence and UI.
2. Select one canonical state owner per field and one explicit projection boundary.
3. Identify duplicated derived data that can be recomputed deterministically.
4. Remove redundant copies only when snapshots, migration and recovery can reproduce the previous observable state.
5. Preserve the revision and provenance chain across migration.
6. Add interruption, stale-undo, duplicate-outbox, malformed-state and save/restore equivalence tests.
7. Keep any state compaction operation explicit, bounded and recoverable.

## 5. Acceptance evidence

Require schema validation, lifecycle-transition tests, deterministic projection fixtures, exact undo/redo restoration, atomic snapshot behavior, stale-state rejection and native/reference contract checks. Compare the canonical state and all supported projections before and after a change. Recovery equivalence is a release gate, not a best-effort feature.

Measure duplicate stored fields, derived-state recomputation cost, snapshot size, revision conflicts and recovery success. Smaller snapshots are not an improvement if they lose context needed for undo or audit.

## 6. Stop conditions

Stop if a migration cannot restore the prior state, an unknown field is silently dropped, a terminal lifecycle state becomes reversible by accident, hidden time/network access appears, or the UI can mutate canonical state through a presentation-only update.

## 7. Terminology note

“Controlled state implosion” is a MEMENTO architecture analogy. It does not mean deleting memories, compressing user content without consent or flattening the event history.

## Sources

- [Académie française: implosion](https://www.dictionnaire-academie.fr/article/A9I0413).
- [Etymology of implosion](https://www.etymonline.com/word/implosion).
- [Bozeman, organizational implosion](https://doi.org/10.1177/0275074010381781).
