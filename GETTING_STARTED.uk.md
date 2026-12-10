# MEMENTO — початок роботи

Посібник із локальних завдань, нотаток, сповіщень і контрактів RIFT.

## 1. Що моделює MEMENTO

MEMENTO представляє завдання, нотатки та сповіщення як типізовані версіоновані записи — stickers. Репозиторій містить приклад для Reaper reference runtime, нативні бібліотеки RIFT на C11 і настільний застосунок Qt. Зберігання та відновлення стану є явними й обмеженими; не слід припускати наявність хмарної синхронізації або фонового доставлення сповіщень.

Основна схема sticker — memento.rift.sticker.v1; стан робочого простору використовує memento.rift.state.v2.

## 2. Структура sticker

Запис містить стабільний ID, тип, заголовок і текст, пріоритет, часові позначки, теги, статус і номер ревізії. Допустимі статуси: active, archived і crystallized. Звичайні переходи життєвого циклу:

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

Crystallized є кінцевим статусом у стандартному API життєвого циклу. Невідомі версії схеми та некоректні записи відхиляються, а не нормалізуються мовчки.

## 3. Встановлення Reaper reference runtime

Потрібні Python 3.10+ і Reaper reference runtime.

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
~~~

Перевірка прикладу без виконання:

~~~sh
python -m reaper --check rift/main.rpr
~~~

Запуск із явним локальним каталогом Capsule:

~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

У перевіреному прикладі використовується фіксована часова позначка. Хост має явно передавати довірений поточний час; вихідний код не отримує доступу до системного годинника автоматично.

## 4. Перевірка reference-контрактів

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

## 5. Збирання нативних бібліотек RIFT

Потрібні CMake 3.16+ і компілятор C11.

~~~sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
~~~

Нативні тести C перевіряють відповідну реалізацію; вони не підтверджують повний паритет із моделлю значень Reaper reference runtime.

## 6. Запуск настільного застосунку

Інструкції зі збирання настільного застосунку Qt 6 наведено в кореневому README. Локальне збирання:

~~~sh
cmake -S apps/desktop -B build/desktop
cmake --build build/desktop --config Release
~~~

Див. [архітектуру RIFT v2](docs/RIFT_V2.md), [контракт RIFT v1](docs/RIFT_V1.md), [індекс документації](docs/README.md) і [контракт інтеграції MORA](integrations/mora/README.md).

## Перший внесок

Зберігайте явне передавання часу, обмеженість записів, семантику ревізій і fail-closed відновлення. Перш ніж змінювати зберігання або життєвий цикл, додайте тести для некоректних схем і застарілого стану.
