# Ultra Blaster — Model B CLI contract

Deterministic, integer-only space-combat simulation. Input is stdin, one command
per line; blank lines are ignored. `EXIT` or `QUIT` stops with exit code 0.
Malformed input prints `ERR <CODE>` and processing continues.

## Commands

### INIT
`INIT [callsign=ACE] [weapon=mk1] [hull=100] [shield=100] [energy=100] [credits=100]`
Resets the run and journal. callsign is 1-12 letters/digits/underscore and must
start with a letter. weapon is mk1/mk2/mk3 with damage factors 10/13/16.
hull 1..200, shield 0..300, energy 0..300, credits 0..1000.
Output: `OK INIT callsign=<c> weapon=<w> hull=<h> shield=<s> energy=<e> credits=<c> total=0`

### DEPLOY
`DEPLOY [id=E1] [hull=40] [threat=1] [bounty=10]`
Adds one enemy. id is 1-12 letters/digits/underscore, starts with a letter, and
must be unique. hull 1..1000, threat 0..5, bounty 0..500.
Output: `OK DEPLOY id=<id> hull=<h> threat=<t> bounty=<b> total=<n>`

### FIRE
`FIRE target=<id> power=<1..9>`
Costs `power*4` energy. Damage is `power*weapon_factor`. Remaining hull is floored
at zero. A newly destroyed target adds `bounty + threat*5` score and `bounty`
credits. Destroyed targets cannot be fired at again.
Output: `OK FIRE id=<id> damage=<d> hull=<h> destroyed=<0|1> score=<s> energy=<e> credits=<c>`

### BOOST
`BOOST kind=<shield|energy|hull> amount=<1..100>`
Adds amount to the selected stat. Shield and energy cost `amount` credits; hull
costs `amount*2`. Caps are shield/energy 300 and hull 200. A cap overshoot or
insufficient credits changes nothing.
Output: `OK BOOST kind=<k> hull=<h> shield=<s> energy=<e> credits=<c>`

### STEP
`STEP ticks=<1..20>`
Each tick adds 2 energy (cap 300), increments the tick counter, then every alive
enemy deals `threat*2` raw damage in id order. Shield absorbs first, then hull.
Hull is floored at zero. Game-over is sticky for mutating combat commands.
Output: `OK STEP ticks=<n> tick=<t> damage=<raw> hull=<h> shield=<s> energy=<e> credits=<c> gameover=<0|1>`

### UNDO
`UNDO [count=1]`
Restores up to count pre-mutation snapshots (count 1..10). It never crosses the
most recent INIT. If too many are requested nothing changes.
Output: `OK UNDO count=<n> tick=<t> total=<n> score=<s>`

### REPORT
`REPORT [filter=all|alive|destroyed|critical] [sort=id|hull|threat|bounty] [order=asc|desc] [limit=1..50]`
Prints run metrics followed by matching `ROW` lines. Critical means alive with
`hull <= threat*5`. Numeric sorts use id ascending as the tie-break for equal
primary keys; descending reverses only the primary key. limit defaults to 10.
Metrics use integer floor division. median uses the middle value, or the floor
average of the two middle values for an even count. p90 uses ceiling-rank.

Header: `OK REPORT callsign=<c> tick=<t> score=<s> hull=<h> shield=<s> energy=<e> credits=<c> total=<n> alive=<a> destroyed=<d> match=<m> shown=<k> mean_hull=<mh> median_hull=<med> p90_threat=<p> max_threat=<mt> mean_bounty=<mb> outliers=<o>`
Row: `ROW id=<id> hull=<h> threat=<t> bounty=<b> state=<alive|destroyed>`

## Error codes
`ERR SYNTAX` malformed key/value, duplicate key or empty token
`ERR UNKNOWN` unknown command
`ERR ARG <key>` missing, malformed, out-of-range or bad enum argument
`ERR STATE` command needs an active run, or combat after game-over
`ERR EXISTS` duplicate enemy id
`ERR NOTFOUND` unknown enemy id
`ERR TARGET` destroyed target
`ERR ENERGY` insufficient energy
`ERR CREDITS` insufficient credits
`ERR CAP` boost would exceed a stat cap
`ERR UNDO` undo stack too short
