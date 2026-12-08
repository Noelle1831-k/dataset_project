# Restaurant Manager (Model B)

Pure stdin/stdout deterministic management simulation. One restaurant starts with a
budget, seat count and reputation 500. Staff and menu records are added or removed by
id. Each STEP advances one or more ticks: demand derives from reputation and tick,
capacity derives from seats plus staff skill, and integer checks are allocated round-robin
to menu items. Revenue, ingredient cost and wages update budget and lifetime counters.

Commands: INIT budget= seats=; STAFF ADD|REMOVE id= ...; MENU ADD|REMOVE id= ...;
STEP n=; ROLLBACK n=; REPORT [TOP n= key= | FILTER kind= min= max=]; EXIT/QUIT/EOF.
Inputs are integer-only. Invalid input prints one ERR line and never exits abnormally.
ROLLBACK truncates the journal and deterministically replays the retained mutations from
the INIT baseline. Output ordering and tie-breaks (id ascending) are stable across languages.
