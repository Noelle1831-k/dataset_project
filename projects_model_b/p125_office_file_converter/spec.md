# Office File Converter (Model B)

Line protocol CLI. Reads stdin until EOF, `EXIT` or `QUIT`; blank lines are ignored.
All arithmetic is integer and all collection ordering is explicit.

## Records
`id kind src dst size_kb priority status score attempts`
- kind: `doc`, `sheet`, `slide`, `image`
- formats: doc uses `docx|pdf`; sheet `xlsx|csv`; slide `pptx|pdf`; image `png|jpg`
- priority `0..5`; size `1..1000000`; status `queued|converted|failed`
- score `0..1000`; attempts `0..999`

## Commands
- `REGISTER id kind src dst size [priority]` -> `OK REGISTER id=<id>`
- `UPDATE id field=value...` (priority, size, dst, status) -> `OK UPDATE id=<id> changes=<n>`
- `REMOVE id` -> `OK REMOVE id=<id>`
- `CONVERT id [fast|balanced|quality]` -> `OK CONVERT id=<id> score=<n> status=converted`
- `ROLLBACK [steps]` -> `OK ROLLBACK steps=<n> records=<n>` (default 1)
- `FILTER key=value...` supports kind/src/dst/status/min_size/max_size/min_score/sort/order/top
  -> `REC ...` rows and `OK FILTER n=<n>`
- `REPORT` -> one deterministic `METRICS ...` line
- `INSPECT id` -> one `ITEM ...` line
- `EXIT` -> exit status 0

Mutations snapshot registry state before success. Journal keeps the newest 50 snapshots.
Invalid input prints `ERR <CODE>` and continues; exit status stays 0.

## Conversion score
Base by kind: doc 800, sheet 850, slide 780, image 900.
Profile: fast -80, balanced 0, quality +120.
Efficiency: `max(0, 100 - size_kb // 1000)`. Clamp total to `0..1000`.

## Filtering
Keys must be known. Sort keys: `id,kind,src,dst,size,priority,status,score`; default `id asc`.
Ties always use id ascending even when the primary sort is descending. `top` is `0..100`.
