# Качество и доказуемая готовность — MEMENTO

## Обязательные проверки
- Schema validation: типы, пределы полей, timestamp finite/non-negative, updated ≥ created, tags unique/bounded.
- Revision: строго положительная revision и monotonic increment при replacement.
- Lifecycle: все допустимые переходы; запрещённые переходы и терминальность crystallized.
- Graph: invalid links и malformed relationships отклоняются.
- Projection: одинаковый snapshot + now_ms + horizon_ms даёт одинаковый результат.
- Recovery: atomic snapshots, stale-safe undo/redo и проверка полного before/after state.
- Outbox: bounded capacity, idempotency и fail-closed overflow.

## Evidence
Для каждой проверки сохраняй commit SHA, schema version, runtime/compiler, seed/time inputs при наличии, команду, exit code и fixture set. Тест deterministic projection должен фиксировать переданные часы, а не обращаться к wall clock.

## Шкала 0–100
Пять областей по 20 баллов: contracts/architecture; record lifecycle and persistence implementation; schema/regression/recovery tests; docs and local-first UX; versioning and release evidence. Успешный unit test не доказывает безопасное восстановление в реальной файловой системе без integration test.

## Gate 100%
100% применим только к объявленному scope: схемы валидны, lifecycle и stale recovery подтверждены, bounded behavior доказано тестами, документация согласована, а заявленные артефакты релиза проверены. Не объявляй cloud sync, push delivery или фоновые уведомления без отдельной реализации и evidence.