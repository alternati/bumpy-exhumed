#!/bin/sh
# A session whose recording is large is committed compressed (sessions/sN/RECORD.OUT.xz:
# recordings are inputs, not game data); this unpacks each one next to itself as RECORD.OUT
# (git-ignored) when missing or older, so the controls glob sessions/*/RECORD.OUT as before.
for X in sessions/*/RECORD.OUT.xz; do
    [ -f "$X" ] || continue
    R=${X%.xz}
    if [ ! -f "$R" ] || [ "$X" -nt "$R" ]; then
        xz -dc "$X" > "$R.tmp" && mv "$R.tmp" "$R" || { echo "FAIL  unpack-sessions: $X does not unpack"; exit 1; }
    fi
done
