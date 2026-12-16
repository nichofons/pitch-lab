# Data sources and terms

This page says where Pitch Lab's data comes from, what each source allows, and how the project stays
inside those terms. It is part of the design: what the public site can show depends on it.

## Sources

| Source | What it gives | Terms | How Pitch Lab uses it |
|---|---|---|---|
| [Retrosheet](https://www.retrosheet.org/) | Play-by-play and pitch-by-pitch result sequences (ball, strike, foul, in play) with full game context | Free for any use, provided the notice below appears prominently | **Public tier.** Game context, pitch sequences, and the public outcome model |
| Synthetic pitch generator (this repo) | Pitch flights from textbook physics and pitch archetypes | Original work, MIT license | **Public tier.** Illustrative flights on the public site |
| Statcast via [Baseball Savant](https://baseballsavant.mlb.com/) | Per-pitch physics: release point, velocity, spin, trajectory fit, plate location | The [MLB.com Terms of Use](https://www.mlb.com/official-information/terms-of-use) allow one copy for personal, non-commercial use. They prohibit automated collection, and they require MLB's written permission to display, distribute or make derivative works | **Local tier only** (below) |
| Third-party Statcast mirrors (e.g. on Kaggle) | The same data | A mirror's license label can't relicense MLB's data | Treated exactly like Statcast |

## Three tiers

1. **Public.** Retrosheet data and synthetic pitches. Everything in the repo, in CI, and on the website comes
   from this tier.
2. **Local.** Statcast files a person downloads by hand, for personal non-commercial use, into
   `data/local/statcast/` (gitignored). The Statcast-trained model, its evaluation and real-trajectory replays
   run only on that machine. The repo contains the code and a written description of the method. It contains no
   Statcast rows, Statcast-derived numbers, tables, model weights, or screenshots and recordings of local
   replays.
3. **Permission.** Publishing a Statcast-derived model or replays would need MLB Advanced Media's written
   permission. Pitch Lab doesn't do this.

Rules that follow from this:

- No scripted downloads from Baseball Savant: no `pybaseball`, no scrapers, no CI jobs that fetch Statcast.
- CI tests the Statcast code paths on synthetic fixtures with the same columns, never on real rows.
- Labels on the site say plainly when a pitch flight is synthetic.

## Names and trademarks

Team and player names appear only as plain text data. There are no MLB or club logos, wordmarks, uniforms or
team color schemes, and the 3D figures are generic and unnamed. All art, type and layout are original; the
asset list in `web/ASSETS.md` (from M1.6) records where every asset came from.

## Retrosheet notice

Retrosheet's terms require the following statement to appear prominently wherever its data is used. It
appears in the README and on every page of the site that shows Retrosheet data.

> The information used here was obtained free of charge from and is copyrighted by Retrosheet. Interested
> parties may contact Retrosheet at "www.retrosheet.org".
