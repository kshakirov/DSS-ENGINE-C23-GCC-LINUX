[[English|Home-EN]] | [[Русский|Home-RU]]

# DSS Engine

Working project documentation: current architecture, accepted decisions and
research. Structure reviewed against baseline `d31b2a0` on 2026-12-12.

## Computer Science Passport

| Area | Subject | Status |
|---|---|---|
| Storage Model | Logical files and physical blocks | In-memory prototype |
| Execution Model | Cooperative task states | Working explicit-step prototype |
| Scheduling | Dispatcher and service models | Simple dispatcher implemented; mathematical policies are research |
| Deduplication | Block identity and reuse | XXH64 lookup prototype |
| Content-Defined Chunking | Rabin fingerprint | Tested component; PUT/GET integration in progress |
| Algebraic Foundation | Polynomial arithmetic over `GF(2)` | Experimental implementation and comparisons |
| Associative Addressing | Query-based object discovery | Accepted model; not implemented |
| Physical Implementation | C23, GCC, Linux, x86-64 | Active platform |

## Architecture

- [[Overview|Architecture]]
- [[Storage Model|Storage-Model]]
- [[Execution Model|Execution-Model]]
- [[Associative Addressing|Associative-Addressing]]

## Engineering Decisions

- [[Decision index|Engineering-Decisions]]

## Research

- [[Research index|Research]]
- [[Rabin CDC|Rabin-CDC]]

Historical pages are linked from the relevant section. A historical page is
not a statement of the current implementation.
