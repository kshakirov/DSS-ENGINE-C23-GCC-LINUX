[[English|Architecture]] | [[Русский|Architecture-RU]]

# Architecture

Текущее устройство системы на baseline `d31b2a0`. Принятые решения и их
статусы собраны в [[Engineering Decisions|Engineering-Decisions-RU]], гипотезы
и незавершённые механизмы — в [[Research|Research-RU]].

```text
Facade
  |
  v
Dispatcher / явное состояние Task
  |                       |
  v                       v
File Table             Block Storage
ordered HashIndex[]    XXH64 -> address
```

- [[Storage Model|Storage-Model-RU]] — метаданные файла, ссылки на блоки, физические блоки и дедупликация.
- [[Execution Model|Execution-Model-RU]] — явные шаги задач и кооперативный диспетчер.
- [[Associative Addressing|Associative-Addressing-RU]] — принятая семантика обнаружения объектов, но не реализованный слой.

Rabin CDC проверен как отдельный компонент, но ещё не встроен: [[Rabin CDC|Rabin-CDC-RU]].

## Текущая граница

`file_table` и `storage` не вызывают друг друга. PUT и GET координирует
диспетчер. Файл хранит упорядоченные логические индексы блоков, а не физические
адреса.

Текущий PUT/GET всё ещё копирует фиксированные блоки по 512 байт. Baseline
находится в переходном состоянии: начальная ёмкость массива индексов уже
оценивается через будущий максимальный CDC-чанк, но динамический рост не
реализован. До решения [#9](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/issues/9)
многоблочный PUT нельзя описывать как безопасный по памяти.

## Исторические материалы

- [[Исходный набросок storage|storage-architecture]]
- [[File table и associative layer: снимок проектирования|DSS-File-Table-and-Associative-Layer]]
- [[Ассоциативная файловая система: исходный текст решения|Associative-Filesystem]]
