# MEMENTO — руководство по RIFT

![MEMENTO handbook cover](assets/cover.svg)

**Назначение:** local-first система типизированных задач, заметок и напоминаний с явным управлением состоянием, историей, snapshot recovery и детерминированными проекциями.

## Навигация
- [Учебный маршрут](LEARNING_PATH.md)
- [Карта RIFT-архитектуры](ARCHITECTURE_MAP.md)
- [Ветки и версии](BRANCHES_AND_VERSIONING.md)
- [Качество и доказуемая готовность](QUALITY_AND_COMPLETION.md)
- [Дополнительные материалы](SUPPLEMENTARY_MATERIALS.md)
- [Дизайн-система](DESIGN_SYSTEM.md)

## Точки входа

- [README.md](../../README.md)
- [ARCHITECTURE.md](../../ARCHITECTURE.md)
- [GETTING_STARTED.md](../../GETTING_STARTED.md)
- [CONTRIBUTING.md](../../CONTRIBUTING.md)
- [CHANGELOG.md](../../CHANGELOG.md)
- [SECURITY.md](../../SECURITY.md)
- [AGENTS.md](../../AGENTS.md)

## Основное правило
Стикер — типизированный контракт, а не произвольная заметка. Workspace state, record schema, lifecycle events и Capsule snapshots имеют разные ответственности и версионность.

## Область обещаний
Проекция напоминаний вычисляется из переданного времени и горизонта; сама по себе она не означает фоновой polling, push delivery или cloud sync. Описание Qt Workbench в README следует сверять с фактическим состоянием release workflow и артефактов.