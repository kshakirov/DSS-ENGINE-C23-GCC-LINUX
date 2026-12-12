[[English|Home-EN]] | [[Русский|Home-RU]]

# DSS Engine

Рабочая документация проекта: текущая архитектура, принятые решения и
исследования. Структура сверена с baseline `d31b2a0` 2026-12-12.

## Computer Science Passport

| Направление | Предмет | Статус |
|---|---|---|
| Storage Model | Логические файлы и физические блоки | Прототип в памяти |
| Execution Model | Кооперативные состояния задач | Рабочий прототип с явными шагами |
| Scheduling | Диспетчеризация и модели обслуживания | Простой диспетчер реализован; математические политики исследуются |
| Deduplication | Идентификация и повторное использование блоков | Прототип поиска по XXH64 |
| Content-Defined Chunking | Rabin fingerprint | Компонент проверен; интеграция PUT/GET продолжается |
| Algebraic Foundation | Полиномиальная арифметика над `GF(2)` | Экспериментальная реализация и сравнения |
| Associative Addressing | Обнаружение объектов через запросы | Модель принята; не реализована |
| Physical Implementation | C23, GCC, Linux, x86-64 | Текущая платформа |

## Architecture

- [[Обзор|Architecture-RU]]
- [[Storage Model|Storage-Model-RU]]
- [[Execution Model|Execution-Model-RU]]
- [[Associative Addressing|Associative-Addressing-RU]]

## Engineering Decisions

- [[Реестр решений|Engineering-Decisions-RU]]

## Research

- [[Раздел исследований|Research-RU]]
- [[Rabin CDC|Rabin-CDC-RU]]

Исторические страницы связаны с соответствующими разделами. Исторический
документ не является описанием текущей реализации.

