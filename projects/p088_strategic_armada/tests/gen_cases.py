"""Deterministic case generator for the Strategic Armada CLI engine.

Emits tests/cases/*.in plus tests/manifest.json. Expected outputs are recorded
from the Python reference implementation by smoke_runner.py --record-oracle.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
CASE_IDS = []


def add(cid, tag, description, body):
    CASE_IDS.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "body": body,
    })


def blank(*rows):
    return "\n".join(rows)


def stress_scale(rng):
    rows = ["INIT 900000 500000"]
    fleet = []
    classes = ["SCOUT", "CRUISER", "DREAD"]
    for index in range(40):
        sid = "u%02d" % index
        rows.append("BUILD %s %s %d" % (sid, classes[index % 3], index % 10))
        fleet.append(sid)
    for step in range(560):
        pick = rng.randrange(10)
        if pick < 3:
            rows.append("QUERY *" if rng.randrange(2) == 0 else "QUERY %d" % rng.randrange(10))
        elif pick == 3:
            rows.append("RANK %d" % rng.randrange(1, 9))
        elif pick == 4:
            rows.append("STATS")
        elif pick in (5, 6):
            rows.append("UPGRADE %s %d" % (rng.choice(fleet), rng.randrange(1, 11)))
        elif pick == 7:
            rows.append("MOVE %s %d" % (rng.choice(fleet), rng.randrange(10)))
        elif pick == 8:
            rows.append("ENGAGE %s %s" % (rng.choice(fleet), rng.choice(fleet)))
        else:
            rows.append("UNDO")
    rows.append("QUIT")
    return blank(*rows) + "\n"


def stress_churn(rng):
    rows = ["INIT 40000 20000"]
    built = 0
    for step in range(500):
        action = rng.randrange(7)
        if action <= 1:
            built += 1
            sid = "c%03d" % built
            rows.append("BUILD %s %s %d"
                        % (sid, rng.choice(["SCOUT", "CRUISER", "DREAD"]), rng.randrange(10)))
        elif action == 2:
            rows.append("UPGRADE c%03d %d" % (rng.randrange(1, max(2, built + 1)), rng.randrange(1, 4)))
        elif action == 3:
            rows.append("MOVE c%03d %d" % (rng.randrange(1, max(2, built + 1)), rng.randrange(10)))
        elif action == 4:
            rows.append("UNDO")
        elif action == 5:
            rows.append("QUERY *" if rng.randrange(2) == 0 else "RANK 4")
        else:
            rows.append("STATS")
    rows.append("STATS")
    rows.append("QUIT")
    return blank(*rows) + "\n"


add("01_smoke_basic", "smoke", "init, build and list a small fleet",
    """INIT 2000 500
BUILD a1 SCOUT 0
BUILD b1 CRUISER 1
QUERY 0
STATS
RANK
QUIT
""")

add("02_smoke_workflow", "smoke", "full build-upgrade-move-fight-undo cycle",
    """INIT 6000 400
BUILD s1 SCOUT 1
BUILD c1 CRUISER 1
BUILD d1 DREAD 3
UPGRADE s1 3
ENGAGE s1 c1
MOVE d1 5
QUERY 1
QUERY 3
RANK 3
STATS
UNDO
STATS
QUIT
""")

add("03_func_build_matrix", "functional", "every class in every sector region",
    """INIT 8000 900
BUILD k1 SCOUT 0
BUILD k2 SCOUT 9
BUILD k3 CRUISER 4
BUILD k4 CRUISER 7
BUILD k5 DREAD 2
BUILD k6 DREAD 8
QUERY *
QUERY 4
QUERY 2
STATS
RANK 20
QUIT
""")

add("04_func_upgrade_ladder", "functional", "repeated upgrades accumulate power and hull",
    """INIT 9000 200
BUILD g1 SCOUT 5
UPGRADE g1 1
UPGRADE g1 2
UPGRADE g1 3
UPGRADE g1 10
UPGRADE g1 10
UPGRADE g1 10
UPGRADE g1 10
UPGRADE g1 10
QUERY 5
STATS
RANK 1
BUILD g2 DREAD 5
UPGRADE g2 10
UPGRADE g2 10
UPGRADE g2 10
UPGRADE g2 10
UPGRADE g2 10
UPGRADE g2 10
UPGRADE g2 10
QUERY 5
STATS
QUIT
""")

add("05_func_move_fuel", "functional", "fuel drain across ship classes",
    """INIT 4000 120
BUILD m1 SCOUT 0
BUILD m2 CRUISER 9
BUILD m3 DREAD 4
MOVE m1 9
MOVE m1 0
MOVE m2 0
MOVE m3 4
MOVE m3 8
MOVE m3 0
MOVE m3 9
STATS
QUERY *
UNDO
QUERY *
STATS
QUIT
""")

add("06_func_engage_win", "functional", "dreadnought destroys a scout and earns bounty",
    """INIT 5000 300
BUILD d1 DREAD 3
BUILD s1 SCOUT 3
UPGRADE s1 2
ENGAGE d1 s1
STATS
QUERY 3
RANK 5
UNDO
STATS
QUERY 3
QUIT
""")

add("07_func_engage_mutual", "functional", "symmetric upgraded scouts destroy each other",
    """INIT 4000 300
BUILD t1 SCOUT 6
BUILD t2 SCOUT 6
UPGRADE t1 10
UPGRADE t1 3
UPGRADE t2 10
UPGRADE t2 3
STATS
ENGAGE t1 t2
STATS
QUERY 6
RANK 5
QUIT
""")

add("08_func_undo_chain", "functional", "stacked rollback restores earlier snapshots",
    """INIT 7000 400
BUILD u1 SCOUT 1
BUILD u2 CRUISER 2
UPGRADE u1 4
MOVE u2 8
ENGAGE u1 u2
UNDO
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
QUIT
""")

add("09_func_query_filter", "functional", "sector predicates and wildcard scans",
    """INIT 9000 500
BUILD f1 SCOUT 0
BUILD f2 SCOUT 0
BUILD f3 CRUISER 5
BUILD f4 CRUISER 5
BUILD f5 DREAD 5
BUILD f6 DREAD 9
QUERY 0
QUERY 5
QUERY 9
QUERY 3
QUERY *
MOVE f1 5
MOVE f2 5
QUERY 5
QUERY 0
STATS
QUIT
""")

add("10_func_rank_ties", "functional", "equal scores break ties by ascending id",
    """INIT 9000 500
BUILD r1 SCOUT 0
BUILD r2 SCOUT 0
BUILD r3 SCOUT 0
BUILD r4 SCOUT 0
BUILD r5 CRUISER 0
BUILD r6 DREAD 0
RANK
RANK 1
RANK 3
RANK 6
RANK 20
UPGRADE r4 2
RANK 4
STATS
QUIT
""")

add("11_edge_empty", "boundary", "empty and whitespace-only streams",
    """
   
\t
QUIT
BUILD ghost SCOUT 0
""")

add("12_edge_thresholds", "boundary", "exact cut-offs for cost, fuel and ranges",
    """INIT 0 0
BUILD z1 SCOUT 0
BUILD z2 SCOUT 9
BUILD z3 SCOUT 10
INIT 100 1
BUILD q1 SCOUT 9
MOVE q1 8
MOVE q1 7
UPGRADE q1 10
UPGRADE q1 11
UPGRADE q1 1
RANK 0
RANK 21
STATS
QUERY 9
UNDO
STATS
QUIT
""")

add("13_edge_zero_neg_extremes", "boundary", "signed tokens, zeros and range extremes",
    """INIT -1 0
INIT 1000000 1000000
BUILD n1 SCOUT -1
BUILD n2 SCOUT +00000003
MOVE n2 -0
MOVE n2 9
UPGRADE n2 -0
UPGRADE n2 +5
BUILD n3 DREAD 000000010
RANK -1
QUERY -2
QUERY 9
STATS
QUIT
""")

add("14_edge_single_and_ties", "boundary", "single-ship statistics and rank ties",
    """INIT 5000 900
BUILD solo CRUISER 4
STATS
BUILD t1 SCOUT 4
BUILD t2 SCOUT 4
BUILD t3 SCOUT 4
RANK 2
RANK 20
QUERY 4
ENGAGE t1 t2
STATS
RANK 3
QUIT
""")

add("15_cf_early_exits", "control_flow", "guard clauses return before mutating state",
    """INIT 1000 50
BUILD x1 SCOUT 2
UPGRADE x1 0
UPGRADE x1 11
ENGAGE x1 x1
MOVE x1 2
MOVE ghost 3
ENGAGE x1 ghost
BUILD x1 SCOUT 3
QUERY 2
STATS
quit
this line is never read
""")

add("16_cf_loop_continue_break", "control_flow", "blank lines and rejects interleaved with valid work",
    """INIT 2000 200
BUILD a SCOUT 0

BADCMD
BUILD b CRUISER 0
UPGRADE a 1
BUILD a SCOUT 1
ENGAGE a b
STATS
QUERY 0
   
RANK 3
UNDO
UNDO
UNDO
STATS
QUIT
""")

add("17_err_syntax_args", "error_handling", "malformed command shapes and bad tokens",
    """STATS
BUILD
BUILD a
BUILD a SCOUT
BUILD a BATTLESHIP 0
BUILD abcdefghij SCOUT 0
BUILD a-b SCOUT 0
INIT 1
INIT 1 2 3
INIT 1x 5
INIT 5 5y
QUERY
QUERY 0 1
RANK 1 2
RANK x
STATS 5
UNDO 9
MOVE a b
FOO 1 2 3
INIT 500 50
STATS
QUIT
""")

add("18_err_domain_recovery", "error_handling", "domain errors then successful recovery",
    """INIT 600 40
BUILD p1 SCOUT 0
BUILD p1 SCOUT 1
MOVE p1 5
MOVE p1 5
ENGAGE p1 p9
BUILD p2 DREAD 0
UPGRADE p2 1
ENGAGE p1 p2
BUILD p3 CRUISER 0
UPGRADE p1 2
ENGAGE p1 p3
STATS
QUERY 0
UNDO
STATS
QUIT
""")

add("19_stress_scale", "stress", "600+ deterministic commands over a 40 ship fleet",
    stress_scale(random.Random(2026)))

add("20_stress_adversarial_churn", "stress", "interleaved build/upgrade/move/undo churn",
    stress_churn(random.Random(777)))


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p088_strategic_armada",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in CASE_IDS:
        in_name = "cases/%s.in" % entry["id"]
        path = os.path.join(HERE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(entry["body"])
        manifest["cases"].append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": in_name,
            "out_file": "cases/%s.out" % entry["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASE_IDS))


if __name__ == "__main__":
    main()
