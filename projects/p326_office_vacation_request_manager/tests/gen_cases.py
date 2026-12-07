"""Deterministic generator for the 21-case semantic preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")

CASES = []


def add(cid, tag, desc, body):
    lines = [ln for ln in body.strip("\n").splitlines()]
    CASES.append((cid, tag, desc, lines))


add("01_smoke_basic", "smoke", "single add, get, approve and balance", """
ADD ann 5 10 ANNUAL 4
ADD bob 3 20 SICK 2
GET 1
LIST
APPROVE 1
BALANCE ann
STATS
""")

add("02_smoke_workflow", "smoke", "limit, approve, reject, status, undo", """
SETLIMIT ann 20
ADD ann 4 100 ANNUAL 6
ADD ann 3 120 SICK 3
APPROVE 1
REJECT 2
STATUS 1
LIST APPROVED
TOP 3
UNDO
BALANCE ann
HISTORY
""")

add("03_func_crud_lifecycle", "functional", "create, update, approve, delete and refund", """
ADD cid 2 1 UNPAID 1
UPDATE 1 7 1 ANNUAL 5
GET 1
UPDATE 1 7 30 ANNUAL 5
APPROVE 1
GET 1
DEL 1
GET 1
BALANCE cid
STATS
""")

add("04_func_update_filters", "functional", "update pending rows and filtered listing", """
ADD ann 3 10 ANNUAL 2
ADD bob 2 11 SICK 8
ADD cid 4 60 UNPAID 4
ADD dan 1 200 ANNUAL 7
LIST
LIST PENDING
LIST ALL SICK
LIST APPROVED ANNUAL
UPDATE 2 3 12 SICK 9
UPDATE 3 5 61 UNPAID 3
APPROVE 2
LIST PENDING
LIST SICK
GET 3
""")

add("05_func_approval_balance", "functional", "allowance ceiling then limit raise", """
SETLIMIT ann 10
ADD ann 6 1 ANNUAL 9
ADD ann 5 10 ANNUAL 3
APPROVE 1
APPROVE 2
BALANCE ann
SETLIMIT ann 12
APPROVE 2
SETLIMIT ann 4
BALANCE ann
STATS
""")

add("06_func_overlap_rules", "functional", "interval overlap rejection and delete refund", """
ADD ann 3 10 ANNUAL 5
ADD ann 2 11 ANNUAL 7
ADD ann 1 15 SICK 2
APPROVE 1
APPROVE 2
APPROVE 3
ADD ann 3 13 ANNUAL 4
APPROVE 4
DEL 1
APPROVE 4
WINDOW 8 20
""")

add("07_func_ranking_ties", "functional", "multi key ranking with name tie-break", """
ADD ann 3 1 ANNUAL 5
ADD bob 3 1 ANNUAL 5
ADD cid 2 1 ANNUAL 9
ADD cid 5 100 ANNUAL 1
ADD dan 7 200 ANNUAL 3
APPROVE 1
APPROVE 2
APPROVE 3
APPROVE 4
APPROVE 5
TOP 10
TOP 2
TOP 10 SICK
ADD eve 4 300 SICK 8
APPROVE 6
TOP 3 ANNUAL
""")

add("08_func_undo_chain", "functional", "nested undo of add, update, approve and limit", """
SETLIMIT ann 12
ADD ann 5 1 ANNUAL 4
APPROVE 1
UPDATE 1 6 3 SICK 8
UNDO
GET 1
UPDATE 1 6 2 SICK 8
APPROVE 1
APPROVE 1
UNDO
DEL 1
UNDO
HISTORY
GET 1
STATS
UNDO
UNDO
UNDO
""")

add("09_func_stats_median", "functional", "lower median, integer mean and dominant kind", """
ADD ann 2 1 ANNUAL 6
ADD bob 4 4 SICK 3
ADD cid 5 10 ANNUAL 5
ADD dan 9 20 ANNUAL 8
ADD eve 3 40 UNPAID 2
APPROVE 1
APPROVE 2
APPROVE 3
APPROVE 4
STATS
ADD fay 6 50 ANNUAL 9
STATS
""")

add("10_func_window_sweep", "functional", "calendar window overlap and peak headcount", """
ADD ann 5 10 ANNUAL 4
ADD bob 5 12 SICK 6
ADD cid 2 20 UNPAID 1
ADD dan 3 1 ANNUAL 2
APPROVE 1
APPROVE 2
APPROVE 3
APPROVE 4
WINDOW 10 16
WINDOW 1 365
WINDOW 25 30
WINDOW 365 365
""")

add("11_edge_empty", "boundary", "empty and whitespace-only stdin", """
   
	

""")

add("12_edge_thresholds", "boundary", "inclusive bounds for days, start, limit and priority", """
SETLIMIT ann 1
ADD ann 1 1 ANNUAL 9
APPROVE 1
ADD ann 1 5 ANNUAL 1
APPROVE 2
SETLIMIT ann 60
APPROVE 2
ADD bob 60 1 SICK 5
APPROVE 3
ADD cid 60 306 ANNUAL 3
APPROVE 4
ADD dan 60 307 SICK 1
ADD dan 1 365 ANNUAL 2
ADD dan 60 366 UNPAID 4
WINDOW 1 365
TOP 1
""")

add("13_edge_zero_neg_extremes", "boundary", "zero, negative, signed and oversized integers", """
ADD ann 0 1 ANNUAL 5
ADD ann -3 10 ANNUAL 1
ADD ann +4 +2 ANNUAL +2
ADD ann 5 0 ANNUAL 2
ADD ann 5 370 ANNUAL 2
ADD ann 999999999999 1 ANNUAL 1
SETLIMIT ann 0
SETLIMIT ann -2
SETLIMIT ann 60
APPROVE 1
TOP 0
TOP 101
TOP -1
WINDOW 0 5
WINDOW 5 1
BALANCE nobody
GET -1
""")

add("14_edge_single_and_ties", "boundary", "identical keys ranked by name, single row store", """
ADD ann 4 10 ANNUAL 5
ADD bob 4 20 ANNUAL 5
ADD cid 4 30 ANNUAL 5
APPROVE 1
APPROVE 2
APPROVE 3
TOP 5
TOP 1
GET 3
BALANCE ann
STATS
""")

add("15_edge_calendar_bounds", "boundary", "day 1, day 365 and touching intervals", """
ADD ann 1 1 ANNUAL 1
ADD bob 1 365 SICK 2
APPROVE 1
APPROVE 2
ADD cid 1 364 UNPAID 3
ADD cid 2 363 UNPAID 4
APPROVE 3
APPROVE 4
WINDOW 1 1
WINDOW 365 365
WINDOW 363 365
STATS
""")

add("16_cf_early_exits", "control_flow", "blank lines, unknown commands and QUIT short circuit", """
ADD ann 1 1 ANNUAL 1

QUIT
ADD bob 5 5 ANNUAL 5
STATS
""")

add("17_cf_loop_continue_break", "control_flow", "guard clauses, repeated undo and filtered scans", """
ADD ann 2 1 ANNUAL 9
ADD bob 2 2 SICK 1
ADD cid 2 3 UNPAID 5
ADD dan 2 4 ANNUAL 7
APPROVE 1
REJECT 2
APPROVE 3
LIST PENDING
LIST REJECTED
LIST ALL ANNUAL
UNDO
UNDO
UNDO
UNDO
UNDO
UNDO
HISTORY
STATS
""")

add("18_err_syntax_args", "error_handling", "bad arity, unknown verbs, malformed tokens then recovery", """
BOGUS
ADD
ADD ann
ADD ann 3 5 ANNUAL
ADD ann 3 5 ANNUAL 2 extra
ADD ann 3 5 HOLIDAY 3
ADD ann 3 5 ANNUAL 0
ADD ann 3 5 ANNUAL abc
LIST UNKNOWN
LIST PENDING HOLIDAY
UPDATE 99 2 2 ANNUAL 1
UPDATE 1 2 2
DEL
APPROVE x
STATUS
BALANCE ann extra
TOP
TOP abc
WINDOW 10
WINDOW x y
SETLIMIT
SETLIMIT ann 61
HISTORY extra
ADD ann 3 5 ANNUAL 2
APPROVE 1
GET 1
BALANCE ann
""")

add("19_err_domain_recovery", "error_handling", "state conflicts and domain errors then valid recovery", """
SETLIMIT ann 5
ADD ann 5 1 ANNUAL 1
APPROVE 1
APPROVE 1
REJECT 1
UPDATE 1 2 2 ANNUAL 2
ADD ann 2 5 ANNUAL 4
APPROVE 2
BALANCE ann
DEL 1
GET 1
BALANCE ann
ADD ann 1 1 ANNUAL 3
APPROVE 3
DEL 2
BALANCE ann
STATS
""")

rnd = random.Random(2026)
stress = []
for idx in range(700):
    roll = rnd.randrange(100)
    if roll < 42:
        emp = rnd.choice(["ann", "bob", "cid", "dan", "eve", "fay"])
        days = rnd.randrange(1, 13)
        start = rnd.randrange(1, 366 - days)
        kind = rnd.choice(["ANNUAL", "SICK", "UNPAID"])
        prio = rnd.randrange(1, 10)
        stress.append("ADD %s %d %d %s %d" % (emp, days, start, kind, prio))
    elif roll < 52:
        rid = rnd.randrange(1, idx + 3)
        days = rnd.randrange(1, 10)
        start = rnd.randrange(1, 366 - days)
        kind = rnd.choice(["ANNUAL", "SICK", "UNPAID"])
        stress.append("UPDATE %d %d %d %s %d" % (rid, days, start, kind, rnd.randrange(1, 10)))
    elif roll < 60:
        stress.append("DEL %d" % rnd.randrange(1, idx + 3))
    elif roll < 74:
        stress.append("APPROVE %d" % rnd.randrange(1, idx + 3))
    elif roll < 79:
        stress.append("REJECT %d" % rnd.randrange(1, idx + 3))
    elif roll < 88:
        stress.append("UNDO")
    elif roll < 93:
        stress.append("GET %d" % rnd.randrange(1, idx + 3))
    elif roll < 96:
        stress.append("LIST %s" % rnd.choice(["ALL", "PENDING", "APPROVED", "REJECTED"]))
    elif roll < 98:
        stress.append("STATS")
    else:
        stress.append("TOP %d" % rnd.randrange(1, 8))
add("20_stress_scale", "stress", "700 deterministic mixed commands at scale", "\n".join(stress))

churn = []
for idx in range(560):
    roll = rnd.randrange(100)
    if roll < 30:
        emp = rnd.choice(["ann", "bob", "cid", "dan"])
        days = rnd.randrange(1, 9)
        start = rnd.randrange(1, 366 - days)
        churn.append("ADD %s %d %d %s %d" % (
            emp, days, start, rnd.choice(["ANNUAL", "SICK", "UNPAID"]), rnd.randrange(1, 10)))
    elif roll < 42:
        churn.append("UPDATE %d %d %d %s %d" % (
            rnd.randrange(1, idx + 2), rnd.randrange(1, 8), rnd.randrange(1, 360),
            rnd.choice(["ANNUAL", "SICK", "UNPAID"]), rnd.randrange(1, 10)))
    elif roll < 52:
        churn.append("DEL %d" % rnd.randrange(1, idx + 2))
    elif roll < 66:
        churn.append("APPROVE %d" % rnd.randrange(1, idx + 2))
    elif roll < 76:
        churn.append("UNDO")
    elif roll < 84:
        churn.append("REJECT %d" % rnd.randrange(1, idx + 2))
    elif roll < 90:
        churn.append("BALANCE %s" % rnd.choice(["ann", "bob", "cid", "dan"]))
    elif roll < 95:
        churn.append("STATUS %d" % rnd.randrange(1, idx + 2))
    else:
        churn.append("SETLIMIT %s %d" % (rnd.choice(["ann", "bob", "cid", "dan"]), rnd.randrange(1, 31)))
add("21_stress_adversarial_churn", "stress", "560 interleaved mutations, undo and ledger queries", "\n".join(churn))

os.makedirs(CASES_DIR, exist_ok=True)

entries = []
for cid, tag, desc, lines in CASES:
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines))
        if lines:
            handle.write("\n")
    entries.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 5000 if tag == "stress" else 2000,
        "description": desc,
    })

manifest = {
    "schema_version": "2.0",
    "task_id": "p326_office_vacation_request_manager",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": entries,
}
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")

print("generated %d cases" % len(entries))
