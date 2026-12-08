# Fare Comparator CLI (Model-B)

Line protocol: one command per line, blank lines ignored, `EXIT` or `QUIT` stops.
Tokens are space separated; arguments use `key=value`. All money is integer cents.

Commands:
- `REGISTER provider=<id> mode=<bus|rail|taxi|rideshare> base=<cents> km=<cents/km> min=<cents/min>`
- `UPDATE provider=<id> discount=<basis_points 0..9000>`
- `QUOTE route=<id> distance_m=<1..1000000> duration_s=<1..86400>`
- `FILTER mode=<mode> max_fare=<cents 0..100000000>`
- `LEADERBOARD k=<1..20>`
- `ROLLBACK steps=<1..1000>`
- `REPORT`

Fare: `base + floor(km*distance_m/1000) + floor(min*duration_s/60)`, then the
provider discount in basis points is deducted with floor division. A quote ranks
registered providers by `(fare, provider id)`; rank 1 is the winner. Filtering
uses the historical quote snapshots. Leaderboard counts rank-1 quotes only.
All errors print one `ERR <CODE>` line and the process keeps running.
