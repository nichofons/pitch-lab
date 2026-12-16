# 0002: Write the streaming pipeline in Rust

**Status:** accepted (2026-12-15)

## Context

The pipeline is a partitioned append-only log, consumers that must produce each output exactly once despite
crashes and redelivery, a fault injector, and a checker that compares stream output with a batch recompute.
Physics and replay are already in C++, and the ML is in Python.

## Decision

Write `pipeline/` as a Rust cargo workspace. Data preparation stays in Python next to the ML code.

## Why

- Correctness of offsets and commits is the hard part, and Rust makes it explicit: `Result` for every I/O
  failure, types that separate "read" from "committed", and no shared mutable state by accident.
- Property tests (`proptest`) fit the invariant naturally: for any seed of injected faults, stream output
  equals batch output.
- The pipeline is shared core, reused by a later project, so it is worth building carefully once.
- It is also deliberate practice in Rust for the author.

## Costs

- A fourth language and toolchain in CI.
- The C++ replay engine and the Rust log talk through files (newline-delimited JSON), not a shared library,
  so there is a serialization boundary to keep in sync. A schema version in every record and a
  cross-language round-trip test cover it.
