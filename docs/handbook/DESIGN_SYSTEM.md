# Дизайн-система — MEMENTO

## Ivan-VHS tokens
Основная палитра: Asphalt `#101112`, Paper `#F4F1E8`, Signal Yellow `#F2D400`, Graphite `#777B80`, Line `#2A2D30`. Статусы всегда имеют текстовую метку и не зависят только от цвета.

## RIFT interaction patterns
- Typed stickers показывают тип, status, priority, due date и revision как отдельные поля.
- Lifecycle action объясняет последствия до подтверждения.
- Crystallized record должен визуально отличаться как терминальный.
- Timeline отображает сортировку и источник времени явно.
- Undo показывает, какой snapshot будет восстановлен, и сообщает об устаревании.
- Local-first статус не должен изображаться как cloud synchronization.

![MEMENTO handbook cover](assets/cover.svg)

Типографика читаемая, технические идентификаторы — monospace. Даты/время сопровождаются единицами или timezone. Графики и диаграммы имеют текстовые альтернативы.