# Music Playlist Generator — line protocol spec

One command per line (tokens split on ASCII whitespace, blank lines ignored,
`QUIT` or EOF exits 0). All arithmetic is exact integer arithmetic.

## Commands

- `ADD <sid> <title> <genre> <mood> <energy> <dur> <pop>`
  Adds a song. energy/pop in 0..100, dur in 1..3600. Prints `OK ADD <sid>`.
- `UPD <sid> <field> <value>`
  Field is one of title, genre, mood (words), energy, dur, pop (integers).
  Prints `OK UPD <sid> <field>`.
- `DEL <sid>` Removes the song and every playlist reference to it.
  Prints `OK DEL <sid>`.
- `GEN <pid> <name> <mood> <genre> <count>`
  `any` wildcard for mood/genre, count 1..50. Ranks matching songs by
  `score = energy*3 + pop*2 + dur/60` (integer floor), ties by higher
  popularity then lexicographically smaller song id. Prints `OK GEN <pid> <n>`.
- `SHOW <pid>` Prints `PLAYLIST <pid> <name> <n>`, then one
  `TRACK <rank> <sid> <title> <genre> <mood> <energy> <dur> <pop> <score>`
  line per track (rank starts at 1), then `END`.
- `LIST <genre> <mood> <min_energy> <max_energy>`
  Prints `LIST <n>`, one `SONG <sid> <title> <genre> <mood> <energy> <dur>
  <pop> <score>` line per match ordered by song id, then `END`.
- `STATS` Prints one line
  `STATS songs=<n> playlists=<p> mean_energy=<e> median_dur=<m> top_genre=<g>`
  where mean_energy is floor(total/count), median_dur is the lower-middle
  average for even counts (integer floor), top_genre breaks count ties by
  lexicographically smallest name and is `-` when the library is empty.
- `UNDO` Reverts the most recent ADD/UPD/DEL/GEN and prints
  `OK UNDO <OP>` (`ERR EMPTY` when the history stack is empty).

## Errors

Always on stdout, exit code stays 0:
`ERR CMD`, `ERR ARGS`, `ERR ID`, `ERR VALUE`, `ERR DUP`, `ERR NOTFOUND`,
`ERR FIELD`, `ERR FULL`, `ERR RANGE`, `ERR EMPTY`.

Limits: 512 songs, 64 playlists, 64 tracks per playlist, 128 history entries.
