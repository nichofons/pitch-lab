# Pitch Lab design

Pitch Lab replays baseball games pitch by pitch. For each pitch it shows, before the pitch resolves, a
model's probabilities for what happens next (ball, called strike, swinging strike, foul, or the ball put in
play). Then it draws the ball's flight in a stylized 3D view from behind the pitcher. Short written
commentary explains the key at-bats, and every claim in it cites the pitches it is about.

The project is a set of small, separately testable parts held together by three invariants. If one of them
breaks, a test fails.

## The three invariants

1. **Trajectory invariant.** A pitch drawn on screen is computed from its release parameters by the C++
   physics code, and it must reach its recorded plate location within a stated tolerance: 1 inch for
   the constant-acceleration model. The graphics show the physics, not an animation that only looks
   right.
2. **Replay invariant.** Replaying a game through the streaming pipeline, including faults such as a consumer
   crash, redelivery or reordering, must produce exactly the same scored pitches as a batch recompute
   over the whole game.
3. **Prediction invariant.** Probabilities shown for a pitch are computed only from what was known before
   that pitch, by the same model version the reports describe. The leakage audit (`docs/model.md`, from M1.4)
   lists every feature and why it is pre-pitch.

## Components

```mermaid
flowchart LR
  RS["Retrosheet event files"] --> DP["data-prep (Python)<br/>canonical pitch events"]
  SC["Statcast CSVs<br/>(local only)"] -.-> DP
  DP --> RE["replay (C++)<br/>virtual clock"]
  RE --> PH["physics (C++)<br/>trajectory + invariant check"]
  PH --> LOG[("pipeline (Rust)<br/>partitioned event log")]
  LOG --> CON["pipeline (Rust)<br/>idempotent scoring consumer"]
  MOD["model (Python)<br/>XGBoost + baselines"] -->|"model artifact"| CON
  CON --> OUT[("scored pitches")]
  OUT --> COM["commentary (Python)<br/>Claude + citation validator"]
  OUT --> WEB["web (Astro + WebGPU)"]
  COM --> WEB
  FI["fault injector"] -.-> LOG
  CHK["stream == batch checker"] -.-> OUT
```

| Folder | Language | Role | Shared core? |
|---|---|---|---|
| `physics/` | C++20 | Pitch trajectories, plate-crossing solver, synthetic pitch generator | No |
| `replay/` | C++20 | Replays an event file on a virtual clock at 1× to 100× speed | **Yes** |
| `pipeline/` | Rust | Partitioned append-only log, idempotent consumer, fault injector, stream == batch checker | **Yes** |
| `data-prep/` | Python | Parses Retrosheet (and, locally, Statcast) into canonical pitch events | No |
| `model/` | Python | Features, baselines, XGBoost, calibration, reports | No |
| `commentary/` | Python | Builds structured facts, asks Claude for commentary, validates every citation | Validator: **yes** |
| `web/` | TypeScript | Static Astro site: game page, accessible pitch table, WebGPU view | Shell: **yes** |

"Shared core" parts are meant to be reused later by a hockey project with the same backbone. They may not
import anything baseball-specific; a test enforces this once there is code to check. They are kept as
folders in this repo, not a separate library, until a second project actually uses them.

### Why four languages

Each language is there because it fits its job, not to collect languages:

- **C++** for the physics integrator and the real-time replay loop: fixed timesteps, tight numeric code,
  sanitizers and fuzzing.
- **Rust** for the fault-tolerant pipeline: the log, offsets and exactly-once output are where ownership and
  explicit error handling pay off. See [ADR 0002](decisions/0002-rust-pipeline.md).
- **Python** for data preparation and machine learning, where the libraries are.
- **TypeScript** for the browser.

The boundaries between them are files: newline-delimited JSON with a schema version, so each part can be
tested alone with fixtures.

## Data tiers

What may be published depends on where the data came from. The short version (full details in
[data-terms.md](data-terms.md)):

| Tier | Data | Where it can go |
|---|---|---|
| Public | Retrosheet (with its notice), synthetic pitches from public physics | Repo, CI, website |
| Local | Statcast, downloaded by hand for personal use, and anything derived from it | This machine only |
| Permission | Statcast-derived models and replays | Only with MLB's written permission |

So the public site shows real game sequences from Retrosheet, a model trained on Retrosheet, and
**illustrative** synthetic pitch flights, clearly labeled as such.

## v1 scope

v1 is a thin slice through every part. Depth comes in later milestones.

| Milestone | Ships |
|---|---|
| M1.1 | Repo skeleton, docs, CI for all four stacks |
| M1.2 | Constant-acceleration trajectory, plate-crossing solver, synthetic generator with 4 pitch archetypes, trajectory invariant in CI, a fuzzed parser |
| M1.3 | Retrosheet normalizer, replay engine, file-backed Rust log, stream == batch test with a consumer crash |
| M1.4 | Public outcome model (frequency table vs XGBoost, time-based splits, per-class reliability), local-only Statcast variant |
| M1.5 | Cited commentary for 10 at-bats of one featured game, with a validator |
| M1.6 | Game page, accessible pitch table, WebGPU view with HUD and info cards, Canvas fallback, accessibility and performance checks, deploy |

Later milestones: a deeper model (two-stage model, SHAP on the cards, full leakage audit), deeper physics (RK4
drag and Magnus with a convergence study), game-like graphics, a commentary eval suite, and a networked log
(NATS JetStream) with a full chaos suite.

## Things v1 leaves out on purpose

- **No server.** The site is static. The browser replays precomputed JSON on its own virtual clock.
- **No networked log yet.** v1's log is a set of files behind a trait, which keeps tests deterministic and
  fast. The JetStream implementation comes later behind the same trait.
- **No in-browser model.** Probabilities are precomputed in the pipeline. Running the model in the browser
  (with a parity test) is a later what-if feature.
- **No C++ in the browser.** Evaluating a constant-acceleration trajectory takes a few lines of TypeScript;
  a parity test against the C++ output keeps the two in step. Compiling the C++ to WebAssembly is
  worth it only once the browser needs the RK4 integrator.
