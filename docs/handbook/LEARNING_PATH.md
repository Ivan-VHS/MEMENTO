# Учебный маршрут MEMENTO

## 1. Понять тип записи
Разбери task, memo и alert. Найди обязательные поля, ограничения строк, priority range, tags, due time, status и revision.

## 2. Проверить схемы
Изучи `memento.rift.sticker.v1` и `memento.rift.state.v2`. Проследи, где проверяются типы, временные поля, уникальность, пределы и отношения.

## 3. Проследить lifecycle
Повтори допустимые переходы active ↔ archived и active/archived → crystallized. Убедись, что crystallized — терминальное состояние нормального API, а undo работает через полные snapshots и отвергает устаревшее восстановление.

## 4. Разобрать deterministic projection
Передай явные `now_ms` и `horizon_ms`. Проверь, что projection не читает скрытые часы, не выполняет сетевую операцию и не отправляет уведомления самостоятельно.

## 5. Изучить persistence/recovery
Проследи Capsule snapshot, revision metadata, outbox, domain history и безопасную атомарную запись. Отличай ограниченную domain history от неизменяемой истории snapshots.

## 6. Сделать изменение
Добавь fixture для граничного случая, тестируй монотонность revision, stale state, недопустимые graph links и поведение на переполнении bounded outbox. Формат меняй вместе с версией схемы и миграцией.

## Признак освоения
Ты можешь объяснить структуру RIFT record, применимые переходы, deterministic input boundary и точную процедуру восстановления без предположения о сетевой синхронизации.