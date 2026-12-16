# 0001: Split the data into a public tier and a local-only tier

**Status:** accepted (2026-12-15)

## Context

The most useful data for a per-pitch model is Statcast: release point, velocity, spin and plate location for
every pitch. MLB's terms allow a personal, non-commercial copy but not automated collection, redistribution,
or public derivative works without written permission. Retrosheet has real pitch-result sequences and game
context, free for any use with a notice, but no pitch physics.

## Decision

Everything public (repo, CI, website) uses Retrosheet plus synthetic pitches from public physics. Statcast
work runs only on a local machine, from files downloaded by hand, and only its method is published.

## Consequences

- The public outcome model can't use pitch location or movement. It predicts from count, game state and
  player history only, so it will be less sharp than the local model. That gap is itself a useful result to
  describe (qualitatively).
- Pitch flights on the public site are illustrative, and labeled that way.
- The Statcast code paths still get tested, on synthetic fixtures with the same columns.
