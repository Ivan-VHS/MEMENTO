# MEMENTO Multi-Language Bridge v1

**Status:** first integrated contract slice  
**Primary runtime:** Reaper reference runtime  
**Boundary:** typed artifacts and bounded evidence imports; no grammar merging or implicit tool execution

## 1. Decision

MEMENTO uses one executable language inside its current RIFT runtime: Reaper (.rpr). Other Ivan-VHS language systems remain independent and are connected through explicit, versioned artifact/report contracts.

This is intentionally not a polyglot runtime. MEMENTO does not embed OPL, YNI or K3 grammars into Reaper, and it does not claim that one parser can execute all of them.

## 2. Registered systems

| ID | Owner / source | Purpose in MEMENTO | Current integration |
|---|---|---|---|
| reaper | Ivan-VHS/Reaper | RIFT domain, queries, deterministic projections and Capsule orchestration | Integrated reference-runtime source |
| opl | Ivan-VHS/OPlague | Read-only inspection program and evidence | Bounded report import contract; external CLI is not launched by MEMENTO |
| yni | Ivan-VHS/Ynifed | Repository graph, typed peer contracts and read-only reachability manifest | Bounded manifest/report import contract; native CLI is not launched by MEMENTO |
| k3 | Ivan-VHS/Kaskad | Mathematical notation and reproducible computation evidence | Artifact-only; K3 is not a general-purpose programming language |

K3 preserves two comparison meanings: value equality and structure equality. The registry also preserves canonical and structural text profiles. K3's specification does not declare a source file extension, so MEMENTO does not invent one.

Pytyliki is registered separately as a C11/native tooling provider, not as a programming language. Its C ABI requires an explicitly trusted library path and version negotiation. The provider contract is recorded, but this MEMENTO bridge does not load a native library. VentuSample is a C11/C++20 application and is not added as a language profile.

## 3. Registry and source pins

The machine-readable registry is integrations/languages/registry.v1.json. It records the upstream contract files and immutable repository revisions discovered on 2026-12-08:

| System | Repository revision | Normative source |
|---|---|---|
| Reaper | b37f43c013b49a0db6df1f0712619261392d175d | docs/REAPER_SEMANTIC_CORE_V1.md |
| OPL | 1802f74b80f49c66f2170f6e1f15b3588fa5c12e | docs/OPL_LANGUAGE_V1.md |
| YNI | dbc850707d7f3c9c96eeddd41a6d68d4bc35fc71a4c38b72d9fb627edb012d09 | docs/yni_language_v1.md |
| K3 | 4b5ef856bce5be9769aec74a8dead455b3371054 | docs/K3_CANONICAL_SYNTAX.md |
| Pytyliki provider | c9849cea77c22b21c70c81c86cee9cec466c4106 | pytyliki.c-abi.v1 / K3 CLI |

These are provenance pins, not claims that all peer repositories are built or executed by MEMENTO. Refresh the pins deliberately when updating a contract.

## 4. Artifact and report functions

The Reaper module rift/language_bridge.rpr provides:

- get_registry and validate_registry;
- profile_by_id and execution_policy;
- make_language_artifact and validate_language_artifact;
- make_language_report and validate_language_report;
- make_import_receipt and validate_import_receipt.

A language artifact records the language contract version, the original source repository and commit, the exact source path and format, source byte count, SHA-256 text, capture time and optional RIFT entity link.

A report must name the expected provider for the selected language, match the artifact ID and source digest, use an allow-listed effect, carry a bounded JSON object and include its own provenance fields. A failed, partial or not-run report remains review_required; it cannot be promoted to accepted.

The bridge stores metadata and normalized report payloads. It does not silently download source code or infer that a remote branch still points to a recorded revision.

## 5. Persistence

rift/persistence.rpr exposes commit_language_import(capsule_id, receipt). It validates the receipt, writes it through the existing Capsule Store, restores the just-written snapshot and compares the restored value with the candidate before returning durable=true.

Use an independent Capsule ID for each immutable language evidence record. The workspace state schema remains memento.rift.state.v2; language artifacts are separate Capsule records and do not silently change the RIFT sticker contract.

## 6. Security and execution policy

Default behavior is import-only for OPL, YNI and K3:

- no automatic subprocess launch;
- no shell command construction;
- no GitHub credentials or repository writes;
- no network discovery or remote execution;
- no driver, device or firmware mutation;
- no implicit native FFI loading.

External tools must be selected explicitly by a host adapter. OPL's own runtime remains read-only with bounded source/artifact limits. YNI's native validator performs declared graph validation and read-only reachability only; its penetration term is not network probing. K3 remains mathematical evidence, not executable application code.

Limits enforced by the Reaper bridge are 1 MiB per source artifact and 1 MiB per imported report. Source paths must be canonicalized and confined by the host adapter before import. The Reaper module validates digest shape and provenance fields; it does not recompute SHA-256 from external bytes or authenticate the provider. A trusted host adapter must recompute hashes and verify provider identity before treating an imported result as verified evidence.

## 7. Verification

Run from the MEMENTO repository root:

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper --steps 10000000 tests/language_bridge_checks.rpr
python -m reaper --capsule-root .memento/language-test-capsules tests/language_bridge_capsule_checks.rpr
python -m json.tool integrations/languages/registry.v1.json
python -m json.tool integrations/languages/artifact.schema.v1.json
python -m json.tool integrations/languages/report.schema.v1.json
python -m json.tool integrations/languages/import.schema.v1.json
~~~

The tests establish profile validation, source/report bounds, provenance matching and Capsule round-trip behavior. They do not establish that external OPL/YNI/Pytyliki executables can be launched from MEMENTO or that imported provider signatures are authentic.
