# NEXT-10 — RIFT replacement timestamp integrity

**Task:** prevent a replacement operation from moving a durable sticker's creation identity or update clock backwards.

## Known / Inferred / Unknown

- **Known:** `rift_sticker_validate` requires `updated_ms >= created_ms`.
- **Known:** `rift_workspace_replace` currently validates the new record but does not compare its timestamps with the stored record.
- **Inferred:** a caller can replace an existing record with an earlier update time or a different creation time, weakening chronology and making deterministic projections/audit interpretation unreliable.
- **Unknown:** none for this local C11 contract; all behavior is covered by the native unit test.

## Rolling stages

| # | Deliverable | Dependency / reason | Acceptance evidence | Risk / contingency | Confidence | Status |
|---:|---|---|---|---|---|---|
| 1 | Inspect RIFT replacement logic and native tests | Establish the exact public contract | Existing source and tests reviewed | None | High | Verified |
| 2 | Require stable creation timestamp on replacement | A replacement is the same record identity | Different created_ms rejected | Could require a versioned migration only if callers intentionally rewrite creation time | High | Ready |
| 3 | Require non-decreasing updated_ms | Preserve chronology across replacement | Older updated_ms rejected | Equal timestamps remain allowed for deterministic replay | High | Predicted |
| 4 | Preserve failure atomicity | Rejected input must not mutate workspace | Original sticker and revision unchanged | None | High | Predicted |
| 5 | Add positive replacement test | Avoid false rejection | Forward timestamp accepted | None | High | Predicted |
| 6 | Add negative timestamp tests | Prevent backdating and creation rewrite | Both invalid cases rejected | None | High | Predicted |
| 7 | Add API and RIFT v1 documentation | Make contract explicit | Header + domain spec updated | None | High | Predicted |
| 8 | Compile the C11 library and test | Validate warnings and behavior | CMake/CTest on CI | Local clone/build network unavailable in this environment | Medium | Predicted |
| 9 | Run sanitizers where supported | Check bounds and memory safety | CI sanitizer job | Runner/toolchain support | Medium | Predicted |
| 10 | Review the exact diff and workflow evidence | Release gate | No schema/ABI change, focused patch | CI pending | High | Predicted |

## Invariants

- No public struct layout or serialized format changes.
- Sticker identity and creation time are stable across replacement.
- Update time never moves backwards.
- Rejected replacement leaves both sticker data and workspace revision unchanged.
- Lifecycle and undo APIs remain unchanged.
