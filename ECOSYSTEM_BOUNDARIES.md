# MEMENTO — Ecosystem Boundary Contract

**Status:** architectural boundary policy, 2026-12-16. This document defines ownership and exchange rules; it does not claim that every integration adapter is implemented.

## Product responsibility

MEMENTO owns local-first task, memo, alert, and personal/work context records. RIFT defines typed record identity and lifecycle; Capsule owns local persistence, migration, backup, and recovery.

## MEMENTO owns

- Task, memo, and alert records, their schemas, validation, versioning, and lifecycle transitions.
- Inbox, threads, timeline projections, reminders/nudges, and user-facing record workflows.
- Capsule storage, deterministic migrations, audit history, backup, and restore behavior.
- Stable record identifiers and explicit links between related context items.

## MEMENTO does not own

- Durable decision records, alternatives, rationale, and evidence adjudication — Ynifed owns those.
- General GitHub issue/PR merge automation — SAM owns merge policy and actuation.
- General-purpose compiler/language semantics — Reaper owns those.
- Operating-system services, native ABI, or desktop shell — DAK owns those.
- Product-specific state for audio projects, hardware benchmarks, or device lifecycle — VentuSample, Pytyliki, and OPlague own those respective domains.

## Approved integration boundaries

| Peer | Permitted exchange | Ownership rule |
|---|---|---|
| Ynifed | Stable links from a task/memo to a decision record or evidence reference | MEMENTO keeps its task lifecycle; Ynifed keeps the decision canonical |
| DAK | App manifest and local notification/storage capability integration | DAK owns the OS service; MEMENTO owns record meaning |
| Reaper | Optional typed bindings for RIFT schemas or tooling | Reaper owns language semantics; MEMENTO owns RIFT |
| SAM | Link to a PR/issue or merge-decision receipt | SAM owns merge eligibility and queue state |

These are contract directions, not claims that all connectors are currently present.

## Record and persistence invariants

1. Every record has a stable identity, explicit type, schema version, and validated lifecycle state.
2. Timeline and filtered views are derived projections; they are not independent sources of truth.
3. State transitions and migrations are deterministic, validated, and auditable.
4. Notifications record delivery outcomes and do not silently convert failed delivery into success.
5. Backups and archives are verified before restore; recovery reports partial or unavailable data explicitly.
6. Cross-project references store stable external identifiers and provenance, not copied canonical records.

## Cross-repository change gates

A shared feature must identify the owning record type, specify reference/version behavior, test migration and failure paths, preserve local-first operation, and prove that no peer repository becomes a second writer for RIFT state.

## Change acceptance

A cross-project change is ready only when the MEMENTO data owner is explicit, schemas and migrations are tested, backup/restore behavior is verified, external references remain stable, and task/memo/alert records remain separate from decision records.
