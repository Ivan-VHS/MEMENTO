# NEXT-10 — MEMENTO / RIFT shell

| Stage / outcome | Dependency and reason | Acceptance gate | Risk / contingency | Confidence | Status |
|---|---|---|---|---|---|
| 1. Inspect RIFT domain contract | Keep shell state separate from domain state | Navigation matches inbox, stickers, capsules and outbox | More local views may be added later | High | Verified |
| 2. Add Reaper route and action contract | Shell policy is user-space orchestration | Unknown pages/actions fail closed | Native renderer binding not present | High | Ready |
| 3. Add local-first mutation approvals | Sticker/capsule actions affect persisted state | Every mutation is confirmed and transactional | Host transaction API remains separate | High | Ready |
| 4. Require inverse snapshots for undo | Preserve advertised undo behavior | Mutating actions report snapshot requirement | Exact snapshot data stays RIFT-owned | High | Ready |
| 5. Implement explicit-time notification projection | Existing policy forbids hidden clock reads | Visibility function takes now_ms input | Host must pass a deterministic timestamp | High | Ready |
| 6. Block background polling and remote-delivery claims | Prevents scope inflation | Both contracts remain false | Future transport requires new product contract | High | Ready |
| 7. Run Reaper shell fixtures | Verify routes and time boundaries | Reference runtime checks pass | Local checkout blocked by DNS | Medium | Blocked |
| 8. Bind desktop views to RIFT state | Host integration follows contract | Domain and presentation state stay separate | Needs desktop source inspection | Medium | Predicted |
| 9. Test persistence/recovery and keyboard flow | RIFT local-first core | Save/restore and undo tests pass | Need native fixture environment | Medium | Predicted |
| 10. Promote shell integration | Requires native CI and user-flow evidence | UI checks attached to PR | Keep maturity separate from policy code | High | Predicted |

## Known / Inferred / Unknown
- **Known:** MEMENTO owns local-first RIFT state, undo snapshots, Capsule persistence and deterministic notification projections using explicit now_ms.
- **Inferred:** Reaper can define navigation and action approval without owning persisted RIFT data.
- **Unknown:** Whether the current native desktop host loads Reaper shell modules directly; this change is a contract slice, not proof of rendering integration.
