"""Deterministic case generator for the TimeTrack semantic-preservation suite.

Produces 22 cases spanning smoke, functional, boundary, control-flow, error
handling and stress tags. The manifest is written relative to tests/; oracle
outputs are recorded by smoke_runner.py --record-oracle.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TASK_ID = "p084_timetrack"


def lines(text):
    body = text.strip("\n")
    if not body:
        return ""
    return body + "\n"


def build_cases():
    cases = []

    cases.append(
        {
            "id": "01_smoke_basic",
            "tag": "smoke",
            "description": "Add two activities, list them and read global stats.",
            "input": lines(
                """
ADD a1 work 60
ADD a2 study 120
LIST
STATS
"""
            ),
        }
    )
    cases.append(
        {
            "id": "02_smoke_workflow",
            "tag": "smoke",
            "description": "Complete add/update/delete/undo workflow with category report.",
            "input": lines(
                """
ADD t1 focus 45
ADD t2 rest 15
UPDATE t1 focus 90
DEL t2
CAT focus
TOP 2
UNDO
LIST
"""
            ),
        }
    )

    cases.append(
        {
            "id": "03_func_crud_lifecycle",
            "tag": "functional",
            "description": "CRUD lifecycle with reinsertion and ordered listing.",
            "input": lines(
                """
ADD a3 work 10
ADD b2 life 20
ADD c1 work 30
UPDATE b2 life 25
DEL a3
ADD a3 work 40
LIST
STATS
"""
            ),
        }
    )
    cases.append(
        {
            "id": "04_func_undo_stack",
            "tag": "functional",
            "description": "Nested undo across add, update and delete pre-states.",
            "input": lines(
                """
ADD u1 work 50
ADD u2 study 20
UPDATE u1 work 70
DEL u2
UNDO
UNDO
UNDO
STATS
UNDO
"""
            ),
        }
    )
    cases.append(
        {
            "id": "05_func_list_filter_paging",
            "tag": "functional",
            "description": "Category filtering with offset/limit windows.",
            "input": lines(
                """
ADD a1 work 10
ADD a2 study 20
ADD a3 work 30
ADD a4 life 40
ADD a5 work 50
LIST work 1 2
LIST study 0 5
LIST * 2 2
LIST life 9 9
LIST
"""
            ),
        }
    )
    cases.append(
        {
            "id": "06_func_top_ties",
            "tag": "functional",
            "description": "Top-K ordering with minutes, category and ID tie breaks.",
            "input": lines(
                """
ADD d1 alpha 30
ADD c1 beta 30
ADD b1 alpha 30
ADD a1 gamma 50
ADD e1 gamma 50
TOP 10
TOP 2
TOP 3 alpha
"""
            ),
        }
    )
    cases.append(
        {
            "id": "07_func_category_stats",
            "tag": "functional",
            "description": "Per-category totals, integer averages and basis-point shares.",
            "input": lines(
                """
ADD a1 work 33
ADD a2 work 34
ADD a3 work 34
ADD b1 study 100
ADD c1 rest 0
CAT work
CAT study
CAT rest
STATS
"""
            ),
        }
    )
    cases.append(
        {
            "id": "08_func_stats_median",
            "tag": "functional",
            "description": "Lower-median behaviour for odd and even populations.",
            "input": lines(
                """
ADD m1 c 10
ADD m2 c 40
ADD m3 c 20
STATS
ADD m4 c 30
STATS
DEL m1
STATS
DEL m3
STATS
"""
            ),
        }
    )
    cases.append(
        {
            "id": "09_func_state_isolation",
            "tag": "functional",
            "description": "Undo changes one ID only and keeps other entries intact.",
            "input": lines(
                """
ADD x1 work 11
ADD x2 work 22
ADD x3 study 33
UPDATE x2 work 99
UNDO
STATS
DEL x1
DEL x3
UNDO
UNDO
LIST
"""
            ),
        }
    )
    cases.append(
        {
            "id": "10_func_del_restore",
            "tag": "functional",
            "description": "Deleting and restoring entries preserves category and minutes.",
            "input": lines(
                """
ADD r1 alpha 5
ADD r2 beta 6
ADD r3 alpha 7
DEL r1
DEL r3
LIST alpha
UNDO
UNDO
LIST alpha
CAT alpha
"""
            ),
        }
    )
    cases.append(
        {
            "id": "21_func_reinsert_after_del",
            "tag": "functional",
            "description": "Reinsert a deleted ID with new values and undo the reinsertion.",
            "input": lines(
                """
ADD q1 old 100
DEL q1
ADD q1 new 20
LIST
UNDO
LIST
UNDO
LIST
"""
            ),
        }
    )

    cases.append(
        {
            "id": "11_edge_empty",
            "tag": "boundary",
            "description": "Empty stdin and whitespace-only lines produce no output.",
            "input": "\n   \n\t\n",
        }
    )
    cases.append(
        {
            "id": "12_edge_thresholds",
            "tag": "boundary",
            "description": "Exact 0/1440 minute limits and offset/limit/k boundaries.",
            "input": lines(
                """
ADD z0 zero 0
ADD z9 max 1440
ADD bad1 c 1441
ADD bad2 c 0
LIST * 0 0
LIST * 0 1
LIST * 0 10000
LIST * 1000000 10000
TOP 100
TOP 101

"""
            ),
        }
    )
    cases.append(
        {
            "id": "13_edge_zero_neg_extremes",
            "tag": "boundary",
            "description": "Zero durations, negative numbers, leading zeros and overflow.",
            "input": lines(
                """
ADD n1 c 0
ADD n2 c 0007
ADD n3 c -1
ADD n4 c 999999999
ADD n5 c 1234567890
ADD n6 c +5
ADD n7 c 5x
STATS
CAT c
"""
            ),
        }
    )
    cases.append(
        {
            "id": "14_edge_single_and_ties",
            "tag": "boundary",
            "description": "Single-row state plus exact ranking ties.",
            "input": lines(
                """
ADD solo only 0
LIST
TOP 1
STATS
ADD t2 k 60
ADD t1 k 60
ADD t0 a 60
TOP 5
TOP 1 k
"""
            ),
        }
    )
    cases.append(
        {
            "id": "22_edge_duplicate_ids",
            "tag": "boundary",
            "description": "Duplicate IDs rejected without consuming undo history.",
            "input": lines(
                """
ADD dup work 10
ADD dup life 20
ADD DUP work 30
STATS
UNDO
STATS
UNDO
STATS
"""
            ),
        }
    )

    cases.append(
        {
            "id": "15_cf_early_exits",
            "tag": "control_flow",
            "description": "QUIT stops processing immediately; trailing lines are ignored.",
            "input": lines(
                """
ADD e1 work 10
QUIT
ADD e2 work 20
LIST
"""
            ),
        }
    )
    cases.append(
        {
            "id": "16_cf_loop_continue_break",
            "tag": "control_flow",
            "description": "Scan every row through filters, empty windows and zero limits.",
            "input": lines(
                """
ADD l01 work 1
ADD l02 work 2
ADD l03 study 3
ADD l04 work 4
ADD l05 life 5
ADD l06 study 6
LIST work 0 100
LIST study 0 0
LIST * 1 3
LIST * 3 0
LIST * 2 100
LIST nope 0 3
TOP 3 work
TOP 2 study
"""
            ),
        }
    )

    cases.append(
        {
            "id": "17_err_syntax_args",
            "tag": "error_handling",
            "description": "Malformed syntax, bad tokens and wrong arities recover cleanly.",
            "input": lines(
                """
ADD
ADD onlyid
ADD a b
ADD a b 10 extra
ADD !bad work 10
ADD a1 bad!cat 10
UPDATE a1 work
DEL
DEL a1 extra
UNDO extra
LIST a b
LIST work 0
TOP
TOP zero
TOP 0
STATS extra
CAT
CAT bad!cat
CAT missing
WHAT a b
quit
"""
            ),
        }
    )
    cases.append(
        {
            "id": "18_err_domain_recovery",
            "tag": "error_handling",
            "description": "Domain errors (missing ID, bad duration) followed by valid recovery.",
            "input": lines(
                """
UPDATE ghost work 10
DEL ghost
ADD g1 work 10
UPDATE g1 work 1441
UPDATE g1 work -5
UPDATE g1 work 25
ADD g1 work 30
CAT absent
ADD g2 study 0
STATS
UNDO
STATS
"""
            ),
        }
    )

    rng = random.Random(2026)
    scale = []
    cats = ["work", "study", "life", "rest", "focus"]
    live = []
    next_id = 1
    for step in range(620):
        pick = rng.randrange(100)
        if pick < 45 or not live:
            new_id = "s%04d" % next_id
            next_id += 1
            cat = cats[rng.randrange(len(cats))]
            mins = rng.randrange(0, 241)
            live.append(new_id)
            scale.append("ADD %s %s %d" % (new_id, cat, mins))
        elif pick < 66:
            target = live[rng.randrange(len(live))]
            cat = cats[rng.randrange(len(cats))]
            mins = rng.randrange(0, 241)
            scale.append("UPDATE %s %s %d" % (target, cat, mins))
        elif pick < 80:
            target = live[rng.randrange(len(live))]
            live.remove(target)
            scale.append("DEL %s" % target)
        elif pick < 88:
            scale.append("UNDO")
        elif pick < 93:
            cat = cats[rng.randrange(len(cats))]
            off = rng.randrange(0, 40)
            lim = rng.randrange(0, 12)
            scale.append("LIST %s %d %d" % (cat, off, lim))
        elif pick < 97:
            scale.append("TOP %d %s" % (rng.randrange(1, 16), cats[rng.randrange(len(cats))]))
        else:
            scale.append("STATS")
    cases.append(
        {
            "id": "19_stress_scale",
            "tag": "stress",
            "description": "620 deterministic mixed commands over a growing store.",
            "input": lines("\n".join(scale)),
        }
    )

    churn = []
    live = []
    rng2 = random.Random(2026)
    for step in range(520):
        action = rng2.randrange(10)
        if action < 3 or not live:
            new_id = "c%03d" % (step + 1)
            live.append(new_id)
            churn.append("ADD %s %s %d" % (new_id, cats[rng2.randrange(len(cats))], rng2.randrange(0, 91)))
        elif action < 5:
            target = live[rng2.randrange(len(live))]
            churn.append("UPDATE %s %s %d" % (target, cats[rng2.randrange(len(cats))], rng2.randrange(0, 91)))
        elif action < 7:
            target = live[rng2.randrange(len(live))]
            live.remove(target)
            churn.append("DEL %s" % target)
        elif action < 8:
            churn.append("UNDO")
        elif action < 9:
            churn.append("LIST %s %d %d" % (cats[rng2.randrange(len(cats))], rng2.randrange(0, 20), rng2.randrange(0, 8)))
        else:
            churn.append("TOP %d" % rng2.randrange(1, 11))
    churn.append("STATS")
    churn.append("UNDO")
    churn.append("STATS")
    cases.append(
        {
            "id": "20_stress_adversarial_churn",
            "tag": "stress",
            "description": "520 interleaved add/update/del/undo/list/top operations.",
            "input": lines("\n".join(churn)),
        }
    )
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    manifest_entries = []
    for case in cases:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(case["input"])
        manifest_entries.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_entries,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest_entries))


if __name__ == "__main__":
    main()
