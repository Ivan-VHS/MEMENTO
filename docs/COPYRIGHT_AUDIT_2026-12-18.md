# Copyright and source-provenance audit — MEMENTO

**Audit date:** 2026-12-18  
**Scope:** current `main` tree at PR creation; 193 tracked paths.  
**Root license:** Apache-2.0 (root LICENSE).

## Result

No obvious third-party vendor/source tree, external image/audio payload, or bundled font directory was identified in the tracked-path inventory.

## Reviewed provenance
- The tracked tree is primarily project documentation, native modules and desktop application sources.
- No `vendor/`, `third_party/` or `upstream/` source directory was identified.
- Shared `Ivan-VHS` visual identity references are internal project assets; no external logo or stock-media pack was detected by the inventory.

## Risk and limits

The current review does not enumerate transitive dependencies or remote services declared by application/build metadata. Those must be verified with a package-level license/SBOM scan before distribution.

This is a current-tree path and document review, not a legal opinion, trademark clearance, exhaustive source-similarity scan, binary/media rights review, or audit of every historical branch and commit. Where provenance is unknown, confirm it with the author/rightsholder; do not infer infringement from a filename or license difference.

## Maintainer checklist

- Keep project ownership notices intact.
- Keep internal cross-repository license records adjacent to integrated code.
- Document any external source, media, font, data or text before adding it.
- Re-run a package-level license/SBOM check when dependencies change.
