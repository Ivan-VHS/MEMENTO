# MEMENTO

![MEMENTO — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** Проект входит в инженерный портфель с общей визуальной оболочкой; локальная модель записей MEMENTO, семантика жизненного цикла и границы восстановления остаются определяющими. [Стандарт портфельного бренда](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_BRAND_STANDARD_V1.md).

![Ivan-VHS](assets/ivan-vhs-brand.svg)

**Локальная система задач и контекстных контрактов на основе RIFT.**

MEMENTO моделирует задачи, заметки и уведомления как типизированные версионированные записи. Реализация ориентирована на ограниченное состояние, детерминированные проекции, явное хранение и безопасное восстановление. Репозиторий предоставляет контракты данных, примеры для reference runtime и нативные библиотеки C11; он не предоставляет production desktop-приложение как часть базового runtime.

[![RIFT verification](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml)
[![Native function access](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml)

## Настольное приложение

[**Скачать MEMENTO RIFT Workbench — Windows x64**](https://github.com/Ivan-VHS/MEMENTO/releases)

Настольное приложение Qt 6 создаёт и редактирует задачи, заметки и уведомления через нативный API RIFT на C11, сохраняет локальное рабочее пространство Capsule/RIFT, поддерживает переходы жизненного цикла и формирует проекцию приближающихся сроков. Теги версий (v*) прикрепляют MEMENTO-Desktop-windows-x64.zip к GitHub Release. Это хостовое приложение, а не сессия ядра и не клиент облачной синхронизации.

Локальная сборка требует CMake 3.21+, Qt 6 Widgets и toolchain C11/C++17:

~~~sh
cmake -S apps/desktop -B build/desktop
cmake --build build/desktop --config Release
~~~

## Модель записей RIFT

RIFT sticker — типизированный контракт данных, а не неструктурированная заметка. Текущая схема sticker: memento.rift.sticker.v1; состояние рабочего пространства использует memento.rift.state.v2.

| Поле | Контракт |
|---|---|
| id | Стабильный непустой идентификатор, до 128 символов |
| type | task, memo или alert |
| title, body | Ограниченный текст; title обязателен |
| priority | Целое число от 0 до 10 |
| created_ms, updated_ms | Конечные неотрицательные epoch milliseconds; обновление не может предшествовать созданию |
| due_epoch_ms | Неотрицательное число миллисекунд; ноль означает отсутствие срока |
| tags | До 32 уникальных непустых значений |
| status | active, archived или crystallized |
| revision | Положительное целое число, увеличивается на единицу при каждой замене |

Расширенные записи могут включать типизированные триггеры, конечные координаты раскладки, массу, период полураспада и временные метки жизненного цикла. Конструкторы и границы состояния проверяют типы и взаимосвязи полей.

## Состояние рабочего пространства и жизненный цикл

Снимок рабочего пространства содержит записи sticker, связи графа, локальную outbox-очередь, монотонно возрастающую ревизию, явное время синхронизации, ограниченную историю доменных событий и метаданные снимков Capsule.

История домена хранит не более 32 событий. Она отличается от неизменяемой истории снимков Capsule Store. Неизвестные версии схем, некорректные записи и недействительные связи графа отклоняются, а не нормализуются молча.

Поддерживаемые обычные переходы:

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

Crystallization является конечным состоянием в стандартном API жизненного цикла. Undo восстанавливает полный снимок и отклоняет устаревшее восстановление, если текущее состояние больше не совпадает с записанным after-state.

## Детерминированная проекция уведомлений

~~~text
stickers + now_ms + horizon_ms
                |
                v
        deterministic projection
                |
                v
       rift.notification.v1 records
~~~

Хост передаёт now_ms и неотрицательный horizon_ms. Проекция не читает скрытые системные часы, не опрашивает фоновые источники, не обращается к сети, не отправляет push-уведомления и не вызывает API уведомлений платформы. Дедупликацию и доставку выполняет отдельный host adapter.

## Запросы, хранение и восстановление

Текущий контракт включает:

- Точную фильтрацию по тегу, типу, статусу и диапазону приоритета.
- Поиск по заголовку/тексту без изменения исходных записей, без учёта регистра.
- Атомарные снимки Capsule с метаданными ревизии.
- Безопасные к устареванию undo/redo на основе полных снимков.
- Ограниченные идемпотентные outbox-записи с fail-closed поведением при заполнении.
- Контракт раскладки memento.mora.layout.v1 для будущей хостовой поверхности.

Интеграция панели MORA описана, но не активирована. Это контракт адаптера, а не работающая настольная оболочка или нативный launcher.

## Запуск примера Reaper reference runtime

**Требования:** Python 3.10 или новее и Reaper reference runtime.

Установите Reaper из репозитория:

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
~~~

Проверьте точку входа:

~~~sh
python -m reaper --check rift/main.rpr
~~~

Запустите детерминированный пример с явным локальным каталогом Capsule:

~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

В примере используется фиксированная временная метка. Production-хост должен явно передавать доверенное текущее время в миллисекундах epoch; исходный код не получает доступ к системным часам неявно.

## Проверка reference-контрактов

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

## Сборка нативных библиотек C11

Нативная библиотека RIFT и её тесты — отдельная поверхность реализации. Требуются CMake 3.16+ и компилятор C11.

~~~sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
~~~

Нативные тесты C не доказывают паритет с полной моделью значений Reaper reference runtime.

## Схемы и архитектура

| Схема | Назначение |
|---|---|
| memento.rift.sticker.v1 | Типизированная sticker-запись |
| memento.rift.state.v2 | Состояние рабочего пространства |
| memento.rift.history.v1 | Ограниченная история before/after |
| rift.notification.v1 | Детерминированная проекция уведомлений |
| memento.mora.layout.v1 | Контракт будущей раскладки MORA |

~~~text
typed sticker records
        |
        v
validated workspace state
   |        |        |
 queries notifications history
   |        |        |
   +--------+--------+
            v
     Capsule snapshots
            |
            v
     stale-safe recovery
~~~

## Документация и лицензия

- [Индекс документации](docs/README.md) — каталог тем, статусы реализации и контракты.
- [Стандарт сжатия и целостности документации](docs/DOCUMENTATION_COMPRESSION_STANDARD.md) — правила сохранения содержания при обслуживании документации.
- [Архитектура RIFT v2](docs/RIFT_V2.md)
- [Контракт RIFT v1](docs/RIFT_V1.md)
- [Контракт интеграции MORA](integrations/mora/README.md)
- [Исходная точка RIFT](rift/main.rpr)

Сохраняйте явную передачу времени, ограниченность состояния и fail-closed поведение. Условия распространения приведены в [LICENSE](LICENSE).

## Общая визуальная система

Репозиторий использует цветовую систему [IVHS Triad 22](design-system/IVHS_COLOR_SYSTEM_V1.md). Проверка канонического контракта 22 цветов:

~~~sh
python design-system/validate_palette.py
~~~

## Стандарт бренда Ivan-VHS

Репозиторий использует [стандарт бренда Ivan-VHS](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_BRAND_STANDARD_V1.md) для общего издательского оформления. Идентичность продукта, область применения и техническая зрелость остаются главными.

## Ресурсы для новичков

- [Начало работы](GETTING_STARTED.ru.md)
- [Частые вопросы](FAQ.ru.md)
