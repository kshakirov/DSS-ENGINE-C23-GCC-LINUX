# Engineering Decisions

ADRs record decisions, their original context and consequences. They do not
prove that every described mechanism is implemented in the current baseline.
Current architecture and research status are maintained in the project Wiki.

| ADR | Decision | Current implementation status |
|---|---|---|
| [0001](0001-context-management-and-yield.md) | Context switching and cooperative yield | Stackful coroutine prototype exists; storage tasks currently execute as explicit resumable steps without stack switching. |
| [0002](0002-lifecycle-management-raii.md) | GCC `cleanup` for resource lifecycle | Accepted direction; not integrated into the current dispatcher. |
| [0003](0003-storage-flat-parallel-arrays-and-encapsulation.md) | Flat parallel arrays for the block index | Implemented as an in-memory, fixed-capacity prototype. |
| [0004](0004-associative-filesystem-addressing.md) | Associative object addressing | Accepted semantic model; query and association layers are not implemented. |
| [0005](0005-storage-block-self-describing-layout.md) | Self-describing in-memory blocks using a flexible array member | Implemented; on-disk serialization remains undefined. |

The Wiki separates working architecture, accepted decisions and research.
Issues contain executable tasks and milestones contain development stages.

