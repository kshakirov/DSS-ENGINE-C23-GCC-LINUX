[[English|Engineering-Decisions]] | [[Русский|Engineering-Decisions-RU]]

# Engineering Decisions

ADR фиксируют принятые решения, исходные основания и ограничения. Сам статус
ADR не доказывает, что механизм интегрирован в текущий baseline.

Реестр решений в репозитории: [doc/adr/README.md](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/README.md).

- [ADR 0001 — Управление контекстом и yield](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0001-context-management-and-yield.md): исходное решение о stackful-корутинах; текущие storage-задачи используют явные шаги.
- [ADR 0002 — Lifecycle через GCC cleanup](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0002-lifecycle-management-raii.md): принятое направление; не интегрировано.
- [ADR 0003 — Плоские параллельные массивы](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0003-storage-flat-parallel-arrays-and-encapsulation.md): реализовано как ограниченный прототип в памяти.
- [ADR 0004 — Ассоциативная адресация](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0004-associative-filesystem-addressing.md): семантическое направление принято; слой запросов не реализован.
- [ADR 0005 — Самоописывающийся блок storage](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0005-storage-block-self-describing-layout.md): реализован через flexible array member; сериализация на диск определяется отдельно.

[[Hybrid Cooperative Execution|DSS-Hybrid-Cooperative-Execution-ADR]] остаётся
исследовательским предложением. Ему не присвоен номер ADR, и оно не включено в
реестр принятых решений.

[[Architecture|Architecture-RU]] · [[Research|Research-RU]]

## Двуязычная документация

Актуальные страницы Wiki поддерживаются парами English/Russian. Исторические
документы сохраняют исходный язык и адрес; их статус отмечается явно.
