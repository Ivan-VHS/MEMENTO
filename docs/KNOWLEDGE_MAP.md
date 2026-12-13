# MEMENTO — knowledge map

This is the reader-facing index for the MEMENTO living textbook. It connects the RIFT record model, task/context lifecycle, persistence artifacts and native C11 interfaces.

## Reading routes

- Newcomer: project overview → first supported workflow → architecture → RIFT record and persistence contracts → this map.
- Contributor: record model → lifecycle transitions → native interfaces and fixtures → documentation rules → engineering acceptance.
- Maintainer: persistence and restore fixtures → idempotency and bounds → change history.

The [document graph](../.knowledge/graph.json), [learning paths](../.knowledge/curriculum.yaml) and [glossary](../.knowledge/glossary.toml) provide a local, versioned knowledge index.

## Canonical material

- [Project overview](../README.md)
- [Getting started](../GETTING_STARTED.md)
- [Architecture](../ARCHITECTURE.md)
- [RIFT v1 contract](RIFT_V1.md)
- [Unified documentation standard](UNIFIED_DOCUMENTATION_STANDARD.md)
- [Engineering completeness profile](REPOSITORY_ENGINEERING_COMPLETENESS_V1.md)
- [Change history](../CHANGELOG.md)

## Local knowledge CLI

~~~sh
python tools/repository_knowledge.py verify
python tools/repository_knowledge.py paths
python tools/repository_knowledge.py map
python tools/repository_knowledge.py search "capsule"
~~~

The verifier checks document references, graph relationships, learning steps and glossary definitions. Search works offline over Markdown. Python 3.11 or newer is required for the standard-library TOML reader.

## Maintenance rule

Task and context records, lifecycle transitions and persistence capsules must keep explicit versioning, bounds and recovery behavior. The knowledge map does not imply remote synchronization, service availability or durable guarantees beyond the tested local contract.
