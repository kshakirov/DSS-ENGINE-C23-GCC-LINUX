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
linear. Each address points to one allocation containing a `size_t` length and
the payload in a C flexible array member. A repeated hash reuses the existing
index. The hash covers payload bytes only.

Current limitations:

- memory only; no disk layout or recovery;
- capacity fixed at 10,000 entries;
- no length and byte comparison after a hash match;
- no storage-wide destruction path;
- a full table has no complete error result.

## PUT and GET

The dispatcher currently treats one fixed block as one cooperative step. PUT
obtains a `HashIndex` from storage and appends it to task state. After all blocks,
the sequence is transferred to the file table. GET borrows the sequence, requests
each block from storage and copies it into the result buffer.

GET reads each block's stored length and copies exactly that payload size.
Variable Rabin chunks still require dynamic file-index capacity and complete
PUT/GET integration. That work is tracked in
[#9](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/issues/9).

The in-memory FAM structure is not a serialized disk format; disk field widths,
byte order, padding and versioning remain separate design work.

[[Architecture]] · [[Rabin CDC|Rabin-CDC]]

