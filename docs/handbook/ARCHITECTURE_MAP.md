# Архитектурная карта — MEMENTO / RIFT

## Основные контракты
| Объект | Назначение |
|---|---|
| `memento.rift.sticker.v1` | Типизированные записи task/memo/alert с приоритетом, временем, тегами, статусом и revision. |
| `memento.rift.state.v2` | Workspace snapshot: records, links, outbox, revision, sync metadata и Capsule metadata. |
| Domain history | Ограниченная история событий предметной области; не равна snapshot history. |
| Capsule Store | Атомарные snapshots и история состояний для recovery. |
| Notification projection | Детерминированный список будущих записей по переданным now/horizon. |
| Host/UI adapter | Отображение, запись и интерактивность поверх RIFT contracts. |

## Lifecycle
active → archived → active (восстановление) и active/archived → crystallized. Crystallized терминально в обычном lifecycle API. Undo восстанавливает полный snapshot и проверяет, что текущий state соответствует ожидаемому after-state.

## Временная граница
Notification projection принимает `now_ms` и `horizon_ms` от вызывающего кода. Она не читает скрытые wall clock, не запускает polling, не обращается к сети и не вызывает platform notification API.

## Persistence and safety
Схемы проверяются fail-closed: неизвестные версии, malformed records и недопустимые graph relationships отклоняются, а не исправляются молча. Outbox имеет ограниченную ёмкость и определённую политику idempotency/overflow.

## Desktop boundary
README описывает Qt 6 Workbench. Его наличие, доступность на релизе и фактическая глубина возможностей проверяются независимо; это host application, не kernel session и не cloud-sync service.