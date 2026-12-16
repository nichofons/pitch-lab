#!/usr/bin/env bash
# Fails if the repository tracks data files or code that scrapes Statcast.
# See docs/data-terms.md for the rules this enforces.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

status=0

# 1. Nothing under data/ except its README.
tracked=$(git ls-files data | grep -vx 'data/README.md' || true)
if [[ -n "$tracked" ]]; then
  echo "error: files under data/ must not be committed:" >&2
  echo "$tracked" >&2
  status=1
fi

# 2. No large tabular data files anywhere (test fixtures must stay small and synthetic).
big=$(git ls-files -z '*.csv' '*.parquet' '*.feather' '*.zip' '*.EV?' \
  | xargs -0 -r du -k | awk '$1 > 256 { print $2 " (" $1 " KiB)" }')
if [[ -n "$big" ]]; then
  echo "error: data files over 256 KiB are not allowed in the repo:" >&2
  echo "$big" >&2
  status=1
fi

# 3. No automated Statcast collection.
if git grep -n -I -i -E 'pybaseball|baseballsavant\.mlb\.com/(statcast_search|feed)' -- \
  ':!docs/' ':!scripts/check-data-guard.sh' ':!README.md' ':!data/README.md'; then
  echo "error: automated Statcast collection is not allowed (see docs/data-terms.md)" >&2
  status=1
fi

if [[ $status -eq 0 ]]; then
  echo "data guard: ok"
fi
exit $status
