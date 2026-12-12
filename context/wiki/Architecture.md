[[English|Architecture]] | [[Русский|Architecture-RU]]

# Architecture

Current system structure at baseline `d31b2a0`. Accepted decisions and their
status are indexed in [[Engineering Decisions|Engineering-Decisions]]; hypotheses
and unfinished mechanisms belong in [[Research]].

```text
Facade
  |
  v
Dispatcher / explicit Task state
  |                       |
  v                       v
File Table             Block Storage
ordered HashIndex[]    XXH64 -> address
```

- [[Storage Model|Storage-Model]] — file metadata, block references, physical blocks and deduplication.
- [[Execution Model|Execution-Model]] — explicit task steps and the cooperative dispatcher.
- [[Associative Addressing|Associative-Addressing]] — accepted object-discovery semantics, not an implemented layer.

Rabin CDC is a tested but not yet integrated component: [[Rabin CDC|Rabin-CDC]].

## Current boundary

`file_table` and `storage` do not call each other. The dispatcher coordinates
PUT and GET. A file stores ordered logical block indices, not physical addresses.

The current PUT/GET code still copies fixed 512-byte blocks. The baseline is in
a transitional state: initial block-index capacity is estimated using the future
maximum CDC chunk while dynamic growth is not implemented. Multi-block PUT must
not be described as memory-safe until issue [#9](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/issues/9) resolves this gap.

## Historical material

- [[Original storage sketch|storage-architecture]]
- [[File table and associative layer: design snapshot|DSS-File-Table-and-Associative-Layer]]
- [[Associative filesystem: original decision text|Associative-Filesystem]]

