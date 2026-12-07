# Roleplay Kingdom (Model B)

A deterministic stdin/stdout kingdom simulator. Seven domain verbs plus EXIT:
REGISTER, BUILD, ACT, STEP, DIPLOMACY, QUERY, ROLLBACK.

State is integer-only: resources are clamped to 0..2,000,000; stability is
0..100. QUERY multiplexes state, report, filter, leaderboard and metrics.
Every successful mutation is journaled; ROLLBACK steps=N restores N prior
snapshots. Invalid input prints one `ERR <CODE>` line and never exits nonzero.
