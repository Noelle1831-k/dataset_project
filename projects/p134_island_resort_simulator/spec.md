# Island Resort Simulator

A deterministic stdin/stdout resort management engine. Blank lines are ignored. `QUIT` or EOF exits with status 0. All failures print one `ERR <CODE>` line and keep the engine alive.

## Commands
- `INIT <capital>` resets all state and history. Capital is an integer from 0 to 1000000000.
- `BUILD <id> <TYPE> <size>` creates a facility. IDs are 1..9999, size 1..9, and TYPE is HOTEL, RESTAURANT, WATER, or SPA. The build cost is deducted. At most 64 facilities are allowed.
- `GUEST <id> <nights> <party> <PREF>` checks in a guest. IDs are 1..9999, nights 1..30, party 1..20, and PREF is a facility type or ANY. A booking fee of `party * 50` is charged. At most 128 guest records are kept.
- `STEP <days>` advances 1..30 days, collecting guest spending, distributing facility income, and paying upkeep. The entire step is one undoable action.
- `UNDO [n]` restores the state before the last n (default 1) successful mutating actions. At most 50 snapshots are retained.
- `REPORT FAC <id>`, `REPORT GUEST <id>`, or `REPORT STATS` prints a facility, guest, or aggregate state report.
- `RANK <k>` prints up to k facilities sorted by descending performance score, then ascending id.

## Economy
Facility metrics by type and size S:
- HOTEL: cost 700+200S, upkeep 40+10S, capacity 4S, appeal 5S
- RESTAURANT: cost 500+150S, upkeep 30+8S, capacity 3S, appeal 4S
- WATER: cost 600+180S, upkeep 35+9S, capacity 2S, appeal 6S
- SPA: cost 650+220S, upkeep 45+11S, capacity 2S, appeal 7S

Daily guest satisfaction is `40 + min(30, total_appeal/10) + preference_bonus - crowding_penalty`, clamped to 0..100. Preference bonus is +10 for ANY, +20 when the preferred type exists, and -15 otherwise. Crowding penalty is `3 * (occupied - capacity)` when occupied exceeds capacity. Daily spend is `party * (50 + satisfaction/2)`. Spending is split among matching facilities by appeal, with the integer remainder assigned to the lowest-id match. All arithmetic is non-negative integer arithmetic except net capital, which may become negative.

## Output
- `OK INIT <capital>`
- `OK BUILD <id> <cost> <capital>`
- `OK GUEST <id> <fee> <capital>`
- `OK STEP <days> <revenue> <upkeep> <net> <capital> <active>`
- `OK UNDO <n> <capital> <day>`
- `FAC <id> <TYPE> <size> <appeal> <capacity> <income> <upkeep>`
- `GUEST <id> <party> <PREF> <nights_left> <stayed> <active> <spent> <avg_happiness>`
- `STATS <day> <capital> <facilities> <capacity> <appeal> <active_guests> <occupied> <revenue_total> <upkeep_total> <net_total> <avg_happiness>`
- `RANK <count>` followed by `R <position> <id> <TYPE> <score> <income>`
