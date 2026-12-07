"""Deterministic case generator for the error logger (fixed seed 2026)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
CASES = []


def emit(cid, tag, desc, body):
    if not body.endswith("\n"):
        body += "\n"
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def stress_scale():
    rnd = random.Random(2026)
    lines = []
    for i in range(240):
        rid = i + 1
        proj = ["api", "web", "db", "infra"][i % 4]
        sev = ["low", "med", "high", "crit"][(i * 3) % 4]
        ts = 1700000000 + i * 37
        lines.append("ADD %d %s mod%d %s %d failure trace %d" % (rid, proj, i % 5, sev, ts, i))
        if i % 7 == 0:
            lines.append("TAG %d t%d" % (rid, i % 9))
        if i % 11 == 0:
            lines.append("RESOLVE %d" % rid)
    for _ in range(300):
        rid = rnd.randint(1, 250)
        pick = rnd.randint(0, 6)
        if pick == 0:
            lines.append("UPDATE %d %s %d patched %d" % (rid, rnd.choice(["low", "med", "high", "crit"]), 1700000000 + rid, rid))
        elif pick == 1:
            lines.append("TAG %d g%d" % (rid, rnd.randint(0, 9)))
        elif pick == 2:
            lines.append("UNTAG %d g%d" % (rid, rnd.randint(0, 9)))
        elif pick == 3:
            lines.append("RESOLVE %d" % rid)
        elif pick == 4:
            lines.append("QUERY %s %s * *" % (rnd.choice(["api", "web", "db", "*"]), rnd.choice(["low", "high", "*"])))
        elif pick == 5:
            lines.append("STATS %s" % rnd.choice(["api", "db", "web", "*"]))
        else:
            lines.append("RANK %s %d" % (rnd.choice(["*", "api", "infra"]), rnd.randint(1, 9)))
    for i in range(60):
        lines.append("DEL %d" % rnd.randint(1, 250))
    lines.append("HISTORY 12")
    lines.append("UNDO")
    lines.append("STATS *")
    lines.append("QUIT")
    return "\n".join(lines)


def stress_churn():
    rnd = random.Random(2026)
    lines = []
    for step in range(420):
        rid = rnd.randint(1, 60)
        pick = rnd.randint(0, 9)
        if pick <= 2:
            lines.append("ADD %d core mod%d %s %d churn event %d" % (rid, step % 4, rnd.choice(["low", "med", "high", "crit"]), 1600000000 + step, step))
        elif pick == 3:
            lines.append("UPDATE %d %s %d churn patch %d" % (rid, rnd.choice(["low", "med", "crit"]), 1600000000 + step, step))
        elif pick == 4:
            lines.append("DEL %d" % rid)
        elif pick == 5:
            lines.append("UNDO")
        elif pick == 6:
            lines.append("QUERY * * * *")
        elif pick == 7:
            lines.append("TAG %d tag%d" % (rid, step % 6))
        elif pick == 8:
            lines.append("RESOLVE %d" % rid)
        else:
            lines.append("RANK * 4")
    lines.append("DEPTH")
    lines.append("HISTORY 20")
    lines.append("STATS *")
    return "\n".join(lines)


emit("01_smoke_basic", "smoke", "Add two errors, inspect one, scan and summarize.",
     "ADD 101 api auth high 1700000100 token refresh loop\n"
     "ADD 102 api db med 1700000200 slow select on users\n"
     "GET 101\n"
     "QUERY * * open *\n"
     "STATS *\n")

emit("02_smoke_workflow", "smoke", "Full add/tag/resolve/rank/undo round trip.",
     "ADD 201 web render crit 1700001000 null deref in view\n"
     "TAG 201 ui\n"
     "TAG 201 crash\n"
     "RESOLVE 201\n"
     "RANK web 3\n"
     "STATS web\n"
     "UNDO\n"
     "GET 201\n"
     "HISTORY 2\n")

emit("03_func_add_get", "functional", "Add records across projects and read them back.",
     "ADD 1 api auth low 10 disk cache miss\n"
     "ADD 2 web render high 20 css layout broke\n"
     "ADD 3 db index crit 30 deadlock on orders\n"
     "TAG 3 hot\n"
     "TAG 3 sql\n"
     "GET 1\n"
     "GET 2\n"
     "GET 3\n"
     "GET 99\n"
     "STATS *\n")

emit("04_func_update", "functional", "Field updates replace severity, timestamp and message.",
     "ADD 11 api queue med 500 enqueue stalled\n"
     "GET 11\n"
     "UPDATE 11 crit 900 queue drained twice\n"
     "GET 11\n"
     "UPDATE 11 low 950 retry storm\n"
     "QUERY api * * *\n"
     "UPDATE 77 high 5 missing record\n"
     "STATS api\n")

emit("05_func_tags", "functional", "Tag add, duplicate add, untag and tag capacity.",
     "ADD 21 api auth high 100 login rejected\n"
     "TAG 21 auth\n"
     "TAG 21 auth\n"
     "TAG 21 net\n"
     "UNTAG 21 auth\n"
     "GET 21\n"
     "UNTAG 21 auth\n"
     "UNTAG 21 net\n"
     "GET 21\n"
     "QUERY * * * net\n"
     "QUERY * * * -\n")

emit("06_func_lifecycle", "functional", "Resolve, reopen, illegal transitions and deletion.",
     "ADD 31 db index crit 300 lock timeout\n"
     "RESOLVE 31\n"
     "RESOLVE 31\n"
     "GET 31\n"
     "REOPEN 31\n"
     "REOPEN 31\n"
     "GET 31\n"
     "DEL 31\n"
     "GET 31\n"
     "DEL 31\n"
     "ADD 31 db index low 400 recreated\n"
     "QUERY db * * *\n")

emit("07_func_query_filters", "functional", "Predicate combinations across project, severity and status.",
     "ADD 41 api auth crit 1000 a\n"
     "ADD 42 api auth low 1001 b\n"
     "TAG 42 slow\n"
     "ADD 43 web render high 1002 c\n"
     "RESOLVE 43\n"
     "ADD 44 web render med 1003 d\n"
     "TAG 44 slow\n"
     "ADD 45 db index crit 1004 e\n"
     "RESOLVE 45\n"
     "QUERY api * * *\n"
     "QUERY * crit * *\n"
     "QUERY * * open *\n"
     "QUERY * * resolved *\n"
     "QUERY * * * slow\n"
     "QUERY web * * bad!\n"
     "QUERY nope * * *\n")

emit("08_func_rank_ties", "functional", "Score ties broken by timestamp then id.",
     "ADD 51 api auth crit 5000 oldest crit\n"
     "ADD 52 api auth crit 5001 newer crit\n"
     "ADD 53 api auth crit 5001 same ts lower id\n"
     "TAG 53 a\n"
     "TAG 53 b\n"
     "ADD 54 web render crit 5002 tagged twice\n"
     "TAG 54 a\n"
     "TAG 54 b\n"
     "RANK * 10\n"
     "RANK api 2\n"
     "RESOLVE 52\n"
     "RANK api 3\n"
     "RANK * 1\n")

emit("09_func_stats_median", "functional", "Integer mean, median and per-project rolls.",
     "ADD 61 api auth low 10 one\n"
     "ADD 62 api auth med 11 two\n"
     "ADD 63 api auth high 12 three\n"
     "ADD 64 api auth crit 13 four\n"
     "STATS api\n"
     "ADD 65 web render crit 14 five\n"
     "RESOLVE 65\n"
     "TAG 65 ui\n"
     "STATS *\n"
     "STATS web\n"
     "STATS ghost\n")

emit("10_func_undo_history", "functional", "Undo replays inverses in LIFO order.",
     "ADD 71 api auth med 700 first\n"
     "ADD 72 api auth high 701 second\n"
     "TAG 72 hot\n"
     "UPDATE 72 crit 702 updated\n"
     "RESOLVE 72\n"
     "HISTORY 4\n"
     "UNDO\n"
     "GET 72\n"
     "UNDO\n"
     "GET 72\n"
     "UNDO\n"
     "GET 72\n"
     "UNDO\n"
     "UNDO\n"
     "UNDO\n"
     "DEPTH\n")

emit("11_edge_empty", "boundary", "Whitespace-only and empty stream.",
     "\n"
     "   \n"
     "\t\n"
     "\n")

emit("12_edge_thresholds", "boundary", "Exact limits for timestamps, ids, tags and counters.",
     "ADD 1 p m low 0 zero stamp\n"
     "ADD 2 p m med 4102444800 max stamp\n"
     "ADD 3 p m high 4102444801 over stamp\n"
     "ADD 4 p m low -1 negative stamp\n"
     "ADD 2147483647 p m crit 2147483647 huge id\n"
     "ADD 2147483648 p m low 5 over id\n"
     "ADD 0 p m low 5 zero id\n"
     "ADD 6 p m low 6 tag target\n"
     "TAG 6 t1\n"
     "TAG 6 t2\n"
     "TAG 6 t3\n"
     "TAG 6 t4\n"
     "TAG 6 t5\n"
     "TAG 6 t6\n"
     "TAG 6 t7\n"
     "TAG 6 t8\n"
     "TAG 6 t9\n"
     "GET 6\n"
     "RANK p 1000\n"
     "RANK p 1001\n"
     "RANK p 0\n"
     "HISTORY 500\n"
     "HISTORY 501\n"
     "HISTORY 0\n")

emit("13_edge_zero_neg_extremes", "boundary", "Signed tokens, leading zeros and extreme integers.",
     "ADD 001 api auth low 0077 leading zeros\n"
     "GET 1\n"
     "ADD +5 api auth low +123 signed plus\n"
     "ADD -5 api auth low 10 negative id\n"
     "ADD 7 api auth low 12 negative tag test\n"
     "ADD 8 api auth low -0 negative zero stamp\n"
     "ADD 9 api auth low 999999999999999999999 overflow stamp\n"
     "RANK * 2\n"
     "STATS *\n")

emit("14_edge_single_and_ties", "boundary", "Single record, identical scores, k larger than pool.",
     "ADD 90 solo solo crit 100 identical a\n"
     "GET 90\n"
     "STATS solo\n"
     "RANK solo 5\n"
     "ADD 91 solo solo crit 100 identical b\n"
     "TAG 91 x\n"
     "ADD 92 solo solo crit 100 identical c\n"
     "TAG 92 x\n"
     "TAG 92 y\n"
     "RANK solo 9\n"
     "QUERY solo * * *\n"
     "STATS solo\n")

emit("15_cf_early_exits", "control_flow", "QUIT short-circuits the stream; guards exit early.",
     "ADD 1 api auth low 5 before quit\n"
     "GET 1\n"
     "QUIT\n"
     "ADD 2 api auth low 6 after quit\n"
     "BOGUS\n"
     "STATS *\n")

emit("16_cf_loop_continue_break", "control_flow", "Scans skip non-matching rows and stop at k.",
     "ADD 10 api auth low 100 skip me\n"
     "ADD 11 api auth med 101 keep me\n"
     "RESOLVE 11\n"
     "ADD 12 api auth high 102 skip me too\n"
     "ADD 13 db index crit 103 keep crit\n"
     "TAG 13 hot\n"
     "ADD 14 db index crit 104 second crit\n"
     "RESOLVE 13\n"
     "ADD 15 web render med 105 third\n"
     "QUERY * crit open *\n"
     "QUERY * * open *\n"
     "RANK * 2\n"
     "RANK * 3\n"
     "HISTORY 6\n"
     "HISTORY 1\n")

emit("17_err_syntax_args", "error_handling", "Arity and token type failures.",
     "ADD\n"
     "ADD 1\n"
     "ADD 1 p m low\n"
     "ADD x p m low 5 msg\n"
     "ADD 1 PROJ m low 5 msg\n"
     "ADD 1 p MOD low 5 msg\n"
     "ADD 1 p m nope 5 msg\n"
     "ADD 1 p m low abc msg\n"
     "UPDATE 1 low 5\n"
     "TAG 1\n"
     "TAG 1 BAD!\n"
     "UNTAG 1\n"
     "QUERY a b c\n"
     "QUERY p nope * *\n"
     "QUERY p * weird *\n"
     "STATS\n"
     "STATS P\n"
     "RANK p\n"
     "RANK p x\n"
     "HISTORY\n"
     "UNDO extra\n"
     "GET\n"
     "GET x\n"
     "FLUSH\n")

emit("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.",
     "ADD 1 api auth low 5 first\n"
     "ADD 1 api auth low 6 duplicate\n"
     "GET 42\n"
     "DEL 42\n"
     "RESOLVE 42\n"
     "UNTAG 42 ghost\n"
     "UPDATE 42 low 5 no target\n"
     "UNDO\n"
     "ADD 2 web render high 7 second\n"
     "TAG 2 ui\n"
     "UNDO\n"
     "STATS *\n"
     "UNDO\n"
     "UNDO\n"
     "DEPTH\n"
     "QUERY * * * *\n")

emit("21_err_state_transitions", "error_handling", "Illegal status transitions and duplicate ids.",
     "ADD 5 api auth low 5 one\n"
     "RESOLVE 5\n"
     "REOPEN 5\n"
     "RESOLVE 5\n"
     "DEL 5\n"
     "RESOLVE 5\n"
     "ADD 5 api auth low 6 again\n"
     "ADD 5 api auth low 7 twice\n"
     "REOPEN 5\n"
     "UNTAG 5 nothere\n"
     "TAG 5 ok\n"
     "UNDO\n"
     "GET 5\n")

emit("22_func_swap_projects", "functional", "Cross-command state moves between projects.",
     "ADD 81 api auth low 800 pending\n"
     "ADD 82 api auth high 801 broken\n"
     "DEL 81\n"
     "ADD 81 web render high 900 moved to web\n"
     "TAG 81 ui\n"
     "RESOLVE 82\n"
     "STATS api\n"
     "STATS web\n"
     "RANK * 4\n"
     "QUERY * high * *\n"
     "HISTORY 5\n")

emit("19_stress_scale", "stress", "Seven hundred deterministic mixed commands.",
     stress_scale())

emit("20_stress_adversarial_churn", "stress", "Interleaved add/update/del/undo/query churn.",
     stress_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p244_error_logger",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}

with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")

print("cases written:", len(CASES))
