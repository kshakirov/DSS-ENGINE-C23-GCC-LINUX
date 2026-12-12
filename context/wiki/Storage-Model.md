[[English|Storage-Model]] | [[Русский|Storage-Model-RU]]

# Storage Model

Status: experimental in-memory vertical; no persistent format exists.

## Logical file

`file_table` stores a fixed-size filename field, the original content size and
an ordered dynamically allocated `HashIndex[]`. The order reconstructs the byte
sequence of the logical file.

Filename lookup currently uses only XXH64 of the filename. The implementation
does not confirm hash matches with the original filename, and `strcpy` does not
enforce the 256-byte metadata buffer limit.

## Physical block storage

`storage` owns two fixed-capacity parallel arrays:

```text
blockHashTable[i] <-> blockAddressTable[i]
```

The first stores XXH64 values and the second stores heap addresses. Lookup is
linear. A new block is copied into separately allocated memory. A repeated hash
reuses the existing index.

Current limitations:

- memory only; no disk layout or recovery;
- capacity fixed at 10,000 entries;
- no stored block length;
- no length and byte comparison after a hash match;
- no storage-wide destruction path;
- a full table has no complete error result.

## PUT and GET

The dispatcher currently treats one fixed block as one cooperative step. PUT
obtains a `HashIndex` from storage and appends it to task state. After all blocks,
the sequence is transferred to the file table. GET borrows the sequence, requests
each block from storage and copies it into the result buffer.

Variable Rabin chunks require actual block lengths and dynamic index capacity.
That integration is tracked in [#9](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/issues/9).

[[Architecture]] · [[Rabin CDC|Rabin-CDC]]

