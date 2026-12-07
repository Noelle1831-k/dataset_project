import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
CASE_ROWS = []


def add(cid, tag, text, description):
    CASE_ROWS.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    (CASES / (cid + ".in")).write_text(text.rstrip("\n") + "\n", encoding="utf-8")


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 30"]
    pending = 0
    for i in range(650):
        pick = rng.randrange(10)
        if pick <= 1:
            rid = 1000 + i
            lines.append("ADD %d N%d hill 1 %d %d %d" % (
                rid, i, rng.randrange(1, 40), rng.randrange(20, 120), rng.randrange(0, 12)))
        elif pick <= 3:
            lines.append("TRAIN %d %d" % (rng.randrange(1, 31), rng.randrange(1, 12)))
        elif pick <= 5:
            lines.append("MOVE %d %d %d" % (rng.randrange(1, 31), rng.randrange(1, 31), rng.randrange(1, 15)))
        elif pick == 6:
            lines.append("LIST %d" % rng.randrange(0, 3))
        elif pick == 7:
            lines.append("RANK %d" % rng.randrange(1, 6))
        elif pick == 8:
            lines.append("STATS")
        else:
            lines.append("UNDO")
            pending += 1
    lines.extend(["LIST 1", "RANK 10", "STATS", "QUIT"])
    return "\n".join(lines)


def stress_churn():
    rng = random.Random(777)
    lines = ["INIT 12"]
    for i in range(620):
        pick = rng.randrange(12)
        if pick <= 2:
            lines.append("MOVE %d %d %d" % (rng.randrange(1, 13), rng.randrange(1, 13), rng.randrange(1, 18)))
        elif pick <= 5:
            lines.append("TRAIN %d %d" % (rng.randrange(1, 13), rng.randrange(1, 9)))
        elif pick <= 7:
            lines.append("ADD %d C%d forest 1 20 60 5" % (200 + i, i))
        elif pick <= 9:
            lines.append("UNDO")
        elif pick == 10:
            lines.append("RANK 4")
        else:
            lines.append("STATS")
    lines.extend(["UNDO", "UNDO", "LIST", "STATS", "QUIT"])
    return "\n".join(lines)


add("01_smoke_basic", "smoke", "INIT 4\nLIST\nSTATS\nQUIT\n", "Initialize, list and summarize four generated realms.")
add("02_smoke_workflow", "smoke", """INIT 5
ADD 99 A plain 1 50 100 8
TRAIN 99 5
MOVE 99 2 10
LIST 1
RANK 3
STATS
UNDO
STATS
QUIT
""", "Full create-train-attack-query-undo workflow.")
add("03_func_init_list", "functional", """INIT 7
LIST 1
LIST 2
LIST 0
LIST 7
QUIT
""", "Owner-filtered listings and out-of-range owner rejection.")
add("04_func_add_train", "functional", """INIT 3
ADD 40 Fortress hill 1 25 80 9
ADD 41 Camp forest 2 30 12 4
TRAIN 40 5
TRAIN 41 2
LIST
STATS
QUIT
""", "Create realms, train on one, and reject training enemy troops.")
add("05_func_move_reinforce", "functional", """INIT 2
ADD 10 Base plain 1 80 200 5
ADD 11 Depot forest 1 20 40 6
MOVE 10 11 17
LIST 1
STATS
UNDO
LIST 1
QUIT
""", "Reinforcement transfer and rollback of a successful move.")
add("06_func_combat_capture", "functional", """INIT 2
ADD 20 Sword plain 1 40 100 4
ADD 21 Target plain 2 5 30 2
ADD 22 Wood forest 0 8 20 3
MOVE 20 21 20
LIST
MOVE 20 22 8
RANK 5
STATS
QUIT
""", "Plain capture followed by forest capture with strict integer combat.")
add("07_func_combat_repel", "functional", """INIT 2
ADD 30 Guard plain 1 20 50 2
ADD 31 Wall hill 2 15 20 5
MOVE 30 31 15
STATS
MOVE 30 31 5
STATS
QUIT
""", "Hill defense repels attacks and reports remaining defenders.")
add("08_func_undo", "functional", """INIT 4
ADD 50 New plain 1 30 60 3
TRAIN 1 7
MOVE 1 2 8
UNDO
STATS
UNDO
STATS
UNDO
UNDO
QUIT
""", "Nested undo restores turn and state repeatedly, then reports empty history.")
add("09_func_rank", "functional", """INIT 6
ADD 60 Alpha plain 1 10 10 10
ADD 61 Beta hill 1 10 10 10
ADD 62 Gamma forest 2 50 90 1
RANK 1
RANK 3
RANK 10
QUIT
""", "Ranking uses score descending and id ascending for ties.")
add("10_func_stats", "functional", """INIT 9
STATS
TRAIN 1 9
MOVE 1 2 5
LIST
STATS
QUIT
""", "Aggregate statistics change after economy and combat mutations.")
add("11_edge_empty", "boundary", "\n   \n\t\nQUIT\n   \n", "Blank and whitespace-only input is ignored.")
add("12_edge_thresholds", "boundary", """INIT 1
ADD 1 Base plain 1 50 100 5
ADD 10 Eq plain 2 4 0 2
ADD 11 Over plain 2 4 0 2
ADD 12 HillEq hill 2 2 0 2
ADD 13 HillOver hill 2 2 0 2
MOVE 1 10 3
MOVE 1 11 4
MOVE 1 12 4
MOVE 1 13 5
QUIT
""", "Exact, one-over and terrain-scaled attack/defense thresholds.")
add("13_edge_zero_neg_extremes", "boundary", """INIT 1
TRAIN 1 0
TRAIN 1 -2
MOVE 1 1 0
ADD 80 Zero plain 0 0 0 0
LIST 0
RANK 1
STATS
QUIT
""", "Zero and negative quantities are rejected while zero-valued realms remain valid.")
add("14_edge_single_and_ties", "boundary", """INIT 1
LIST
RANK 2
STATS
ADD 2 Lone plain 1 5 5 5
RANK 3
STATS
QUIT
""", "Single-realm state and equal-score ranking ties by id.")
add("15_cf_early_exits", "control_flow", """INIT 2
TRAIN 9 5
MOVE 2 1 3
UNDO 1
RANK 0
STATS
ADD 70 Last plain 1 7 8 9
TRAIN 70 2
MOVE 70 1 1
QUIT
""", "Early-return guards for missing ids, enemy ownership, and invalid arguments.")
add("16_cf_loop_continue_break", "control_flow", """INIT 4
LIST 0
ADD 90 Z plain 2 2 2 2
MOVE 1 90 1
MOVE 1 90 5
LIST 1
UNDO
UNDO
UNDO
STATS
QUIT
""", "Filter loops, alternating capture checks and repeated rollback branches.")
add("17_err_syntax_args", "error_handling", """INIT 2
ADD 1
ADD x One plain 1 9 9 9
ADD 2 Two lava 1 9 9 9
ADD 3 Three plain 5 9 9 9
TRAIN 1
TRAIN 1 x
MOVE 1 2
BOGUS
LIST 9
STATS extra
QUIT
""", "Malformed arity, non-integers and invalid enumerations recover cleanly.")
add("18_err_domain_recovery", "error_handling", """INIT 2
ADD 4 Dup plain 1 20 50 5
ADD 4 Dup2 plain 1 20 50 5
TRAIN 4 30
TRAIN 999 5
MOVE 4 999 2
MOVE 4 4 1
MOVE 4 5 99
UNDO
INIT 3
LIST
STATS
QUIT
""", "Domain errors and a full reset are followed by valid recovery commands.")
add("19_stress_scale", "stress", stress_scale(), "650 deterministic mixed commands exercise scaling and stable indexing.")
add("20_stress_adversarial_churn", "stress", stress_churn(), "Interleaved create, train, move, undo and query churn.")
add("21_func_cross_state", "functional", """INIT 6
LIST
ADD 100 Nexus plain 1 40 90 7
MOVE 100 2 20
MOVE 100 3 3
TRAIN 100 4
STATS
RANK 6
UNDO
UNDO
LIST 1
STATS
QUIT
""", "Cross-command state changes and two-step rollback after mixed mutations.")
add("22_boundary_caps", "boundary", """INIT 1
ADD 1000 Edge plain 0 1000000 1000000000 1000000
TRAIN 1 250
LIST 1
STATS
QUIT
""", "Large legal field values and maximum training cost arithmetic.")

with (ROOT / "manifest.json").open("w", encoding="utf-8") as handle:
    json.dump({
        "schema_version": "2.0",
        "task_id": "p035_realm_conquest",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }, handle, indent=2)
    handle.write("\n")
print("generated", len(CASE_ROWS), "cases")
