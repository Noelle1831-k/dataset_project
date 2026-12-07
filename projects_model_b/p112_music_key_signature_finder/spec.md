# Music Key Signature Finder — Model B CLI

A deterministic, stdin-to-stdout symbolic music engine. Each track is a named sequence of
absolute note tokens. `ANALYZE` ranks all 24 major/natural-minor tonic candidates with
integer-only scoring, then stores the best key and a basis-point confidence.

## Line protocol
Commands are uppercase and fields are whitespace-separated `key=value` tokens.
Blank lines are ignored. `EXIT` and `QUIT` leave with status 0. All errors print exactly
one `ERR <CODE>` line and processing continues. Fields must not repeat.

- `REGISTER id=<id> notes=<C4,D4,...>` — add a fresh track (1..64 notes).
- `UPDATE id=<id> notes=<...>` — replace notes and clear the prior analysis.
- `REMOVE id=<id>` — delete a track.
- `ANALYZE id=<id>` — infer key; output key, signature, confidence and evidence.
- `FILTER [mode=major|minor] [key=<tonic>] [min_confidence=<0..10000>]` — analyzed tracks.
- `LEADERBOARD n=<1..20> [mode=major|minor]` — confidence ranking.
- `ROLLBACK steps=<n>` — undo the latest n state mutations.

IDs are 1..32 ASCII alphanumerics, `_` or `-`. Note tokens are `A`..`G`, optional one
`#`/`b`, optional octave `0`..`8`. Tonic filters omit the octave. Signatures print as
`0`, `Ns` (sharps) or `Nf` (flats). Values are lowercase `major` or `minor`.

## Inference
For a candidate tonic and mode, the scale is major `0,2,4,5,7,9,11` or natural minor
`0,2,3,5,7,8,10`. Every occurrence contributes 6 (tonic), 4 (third), 5 (fifth), 2
(other scale tone), or -4 (chromatic). The final note on the tonic adds 3, and each
present scale degree adds 2. The raw score is normalized over `6*n + 17` (note maxima,
final-note bonus and seven degree bonuses) and floored to `0..10000` basis points.
Candidates rank by raw score, then fewer accidentals, major before minor, then pitch
class. `signature` is the conventional circle-of-fifths count; negative is flats.

Rollback replays inverse journal entries. It never deletes history from earlier than
the requested suffix, reports the restored revision, and does not create a new entry.

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND id=<id>`, `ERR CONFLICT id=<id>`,
`ERR RANGE steps=<n>`. Invalid commands never terminate the process with a nonzero code.
