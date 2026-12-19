[[English|Engineering-Decisions]] | [[Русский|Engineering-Decisions-RU]]

# Engineering Decisions

ADRs record accepted decisions, their original rationale and constraints. An
accepted ADR does not by itself prove that the mechanism is integrated in the
current baseline.

Repository decision index: [doc/adr/README.md](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/README.md).

- [ADR 0001 — Context management and yield](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0001-context-management-and-yield.md): original stackful-coroutine decision; current storage tasks use explicit steps.
- [ADR 0002 — Lifecycle management with GCC cleanup](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0002-lifecycle-management-raii.md): accepted direction; not integrated.
- [ADR 0003 — Flat parallel arrays](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0003-storage-flat-parallel-arrays-and-encapsulation.md): implemented as a limited in-memory prototype.
- [ADR 0004 — Associative addressing](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0004-associative-filesystem-addressing.md): accepted semantic direction; not implemented as a query layer.
- [ADR 0005 — Self-describing in-memory storage blocks](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/blob/dev-1/doc/adr/0005-storage-block-self-describing-layout.md): implemented with a flexible array member; disk serialization remains separate work.

[[Hybrid Cooperative Execution|DSS-Hybrid-Cooperative-Execution-ADR]] remains a
proposal under research. It is not assigned an ADR number and is not listed as
an accepted decision.

[[Architecture]] · [[Research]]

## Bilingual documentation

Current Wiki pages are maintained as English/Russian pairs. Historical documents
retain their original language and address; their status is marked explicitly.

