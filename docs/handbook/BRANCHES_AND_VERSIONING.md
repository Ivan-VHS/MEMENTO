# Ветки и версии — MEMENTO

`main` — интеграционная/релизная линия. Изменения веди в коротких `feat/`, `fix/`, `docs/`, `test/`, `refactor/`, `ci/` и `release/` ветках. Не создавай постоянную `develop` без подтверждённой необходимости.

## Раздельные версии
- Sticker schema `memento.rift.sticker.v1` — публичный контракт отдельной записи.
- Workspace schema `memento.rift.state.v2` — структура состояния и его графа.
- Capsule snapshot format — формат восстановления и история snapshots.
- Notification projection schema — формат вычисленного списка уведомлений.
- Desktop/host release — версия приложения и пакета, независимая от schema version.

Breaking field/type/relationship changes требуют нового schema major и миграции fixtures. Совместимые добавления не должны неожиданно менять сериализацию старых клиентов. SemVer `vMAJOR.MINOR.PATCH` для программного артефакта: несовместимый API/формат — MAJOR, совместимое расширение — MINOR, исправление — PATCH.

PR должен включать migration path, backward/forward compatibility decision, lifecycle tests, fixture updates и конкретный CI run. Tag указывает на проверенный SHA.