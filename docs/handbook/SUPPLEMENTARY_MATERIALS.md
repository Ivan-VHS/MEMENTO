# Дополнительные материалы — MEMENTO

## Основные источники

- [README.md](../../README.md)
- [ARCHITECTURE.md](../../ARCHITECTURE.md)
- [GETTING_STARTED.md](../../GETTING_STARTED.md)
- [CONTRIBUTING.md](../../CONTRIBUTING.md)
- [CHANGELOG.md](../../CHANGELOG.md)
- [SECURITY.md](../../SECURITY.md)
- [AGENTS.md](../../AGENTS.md)

## Набор материалов
- Формальные schema references для sticker, state, Capsule snapshot и projection.
- Таблица полей: тип, required/optional, bounds, default и compatibility note.
- Lifecycle transition matrix с разрешёнными и запрещёнными переходами.
- Fixtures: valid records, malformed records, unknown schema versions, stale snapshots и invalid graph links.
- Recovery handbook: snapshot creation, restore, undo/redo, crash recovery и conflict handling.
- Outbox contract: capacity, deduplication/idempotency и overflow behavior.
- Local data location, backup/export и privacy notes.
- Release notes и точные ограничения host application.

Отдельно документируй различия между domain event history и immutable snapshot history.