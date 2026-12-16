# Pitch Lab

Pitch-by-pitch baseball replays with physics you can check, outcome probabilities shown before each pitch
resolves, and commentary that cites its sources.

> **Status:** early development (v1 milestone 1 of 6). The demo arrives with milestone 6.

## What it is

- **C++ pitch physics.** Each pitch flight is computed from its release parameters, and a test checks that it
  reaches its recorded plate location within 1 inch.
- **A Rust streaming pipeline.** Games are replayed through a partitioned log and a scoring consumer. With a
  consumer crash, redelivery or reordering injected, the output must still equal a batch recompute.
- **An XGBoost outcome model.** It predicts ball, called strike, swinging strike, foul or in play from what
  was known before the pitch, compared against simpler baselines, with time-based splits and calibration.
- **Grounded commentary.** Claude writes short notes on key at-bats, and a validator rejects any claim that
  doesn't cite the pitches it's about.
- **A stylized 3D view** in WebGPU from behind the pitcher, with an accessible pitch table as an equal
  alternative.

## Docs

- [Design](docs/design.md): components, invariants and v1 scope
- [Data sources and terms](docs/data-terms.md): what is public, what stays local, and why
- [Decision records](docs/decisions/README.md)

## Data notice

Real game data comes from Retrosheet:

> The information used here was obtained free of charge from and is copyrighted by Retrosheet. Interested
> parties may contact Retrosheet at "www.retrosheet.org".

Pitch flights on the public site are synthetic, generated from textbook physics. Statcast data is used only
locally for personal research and is never included in this repository. Team and player names appear only as
plain data; Pitch Lab is not affiliated with MLB or any club.

## License

[MIT](LICENSE) for the code. Data keeps its own terms; see [data-terms.md](docs/data-terms.md).
