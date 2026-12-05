# Reference

[[Русский|Reference-RU]] · **English** · [[Home|Home-EN]]

## Platform

```text
OS:       Linux
CPU ABI:  x86-64 / System V AMD64
Language: C23
Compiler: GCC 16
```

Portability beyond this platform is not a current project objective.

## Build and tests

Main `Makefile` targets:

```text
bits             main experimental binary
sanitize         ASan + UBSan
test_storage     block storage
test_filetable   end-to-end PUT/GET
test_coroutine   context switching
test_rabin       Rabin / GF(2) experiments
```

## Terminology

| Term | DSS meaning |
|---|---|
| `BlockHash` | Content hash of a physical block |
| `HashIndex` | Logical reference to a block-storage entry |
| `FileIndex` | Index of a file-table entry |
| `Task` | Explicit state of a step-based operation |
| `Coroutine` | Stackful continuation intended primarily for external I/O waits |
| Fingerprint | Polynomial-division remainder used for CDC boundary selection |
| Chunk hash | Hash of a completed chunk used for deduplication |
