# Shape Transformer (Model-B)

Pure stdin -> stdout line protocol. One command per line; tokens are separated by
ASCII whitespace. Command words are case-insensitive. Arguments are `key=value`.
Blank lines are ignored. `EXIT` (or `QUIT`) ends the process with status 0.

## Shape model

Each shape has an integer identity (`id`, alphanumeric plus `_`, 1..16 chars),
a type (`rect`, `circle`, or `polygon`), an origin, and a transform stack.
Dimensions are integer units: rectangle/polygon `w,h` (1..10000), circle `r`
(1..10000). Polygon `sides` defaults to 5 and must be 3..12. Origins are
-10000..10000. Scale is an absolute percentage 10..400, rotation is normalized
to 0..359, skew is -80..80, and distortion is 0..50.

The nominal area is `w*h` for rectangles, `floor(314*r*r/100)` for circles, and
`floor(w*h*sides/4)` for polygons. Effective area is one integer floor:

`nominal * scale * (100 + abs(skew)) * (100 - distort) / 1000000`

Status is `tiny` below 100, `large` above 2000000, otherwise `normal`.

## Commands

`REGISTER id=... type=... [x=0] [y=0] (w=... h=... [sides=5] | r=...)`
`TRANSFORM id=... op=move dx=... dy=...` (at least one delta)
`TRANSFORM id=... op=scale factor=...`
`TRANSFORM id=... op=rotate angle=...`
`TRANSFORM id=... op=skew sx=...`
`TRANSFORM id=... op=distort amount=...`
`REMOVE id=...`
`ROLLBACK version=...`
`INSPECT id=...`
`FILTER [type=...] [min_area=...] [max_area=...] [sort=area_desc|area_asc|id_asc|id_desc] [top=1..100]`
`REPORT [top=1..10]`

Successful mutations append a journal snapshot and print `OK ... version=...`.
`ROLLBACK` restores that snapshot and truncates later history. Invalid input
prints exactly one `ERR CODE` line and never terminates the loop. Filter rows
are sorted deterministically (ties by id) and are bounded by `top`.
