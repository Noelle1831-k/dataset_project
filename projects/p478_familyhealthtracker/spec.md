# FamilyHealthTracker CLI Specification

All values are integers. Input is a whitespace-delimited line protocol on stdin.
Blank lines are ignored. `QUIT` or EOF exits with status 0. Invalid requests print
one `ERR <CODE>` line and processing continues. Successful state changes print
one `OK ...` line. IDs/names are single ASCII tokens.

## Commands

### MEMBER ADD <mid> <name> <age>
Create a family profile. mid matches `[A-Za-z0-9_]{1,16}`, name matches
`[A-Za-z][A-Za-z0-9_-]{0,15}`, age is 0..120. Output `OK MEMBER <mid>`.
Errors: E_ARGS, E_ID, E_NAME, E_AGE, E_DUP, E_FULL.

### MEMBER SET <mid> <name> <age>
Update name and age of an existing member. Same syntax/range checks.
Output `OK MEMBER <mid>`. Errors include E_NOENT.

### MEMBER DEL <mid>
Delete a profile only when it has no vitals, goals, or events.
Output `OK MEMBER <mid>`. Errors: E_NOENT, E_NOTEMPTY.

### VITAL <mid> <kind> <value>
Append a measurement. kind is W (weight in 0.1 kg), H (height cm), SYS, or DIA.
Ranges: W 200..3000, H 50..250, SYS 60..260, DIA 30..160.
Output `OK VITAL <mid> <kind> <value>`. Errors: E_NOENT, E_KIND, E_VALUE, E_FULL.

### GOAL <mid> <kind> <target> <deadline>
Insert or replace a metric goal. target uses the same range as the vital kind;
deadline is 0..1000. Output `OK GOAL <mid> <kind>`.
Goal is MET when latest value exists and (kind H: latest >= target, otherwise
latest <= target). Otherwise PENDING, or NODATA without a measurement.

### EVENT <eid> <mid> <day> <type> <duration>
Create an event. eid matches `[A-Za-z0-9_]{1,12}`, day 0..1000, type is one of
M (medical), X (exercise), R (reminder), duration 5..240 minutes.
Output `OK EVENT <eid>`. Errors: E_ID, E_NOENT, E_DAY, E_TYPE, E_VALUE, E_DUP, E_FULL.

### COMPLETE <eid> <day>
Mark an open event done. day must be >= scheduled day and <= 1000.
Output `OK DONE <eid> <day>`. Errors: E_ID, E_NOENT, E_DAY, E_DONE.

### UNDO
Undo the most recent state mutation among MEMBER/VITAL/GOAL/EVENT/COMPLETE.
Output `OK UNDO <TYPE>` where TYPE is M_ADD, M_SET, M_DEL, V_ADD, G_SET,
E_ADD, or E_DONE. Empty history prints `ERR E_EMPTY`.

## REPORT

`REPORT <mid>` prints exactly:
```
MEMBER <mid> <name> <age>
VITALS W <w|NA> H <h|NA> SYS <s|NA> DIA <d|NA>
BMI <scaled|NA>
BP <NORMAL|ELEVATED|HYPERTENSION|NA>
GOALS <count>
GOAL <kind> <target> <deadline> <MET|PENDING|NODATA>
EVENTS <total> <completed> <open>
NEXT <eid> <day> <type> | NEXT NONE
```
BMI is `weight_tenths * 100000 / (height_cm * height_cm)` using floor division,
reported only with both W and H. BP NORMAL when SYS<120 and DIA<80; ELEVATED
when SYS<130 and DIA<80; otherwise HYPERTENSION. Goals print in lexicographic
kind order. NEXT selects the earliest open event by (day, eid).

`REPORT ALL` prints:
```
MEMBERS <n>
AVG_AGE <floor mean, 0 if none>
VITALS <n>
GOALS <n> <met> <pending> <nodata>
EVENTS <n> <completed> <open>
COMPLETION <done*100/total, floor, 0 if none>
BP NORMAL <n>
BP ELEVATED <n>
BP HYPERTENSION <n>
BP NA <n>
```

`REPORT TOP <kind> <k>` prints `TOP <kind> <n>` followed by
`RANK <pos> <mid> <latest-value>` for at most k members holding that metric.
W/SYS/DIA rank ascending, H descending; ties use ascending mid. k is 1..50.
Without data, only `TOP <kind> 0` is printed.
