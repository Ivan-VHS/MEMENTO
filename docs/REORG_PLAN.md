## Практическое руководство по реорганизации

Полная практическая редакция (38 706 символов): [REPOSITORY_TREE_IMPLEMENTATION_GUIDE_RU.md](REPOSITORY_TREE_IMPLEMENTATION_GUIDE_RU.md). Нормативным источником экосистемы остаётся [стандарт DAK](https://github.com/Ivan-VHS/DAK/blob/main/docs/REPOSITORY_STRUCTURE_STANDARD.md); этот документ — руководство по действиям и безопасной миграции.

# План реорганизации репозитория MEMENTO
Дата инвентаризации: 18 декабря 2026 года
Нормативная основа: docs/REPOSITORY_STRUCTURE_PROFILE.md и стандарт экосистемы Ivan-VHS.

## 1. Снимок дерева

Recursive Git tree содержит 189 записей; 20 отслеживаемых файлов находятся непосредственно в корне. Основные области: native/ (41), docs/ (21), examples/ (27), apps/, rift/, tests/, tools/, design-system/, assets/, integrations/, federation/ и .github/.

Корень содержит CMakeLists.txt, PRODUCT_SYSTEM.md, mora-app.json и локализованные README/руководства. .gitignore уже есть. .editorconfig и .gitattributes отсутствовали и добавляются этим PR.

## 2. Главный принцип MEMENTO

Сохранить компактность. Не вводить src/, packages/, services/ или другие пустые слои без реальной архитектурной потребности. У проекта уже есть читаемое разделение на native/, apps/ и rift/; прежде чем что-либо объединять, нужно документировать зависимость и ownership.

## 3. Приоритетные действия

1. Сверить PRODUCT_SYSTEM.md с фактическими точками входа в apps/ и native/.
2. Выяснить назначение и границы rift/: публичный API, потребители, storage/contracts и тесты.
3. Сопоставить CMake targets с native/ и пользовательскими приложениями.
4. Проверить, что tests/ отражает реальные native/app/rift contracts; не создавать пустые suite.
5. Проверить design-system/ tokens и assets/ provenance отдельно от сборочного кода.
6. Сверить integrations/ и federation/ со связанными репозиториями и версионированными соглашениями.
7. Проверить localized root README links и относительные ссылки в docs/.

## 4. Миграционные волны

- Волна A: инвентаризация apps/native/rift entrypoints и build targets без перемещений.
- Волна B: определить интерфейсы, направление зависимостей и общие модули; выявить только подтверждённые дубли.
- Волна C: один домен за PR, git mv, без смешения с изменением функционального поведения.
- Волна D: обновить CMake, resource lookup, test registration, docs links, workflows и packaging.
- Волна E: нативная сборка, unit/integration tests, examples smoke checks и clean-clone verification.

## 5. Изменения текущего PR

Добавляются локальный профиль docs/REPOSITORY_STRUCTURE_PROFILE.md, этот docs/REORG_PLAN.md, read-only audit и PR/manual workflow, а также недостающие .editorconfig и .gitattributes. Существующий .gitignore, CMakeLists.txt, product documents и рабочие каталоги остаются нетронутыми.

## 6. Критерии приёмки

- [ ] Профиль отражает только реальные существующие каталоги и точки входа.
- [ ] CMake targets соответствуют каноническим исходным путям.
- [ ] apps/, native/ и rift/ имеют явные границы.
- [ ] Tests охватывают заявленные продуктовые контракты.
- [ ] Design assets и внешние интеграции имеют понятное происхождение.
- [ ] Документация и локализованные ссылки не сломаны.
- [ ] Чистый клон собирается по опубликованной инструкции.

## 7. Граница текущего внедрения

Никакие исходники, приложения или runtime-каталоги не переносились и не удалялись. История Git, ветки и branch protection не менялись. Любое физическое изменение структуры требует отдельного PR и зависимости/сборочного доказательства.
