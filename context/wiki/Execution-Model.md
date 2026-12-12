[[English|Execution-Model]] | [[Русский|Execution-Model-RU]]

# Execution Model

Status: explicit cooperative task steps are implemented; external event-driven
I/O and its continuation model remain research.

## Current mechanism

`Task` holds command data, status, progress counters and intermediate block
indices. The dispatcher scans registered tasks and calls one operation-specific
step for every task in `TASK_CREATED` or `TASK_READY`.

```text
TASK_CREATED / TASK_READY
          |
          v
 execute_put_step or execute_get_step
          |
          +--> TASK_READY
          +--> TASK_COMPLETED
          `--> TASK_FAILED
```

One current PUT or GET step processes at most one storage block. A task returns
control through an ordinary C function return. The loop repeats while at least
one task remains ready.

This is single-threaded cooperative execution. It provides neither preemption
nor a bound on the wall-clock duration of a step. The registered-task array is
not an intrusive queue and has a fixed capacity of 100.

## Coroutine prototype

The repository also contains a stackful coroutine experiment using `mmap`, a
guard page, a trampoline and an x86-64 assembly context switch. The active
storage dispatcher does not create or resume these coroutines. They must not be
presented as a required stage of current PUT/GET execution.

Possible use for external I/O waits is described by the historical proposal
[[Hybrid Cooperative Execution|DSS-Hybrid-Cooperative-Execution-ADR]]. It is not
an accepted or implemented event-loop architecture.

## Not implemented

- readiness loop (`epoll`, `io_uring` or equivalent);
- asynchronous disk storage;
- stochastic or queueing-theory scheduling policy;
- forced preemption;
- automatic lifecycle management through GCC `cleanup`;
- quantitative fairness guarantees.

[[Architecture]] · [[Engineering Decisions|Engineering-Decisions]]

