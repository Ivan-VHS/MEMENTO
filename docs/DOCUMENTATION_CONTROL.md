# Documentation control

**Scope:** MEMENTO RIFT records, workspace state, lifecycle, persistence, recovery, native APIs and host integrations.

Use the [documentation compression and integrity standard](DOCUMENTATION_COMPRESSION_STANDARD.md) for every documentation change.

## Required preservation

| Area | Details that must remain exact |
|---|---|
| Schemas | Schema IDs/versions, field names, types, requiredness, bounds and compatibility |
| Time | Epoch-millisecond units, timestamp validation, injected `now_ms` and no implicit wall-clock access |
| State | Workspace revisions, ordering, graph constraints, outbox capacity and history limits |
| Lifecycle | Allowed transitions, terminal states, revision increments and rejected transitions |
| Recovery | Complete snapshots, stale-state checks, undo/redo semantics and fail-closed behavior |
| Effects | Local persistence and explicit host actions; no implied network, push or background polling |
| Maturity | Native C11 versus Reaper reference runtime; MORA adapter specification versus active application |

## Publication checklist

- [ ] Verify record and state examples against versioned schemas and contract tests.
- [ ] Preserve timestamp units, revision semantics, transition rules and capacity limits.
- [ ] Describe notification generation as deterministic projection, not notification delivery.
- [ ] Keep reference-runtime/native parity claims explicit and evidence-backed.
- [ ] State that a host integration is specified until an executable integration is present.
- [ ] Check local links, build commands, recovery examples and the complete diff.
