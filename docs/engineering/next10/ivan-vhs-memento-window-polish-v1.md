# NEXT-10 — Ivan-VHS MEMENTO native window polish v1

**Task:** `ivan-vhs-memento-window-polish-v1`  
**Repository:** `Ivan-VHS/MEMENTO`  
**Branch:** `feat/ivan-vhs-memento-window-polish-v1`  
**Primary workstream:** Domain & Integration Engineering  
**Status:** implementation staged; full Qt validation pending.

## Outcome

Improve the existing Qt Widgets workspace using a calm, editorial hierarchy inspired by the supplied reference: a persistent product header, a compact overview panel, live record metrics, a clear record list/editor split and deliberate primary action. Add a small native motion policy with a testable reduced-motion and low-CPU limit.

The visual layer must not alter RIFT records, lifecycle rules, deterministic reminder projection, persistence or outbox semantics.

## Ten-stage rolling horizon

| # | Outcome and dependency | Evidence / acceptance gate | Risk / contingency | Confidence | Status |
|---|---|---|---|---|---|
| 1 | Inspect RIFT desktop implementation, app contracts, brand asset and CMake targets | Source and repository agreement inspected | Any hidden state coupling narrows changes to presentation only | High | Verified |
| 2 | Define the screen hierarchy and preserve the current two-pane editor | Header, glance summary, record list, editor and lifecycle actions retained | Avoid adding a floating window or changing MORA panel ownership | High | Verified |
| 3 | Add live record metrics | Count, revision and lifecycle distribution derive from the loaded RIFT workspace | Do not infer activity or use sample/demo metrics | High | Implemented |
| 4 | Apply the parent-brand layer | Exact Ivan-VHS wordmark and near-black/yellow/warm-white palette; MEMENTO remains primary | Product identity must not be replaced by the publisher identity | High | Implemented |
| 5 | Add accessible native window entrance | 220 ms OutCubic; Reduced Motion/Eco remove the transition | Top-level opacity may be unsupported by some compositors; static UI remains valid | Medium | Implemented |
| 6 | Extract bounded motion timing into a pure policy | Normal maximum 380 ms; Reduce Motion/Eco maximum 80 ms; negative values clamp to zero | Policy must never be reused for domain deadlines | High | Implemented |
| 7 | Add pure policy regression cases and CMake target | Negative, zero, standard, upper-bound, Reduced and Eco cases | Compiler/build environment may differ by platform | High | Added; local test passed |
| 8 | Run Qt desktop build and RIFT persistence smoke | Existing `memento-desktop --self-test` and new CTest pass | Qt toolchain not available in this execution environment | Medium | Pending |
| 9 | Review keyboard focus, 200% scaling and compact-window behavior | GUI walkthrough at supported window sizes; no focus or data loss | Requires actual Windows/Linux window session | Medium | Pending |
| 10 | Merge after green CI and human review | Protected-branch checks pass; no auto-merge or review bypass | Fix issues in the feature branch and rerun all relevant checks | High | Pending |

## Known / Inferred / Unknown

**Known**
- RIFT already owns local persistence, typed records, lifecycle transitions and reminder projections.
- The desktop UI is a Qt Widgets application using C++17.
- The repository includes an Ivan-VHS SVG lockup and a MORA panel window profile.
- The new standalone motion policy and regression cases were compiled and executed locally with warnings-as-errors.

**Inferred**
- A live count/revision overview is the closest useful analogue to the reference's glanceable summary without inventing finance-like features.
- A restrained one-time entrance fade is enough for the current RIFT surface; additional motion should be driven by real UI state changes, not decoration.

**Unknown**
- Full Qt/Windows compilation, offscreen persistence smoke and real display/accessibility review on supported platforms.
