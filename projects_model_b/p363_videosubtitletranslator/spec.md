# VideoSubtitleTranslator (Model B)

Line protocol: `VERB key=value ...`; blank lines ignored; EOF/EXIT/QUIT end with exit 0.
Every invalid line prints `ERR <CODE>` and keeps the engine alive.

## Domain
Project fields: `id` (slug), `video`, `src`/`dst` language, `fmt` (srt|vtt),
`cues`, `chars`, `cost`, `rev`, `status`, `coverage` (basis points), `segs`.

* cost = cues*7 + (chars+3)//4  (all integer, non-negative)
* coverage = segs*10000 // cues ; cues must be > 0 for TRANSLATE
* status: open -> partial (0<coverage<10000) -> complete (coverage==10000); lock freezes

## Commands
* `CREATE id=<t> video=<t> src=<t> dst=<t> fmt=<t> cues=<n> chars=<n>` -> `OK id=.. cost=.. status=open`
* `TRANSLATE id=<t> segs=<n>` -> `OK id=.. status=.. coverage=.. segs=..` + `alert=LOW` when coverage<5000
* `REVISE id=<t> cues=<n> chars=<n> [fmt=<t>]` -> `OK id=.. cost=.. rev=.. status=open`
* `LOCK id=<t>` -> `OK id=.. status=locked` (idempotent)
* `ROLLBACK n=<k>` -> `OK rolled=.. size=..`; k>journal -> `ERR RANGE`
* `FILTER [fmt=][status=][src=][dst=][mincues=][maxcues=][by=cues|chars|cost|coverage][k=<n>]`
  -> `ROW id=.. fmt=.. status=.. cues=.. chars=.. cost=.. coverage=..`, then `COUNT n=..`
* `LEADERBOARD k=<n> by=<field>` -> `RANK n=<i> id=.. value=<v>`; ties by id asc
* `REPORT [id=<t>]` -> `STAT count=.. cues=.. chars=.. cost=.. mean=.. median=.. p90=.. outliers=..`
  or `STAT id=.. cues=.. chars=.. cost=.. coverage=.. rev=.. status=.. segs=..`

## Errors (all exit code 0)
`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR NOTFOUND`, `ERR STATE`, `ERR EMPTY`.
