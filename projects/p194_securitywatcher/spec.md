# SecurityWatcher — line protocol specification

Reads commands from stdin, one per line, writes results to stdout. Blank lines
(only whitespace) are ignored. `QUIT` or EOF terminates with exit code 0. All
numbers are integers; there is no floating point anywhere.

Tokens are separated by arbitrary runs of spaces/tabs. Names and ids are single
tokens (no embedded spaces).

## Entity

An entity is a monitored security finding:

    id     1..16 chars, each in [a-zA-Z0-9_-]
    kind   one of process | file | log
    risk   integer 0..100
    obs    observation counter, starts at 0, only incremented by OBSERVE
    status one of open | quarantined | removed
    name   1..32 chars, any non-space characters

## Commands

### ADD <id> <kind> <risk> <name>
Creates an `open` entity with obs = 0.
Validation order: arity -> id -> kind -> risk -> duplicate.
Output: `OK ADD <id>`

### OBSERVE <id> <delta>
`delta` is a signed integer in -50..50. Only `open` entities may be observed.
Effect: obs += 1, risk = clamp(risk + delta, 0, 100).
Invariant: if the new risk is >= 90 the entity is automatically quarantined.
Output: `OK OBSERVE <id> <risk>` normally, or `OK OBSERVE <id> quarantine`
when the invariant fired.

### QUARANTINE <id>
Transitions `open` -> `quarantined`.
Output: `OK QUARANTINE <id>`

### PURGE <threshold>
`threshold` is 0..100. Every non-`removed` entity whose risk >= threshold
transitions to `removed` in one atomic batch (a single undo unit).
Output: `OK PURGE <count>` where count is the number transitioned (may be 0;
a zero-count purge records no history entry).

### UNDO
Reverts the most recent recorded mutation (ADD / OBSERVE / QUARANTINE / PURGE)
to its exact prior state. Output: `OK UNDO <ACTION>`, or `ERR NOHIST` when the
history stack is empty.

### LIST <status|ALL> [kind]
`status` is open | quarantined | removed | ALL. Optional kind filter.
Rows sorted by risk descending, then id ascending.
Output: `OK LIST <count>` followed by `<id> <kind> <risk> <obs> <status> <name>`
for each row.

### TOP <k> [kind]
`k` is 1..100. Removed entities are excluded. Ranking is risk descending,
then obs descending, then id ascending. At most k rows.
Output: `OK TOP <n>` followed by `<rank> <id> <kind> <risk> <obs>`.

### HEALTH
No arguments. Over `active` entities (open + quarantined):
avg_risk = floor(sum(risk) / active) with avg_risk = 0 when active == 0;
max_risk = maximum risk, 0 when active == 0.
health = max(0, 100 - avg_risk - 2 * quarantined_count).
Output: `OK HEALTH <total> <open> <quarantined> <removed> <obs_total>
<avg_risk> <max_risk> <health>`

## Errors

Every error prints exactly one line and never terminates the process:

    ERR ARGS        wrong number of arguments
    ERR UNKNOWN     unknown command word
    ERR BAD_ID      malformed id
    ERR BAD_KIND    unknown kind
    ERR BAD_RISK    risk not an integer in 0..100
    ERR BAD_NAME    name empty or longer than 32 chars
    ERR BAD_DELTA   delta not an integer in -50..50
    ERR BAD_STATUS  unknown status word
    ERR BAD_THRESHOLD  threshold not an integer in 0..100
    ERR BAD_K     k not an integer in 1..100
    ERR DUPLICATE   id already exists
    ERR NOENT      id does not exist
    ERR BADSTATE   transition not allowed from the current status
    ERR NOHIST     nothing to undo
