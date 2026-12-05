# Research

[[Русский|Research-RU]] · **English** · [[Home|Home-EN]]

## Mathematics and Computer Science

| Foundation | DSS experiment |
|---|---|
| Polynomials over `GF(2)` | Polynomial remainder and Rabin fingerprint |
| Linearity of reduction | Rolling fingerprint and outgoing-byte removal |
| Data representation | A 48-byte window as a 384-bit polynomial |
| Execution model | Explicit state machines and cooperative dispatch |
| Identity and addressing | Separation of an object from its discovery method |

## Rabin fingerprint

Current validation chain:

1. A reference `uint64_t` polynomial division is implemented.
2. A complete window is represented with GCC 16 `unsigned _BitInt(386)`.
3. Wide division produces the same remainder as the sequential implementation.
4. A rolling transition is validated by full recomputation of the final window.
5. A 256-entry set of outgoing-byte contribution remainders is generated; integration and measurement are the next experiment.

Parameters:

```text
window size:       48 bytes
window polynomial: 384 bits
container:         unsigned _BitInt(386)
modulus degree:    53
modulus:           0x3DA3358B4DC173
```

## C23 and GCC 16

DSS uses language and compiler facilities when they change how the model can be expressed. `_BitInt(386)` represents the entire window as one polynomial and enables direct comparison between wide division and the incremental `uint64_t` implementation.

Instruction-level analysis is not a central DSS objective. This project records C23/GCC semantics, correctness, and engineering applicability.
