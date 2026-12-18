# Technical debt register — MEMENTO

Snapshot: 2026-12-13 UTC. This is an evidence-backed working register, not a claim that the entire codebase has been semantically audited.

## P0 — critical

None confirmed in this pass. This does not guarantee that no P0 exists outside the inspected files and CI runs.

## P1 — blocking

- [P1 #77](https://github.com/Ivan-VHS/MEMENTO/issues/77) — replace empty ruleset with enforced main-branch PR/review/required checks.

## P2 — important

- Add SECURITY.md for private reporting, record privacy, revision integrity and recovery in this audit PR. Map RIFT schemas, persistence, projections and recovery ownership before code consolidation.

## P3 — maintenance / polish

Not classified yet. Defer P3 assignment until ownership, canonical documents, dependency graphs and active code paths are reviewed.

## Evidence boundary

The sampled PR checks were 6/6 successful; no P0 is confirmed. P3 polish awaits semantic review.

Every item needs an owner, acceptance criteria and a test or review artifact before closure.
