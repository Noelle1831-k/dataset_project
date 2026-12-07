# Photo Focus Enhancer — Model-B CLI Spec

Pure stdin -> stdout line protocol. Blank lines are skipped. `EXIT`, `QUIT` or EOF
stop the engine with exit code 0. Every malformed or out-of-policy line answers
`ERR <CODE>` and the engine keeps running.

## Assets

`REGISTER id=<id> w=<1..4096> h=<1..4096> base=<0..1000> [intensity=<0..100>]`
creates an asset with an empty focus sample track. `id` is 1..24 chars from
`a-z 0-9 _`. Duplicate ids are rejected. Default intensity is 60.

`FEED id=<id> v=<n1,n2,...>` loads 1..64 integer focus samples, each in
`[-1000,1000]`, replacing the current track.

`ENHANCE id=<id> [strength=<0..100>]` applies one deterministic unsharp-mask
pass and appends a journal snapshot: for sample `s[i]` with edge-clamped
neighbours `l` and `r`, `delta = trunc((2*s[i] - l - r) * strength / 100)` and
the result is clamped to `[-1000,1000]`. The applied strength becomes the asset
intensity.

`METRICS id=<id>` reports `mean`, `median`, `p90`, `contrast = max-min`,
`score = clamp(base + trunc(avg_grad * intensity / 100), 0, 1000)` where
`avg_grad = trunc(sum |s[i]-s[i-1]| / (n-1))` (0 for a single sample).
Verdict bands: `score >= 700 SHARP`, `>= 400 CLEAR`, `>= 200 SOFT`, else
`BLURRY`.

`FILTER key=<score|mean|contrast> min=<int> [max=<2000>|int] [order=<asc|desc>]
[limit=<0..1000>]` scans assets that hold samples. Bounds are inclusive on
both ends. Rows sort by the chosen metric then by id ascending, inverted by
`desc` only on the metric. `limit=0` means no cap.

`ROLLBACK id=<id> [steps=<1..16>]` pops `steps` journal snapshots and restores
that sample track.

`INSPECT id=<id>` prints the asset descriptor, current score and history depth.

## Arithmetic

All maths is integer and truncates toward zero for a positive divisor. No
floating point anywhere. Output ordering is fully deterministic.

## Codes

`SYNTAX` malformed field or unknown key, `BAD_ARG` bad id or non-integer,
`OUT_OF_RANGE` value outside its band, `DUP_ID`, `NOT_FOUND`, `NO_SAMPLES`,
`NO_HISTORY`, `UNKNOWN_CMD`, `EMPTY` for a command with no fields.
