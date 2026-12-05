# Архитектура DSS Engine

**Русский** · [[English|Architecture-EN]] · [[Главная|Home]]

## Слои

```text
Associative addressing
        ↓
File identity and metadata
        ↓
Ordered block references
        ↓
Content-addressed block storage
        ↓
Physical bytes
```

## Существующие материалы

- [[Storage Engine|storage-architecture]] — инкапсуляция block storage и параллельные массивы.
- [[Associative Filesystem|Associative-Filesystem]] — адресация через свойства и запросы.
- [[File Table and Block Mapping|DSS-File-Table-and-Associative-Layer]] — отношение файла, индексов блоков и физического storage.
- [[Hybrid Cooperative Execution|DSS-Hybrid-Cooperative-Execution-ADR]] — разделение пошаговых storage-задач и будущих I/O-корутин.

## Текущее состояние

**Реализовано:** вертикаль PUT/GET, пошаговое выполнение по одному блоку, восстановление бинарного содержимого и проверка через `memcmp`.

**Эксперимент:** Content-Defined Chunking на основе Rabin fingerprint.

**Проектируется:** событийный цикл, неблокирующий внешний транспорт, корутины ожидания I/O, backpressure и политика конкурентного доступа к одному файлу.

## Архитектурный инвариант

`file_table` и `storage` не вызывают друг друга напрямую. Координация проходит через состояние задачи и диспетчер. Файл хранит логический порядок ссылок на блоки, но не физические адреса памяти.
