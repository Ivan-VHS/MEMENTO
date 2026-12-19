# Профиль структуры репозитория — MEMENTO

**Общий стандарт:** [Ivan-VHS Repository Structure Standard](https://github.com/Ivan-VHS/DAK/blob/main/docs/REPOSITORY_STRUCTURE_STANDARD.md).  
**Назначение:** local-first task/context contracts на базе RIFT, native C11 API и host application surfaces.

## Каноническая карта

| Область | Канонический путь | Ответственность |
|---|---|---|
| Публичный вход | README*.md, LICENSE, CONTRIBUTING.md, SECURITY.md | Назначение, status, ограничения host application и вклад |
| Документация | docs/ | RIFT contracts, lifecycle, recovery, architecture и интеграции |
| RIFT domain | rift/ | Versioned record/state contracts, lifecycle и persistence rules |
| Native layer | native/ | C11 API, checked records, state and transition primitives |
| Application surfaces | apps/, control-center/ | Desktop/host workflows и управляющие интерфейсы |
| Интеграции | integrations/ | Явные adapters к другим продуктам и внешним surfaces |
| Проверки | tests/ | Record validation, lifecycle, persistence, regression и native boundaries |
| Поддерживающие материалы | assets/, examples/ | Документированные визуальные ресурсы и воспроизводимые примеры |
| Инструменты и публикация | tools/, scripts/, site/ | Build helpers, validators и статический сайт |
| GitHub automation | .github/workflows/ | CI, release, native conformance и docs gates |

## Границы владения

- RIFT schema — контракт записи; native API — реализация его операций; host application — потребитель, а не источник альтернативной семантики.
- Локальная persistence не означает cloud sync или удалённую синхронизацию.
- MORA/прочие интеграции остаются adapters и не доказывают наличие активированной desktop shell.
- Схема, roadmap или mock-up не доказывают production readiness.

## Правила дальнейшей реорганизации

1. Не дублировать lifecycle/state logic между rift/, native/ и apps/.
2. Перемещения проверять по CMake, public headers, schema paths, desktop build, test discovery и docs links.
3. Новые каталоги вводить только с владельцем, контрактом и тестовой стратегией.
4. Не создавать src/ поверх уже принятой native/rift структуры только ради унификации.
5. Проверять чистый clone и полный native test suite до merge.

