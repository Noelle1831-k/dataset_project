# Solar System Explorer (Model-B)

Pure stdin -> stdout line protocol. Blank lines are ignored. Every malformed
operation prints `ERR <CODE>` and the process continues with exit code 0.
`EXIT`, `QUIT`, or EOF terminates successfully.

## Fixed world
Bodies and travel distances: MERCURY 10, VENUS 20, EARTH 30, MOON 35, MARS 45,
JUPITER 70, IO 75, EUROPA 78, SATURN 95, TITAN 100, URANUS 120, NEPTUNE 145.
Route fuel cost is `max(2, abs(dist[from] - dist[to]) // 3)`.
Scan mode multipliers: ORBIT 5000, LAND 10000, DEEP 15000 basis points applied
to a body's science base. Laboratory level adds 10 percent per level to the
rounded base gain. DEEP scans damage hull by `base // 20` and need hull >= 10.
Fuel and hull reserve alerts fire at values <= 20.

## Commands
- `INIT id=<ID> fuel=<0..400> hull=<1..100> credits=<0..5000> at=<BODY>`
- `MOVE id=<ID> to=<BODY>`
- `SCAN id=<ID> mode=<ORBIT|LAND|DEEP>`
- `UPGRADE id=<ID> module=<FUEL|HULL|LAB>` costs FUEL 100, HULL 80, LAB 150
- `REPORT [id=<ID>] [sort=<SCIENCE|FUEL|HULL|ID>] [order=<ASC|DESC>] [top=<1..50>] [body=<BODY>]`
- `ROLLBACK n=<1..100>` undo the last n successful mutations
- `EXIT` / `QUIT`

Successful mutations are journaled before they alter state. Reports and failed
commands are not journaled. Ranking is deterministic: requested key, then ID
ascending. Integer mean is `sum // count`; even median is `(a+b) // 2`.
