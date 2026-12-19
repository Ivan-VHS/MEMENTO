# Contributing to MEMENTO

## Change boundaries

Preserve the typed RIFT record and workspace contracts, deterministic projections, explicit persistence and recovery rules. Keep native C11 library ownership separate from the host desktop application. A design inventory or roadmap is not proof that a feature is implemented.

## Local verification

Build and test the complete native project from the repository root:

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
```

For RIFT language and Capsule behavior, run the fixtures and verification commands listed in the RIFT workflow.

## Pull requests

State which contract or application surface changes, describe migration and compatibility effects, and include test output. Update schemas, tests, docs and changelog together where applicable. Never commit local Capsule data, credentials, build output or generated binaries.
