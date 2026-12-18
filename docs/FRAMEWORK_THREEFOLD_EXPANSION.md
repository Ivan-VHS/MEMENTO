# Three-layer framework expansion

MEMENTO now contains an independent C11 framework scale core with three reusable concerns: strict contract validation, deterministic dependency ordering, and bounded health/evidence counters. It is a planning and conformance primitive; it does not load code or grant persistence privileges. RIFT remains the owner of MEMENTO's local-first task, memo, alert and capsule behavior.

Build and test with `cmake -S . -B build -DBUILD_TESTING=ON`, `cmake --build build`, then `ctest --test-dir build -R ivhs-framework-scale3-contracts --output-on-failure`.
