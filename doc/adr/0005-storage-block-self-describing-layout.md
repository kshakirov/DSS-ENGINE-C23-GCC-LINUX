# ADR 0005: Self-Describing In-Memory Storage Blocks

* Status: Accepted
* Date: 2026-12-19

## Context

Rabin CDC produces variable-size chunks. Storage must retain each chunk's actual
length so GET can restore it without assuming a fixed block size. Adding another
parallel metadata table would increase the number of structures that must remain
in sync.

## Decision

Represent a stored block as one allocation containing a size field followed by
its bytes, using a C flexible array member:

```c
typedef struct {
    size_t size;
    uint8_t content[];
} BlockAddress;
```

Allocate `sizeof(BlockAddress) + size` bytes. Store the actual byte count in
`BlockAddress.size` and copy the payload into `BlockAddress.content`. The existing
`blockHashTable` and `blockAddressTable` remain the two parallel index arrays.

XXH64 is computed over the payload only; metadata is not part of block identity.
GET obtains the block by `HashIndex`, reads its stored size and copies exactly
that many payload bytes. File Table retains its existing ordered `HashIndex[]`
representation.

## Consequences

- Block metadata and payload share one allocation and one lifetime.
- GET can restore variable-size chunks from their recorded lengths.
- No additional parallel size table is required.
- This in-memory representation is a basis for a future disk format, but is not
  itself a portable disk format. On-disk field widths, byte order, padding and
  versioning must be specified separately.

## Implementation status

Implemented in the current experimental storage path. Persistence and a serialized
block format are not implemented.

