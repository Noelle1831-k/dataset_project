# FitnessCoach (Model-B) protocol spec

stdin -> stdout, one command per line; blank lines ignored; `EXIT`/`QUIT`/EOF stop with exit 0.
Every line is `CMD key=value ...`; keys are lowercase alnum, unique, order-free. Invalid input prints `ERR <CODE>`, exit stays 0.

## Commands
- `REGISTER id= goal= level=1..5 equip= minutes=15..120` -> `OK REGISTER id= goal= users=`
- `ADDEX id= name= muscle= level=1..5 equip= dur=5..90` -> `OK ADDEX id= count=`
- `REMOVEEX id=` -> `OK REMOVEEX id= count=`
- `PLAN id= weeks=1..4 days=1..5` -> `PLAN ...` header, one `DAY` line per session, closing `OK PLAN ... pool=`
- `LOG id= ex= reps=1..50 load=0..500` -> `OK LOG user= ex= volume= sessions= total=`
- `REPORT id=` -> single `REPORT ...` line with mean/median/p90/best/muscles/plan
- `SEARCH [muscle=] [level=] [equip=] [maxdur=]` -> sorted `EX` lines + `OK SEARCH count=`
- `BOARD n=1..20 [goal=]` -> `RANK pos= ...` lines + `OK BOARD count=`
- `ROLLBACK` -> `OK ROLLBACK step= depth=` (restores snapshot taken before last successful mutation)

## Domain
muscles CHEST BACK LEGS CORE ARMS CARDIO; goals STRENGTH FATLOSS ENDURANCE MOBILITY;
equipment NONE DB BAR MACH CARDIO (client ANY accepted). Exercise is usable when
`ex.level <= user.level` and (`ex.equip == NONE` or `user.equip == ANY` or equip equal).
PLAN cycles a goal focus list; per session picks up to 3 usable exercises sorted by
focus match desc, duration desc, id asc. Volume = reps * load (integer kg).

## Codes
SYNTAX BAD_KEY DUP_KEY MISSING TOO_MANY BAD_ARG RANGE DUP NOT_FOUND NOT_ELIGIBLE
NO_EXERCISES NO_HISTORY UNKNOWN_CMD. History depth cap 16 (oldest dropped); per-client
session sample cap 64 (oldest dropped). All arithmetic is non-negative integer math.
