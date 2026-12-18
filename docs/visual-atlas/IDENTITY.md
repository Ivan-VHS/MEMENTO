# MEMENTO — Identity Profile

## Product truth
MEMENTO is a **local-first task and context contract workspace built around RIFT**. Its record model covers tasks, memos and alerts with stable identity, timestamps, priority, tags, status and revision. The README describes native C11 libraries and reference-runtime examples; the Qt 6 RIFT Workbench is a host application, not a claim of a production operating-system or cloud-sync service.

## Visual identity: RIFT Capsule
- **Metaphor:** a personal archive capsule: each record is a bounded card, its history forms a timeline, and local persistence is shown as a closed container.
- **Palette:** Night Plum `#17142C`; Record Mist `#DCE7F5`; Signal Cyan `#84D8E6`; Archive Lilac `#A998D4`; Due Rose `#D88F9E`.
- **Geometry:** rounded capsule outlines, layered record cards, timeline tracks and small state seals.
- **Typography:** calm, highly legible sans for titles and record text; monospaced IDs, timestamps, schema versions and status labels.
- **Graphic signature:** three record cards (task / memo / alert) held inside a local capsule outline. No cloud or sync imagery.

## Verified product map
- **Record types:** task, memo, alert.
- **Record lifecycle described in the architecture:** create → validate → schedule/assign → act → complete/dismiss/archive.
- **State model documented in README:** active, archived or crystallized; priority 0–10; positive revision; bounded tags.
- **RIFT contracts:** README names `memento.rift.sticker.v1` and `memento.rift.state.v2`.
- **Named surfaces:** Qt 6 host Workbench at `apps/desktop/src/main.cpp`; native API at `native/rift/`; reference materials under `rift/`.
- **Named utilities:** `tools/realization_gate.c` and `scripts/verify_ivhs_brand.py`.
- **Repository areas present:** `apps/`, `native/`, `rift/`, `tests/`, `examples/`, `tools/`, `scripts/`, `docs/`, `integrations/`.
- **Workflow files present:** `.github/workflows/rift.yml`, `function-access-c.yml`, `desktop-build.yml`, `native-language-support.yml`, `native-polyglot-conformance.yml`.

## Accuracy boundaries
- MEMENTO data is represented as local-first; no cloud synchronization is implied.
- The Qt Workbench is shown as a host-side application; the README does not claim a production desktop product.
- Workflow file presence is not a successful run. No test count, coverage percentage or release-readiness claim is invented.

## Asset isolation
The RIFT Capsule outline, night-plum/cyan/lilac palette and timeline-card language belong only to MEMENTO. Do not reuse them for Ynifed or SAM.

## Evidence reviewed
`README.md`, `ARCHITECTURE.md`, `CONTROL_CENTER.md`, repository tree on `main`, and the listed workflow paths. Default branch: `main`.
