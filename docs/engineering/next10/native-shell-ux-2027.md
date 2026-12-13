# Native Shell UX 2027 — NEXT-10

## Outcome
Make the existing Qt6 local attention workspace accessible and keyboard-operable, and add a deterministic offscreen smoke test without changing RIFT persistence, snapshot identity, lifecycle or audit behavior.

## Known / Inferred / Unknown
- **Known:** The host is Qt6; RIFT is the C11 persistence authority; the UI is local-first and the Crystallize transition is terminal in the normal lifecycle.
- **Inferred:** Named controls, minimum targets and standard shortcuts improve daily use while retaining the existing typed model.
- **Unknown:** Offscreen smoke and real host rendering still require Qt build/test execution and supported desktop review.

## Ten stages

| # | Stage / outcome | Dependency and reason | Acceptance evidence | Risk / contingency | Confidence | Status |
|---:|---|---|---|---|---|---|
| 1 | Inspect host and RIFT ownership boundary | Keep the UI a projection/command layer | Main window, CMake and RIFT APIs inspected | No new persistence format or remote sync | High | Complete |
| 2 | Add stable control names and descriptions | Assistive technology must identify inputs and actions | Search, list, fields, controls and status have object/accessibility names | Keep descriptions tied to real actions | High | Implemented |
| 3 | Normalize interactive control target size/focus | Improve keyboard and pointer access | Buttons, line edits, combos, date controls and checkbox meet 44px/StrongFocus | Verify style does not clip labels | High | Implemented |
| 4 | Add predictable New/Save/Find/Escape shortcuts | Make common actions repeatable | QShortcut object names and action bindings | Do not bypass lifecycle confirmation | High | Implemented |
| 5 | Preserve terminal transition warning | Destructive-like lifecycle operation needs explicit control | Crystallize confirmation remains | No silent terminal state transition | High | Preserved |
| 6 | Add isolated UI smoke constructor path | Test without touching user database | Optional store path and QTemporaryDir test | Default application store must remain unchanged | High | Implemented |
| 7 | Assert control names, focus and target sizes | Make regressions falsifiable | Expanded ui_smoke_check covers primary form controls | Qt offscreen platform plugin required | High | Added; execution pending |
| 8 | Run Qt build and offscreen CTest | Validate C++ and startup behavior | CMake/CTest results for UI and persistence smoke | Not run in this CaaS session | High | Ready for CI |
| 9 | Verify actual keyboard/screen-reader behavior | Code assertions do not prove assistive usability | Desktop runtime and accessibility tree review | Requires supported OS desktop | Medium | Pending |
| 10 | Review CI and ensure local-only behavior | Delivery gate | Green CI, unchanged RIFT format and local store | Do not add cloud/outbox capability | Medium | Pending |
