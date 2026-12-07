# Trend Analysis - Model B

Line protocol over stdin/stdout. Blank lines are ignored. `EXIT` and `QUIT`
stop with status 0. Every rejection prints one `ERR <CODE>` line and continues.

Commands:
- `TRACK id=<id> topic=<word> category=<cat> sentiment=<int> reach=<int> engagement=<int>`
- `UPDATE id=<id> [topic=...] [category=...] [sentiment=...] [reach=...] [engagement=...]`
- `REMOVE id=<id>`
- `ROLLBACK steps=<1..50>` (steps defaults to 1)
- `FILTER [id=] [category=] [min_reach=] [max_reach=] [min_score=] [max_score=] [sentiment=] [sort=score|reach|sentiment|id] [order=asc|desc] [limit=]`
- `LEADERBOARD [category=] [k=]`
- `REPORT`

Categories: politics, sports, entertainment, technology, health, business.
IDs: 1..16 ASCII alnum/underscore. Topics: 1..32 ASCII alnum/underscore/hyphen.
Ranges: sentiment -100..100; reach/engagement 0..1000000; capacity 500.
Score = floor((reach*7 + engagement*3)/10) + (sentiment+100)*50.
All reported means/medians/percentiles are floor integers. Leaderboard sorting
uses score descending then id ascending. Filter ties always use id ascending.
This file is descriptive only; the Python reference is authoritative for output.
