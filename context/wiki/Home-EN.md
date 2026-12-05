# DSS Engine — Computer Science Passport

[[Русский|Home]] · **English**

**DSS-ENGINE-C23-GCC-LINUX** is an experimental storage engine for Linux x86-64, developed with C23 and GCC 16.

The project treats a storage engine as both a working system and a computational model:

```text
mathematical model
        ↓
verifiable experiment
        ↓
module contract
        ↓
C23 / GCC implementation
```

## Computer Science Passport

| Area | DSS model |
|---|---|
| Logical object | A file is an ordered sequence of block references |
| Physical storage | Blocks are separated from file identity and metadata |
| Deduplication | Content hash → stable reference to a physical block |
| Data partitioning | Rabin-fingerprint Content-Defined Chunking |
| Addressing | Properties and queries; a path is one possible association |
| Execution | Single-threaded cooperative execution of explicitly stateful tasks |
| External I/O | Planned event loop and stackful coroutines for readiness waits |
| Platform | C23, GCC 16, Linux x86-64 |

## Architectural vertical

```text
Facade
  ↓
Dispatcher / Task state
  ↓
File Table ── ordered BlockIndex[]
  ↓
Storage ── BlockHash → BlockIndex → BlockAddress
  ↓
Bytes
```

PUT and GET already traverse this vertical in bounded steps. A task keeps explicit state and returns control to the dispatcher after one block. This computational path does not require stack switching.

Coroutines remain a separate mechanism for future external I/O, where waiting for socket readiness must not block the single execution thread.

## Current research front

Rabin CDC is under active development:

- 48-byte window;
- degree-53 polynomial `0x3DA3358B4DC173`;
- polynomial arithmetic over `GF(2)`;
- a full window represented as `unsigned _BitInt(386)`;
- GCC 16 wide division validated against the sequential `uint64_t` implementation;
- baseline rolling fingerprint validated by full independent recomputation;
- outgoing-byte contribution precomputation under investigation.

## Navigation

- [[Architecture|Architecture-EN]]
- [[Research|Research-EN]]
- [[Engineering Decisions and ADR|Engineering-Decisions-EN]]
- [[Reference|Reference-EN]]

## Knowledge status

- **implemented** — confirmed by working code and tests;
- **experiment** — under investigation and subject to change;
- **planned** — a direction not yet validated by implementation.

Issues contain work history and active tasks. The Wiki describes the system, its foundations, and validated results.
