# DSS Engine Architecture

[[Русский|Architecture-RU]] · **English** · [[Home|Home-EN]]

## Layers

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

## Existing material

- [[Storage Engine|storage-architecture]] — block-storage encapsulation and parallel arrays.
- [[Associative Filesystem|Associative-Filesystem]] — addressing through properties and queries.
- [[File Table and Block Mapping|DSS-File-Table-and-Associative-Layer]] — relation between files, block indices, and physical storage.
- [[Hybrid Cooperative Execution|DSS-Hybrid-Cooperative-Execution-ADR]] — separation of step-based storage tasks from future I/O coroutines.

## Current status

**Implemented:** end-to-end PUT/GET vertical, one-block task steps, binary reconstruction, and `memcmp` verification.

**Experimental:** Rabin-fingerprint Content-Defined Chunking.

**Planned:** event loop, nonblocking external transport, I/O-wait coroutines, backpressure, and same-file concurrency policy.

## Architectural invariant

`file_table` and `storage` do not call each other directly. Coordination flows through task state and the dispatcher. A file stores the logical order of block references, never physical memory addresses.
