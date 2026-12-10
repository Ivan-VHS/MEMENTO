# ПНО — протокол независимого одобрения MEMENTO

**Версия:** 1.0.0 · **Идентификатор:** PNO-IR-1

## 1. Разделение полномочий

Автор создаёт изменение и раскрывает его scope. Автоматический контур запускает тесты, схемы, сборку и проверки переходов состояния. Независимый рецензент отдельно проверяет указанную область и предъявляет свидетельства. Автоматические проверки не могут одобрить собственную работу.

## 2. Статусы

REGISTERED → AUTO_CHECKED → INDEPENDENT_REVIEW_PENDING → INDEPENDENTLY_REVIEWED → CONDITIONALLY_APPROVED / APPROVED. Отрицательные решения фиксируются как REJECTED; отозванные — REVOKED. История сохраняется.

## 3. Аттестация GitHub Review

Каждый засчитываемый approval содержит блок:

    <!-- PNO-REVIEW v1
    {
      "independent": true,
      "conflicts": [],
      "scope": "точные RIFT schemas, state transitions, persistence или native interfaces",
      "evidence": ["ссылка на тест, contract или воспроизводимое свидетельство"],
      "verification": {
        "kind": "test_review",
        "status": "passed",
        "method": "что именно независимо проверено"
      }
    }
    -->

Допустимые verification.kind: reproduction, formal_proof_review, contract_review, test_review. Допустимые статусы: passed, partial, not_applicable. Для passed обязателен method; для not_applicable — rationale. conflicts должен быть пустым массивом.

## 4. Пороги и точная версия

- Обычное изменение: один независимый reviewer.
- Высокорисковое изменение: два независимых reviewer; минимум один указывает passed verification.
- Автор PR, авторы коммитов и bot accounts не засчитываются.
- Approval относится только к точному текущему head SHA.
- Новый commit аннулирует старые approvals.
- Последний review данного reviewer является действующим; DISMISSED, COMMENTED или CHANGES_REQUESTED не сохраняет прежнее согласие.

Высокорисковые пути определены в independent-review-policy.v1.json. Изменение самого PNO, RIFT schemas, workflow или approval policy всегда высокорисковое.

## 5. Особые критерии MEMENTO

Рецензент проверяет schema version, обязательные поля и инварианты RIFT records; допустимость перехода lifecycle; монотонность workspace revision; размер и порядок domain history; связь snapshots с exact before/after state; детерминированность notification projections; границы local outbox и synchronization. Нельзя молча нормализовать неизвестные schema версии или восстанавливать устаревший snapshot без совпадения ожидаемого состояния. Для C/C++/C# adapters проверяются ABI layout, ownership/lifetime и error mapping. Локальная persistence не объявляется cloud synchronization.

## 6. Автоматический gate

.github/workflows/independent-review-gate.yml публикует check PNO / independent-review для текущего head SHA. Он проверяет статус Review, автора PR, авторов коммитов, bot accounts, attestation и порог из independent-review-policy.v1.json. При отказе текущего PNO он отключает native auto-merge, если тот уже включён.

Первый bootstrap PR, добавляющий сам PNO verifier и workflow, не может быть проверен verifier-ом, отсутствующим в base branch. До слияния bootstrap PR требуется обычное независимое ручное ревью; последующие PR проходят PNO gate.

## 7. Ограничения

GitHub identity не доказывает квалификацию reviewer и не раскрывает скрытые конфликты. PNO проверяет структуру review и текущий head SHA, но не доказывает корректность приложения. GitHub Ruleset должен отдельно сделать PNO / independent-review обязательным check; сам workflow не меняет настройки защиты ветки.
## Суммы и языковая политика

PNO остаётся источником проверки независимости reviewer, статуса GitHub Review, автора/коммиттеров и точного head SHA. Политика [APPROVAL_BUDGET_LANGUAGE_POLICY_V1](APPROVAL_BUDGET_LANGUAGE_POLICY_V1.md) дополняет ПНО правилами сумм и технологической нейтральности C/C++/C#.

Денежные полосы пока не настроены: любая ненулевая трата блокируется до явной записи валюты, общего бюджета и порогов независимого согласования. Числовые агрегаты требуют размерности и проверки переполнения; математические суммы — области определения, индексного множества и условий порядка/сходимости.

C, C++ и C# допустимы по контракту владельца модуля и целевого toolchain. Наличие языка в политике не доказывает поддержку конкретного SDK/backend и не отменяет реальную сборку, тесты, ABI и доменные ограничения.
