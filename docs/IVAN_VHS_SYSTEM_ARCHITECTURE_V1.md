# MEMENTO — Ivan-VHS repository architecture profile

**Portfolio:** Ivan-VHS  
**Product:** MEMENTO  
**Primary domain:** local-first tasks, memos, alerts, reminders and record lifecycle  
**Architecture mode:** domain_workbench  
**Local centre:** RIFT Capsule

This profile adapts the [Ivan-VHS System Architecture v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md) to this repository. It is an ownership and path map, not a completion claim. The machine-readable record is [.vhs/repository-architecture.v1.json](../.vhs/repository-architecture.v1.json). Naming follows the [Ivan-VHS Naming Standard v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_NAMING_STANDARD_V1.md).

## Local centre

Own typed personal/work records, lifecycle, local persistence, backup and recovery.

This repository remains authoritative for its domain. Peer contributions are reviewed and adapted; they do not create hidden runtime dependencies or transfer domain ownership.

## Layer map

| Layer | Fit / state | Existing path anchors | Responsibility |
|---|---|---|---|
| foundation | native / mapped | native/, rift/ | Stable record identities, timestamps and lifecycle primitives. |
| contracts | native / mapped | rift/, docs/ | RIFT record shapes, workspace state and migration contracts. |
| systems | native / mapped | native/, rift/ | Inbox, Timeline, Capsule storage, Nudge and query services. |
| frameworks | adapted / mapped | native/, rift/ | Record validation, adapters and transactional API conventions. |
| subroutines | native / mapped | integrations/, rift/ | Scheduling projections, thread links, backup and notification operations. |
| applications | adapted / mapped | apps/ | Personal/work record workbench. |
| tools | native / mapped | tools/, scripts/ | Archive, migration, backup and recovery utilities. |
| design | adapted / mapped | design-system/, assets/ | Record, timeline and reminder presentation. |
| coordination | adapted / mapped | federation/, integrations/ | Explicit links to decisions, merge outcomes and external references. |
| flagship | adapted / mapped | apps/ | Workbench composition over the RIFT API. |
| delivery | native / mapped | CMakeLists.txt, .github/, tests/ | Build, persistence, timezone, migration and backup/restore evidence. |

**Mapping semantics:** “mapped” means the listed path anchor exists in the repository tree. It does not certify implementation completeness, coverage or runtime behavior. “planned” and “not applicable” are deliberate decisions. No placeholder folders are created merely to imitate another repository.

## Peer contribution routes

- **Reaper — incoming, candidate:** Optional user-authored workflow/automation contracts
- **DAK — incoming, candidate:** Native notification/service lifecycle declarations when supported
- **Ynifed — incoming, candidate:** Decision references stored as links, not duplicated rationale
- **SAM — incoming, candidate:** PR/merge outcome references for follow-up reminders
- **Kungen — incoming, candidate:** Optional lesson/training schedule references
- **Pytyliki — incoming, candidate:** Hardware benchmark receipts can be linked as evidence on a task or reminder; Pytyliki remains owner of measurement data.
- **OPlague — incoming, candidate:** Device/package inspection and recovery receipts can be linked to follow-up tasks; no device action is triggered from MEMENTO.
- **VentuSample — incoming, candidate:** Render/pack receipts can be linked to delivery reminders; audio graph and render state remain owned by VentuSample.
- **Kaskad — incoming, candidate:** Open proof-obligation and publication references can be attached to reminders; mathematical claim status remains owned by Kaskad.
## Local guardrails

- MEMENTO owns task, memo and alert lifecycle.
- Local-first storage is default; network transmission needs explicit authorization.
- Failed notification does not change canonical record lifecycle.
- A linked decision or merge event is a reference, not a duplicate record.

## Next implementation gate

1. Audit mapped paths against source, tests, workflows and current feature evidence.
2. Select one end-to-end domain vertical slice and make its canonical service/record the source of truth.
3. Validate contracts and dependency direction in CI.
4. Connect applications and tools to canonical services without duplicating domain behavior.
5. Accept peer contributions individually with provenance and conformance evidence.

“100%” is reserved for acceptance criteria verified against implementation, tests, build, packaging and supported-environment evidence.
