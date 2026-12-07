# Kingdom Conquest - deterministic CLI specification

One command per stdin line, one or more stdout lines per command. Blank lines are
ignored. `EXIT`, `QUIT`, or EOF terminates with exit code 0. Unknown commands emit
`ERR UNKNOWN`. Invalid input never terminates the process; every error line is
`ERR <CODE>` with codes SYNTAX, ARG, RANGE, STATE, CONFLICT, NOT_FOUND, RESOURCE,
EMPTY, UNKNOWN, and still exits 0 at EOF.

## World map (fixed, 8 provinces)

`id name defense income loot`

```
1 Greenfields  40  25 120
2 Riverwatch   70  40 200
3 Iron Hills  110  60 320
4 Sun Coast   150  85 450
5 Frost Pass  200 110 600
6 Ember Plain 260 140 800
7 Crownlands  340 190 1100
8 Ashen Throne 430 250 1500
```

## Kingdom state

gold, food, wood, population, land, owned provinces (set of ids), buildings
(`farm`, `market`, `lumber`, `barracks`), army (`infantry`, `archer`, `cavalry`),
turn, and counters (wins, losses, marches, develops, steps, undos).

Troops `= inf + arc + cav`. Capacity `= 50 + land*10 + barracks*20`.
Costs per built item: farm (20g,40w), market (30g,60w), lumber (50g,20w),
barracks (50g,70w); per trained soldier: infantry (15g,10f), archer (25g,15f),
cavalry (40g,25f). Tick yields: farm +30 food, market +18 gold, lumber +25 wood.
Score `= gold + food + wood + 2*pop + 25*land + 4*troops + 250*owned
+ 20*farm + 25*market + 15*lumber + 40*barracks`.

## Commands

`INIT gold=<n> food=<n> wood=<n> pop=<n> land=<n>` - every key optional; defaults
600/400/300/120/6; ranges 0..1000000 for resources, 0..100000 for pop, 1..100 for
land. Re-INIT is `ERR CONFLICT`; unknown keys are `ERR ARG`. Reply
`OK INIT turn=1 gold=.. food=.. wood=.. pop=.. land=.. cap=..`.

`DEVELOP kind=<kind> n=<k>` - n defaults to 1, range 1..500. Kind is one of
farm/market/lumber/barracks/infantry/archer/cavalry. Unknown kind or missing kind
is `ERR ARG`; unknown key `ERR ARG`; insufficient resources `ERR RESOURCE`; unit
training beyond capacity `ERR RANGE`. Reply
`OK DEVELOP kind=.. n=.. gold=.. food=.. wood=.. troops=.. cap=..`.

`MARCH target=<id> inf=<n> arc=<n> cav=<n>` - troop keys default 0. Validation
order: missing target -> ARG; id outside 1..8 -> NOT_FOUND; province already owned
-> CONFLICT; negative count or count above available -> RANGE; zero total -> ARG.
Battle power `= 3*inf + 5*arc + 8*cav`, province defense `d`. If `power >= d` the
march wins, `losses = (d * sent) // (power + d)`, survivors return home,
`gold += loot`, province is annexed, `land += 2`. Otherwise all sent troops are
lost. Reply `OK MARCH target=.. result=win|loss power=.. def=.. losses=..
survivors=.. loot=.. owned=..`.

`STEP n=<k>` - k defaults 1, range 1..50, applied k ticks. Each tick:
```
gold += market*18; food += farm*30; wood += lumber*25
food -= pop//10 + troops//2; gold -= troops//4
if food < 0: food = 0; pop = pop - pop//20
else: pop = min(pop + land*3 + 1, land*40)
if gold < 0: gold = 0
turn += 1
```
Reply `OK STEP turn=.. gold=.. food=.. wood=.. pop=.. troops=..`.

`UNDO` - restores the snapshot taken before the most recent successful mutating
command (INIT, DEVELOP, MARCH, STEP). No snapshot is `ERR EMPTY`; any argument is
`ERR ARG`. Reply `OK UNDO op=<restored-op> turn=.. gold=.. food=.. wood=..`.

`FILTER owned=any|yes|no min_def=<n> sort=def|income|loot|id top=<k>` - defaults
any/0/def/0; min_def 0..10000, top 0..100. Sorted provices: numeric sorts are
descending with id ascending as tie-break; sort=id is id ascending. top=0 means
all. Reply `OK FILTER count=<n>` then per province
`T rank=.. id=.. name=.. def=.. income=.. loot=.. owned=0|1`.

`REPORT` - no arguments. Emits five lines:
```
REPORT turn=.. gold=.. food=.. wood=.. pop=.. land=.. troops=.. owned=.. score=..
REPORT ARMY inf=.. arc=.. cav=.. cap=..
REPORT BUILD farm=.. market=.. lumber=.. barracks=..
REPORT METRIC count=.. total_income=.. mean_def=.. median_def=.. p90_def=.. outliers=.. top_id=..
REPORT OPS wins=.. losses=.. marches=.. develops=.. steps=.. undos=..
```
Metric inputs are the defense values and incomes of owned provinces. Mean is
floor(total/count); median is the lower median `sorted[(count-1)//2]`; p90 is
`sorted[((count-1)*9)//10]`; outliers count defenses strictly above `2*mean`;
top_id is the owned province with the largest income (smallest id on ties, 0 if
none). `EXIT`/`QUIT` take no arguments and produce no output.
