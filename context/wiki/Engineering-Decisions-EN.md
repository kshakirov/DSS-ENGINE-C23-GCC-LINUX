# Engineering Decisions and ADR

[[Русский|Engineering-Decisions-RU]] · **English** · [[Home|Home-EN]]

ADRs record the context, decision, consequences, and current status of an engineering choice. They do not replace the systematic architecture description.

## Register

| ADR | Decision | Wiki status |
|---|---|---|
| 0001 | Context management and yield | Needs revision: coroutines are separated from step-based storage tasks |
| 0002 | Lifecycle and `__attribute__((cleanup))` | Accepted direction; full integration is incomplete |
| 0003 | Parallel arrays for the storage index | Accepted for the current experimental storage |
| 0004 | Associative addressing | Accepted semantic direction |
| Proposal | Hybrid cooperative execution | Proposed; requires event-loop validation |

## Currency rule

When an experiment changes an ADR's assumptions, the original decision is not silently rewritten. It is marked `Superseded` or followed by a new ADR.

The existing numbering needs a technical correction: the storage ADR filename starts with `0002`, while the document itself is numbered `0003`.
