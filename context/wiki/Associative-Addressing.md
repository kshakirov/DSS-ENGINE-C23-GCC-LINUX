[[English|Associative-Addressing]] | [[Русский|Associative-Addressing-RU]]

# Associative Addressing

Status: accepted semantic direction; no associative query layer is implemented.

ADR 0004 separates object identity from the way an object is discovered:

```text
ObjectId -> Object
query(properties) -> {objects}
```

A pathname may remain a useful name, but it is one association rather than the
foundation of object identity. A directory may eventually be represented as a
saved predicate or query.

The current prototype does not provide `ObjectId`, a query language, property
indexes, saved predicates or ambiguity rules. `file_table` resolves one record
by a hash of its filename. This is a storage experiment, not an implementation
of associative addressing.

The accepted decision deliberately does not choose a physical index structure.
Flat arrays, open addressing, inverted indexes and probabilistic filters are
possible implementation mechanisms, not the semantic model itself.

Original Russian decision: [[Associative Filesystem|Associative-Filesystem]].

[[Architecture]] · [[Storage Model|Storage-Model]]

