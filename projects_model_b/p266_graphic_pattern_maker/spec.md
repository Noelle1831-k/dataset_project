# Graphic Pattern Maker (Model B)

A pure stdin/stdout symbolic pattern-layer engine. Every pattern is an integer-scaled layered design.

## Commands
DEFINE id motif scale rotation opacity blend tiles
UPDATE id [motif] [scale] [rotation] [opacity] [blend] [tiles]
REMOVE id
ROLLBACK steps
FILTER [motif] [blend] [min_scale] [max_scale] [min_opacity] [max_opacity] [min_score] [max_score] [sort] [order] [limit]
LEADERBOARD [k]
REPORT

All mutations are journaled before application. ROLLBACK restores the last N pre-mutation snapshots.
Scores are exact integers: scale*4 + abs(rotation)*2 + opacity//50 + tiles*25.
Errors print one ERR line and processing continues; EOF/EXIT/QUIT exits zero.
