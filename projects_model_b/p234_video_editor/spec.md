# p234_video_editor — Model-B specification

Headless, deterministic video-timeline editor. Input is whitespace-separated
`key=value` commands on stdin, one command per line. Blank lines and `EXIT` /
`QUIT` are terminal-safe. Every malformed request prints `ERR <CODE>` and the
process continues; the exit status is always 0.

## Values and entities

- Asset id: 1..20 ASCII letters/digits/underscore. Clip ids are generated as
  `c1`, `c2`, ... and are never supplied by the user.
- Asset kinds: `video`, `audio`, `image`, `text`.
- Asset duration: integer 1..3600000 ms.
- Clip track: `v1`,`v2` for visual kinds, `a1`,`a2` for audio. Defaults are
  `v1` and `a1`.
- Effects: `none`, `blur`, `sepia`, `sharpen`; strength 0..100. `none` must
  have strength 0, other effects have strength 1..100 and default 50.
- Gain is an integer in -1000..1000 basis points.
- Timeline start 0..3600000; trim range must satisfy
  `0 <= in < out <= asset_duration`.

Capacity limits: 128 assets, 512 clips, 512 history versions. Failures use
`ERR FULL`.

## Commands (exactly seven)

`IMPORT id=<id> kind=<kind> dur=<ms>`
Creates an asset. Output:
`OK IMPORT id=<id> assets=<count>`

`PLACE asset=<id> at=<ms> in=<ms> out=<ms> [track=<track>]`
Adds a clip and returns its generated id and trimmed duration:
`OK PLACE id=cN dur=<out-in> clips=<count>`

`MODIFY id=<clip> [at=] [in=] [out=] [track=] [effect=] [strength=] [gain=]`
At least one mutable field is required. Updates atomically. Output:
`OK MODIFY id=cN start=<at> dur=<dur> track=<track> effect=<effect> strength=<s> gain=<g>`

`REMOVE id=<clip>`
Output: `OK REMOVE id=cN clips=<count>`

`ROLLBACK version=<n>`
Restores the complete registry snapshot at version `n` (0 is the initial
empty state), truncates later snapshots, and reports:
`OK ROLLBACK version=<n> assets=<count> clips=<count>`

`FILTER [kind=] [effect=] [min=] [max=] [track=] [sort=] [order=] [limit=]`
Returns matching clips. `min`/`max` are inclusive duration bounds. `sort`
is one of `start,dur,id,effect,asset` (default `start`), `order` is
`asc|desc` (default `asc`), `limit` is 0..512. Primary-key direction is
requested; ties always use start ascending then id lexicographically ascending.
Output:
`OK FILTER count=<n>` followed by one line per clip:
`CLIP id=<id> asset=<asset> kind=<kind> track=<track> start=<start> dur=<dur> effect=<effect> strength=<s> gain=<g>`

`REPORT [top=<0..5>]`
`OK REPORT assets=<n> clips=<n> total_ms=<sum> occupied_ms=<union>
 overlap_ms=<total-union> mean_ms=<floor total/clips> median_ms=<lower-middle>
 p95_ms=<nearest-rank> effects=<count> gain_bp=<sum> density_bp=<occupied*10000/total>`
followed by `TOP rank=<r> asset=<id> ms=<sum> clips=<count>` for up to
`top` assets (default 3), ordered by summed clip duration descending then
asset id ascending.

## Errors

`SYNTAX` unknown/duplicate keys, bad types, bad enum values, missing required
keys. `RANGE` numeric bounds or invalid trim/version. `EXISTS` duplicate asset
id. `NOT_FOUND` missing asset/clip. `STATE` an operation violates current
state (for example a track incompatible with the asset kind). `FULL` capacity
reached. Errors never mutate state or add a journal version.
