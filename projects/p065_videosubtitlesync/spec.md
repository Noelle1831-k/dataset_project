# VideoSubtitleSync

Headless line protocol engine for subtitle/video synchronization.

Commands:
- LOAD <track_id> <hash> <fps> <cueCount>
- CUE <track_id> <startMs> <endMs> <text_hash>  (append cue)
- SHIFT <track_id> <offset_ms>
- DRIFT <track_id> <factor_bp>  (basis points; end time scaled)
- QUERY <track_id> <from_ms> <to_ms>
- STATS <track_id>
- TOP <n>
- UNDO
- INFO  (active track count and total synchronized duration)
- DROP <track_id>

All arithmetic integer. Offsets may be negative. ERR codes on stdout.
