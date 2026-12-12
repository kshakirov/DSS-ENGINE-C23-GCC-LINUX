[[English|Research]] | [[Русский|Research-RU]]

# Research

Research pages contain mathematical foundations, hypotheses, experiments and
open questions. Their presence does not mean that a mechanism is accepted or
integrated into the working architecture.

## Content-defined storage

- [[Rabin CDC|Rabin-CDC]] — polynomial arithmetic, rolling fingerprints, boundary rules and validation experiments.

## Execution and I/O

- [[Hybrid Cooperative Execution|DSS-Hybrid-Cooperative-Execution-ADR]] — proposal for combining explicit storage steps with future external-I/O continuations; not accepted or implemented.
- Queueing-theory and stochastic scheduling remain project directions; no policy has been implemented or experimentally validated.

## Open validation work

- prove or independently verify the algebraic properties required of the selected Rabin polynomial;
- verify CDC boundary invariance under arbitrary input fragmentation;
- measure chunk-size distributions on distinct data classes;
- complete the variable-chunk PUT/GET vertical;
- define and test an external readiness mechanism before documenting it as architecture.

Working components are described in [[Architecture]]. Accepted decisions are in
[[Engineering Decisions|Engineering-Decisions]]. Executable work belongs in Issues.

