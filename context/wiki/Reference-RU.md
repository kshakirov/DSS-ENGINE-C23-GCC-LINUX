# Справка

**Русский** · [[English|Reference-EN]] · [[Главная|Home]]

## Платформа

```text
OS:       Linux
CPU ABI:  x86-64 / System V AMD64
Language: C23
Compiler: GCC 16
```

Переносимость за пределы этой платформы не является текущей целью проекта.

## Сборка и тесты

Основные цели `Makefile`:

```text
bits             основной экспериментальный бинарник
sanitize         ASan + UBSan
test_storage     block storage
test_filetable   сквозной PUT/GET
test_coroutine   переключение контекста
test_rabin       Rabin / GF(2) эксперименты
```

## Термины

| Термин | Значение в DSS |
|---|---|
| `BlockHash` | Хеш содержимого физического блока |
| `HashIndex` | Логическая ссылка на запись block storage |
| `FileIndex` | Индекс записи файловой таблицы |
| `Task` | Явное состояние пошаговой операции |
| `Coroutine` | Stackful-продолжение, предназначенное прежде всего для ожидания внешнего I/O |
| Fingerprint | Остаток полиномиального деления для определения границ CDC |
| Chunk hash | Хеш готового чанка для дедупликации |
