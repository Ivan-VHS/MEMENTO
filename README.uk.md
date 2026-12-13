# MEMENTO

![MEMENTO — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** Проєкт є частиною інженерного портфеля зі спільною візуальною оболонкою; локальна модель записів MEMENTO, семантика життєвого циклу та межі відновлення залишаються визначальними. [Стандарт бренду портфеля](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_BRAND_STANDARD_V1.md).

![Ivan-VHS](assets/ivan-vhs-brand.svg)

**Локальна система завдань і контекстних контрактів на основі RIFT.**

MEMENTO моделює завдання, нотатки та сповіщення як типізовані версіоновані записи. Реалізація зосереджена на обмеженому стані, детермінованих проєкціях, явному зберіганні та безпечному відновленні. Репозиторій надає контракти даних, приклади для reference runtime і нативні бібліотеки C11; він не надає production desktop-застосунок як частину базового runtime.

[![RIFT verification](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml)
[![Native function access](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml)

## Настільний застосунок

[**Завантажити MEMENTO RIFT Workbench — Windows x64**](https://github.com/Ivan-VHS/MEMENTO/releases)

Настільний застосунок Qt 6 створює та редагує завдання, нотатки й сповіщення через нативний API RIFT на C11, зберігає локальний робочий простір Capsule/RIFT, підтримує переходи життєвого циклу та формує проєкцію наближення строків. Теги версій (v*) додають MEMENTO-Desktop-windows-x64.zip до GitHub Release. Це хостовий застосунок, а не сесія ядра й не клієнт хмарної синхронізації.

Локальне збирання потребує CMake 3.21+, Qt 6 Widgets і toolchain C11/C++17:

~~~sh
cmake -S apps/desktop -B build/desktop
cmake --build build/desktop --config Release
~~~

## Модель записів RIFT

RIFT sticker — типізований контракт даних, а не неструктурована нотатка. Поточна схема sticker: memento.rift.sticker.v1; стан робочого простору використовує memento.rift.state.v2.

| Поле | Контракт |
|---|---|
| id | Стабільний непорожній ідентифікатор, до 128 символів |
| type | task, memo або alert |
| title, body | Обмежений текст; title обов’язковий |
| priority | Ціле число від 0 до 10 |
| created_ms, updated_ms | Скінченні невід’ємні epoch milliseconds; оновлення не може передувати створенню |
| due_epoch_ms | Невід’ємна кількість мілісекунд; нуль означає відсутність строку |
| tags | До 32 унікальних непорожніх значень |
| status | active, archived або crystallized |
| revision | Додатне ціле число, збільшується на одиницю під час кожної заміни |

Розширені записи можуть містити типізовані тригери, скінченні координати макета, масу, період напіврозпаду та часові позначки життєвого циклу. Конструктори й межі стану перевіряють типи та взаємозв’язки полів.

## Стан робочого простору та життєвий цикл

Знімок робочого простору містить записи sticker, зв’язки графа, локальну outbox-чергу, монотонно зростаючу ревізію, явний час синхронізації, обмежену історію доменних подій і метадані знімків Capsule.

Історія домену зберігає не більше 32 подій. Вона відрізняється від незмінної історії знімків Capsule Store. Невідомі версії схем, некоректні записи та недійсні зв’язки графа відхиляються, а не нормалізуються мовчки.

Підтримувані звичайні переходи:

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

Crystallization є кінцевим станом у стандартному API життєвого циклу. Undo відновлює повний знімок і відхиляє застаріле відновлення, якщо поточний стан більше не збігається із записаним after-state.

## Детермінована проєкція сповіщень

~~~text
stickers + now_ms + horizon_ms
                |
                v
        deterministic projection
                |
                v
       rift.notification.v1 records
~~~

Хост передає now_ms і невід’ємний horizon_ms. Проєкція не читає прихований системний годинник, не опитує фонові джерела, не звертається до мережі, не надсилає push-сповіщення й не викликає API сповіщень платформи. Дедуплікацію та доставлення виконує окремий host adapter.

## Запити, зберігання та відновлення

Поточний контракт включає:

- Точну фільтрацію за тегом, типом, статусом і діапазоном пріоритету.
- Пошук за заголовком/текстом без зміни вихідних записів, незалежно від регістру.
- Атомарні знімки Capsule з метаданими ревізії.
- Безпечні до застарівання undo/redo на основі повних знімків.
- Обмежені ідемпотентні outbox-записи з fail-closed поведінкою у разі заповнення.
- Контракт макета memento.mora.layout.v1 для майбутньої хостової поверхні.

Інтеграцію панелі MORA описано, але не активовано. Це контракт адаптера, а не працююча настільна оболонка чи нативний launcher.

## Запуск прикладу Reaper reference runtime

**Вимоги:** Python 3.10 або новіший і Reaper reference runtime.

Установіть Reaper з репозиторію:

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
~~~

Перевірте точку входу:

~~~sh
python -m reaper --check rift/main.rpr
~~~

Запустіть детермінований приклад із явним локальним каталогом Capsule:

~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

У прикладі використовується фіксована часова позначка. Production-хост має явно передавати довірений поточний час у мілісекундах epoch; вихідний код не отримує доступу до системного годинника неявно.

## Перевірка reference-контрактів

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

## Збирання нативних бібліотек C11

Нативна бібліотека RIFT та її тести — окрема поверхня реалізації. Потрібні CMake 3.16+ і компілятор C11.

~~~sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
~~~

Нативні тести C не доводять паритет із повною моделлю значень Reaper reference runtime.

## Схеми та архітектура

| Схема | Призначення |
|---|---|
| memento.rift.sticker.v1 | Типізований запис sticker |
| memento.rift.state.v2 | Стан робочого простору |
| memento.rift.history.v1 | Обмежена історія before/after |
| rift.notification.v1 | Детермінована проєкція сповіщень |
| memento.mora.layout.v1 | Контракт майбутнього макета MORA |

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

## Документація та ліцензія

- [Індекс документації](docs/README.md) — каталог тем, статуси реалізації та контракти.
- [Стандарт стиснення й цілісності документації](docs/DOCUMENTATION_COMPRESSION_STANDARD.md) — правила збереження змісту під час обслуговування документації.
- [Архітектура RIFT v2](docs/RIFT_V2.md)
- [Контракт RIFT v1](docs/RIFT_V1.md)
- [Контракт інтеграції MORA](integrations/mora/README.md)
- [Вихідна точка RIFT](rift/main.rpr)

Зберігайте явне передавання часу, обмеженість стану та fail-closed поведінку. Умови поширення наведено в [LICENSE](LICENSE).

## Спільна візуальна система

Репозиторій використовує кольорову систему [IVHS Triad 22](design-system/IVHS_COLOR_SYSTEM_V1.md). Перевірка канонічного контракту 22 кольорів:

~~~sh
python design-system/validate_palette.py
~~~

## Стандарт бренду Ivan-VHS

Репозиторій використовує [стандарт бренду Ivan-VHS](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_BRAND_STANDARD_V1.md) для спільного видавничого оформлення. Ідентичність продукту, сфера застосування та технічна зрілість залишаються головними.

## Ресурси для початківців

- [Початок роботи](GETTING_STARTED.uk.md)
- [Поширені запитання](FAQ.uk.md)
