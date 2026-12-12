> **Research proposal, not an accepted ADR and not an implemented mechanism.**
> Current execution: [[Execution Model|Execution-Model]].

# Hybrid Cooperative Execution — External Input and Storage Tasks

**Project:** DSS-ENGINE-C23-GCC-LINUX  
**Date:** 2026-10-31  
**Status:** Proposed; requires validation by implementation and experiments  

## Problem

The existing dispatcher runs `put/get` as bounded steps: a task processes a quantum, returns control, and remains `READY` until its next quantum. This does not require switching stacks.

However, tasks must also arrive from the outside world. A file may be megabytes long and arrive in unpredictable fragments with pauses. Receiving an entire file before scheduling its processing is undesirable. Blocking on input in the single OS thread would stall every task.

## Proposed architecture

**Use a hybrid cooperative execution model:**

- **External input:** stackful receive coroutines, suspended when input is unavailable and resumed on readiness notifications.
- **Internal processing:** explicitly stateful, quantum-based `Task` operations (`put/get`) scheduled by `Dispatcher`; no stackful coroutine required per storage task.
- **Event source:** nonblocking I/O plus an event mechanism such as Linux `epoll` for suitable descriptors (e.g., sockets).
- **Data flow:** process received fragments incrementally; never require the whole file to arrive before processing can begin.

```text
External source (partial fragments)
            |
       event / epoll
            |
      RX coroutine
     receive / suspend
            |
    available data buffer
            |
     PUT Task (quantum)
            |
        Dispatcher
```

## Distinctions and constraints

1. **Input fragment != execution quantum.** The source controls fragment boundaries; DSS controls work quanta.
2. **Coroutine != nonblocking I/O.** A coroutine must not execute a blocking read in the single-threaded dispatcher. Readiness and nonblocking descriptors are separate requirements.
3. **No mandatory coroutine per `Task`.** Current `execute_put_step` and `execute_get_step` already return control explicitly.
4. **Backpressure is required.** If reception outpaces processing, the system must bound buffering and temporarily stop accepting more input for that stream.
5. **Ownership and lifetime of fragment buffers must be specified** before implementation: input must remain valid while its processing quantum uses it.
6. **Completion and failure are separate from temporary waiting.** An input stream may await more bytes without being completed or failed.

## Why this choice

Stackful coroutines can preserve a sequential receive routine across suspensions, while explicit `Task` state keeps the storage hot path simple and predictable. This is a design choice, **not a claim that coroutines are logically necessary**: a fully explicit state-machine receiver is a valid alternative and should remain a comparison baseline.

## Next validation

Prototype one fragmented incoming stream and two concurrent storage tasks on one OS thread. Verify that waiting for input never blocks storage quanta; processing does not require full-file buffering; scheduling remains fair; and memory use is bounded under slow consumers.

**This ADR records a proposal, not a final proven architecture.**
