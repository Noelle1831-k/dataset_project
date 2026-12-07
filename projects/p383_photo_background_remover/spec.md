# Photo Background Remover (symbolic grid engine)

Line protocol on stdin, one response per non-blank command line. Exit 0 on EOF or `QUIT`.
Pixel canvases are integer tone grids (0..255); a mask marks pixels as subject (0) or
background (1). Invalid input prints one `ERR <CODE>` line and never aborts the session.

## Commands

- `DEF <id> <w> <h> <seed>` create canvas, pixels `(r*61 + c*37 + seed*13) % 256`, seed 0..1000,
  w/h 1..64, id unique (else `ERR EXISTS`). Reply `OK DEF <id> <w> <h>`.
- `BG <id> <tol>` background detection: bg tone = floor mean of four corners; pixels with
  `abs(pixel - bgtone) <= tol` become background. tol 0..255. Reply
  `OK BG <id> <bgtone> <bgcount>`.
- `SELECT <id> <x1> <y1> <x2> <y2>` force rectangle (clipped) to subject. Reply
  `OK SELECT <id> <x1> <y1> <x2> <y2> <subjectCount>`.
- `REPLACE <id> <color>` set compositing color, -1 means transparent. Reply
  `OK REPLACE <id> <color>`.
- `CROP <id>` crop to the subject bounding box; `ERR EMPTY <id>` when no subject. Reply
  `OK CROP <id> <x1> <y1> <x2> <y2> <neww> <newh>`.
- `QUERY <id>` reply `IMG <id> <w> <h> <subject> <background> <ratioBps> <meanTone> <bbox>`
  where bbox is `x1,y1,x2,y2` or `-`; ratio is subject pixels per 10000 canvas pixels (floor),
  meanTone is floor mean of subject tones (0 when empty).
- `TOP <k>` rank images by ratio desc, then id asc; first line `TOP <count>`, then
  `<rank> <id> <ratio> <subject>`.
- `STATS` reply `STATS images=<n> pixels=<p> subject=<s> background=<b> mean=<m>` (floor mean).
- `UNDO` revert the most recent state-changing command (`ERR EMPTY_UNDO` if none). Reply
  `OK UNDO <OP>`.

## Error codes
`ERR SYNTAX`, `ERR ARGS`, `ERR RANGE`, `ERR UNKNOWN`, `ERR EXISTS <id>`, `ERR NOTFOUND <id>`,
`ERR EMPTY <id>`, `ERR EMPTY_UNDO`.
