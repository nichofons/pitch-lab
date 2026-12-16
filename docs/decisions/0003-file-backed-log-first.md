# 0003: Start with a file-backed log behind a trait

**Status:** accepted (2026-12-15)

## Context

A networked log (NATS JetStream, Redpanda) is the realistic choice, but it needs a running server, which
makes tests slower and less deterministic, and it adds hosting work before anything else exists.

## Decision

v1 implements the log as one append-only file per partition, behind a `Log` trait with `append`, `read_from`
and `commit` operations. A JetStream implementation comes later behind the same trait.

## Consequences

- The replay invariant can be tested in CI in milliseconds, across many fault seeds.
- Nothing in v1 shows behaviour that only a networked log has (partitions on several nodes, consumer-group
  rebalancing). That is the networked log's milestone, not v1's.
