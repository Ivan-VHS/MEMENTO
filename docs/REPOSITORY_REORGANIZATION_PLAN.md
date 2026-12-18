# План реорганизации дерева — MEMENTO

**Базовый профиль:** [REPOSITORY_STRUCTURE_PROFILE.md](REPOSITORY_STRUCTURE_PROFILE.md).  
**Основной контур:** local-first tasks, memos and alerts, RIFT contracts и native C11 API.

## Сохраняемые канонические области

- `rift/` — versioned record/state contracts, lifecycle и persistence model.
- `native/` — C11 API и проверка record/state transitions.
- `apps/`, `control-center/` — host application surfaces.
- `integrations/` — explicit adapters к другим системам.
- `tests/`, `docs/`, `assets/`, `examples/`, `tools/`, `site/` — verification, manuals, media, fixtures and tooling.

## Приоритетные действия

1. Развести schema definitions, native implementation и desktop consumer: это три разных слоя одного контракта.
2. Проверить state transition tests, revision checks, recovery behavior и rejection of malformed/unknown schema versions.
3. При изменении RIFT fields синхронизировать schemas, native constructors, test vectors, desktop adapters и documentation.
4. Отдельно документировать local persistence, outbox semantics и optional integrations; не заявлять cloud sync без работающего consumer/provider.
5. Проверять Qt/CMake app build отдельно от native library tests.
6. Сохранять чистый clone test и обновлять README/docs index после path migrations.

## Что не делать

Не копировать lifecycle semantics в GUI; не смешивать host application с системной оболочкой Duck; не создавать дублирующий record schema; не переводить planned integrations в shipped статус на основании документа.

## Критерий завершения

Native tests подтверждают контракты, host application использует единственный canonical API, а documented recovery/build flow воспроизводится на чистом клоне.