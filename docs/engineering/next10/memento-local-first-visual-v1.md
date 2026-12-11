# MEMENTO local-first visual surface

## Outcome
Apply the Ivan-VHS near-black, warm-white, signal-yellow palette to the native RIFT workbench without changing local storage, record lifecycle, undo, reminder projection or serialization.

## Ten-stage forecast
1. Apply native Qt palette and control states. Status: implemented in branch; build pending.
2. Preserve widgets and signal connections. Status: implemented as stylesheet-only; review pending.
3. Verify search, create, save and selection flows. Status: pending CI.
4. Verify archive, reactivate and crystallize confirmation. Status: pending CI.
5. Verify local persistence and corrupt-store fail-closed behavior. Status: pending CI.
6. Run native C11 RIFT persistence smoke test. Status: pending CI.
7. Build Qt 6 desktop on Windows. Status: pending CI.
8. Check keyboard navigation, minimum targets and contrast. Status: pending visual review.
9. Capture real native Windows screenshots across DPI levels. Status: pending; current preview is illustrative.
10. Review and merge after tests. Status: pending.

## Known / inferred / unknown
- Known: the existing Qt desktop uses the C11 RIFT storage core and keeps records local.
- Inferred: a QSS-only refresh does not mutate domain state or persistence.
- Unknown: actual control rendering on Windows high-DPI until built and run there.
