"""Deterministic case generator for p313_urban_rampage (20 semantic cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

RNG = random.Random(2026)
CASES = []


def emit(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def district_line(did, name, heat, crew, crimes, level):
    return "ADD %d %s %d %d %d %d" % (did, name, heat, crew, crimes, level)


def base_world():
    return [
        "INIT 7 8 4000",
        district_line(1, "downtown", 1200, 6, 45, 3),
        district_line(2, "harbor", 900, 4, 20, 2),
        district_line(3, "alley", 2100, 9, 70, 4),
        district_line(4, "suburb", 300, 2, 5, 1),
        district_line(5, "steelmill", 3300, 5, 90, 5),
    ]


# ---------------------------------------------------------------- smoke
emit("01_smoke_basic", "smoke", "init, add, lookup by id and stats", [
    "INIT 11 4 5000",
    district_line(1, "downtown", 1000, 5, 40, 3),
    district_line(2, "harbor", 500, 3, 10, 1),
    "QUERY id 1",
    "QUERY name harbor",
    "STATS",
    "STATE",
    "QUIT",
])

emit("02_smoke_workflow", "smoke", "full workflow with acts, rank and state", [
    "INIT 3 6 3000",
    district_line(1, "downtown", 800, 4, 30, 2),
    district_line(2, "harbor", 1500, 6, 60, 4),
    "ACT 1 raid 40",
    "ACT 2 stealth 25",
    "ACT 1 patrol 100",
    "RANK 2 heat",
    "STATE",
    "QUIT",
])

# ---------------------------------------------------------------- functional
emit("03_func_add_query", "functional", "add every field extreme and scan by level", [
    "INIT 10 8 10000",
    district_line(10, "alpha", 0, 0, 0, 1),
    district_line(20, "beta_2", 10000, 999, 1000000, 9),
    "QUERY level 1",
    "QUERY level 9",
    "QUERY crimes 0",
    "STATS",
    "QUIT",
])

emit("04_func_act_raid", "functional", "raid deltas, crew decrement and alert threshold", [
    "INIT 21 5 2000",
    district_line(1, "docks", 100, 1, 5, 2),
    "ACT 1 raid 100",
    "ACT 1 raid 500",
    "ACT 1 raid 500",
    "ACT 1 raid 500",
    "QUERY id 1",
    "QUIT",
])

emit("05_func_act_stealth_bribe", "functional", "heat reduction clamps at zero", [
    "INIT 22 5 4000",
    district_line(1, "docks", 30, 3, 10, 2),
    district_line(2, "park", 12, 2, 0, 1),
    "ACT 1 stealth 5",
    "ACT 2 bribe 9",
    "ACT 2 bribe 100",
    "QUERY heat 0 0",
    "STATS",
    "QUIT",
])

emit("06_func_recruit_patrol", "functional", "crew cap and patrol crime increment", [
    "INIT 23 6 600",
    district_line(1, "docks", 5, 990, 3, 2),
    district_line(2, "park", 580, 1, 9, 3),
    "ACT 1 recruit 50",
    "ACT 1 recruit 200",
    "ACT 2 patrol 100",
    "ACT 2 patrol 100",
    "QUERY id 1",
    "QUERY id 2",
    "STATE",
    "QUIT",
])

emit("07_func_query_ranges", "functional", "heat window scan and crime threshold scan", [
    "INIT 24 8 5000",
    district_line(3, "a3", 100, 1, 10, 1),
    district_line(1, "a1", 900, 2, 50, 4),
    district_line(2, "a2", 900, 3, 50, 2),
    district_line(4, "a4", 2500, 4, 900, 5),
    "QUERY heat 900 2500",
    "QUERY crimes 50",
    "QUERY crimes 901",
    "QUERY level 2",
    "QUIT",
])

emit("08_func_rank_ties", "functional", "rank tie-break by crimes then id", [
    "INIT 25 8 5000",
    district_line(5, "e5", 700, 1, 11, 2),
    district_line(2, "e2", 700, 2, 40, 2),
    district_line(9, "e9", 700, 3, 40, 2),
    district_line(1, "e1", 100, 4, 40, 5),
    "RANK 4 heat",
    "RANK 2 crimes",
    "RANK 3 crew",
    "RANK 3 level",
    "QUIT",
])

emit("09_func_undo_rollback", "functional", "undo replays creation and update inverses", [
    "INIT 26 8 4000",
    district_line(1, "keep", 100, 1, 10, 1),
    "ACT 1 raid 20",
    "ACT 1 recruit 30",
    district_line(2, "temp", 50, 0, 0, 2),
    "ACT 2 bribe 3",
    "UNDO 2",
    "QUERY id 1",
    "UNDO 1",
    "QUERY name keep",
    "UNDO 10",
    "QUERY id 2",
    "UNDO 64",
    "STATE",
    "QUIT",
])

emit("10_func_cross_state", "functional", "interleaved updates keep aggregates consistent", [
    "INIT 27 6 2500",
    district_line(1, "one", 100, 2, 10, 2),
    district_line(2, "two", 200, 3, 20, 3),
    "ACT 1 raid 30",
    "ACT 2 recruit 10",
    "STATS",
    "ACT 1 stealth 20",
    "STATS",
    "RANK 2 heat",
    "STATE",
    "UNDO 2",
    "STATS",
    "QUIT",
])

# ---------------------------------------------------------------- boundary
emit("11_edge_empty", "boundary", "empty and whitespace-only input", [
    "",
    "   ",
    "\t\t",
    "QUIT",
])

emit("12_edge_thresholds", "boundary", "heat_limit equality and range edges", [
    "INIT 28 2 100",
    district_line(1, "edge", 0, 1, 0, 1),
    "ACT 1 raid 33",
    "ACT 1 raid 1",
    "ACT 1 bribe 20",
    "ACT 1 recruit 1",
    "QUERY heat 0 100",
    "QUERY crimes 999999 1000000",
    "QUIT",
])

emit("13_edge_zero_neg_extremes", "boundary", "zero magnitudes and out-of-range values", [
    "INIT 0 1 0",
    district_line(1, "zero", 0, 0, 0, 1),
    "ACT 1 raid 0",
    "ACT 1 patrol -5",
    "ACT 1 stealth 501",
    "ADD 0 bad_name 0 0 0 1",
    "ADD 2 Upper 0 0 0 1",
    "QUERY heat 0 10001",
    "QUIT",
])

emit("14_edge_single_and_ties", "boundary", "single entity stats and median parity", [
    "INIT 29 3 900",
    district_line(7, "single", 3, 1, 1, 1),
    "STATS",
    "RANK 1 heat",
    district_line(8, "second", 4, 1, 1, 1),
    "STATS",
    "RANK 5 heat",
    "QUIT",
])

# ---------------------------------------------------------------- control flow
emit("15_cf_early_exits", "control_flow", "guard clauses, unknown commands and quit mid-stream", [
    "INIT 30 4 1000",
    "ADD 1 gate 10 1 1 1",
    "ACT 1 raid 1",
    "QUIT",
    "ACT 1 raid 5",
    "STATS",
])

emit("16_cf_loop_continue_break", "control_flow", "invalid interleaved with alternating kinds", [
    "INIT 31 5 1200",
    "BOGUS",
    "ADD 1 a 10 0 0 1",
    "ADD 1 a 10 0 0 1",
    "ADD 2 b 500 1 5 2",
    "ADD 3 c 1200 2 6 3",
    "ACT 1 raid 500",
    "ACT 2 stealth 500",
    "ACT 3 bribe 500",
    "ACT 9 recruit 1",
    "ACT 2 nope 5",
    "ACT 2 recruit 100",
    "STATS",
    "QUIT",
])

# ---------------------------------------------------------------- error handling
emit("17_err_syntax_args", "error_handling", "wrong arity and bad types followed by recovery", [
    "INIT",
    "INIT a b c",
    "INIT 1 2",
    "ADD",
    "ADD 1 x 1 1 1",
    "UNDO",
    "UNDO 0",
    "QUERY",
    "QUERY nope",
    "RANK",
    "RANK 1",
    "RANK 1 bogus",
    "STATS extra",
    "INIT 5 2 100",
    "ADD 1 ok 4 4 4 4",
    "STATS",
    "QUIT",
])

emit("18_err_domain_recovery", "error_handling", "capacity, dup id and empty undo then recovery", [
    "INIT 32 2 500",
    "ADD 1 aa 10 1 1 1",
    "ADD 2 bb 20 2 2 2",
    "ADD 3 cc 30 3 3 3",
    "ADD 1 zz 0 0 0 1",
    "UNDO 1",
    "UNDO 1",
    "UNDO 1",
    "ADD 3 cc 30 3 3 3",
    "ACT 3 raid 1",
    "QUERY id 3",
    "STATE",
    "QUIT",
])

# ---------------------------------------------------------------- stress
STRESS = ["INIT 33 16 4000"]
for i in range(1, 13):
    STRESS.append(district_line(i, "zone_%d" % i, RNG.randrange(0, 3000),
                                RNG.randrange(0, 8), RNG.randrange(0, 300), RNG.randrange(1, 10)))
for _ in range(600):
    pick = RNG.randrange(0, 100)
    did = RNG.randrange(1, 15)
    if pick < 30:
        STRESS.append("ACT %d raid %d" % (did, RNG.randrange(1, 120)))
    elif pick < 50:
        STRESS.append("ACT %d stealth %d" % (did, RNG.randrange(1, 200)))
    elif pick < 62:
        STRESS.append("ACT %d patrol %d" % (did, RNG.randrange(1, 50)))
    elif pick < 72:
        STRESS.append("ACT %d bribe %d" % (did, RNG.randrange(1, 80)))
    elif pick < 82:
        STRESS.append("ACT %d recruit %d" % (did, RNG.randrange(1, 20)))
    elif pick < 90:
        STRESS.append("UNDO %d" % RNG.randrange(1, 6))
    elif pick < 96:
        STRESS.append("QUERY crimes %d" % RNG.randrange(0, 400))
    else:
        STRESS.append("STATS")
STRESS.append("STATE")
STRESS.append("QUIT")
emit("19_stress_scale", "stress", "600 deterministic interleaved commands", STRESS)

CHURN = ["INIT 34 10 2000"]
for i in range(1, 8):
    CHURN.append(district_line(i, "churn%d" % i, RNG.randrange(0, 1500),
                               RNG.randrange(0, 5), RNG.randrange(0, 50), RNG.randrange(1, 6)))
for step in range(320):
    pick = RNG.randrange(0, 100)
    if pick < 22:
        nid = 20 + step
        CHURN.append(district_line(nid, "new%d" % nid, RNG.randrange(0, 900),
                                   RNG.randrange(0, 3), RNG.randrange(0, 20), RNG.randrange(1, 4)))
    elif pick < 62:
        CHURN.append("ACT %d raid %d" % (RNG.randrange(1, 40), RNG.randrange(1, 30)))
    elif pick < 74:
        CHURN.append("UNDO %d" % RNG.randrange(1, 4))
    elif pick < 84:
        CHURN.append("QUERY id %d" % RNG.randrange(1, 40))
    elif pick < 92:
        CHURN.append("RANK 3 heat")
    elif pick < 96:
        CHURN.append("QUERY heat 0 900")
    else:
        CHURN.append("ACT %d stealth %d" % (RNG.randrange(1, 40), RNG.randrange(1, 40)))
CHURN.append("QUIT")
emit("20_stress_adversarial_churn", "stress", "interleaved add/act/undo/query churn", CHURN)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    for item in CASES:
        in_path = os.path.join(CASES_DIR, item["id"] + ".in")
        out_name = "cases/" + item["id"] + ".out"
        with open(in_path, "w") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p313_urban_rampage",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
