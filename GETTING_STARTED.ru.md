# MEMENTO — начало работы

Руководство по локальным задачам, заметкам, уведомлениям и контрактам RIFT.

## 1. Что моделирует MEMENTO

MEMENTO представляет задачи, заметки и уведомления в виде типизированных версионированных записей — stickers. Репозиторий включает пример для Reaper reference runtime, нативные библиотеки RIFT на C11 и настольное приложение Qt. Хранение и восстановление состояния явные и ограниченные; не следует предполагать наличие облачной синхронизации или фоновой доставки уведомлений.

Основная схема sticker — memento.rift.sticker.v1; состояние рабочего пространства использует memento.rift.state.v2.

## 2. Структура sticker

Запись содержит стабильный ID, тип, заголовок и текст, приоритет, временные метки, теги, статус и номер ревизии. Допустимые статусы: active, archived и crystallized. Обычные переходы жизненного цикла:

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

Crystallized является конечным статусом в стандартном API жизненного цикла. Неизвестные версии схемы и некорректные записи отклоняются, а не нормализуются молча.

## 3. Установка Reaper reference runtime

Требуются Python 3.10+ и Reaper reference runtime.

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
~~~

Проверка примера без выполнения:

~~~sh
python -m reaper --check rift/main.rpr
~~~

Запуск с явным локальным каталогом Capsule:

~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

В проверяемом примере используется фиксированная временная метка. Хост должен явно передавать доверенное текущее время; исходный код не получает доступ к системным часам автоматически.

## 4. Проверка reference-контрактов

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

## 5. Сборка нативных библиотек RIFT

Требуются CMake 3.16+ и компилятор C11.

~~~sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
~~~

Нативные тесты C проверяют соответствующую реализацию; они не подтверждают полный паритет с моделью значений Reaper reference runtime.

## 6. Запуск настольного приложения

Инструкции по сборке настольного Qt 6 приложения находятся в корневом README. Локальная сборка выполняется так:

~~~sh
cmake -S apps/desktop -B build/desktop
cmake --build build/desktop --config Release
~~~

См. [архитектуру RIFT v2](docs/RIFT_V2.md), [контракт RIFT v1](docs/RIFT_V1.md), [индекс документации](docs/README.md) и [контракт интеграции MORA](integrations/mora/README.md).

## Первый вклад

Сохраняйте явную передачу времени, ограниченность записей, семантику ревизий и fail-closed восстановление. Прежде чем менять хранение или жизненный цикл, добавьте тесты для неверных схем и устаревшего состояния.
