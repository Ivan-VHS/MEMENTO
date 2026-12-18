# IVHS Application Release Contract v1

Each desktop application release uses the same archive name: `ivhs-<product-id>-<platform-id>.zip`.

Platform IDs: `windows-x64`, `linux-x64`, `macos-x64`, `macos-arm64`. A project publishes only architectures it actually builds and tests on matching runners.

Each archive contains the complete application payload and runtime dependencies, license/README notices, and `ivhs-app.json`. The manifest binds publisher, product, version, repository, source ref/commit, OS, architecture and optional entrypoint. Its schema is `schemas/ivhs.application-release.v1.schema.json`.

The GitHub Release also includes `IVHS-RELEASE-MANIFEST.json` and `SHA256SUMS.txt`, which index every platform archive and provide SHA-256 checksums. The GitHub Release API asset digest remains the installer’s primary publisher-integrity signal.

Use `scripts/ivhs_release.py package` after staging a complete portable payload and `scripts/ivhs_release.py finalize` after collecting the platform archives. Never relabel binaries from another OS or architecture, and never advertise an unbuilt platform.
