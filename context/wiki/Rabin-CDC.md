[[English|Rabin-CDC]] | [[Русский|Rabin-CDC-RU]]

# Rabin Content-Defined Chunking

Status: the mathematical and rolling-fingerprint experiments work on the current
test vectors. Boundary detection has been exercised with minimum, natural,
maximum and EOF-tail chunks. Rabin CDC is not yet connected to PUT/GET.

Tracking: [#8 — Rabin CDC](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/issues/8),
[#9 — PUT/GET integration](https://github.com/kshakirov/DSS-ENGINE-C23-GCC-LINUX/issues/9).

## Algebraic model

Bytes are interpreted as coefficients of a polynomial over `GF(2)`. Addition
and subtraction are the same operation: bitwise XOR. For modulus polynomial
`P(x)`, the fingerprint of window polynomial `W(x)` is:

```text
R(x) = W(x) mod P(x)
```

Polynomial long division aligns the highest set bit of the divisor with the
highest set bit of the dividend and removes it with XOR. The process stops when
the dividend degree is lower than the modulus degree.

Current parameters:

```text
window:             48 bytes = 384 bits
modulus encoding:   0x3DA3358B4DC173
modulus degree:     53
wide C container:   unsigned _BitInt(386)
```

The constant has 54 significant bits and therefore encodes a degree-53
polynomial. Its irreducibility and suitability beyond the current experiments
have not been independently established; it remains a research obligation.

## Physical representation

The complete 48-byte window is assembled in big-endian byte order inside GCC
`unsigned _BitInt(386)`. This directly represents the 384-bit window polynomial
and permits a wide reference division.

A second implementation feeds bytes incrementally through a `uint64_t`
remainder. The wide representation is used as an experimental oracle for the
incremental implementation, not as proof of the polynomial's algebraic quality.

## Rolling fingerprint

Let `old` be the outgoing byte and `new` the incoming byte. The outgoing byte is
located at bit position `47 * 8 = 376`. Its reduced contribution is:

```text
T[old] = (old * x^376) mod P
```

By linearity of reduction over `GF(2)`, one window shift is:

```text
R_without_old = R XOR T[old]
R_next = ((R_without_old << 8) XOR new) mod P
```

The module constructs a 256-entry table containing `T[b]` for every possible
byte. The table removes a wide polynomial division from each rolling step.
Current code initializes it explicitly before chunk scanning.

## Chunk boundaries

Production experiment parameters:

```text
MIN_CHUNK_SIZE = 128 KiB
AVG_CHUNK_SIZE = 512 KiB
MAX_CHUNK_SIZE = 2 MiB
boundary mask  = 19 low bits
```

Before `MIN_CHUNK_SIZE`, fingerprint matches are ignored. Between minimum and
maximum, a boundary occurs when:

```c
(remainder & ((1ULL << 19) - 1)) == 0
```

At `MAX_CHUNK_SIZE`, a boundary is forced. At EOF, the final nonempty tail is a
chunk even when it is shorter than the minimum.

The 19-bit predicate has probability `1 / 2^19` under an ideal uniform
fingerprint distribution, which motivates but does not empirically prove an
average of 512 KiB. Distribution measurements remain open.

## Validation evidence

The repository tests currently establish:

1. Wide `_BitInt(386)` division and sequential `uint64_t` processing produce the same remainder, `4967560356722810`, for the 48-byte reference window.
2. A 64-byte input produces 17 window positions. The final rolling remainder, `840729933427629`, matches a full recalculation.
3. Every rolling transition in that sequence is compared with full division of the corresponding 48-byte window.
4. Table-based outgoing-byte removal matches the direct wide calculation.
5. The binary fixture `cdc_mixed_fixture.bin` produces chunk lengths `131072`, `433587`, `2097152` and `65536` bytes: minimum, natural fingerprint boundary, forced maximum and EOF tail.
6. The focused Rabin test passes GCC 16 strict warnings and ASan/UBSan on the recorded baseline.

These experiments demonstrate conformance between the implemented calculation
paths on the chosen inputs. They are not a formal proof of CDC correctness.

## Open work

- independent verification of the selected polynomial;
- tests for empty input, exact-window input and arbitrary stream fragmentation;
- empirical distribution measurements;
- removal of explicit table-initialization ordering from the public workflow;
- dynamic growth of file block-index sequences;
- storage of actual block lengths;
- PUT/GET integration and binary round-trip verification.

[[Research]] · [[Storage Model|Storage-Model]]

