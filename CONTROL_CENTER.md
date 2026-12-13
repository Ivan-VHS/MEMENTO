# MEMENTO — System Control Center

**Главное приложение-навигатор:** `control-center/index.html`

Навигация по RIFT record model, Capsule persistence, lifecycle transitions, Timeline, Nudge и native API. Локальные данные остаются локальными; cloud sync не подразумевается.

## Запуск

Из корня репозитория: `python -m http.server 8080 --directory control-center`

Откройте `http://localhost:8080`.

## Проверка

`python control-center/validate.py`

## Главное приложение

**MEMENTO RIFT Workbench** — `apps/desktop/src/main.cpp`

Qt desktop-приложение поверх native C11 RIFT API.

## Слои проекта

### Системные приложения

- **RIFT Workbench** — `apps/desktop/src/main.cpp`: Создание и редактирование task, memo и alert records. [primary]
- **Desktop Build** — `apps/desktop/CMakeLists.txt`: Сборочная конфигурация desktop application. [tool]

### Вспомогательные приложения

- **Realization Gate** — `tools/realization_gate.c`: Проверка формализованных требований. [tool]
- **Brand Validator** — `scripts/verify_ivhs_brand.py`: Проверка брендовой целостности. [tool]

### Системы и подсистемы

- **Native RIFT Core** — `native/rift/src`: Нативная реализация RIFT. [partial]
- **RIFT Public Interface** — `native/rift/include`: Публичные типы и API-контракты. [partial]
- **RIFT Test Suite** — `native/rift/tests`: Тесты record и state transitions. [partial]
- **Capsule Workspace** — `apps/desktop/src/main.cpp`: Desktop-вызовы API и локальный workspace. [host]

### Фреймворки и контракты

- **Architecture Contracts** — `native/function_access/README.md`: Документация нативной границы доступа и её API. [docs]
- **Native Function Access** — `native/function_access`: Нативная граница доступа к функциям. [partial]
- **Native Language Examples** — `examples/native-languages`: Примеры межъязыкового слоя. [partial]
- **CMake Build** — `CMakeLists.txt`: Корневая сборочная конфигурация. [primary]

### Графика и дизайн

- **IVHS Color System** — `design-system/ivhs-color-system-v1.css`: Общие цветовые токены. [primary]
- **Ivan-VHS Brand** — `assets/ivan-vhs-brand.svg`: Общий брендовый знак. [docs]
- **UI / UX Guide** — `docs/UTKA_UNIFIED_UI_UX_2026.md`: Общий контракт интерфейса и доступности. [docs]

### Остальные программные слои

- **Contracts** — `.realization`: Реализационные записи и карта готовности компонентов. [partial]
- **Tests** — `tests`: Автоматические проверки. [partial]
- **Documentation** — `docs`: Архитектура и миграции. [docs]
- **CI Workflows** — `.github/workflows`: RIFT, native API и quality checks. [tool]

## Definition of done

Наличие пути в каталоге не означает полной реализации. Готовность подтверждается согласованными кодом, тестами, документацией, совместимостью и CI evidence. Host-приложения, прототипы и документационные контракты маркируются отдельно.
