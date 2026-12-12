# DSS Engine

> **Experimental content-addressed storage engine**
> C23 / GCC 16 / Linux x86-64.

DSS investigates how logical files, deduplicated physical blocks, cooperative
execution and content-defined chunking can be expressed as one storage model.
It is a research prototype, not a production-ready NoSQL database or filesystem.

## Computer Science Passport

- **Storage Model**: logical files as ordered references to in-memory physical blocks; persistence is not implemented.
- **Execution Model**: explicit `Task` states and cooperative one-step execution; stackful coroutines exist as a separate prototype.
- **Scheduling**: a single-threaded dispatcher scans registered tasks until no task remains ready; queueing-theory policies are research, not implementation.
- **Deduplication**: XXH64-based lookup in flat parallel arrays; collision confirmation and persistent block identity remain open.
- **Content-Defined Chunking**: Rabin fingerprint experiment with a 48-byte rolling window; integration into PUT/GET is in progress.
- **Algebraic Foundation**: polynomial arithmetic over `GF(2)`, compared through incremental `uint64_t` and GCC `_BitInt(386)` implementations.
- **Associative Addressing**: an accepted semantic direction; query-based object addressing is not implemented yet.
- **Physical Implementation**: C23, GCC 16, Linux and x86-64; GCC and ABI-specific experiments are intentional.

## Current vertical

```text
Facade
  -> Dispatcher / explicit Task state
  -> File Table / ordered HashIndex[]
  -> Storage / XXH64 -> block address
```

The fixed-size PUT/GET path is a working experimental vertical. The current
development baseline is transitioning from 512-byte blocks to variable Rabin
chunks; that integration is not complete.

## Build the focused experiments

```bash
make test_storage
make test_rabin
./test/storage/test_insert_find
./test/rabin/test_rabin
```

## Documentation

- [Project Wiki](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/wiki)
- [Engineering decisions](doc/adr/README.md)
- [Issues](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/issues)
