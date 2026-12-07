"""Generate the deterministic semantic-preservation corpus and manifest."""

import json
import pathlib
import random

ROOT = pathlib.Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
VOCAB = ["alpha", "beta", "gamma", "delta", "eps", "zeta", "theta", "iota"]
CASES.mkdir(parents=True, exist_ok=True)


def seq(count=None, offset=0):
    if count is None:
        count = RNG.randint(4, 7)
    values = []
    for index in range(count):
        values.append(VOCAB[(index + offset) % len(VOCAB)])
    return ",".join(values)


def record(case_id, tag, text, description):
    return {
        "id": case_id,
        "tag": tag,
        "text": text.strip("\n") + "\n" if text.strip() else "",
        "description": description,
    }


def similarity_text():
    rows = [
        "ADD 1 src/a.py 10 alpha,beta,gamma,delta",
        "ADD 2 src/b.py 20 alpha,beta,gamma,eps",
        "ADD 3 src/c.py 30 alpha,beta,delta,eps",
        "ADD 4 src/d.py 40 alpha,beta,gamma,delta",
        "ADD 5 src/e.py 50 zeta,beta,gamma,delta",
        "DUP 7500",
        "DUP 8000 3",
        "QUIT",
    ]
    return "\n".join(rows)


cases = []
cases.append(record("01_smoke_basic", "smoke", """
ADD 1 src/a.py 10 int,x,y
ADD 2 src/b.py 40 int,x,y
LIST * 1 100
DUP 9000
STATS
QUIT
""", "Two identical blocks: list, duplicate lookup, and totals."))

cases.append(record("02_smoke_workflow", "smoke", """
ADD 10 src/app.py 20 def,f,x
ADD 11 src/app.py 30 if,x,return
UPDATE 10 src/core.py 25 def,f,y
LIST * 1 99
UNDO
LIST * 1 99
DELETE 11
UNDO
STATS
""", "Create, update, list, delete, undo, and aggregate workflow."))

cases.append(record("03_func_add_list", "functional", """
ADD 3 src/one.py 5 a,b,c,d
ADD 1 src/two.py 2 a,b,c
ADD 2 lib/three.py 9 c,d,e
LIST * 1 100
LIST src 1 100
LIST lib/ 1 100
STATS
""", "Registration and prefix-filtered listing across files."))

cases.append(record("04_func_update_delete", "functional", """
ADD 7 src/x.py 10 a,b,c
ADD 8 src/x.py 20 d,e,f
UPDATE 7 src/y.py 15 a,b,c,d
LIST * 1 50
DELETE 8
LIST * 1 50
STATS
""", "Update replaces a block; delete removes it from every query."))

cases.append(record("05_func_undo_chain", "functional", """
ADD 5 src/a.py 1 p,q,r
UPDATE 5 src/b.py 2 p,q,r,s
DELETE 5
UNDO
UNDO
UNDO
LIST * 1 20
UNDO
STATS
""", "Three inverse replays followed by an empty-history error."))

cases.append(record("06_func_dup_similarity", "functional", similarity_text(),
                    "LCS scoring, threshold filtering, and rank limiting."))

cases.append(record("07_func_ranking_ties", "functional", """
ADD 30 src/f.py 1 a,b,c,d
ADD 10 src/g.py 2 a,b,c,e
ADD 20 src/h.py 3 a,b,c,f
ADD 40 src/i.py 4 a,b,d,e
ADD 50 src/j.py 5 a,b,c,d
DUP 5000 100
DUP 7500 2
""", "Equal scores break ties by ascending block ids."))

cases.append(record("08_func_query_ranges", "functional", """
ADD 9 src/z.py 1 aa,bb,cc
ADD 2 src/a.py 45 aa,bb,cc
ADD 5 src/m.py 45 dd,ee,ff
ADD 1 src/a.py 80 dd,ee,ff
LIST * 45 80
LIST src/a.py 1 100
LIST src/m.py 45 45
LIST * 1 44
""", "Inclusive line bounds, prefix matching, and line/file/id ordering."))

cases.append(record("09_func_stats", "functional", """
ADD 1 src/a.py 10 aa,bb,cc
ADD 2 src/a.py 20 aa,bb,cc,dd
ADD 3 src/b.py 30 aa,bb,ee,ff
ADD 4 src/c.py 40 xx,yy,zz
STATS
DUP 0 100
""", "File count, integer means, exact and near duplicate counts."))

cases.append(record("10_func_cross_state", "functional", """
ADD 12 src/a.py 7 m,n,o,p
ADD 13 src/b.py 8 m,n,o,q
UPDATE 12 src/c.py 70 m,n,o,p
DELETE 13
UNDO
DUP 7000
STATS
UPDATE 13 src/b.py 8 m,n,o,q,r
UNDO
STATS
""", "Mutations, rollback, duplicate reports, and stats share one state."))

cases.append(record("11_edge_empty", "boundary", "\n   \n\t\n\n",
                    "Whitespace-only stdin produces no output and exits cleanly."))

cases.append(record("12_edge_thresholds", "boundary", """
ADD 1 src/a.py 1 a,b,c,d
ADD 2 src/b.py 2 a,b,c,e
ADD 3 src/c.py 3 a,b,zz,zz
DUP 0
DUP 5000
DUP 7500
DUP 7501
DUP 9999
DUP 10000
LIST * 1 2
LIST * 2 2
LIST * 3 1
""", "Exact threshold, inclusive range, and equality boundary sweeps."))

cases.append(record("13_edge_zero_neg_extremes", "boundary", """
ADD 0 src/a.py 1 a,b,c
ADD -5 src/a.py 1 a,b,c
ADD 1 src/a.py 0 a,b,c
ADD 1 src/a.py -1 a,b,c
ADD 1 src/a.py 1000000001 a,b,c
ADD 999999 src/a.py 1000000000 a,b,c
ADD 1 src/b.py 1 a,b
ADD 1 src/b.py 1 a,b,c,d,e,f,g,h,i,j,k,l,m
ADD 1 bad|name.py 1 a,b,c
LIST * 0 1
LIST * 1 0
DUP -1
DUP 10001
DUP 10000 0
DUP 10000 101
UNDO
DELETE 1
STATS
""", "Signed zero/negative, maximum bounds, malformed tokens, and recovery."))

cases.append(record("14_edge_single_and_ties", "boundary", """
ADD 1 src/only.py 5 a,b,c
DUP 10000
DUP 0 100
STATS
ADD 2 src/two.py 6 a,b,c
DUP 10000
DUP 7000 1
""", "Single-block comparisons, empty duplicate sets, and exact ties."))

cases.append(record("15_cf_early_exits", "control_flow", """
ADD 1 src/a.py 1 a,b,c
BOGUS
LIST * 1 1
QUIT extra
STATS
ADD 2 src/b.py 2 d,e,f
QUIT
""", "Unknown-command guard, argument guard on QUIT, and early exit."))

cases.append(record("16_cf_loop_continue_break", "control_flow", """
ADD 2 src/z.py 9 r,s,t
ADD 1 src/a.py 2 a,b,c

UPDATE 1 src/a.py 2 a,b,c,d
DELETE 2

UNDO
UNDO
LIST * 1 10
ADD 3 src/c.py 30 x,y,z
UPDATE 3 src/c.py 31 x,y,z,w
UNDO
DELETE 3
UNDO
LIST * 1 10
""", "Blank-line skipping plus alternating mutations and rollback across loops."))

cases.append(record("17_err_syntax_args", "error_handling", """
ADD 1 src/a.py
ADD 1 src/a.py 1 a,b,c,d,e
ADD one src/a.py 1 a,b,c
ADD 1 src/a.py nope a,b,c
ADD 1 src/a|py 1 a,b,c
ADD 1 src/a.py 1 a,b
DELETE
DELETE one
UNDO x
LIST *
LIST * 5 2
DUP
DUP 5000 0
DUP 5000 101
STATS extra
ADD 2 src/b.py 2 a,b,c
""", "Syntax, arity, type, delimiter, and argument errors followed by recovery."))

cases.append(record("18_err_domain_recovery", "error_handling", """
ADD 5 src/a.py 1 a,b,c
ADD 5 src/b.py 2 a,b,c
UPDATE 6 src/c.py 3 a,b,c
DELETE 6
UNDO
UNDO
ADD 6 src/d.py 4 d,e,f
DUP 10000
DELETE 5
DELETE 6
UNDO
LIST * 1 10
""", "Duplicate-id and missing-entity errors do not disturb later recovery."))

stress = []
live = set()
next_id = 1001
for index in range(80):
    block_id = next_id
    next_id += 1
    live.add(block_id)
    stress.append("ADD {} src/mod{:02d}.py {} {}".format(
        block_id, index % 9, index * 3 + 1, seq(offset=index)))
for step in range(440):
    op = RNG.randrange(100)
    choices = sorted(live)
    if op < 30 and choices:
        block_id = choices[RNG.randrange(len(choices))]
        stress.append("UPDATE {} src/mod{:02d}.py {} {}".format(
            block_id, block_id % 9, RNG.randint(1, 500), seq()))
    elif op < 55 and choices:
        block_id = choices[RNG.randrange(len(choices))]
        live.discard(block_id)
        stress.append("DELETE {}".format(block_id))
    elif op < 75 and len(live) < 180:
        block_id = next_id
        next_id += 1
        live.add(block_id)
        stress.append("ADD {} src/mod{:02d}.py {} {}".format(
            block_id, block_id % 9, RNG.randint(1, 500), seq()))
    elif op < 85:
        stress.append("UNDO")
    elif op < 92:
        stress.append("LIST src/mod0{}.py 1 500".format(RNG.randrange(9)))
    elif op < 98:
        stress.append("DUP {} 5".format(RNG.choice([0, 5000, 7000, 9000, 10000])))
    else:
        stress.append("STATS")
cases.append(record("19_stress_scale", "stress", "\n".join(stress),
                    "520-command scale run with mutation, query, ranking, and stats load."))

churn = []
for block_id in range(1, 31):
    churn.append("ADD {} src/churn.py {} {}".format(block_id, block_id * 2, seq()))
for turn in range(70):
    block_id = RNG.randint(1, 30)
    action = turn % 7
    if action == 0:
        churn.append("UPDATE {} src/churn.py {} {}".format(block_id, block_id * 2 + turn, seq()))
    elif action == 1:
        churn.append("DELETE {}".format(block_id))
    elif action == 2:
        churn.append("UNDO")
    elif action == 3:
        churn.append("LIST src/churn.py 1 500")
    elif action == 4:
        churn.append("DUP 7000 4")
    elif action == 5:
        churn.append("STATS")
    else:
        churn.append("ADD {} src/churn.py {} {}".format(100 + turn, turn, seq()))
cases.append(record("20_stress_adversarial_churn", "stress", "\n".join(churn),
                    "Interleaved add/update/delete/undo/query churn with stale-id probes."))

manifest_cases = []
for case in cases:
    in_file = "cases/{}.in".format(case["id"])
    out_file = "cases/{}.out".format(case["id"])
    (CASES / (case["id"] + ".in")).write_text(case["text"], encoding="utf-8")
    manifest_cases.append({
        "id": case["id"],
        "tag": case["tag"],
        "in_file": in_file,
        "out_file": out_file,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": case["description"],
    })

manifest = {
    "schema_version": "2.0",
    "task_id": "p245_code_duplication_finder",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(cases)))
