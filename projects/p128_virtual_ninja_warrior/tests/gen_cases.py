"""Deterministic generator for the Virtual Ninja Warrior semantic test suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(2026)


def emit(cid, tag, description, lines):
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    if len(lines) == 0:
        body = "\n"
    else:
        body = "\n".join(lines) + "\n"
    path = os.path.join(CASES, cid + ".in")
    handle = open(path, "w", encoding="utf-8")
    handle.write(body)
    handle.close()
    manifest["cases"].append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


manifest = {
    "schema_version": "2.0",
    "task_id": "p128_virtual_ninja_warrior",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}

emit(
    "01_smoke_basic",
    "smoke",
    "Initialize a level, inspect state and enemy detail, then quit.",
    [
        "INIT 2 120 45",
        "STATE",
        "QUERY 1",
        "QUERY 5",
        "STATS",
        "QUIT",
    ],
)

emit(
    "02_smoke_workflow",
    "smoke",
    "Complete a short mission: fight, advance, rank and inspect aggregates.",
    [
        "INIT 3 260 60",
        "ENGAGE 1 KATANA",
        "MOVE 3",
        "QUERY TOP 3",
        "STATE",
        "STATS",
        "UNDO",
        "MOVE 2",
        "QUIT",
    ],
)

lines = ["INIT 2 400 60", "QUERY 1"]
for _ in range(5):
    lines.append("ENGAGE 1 KATANA")
lines.extend(["QUERY 1", "STATS", "QUERY TOP 1", "STATE", "QUIT"])
emit("03_func_combat_kill", "functional", "Repeated katana strikes kill one enemy and score it.", lines)

lines = ["INIT 9 100 0"]
for _ in range(8):
    lines.append("ENGAGE 1 SHURIKEN")
lines.extend(["STATE", "MOVE 1", "UNDO", "STATE", "QUERY 1", "STATS", "QUIT"])
emit("04_func_combat_chip", "functional", "Minimum chip damage drains energy to zero and undo recovers.", lines)

emit(
    "05_func_move_traps",
    "functional",
    "Movement scores distance, pays level traps on multiples of seven, and hits bounds.",
    [
        "INIT 3 500 100",
        "MOVE 7",
        "STATE",
        "STATS",
        "MOVE 7",
        "MOVE 1",
        "MOVE 1",
        "UNDO",
        "STATE",
        "QUERY TOP 2",
        "QUIT",
    ],
)

emit(
    "06_func_undo_chain",
    "functional",
    "A three-deep history stack replays combat and movement in reverse.",
    [
        "INIT 5 300 80",
        "ENGAGE 1 KATANA",
        "MOVE 3",
        "ENGAGE 2 STAFF",
        "STATE",
        "UNDO",
        "STATE",
        "UNDO",
        "UNDO",
        "STATE",
        "QUERY 1",
        "UNDO",
        "STATS",
        "QUIT",
    ],
)

emit(
    "07_func_query_top_ties",
    "functional",
    "Top-K ranking respects threat descending with ascending id tie breaks.",
    [
        "INIT 3 200 50",
        "QUERY TOP 7",
        "QUERY TOP 3",
        "QUERY 5",
        "ENGAGE 3 KATANA",
        "QUERY TOP 1",
        "ENGAGE 3 KATANA",
        "ENGAGE 3 KATANA",
        "ENGAGE 3 KATANA",
        "QUERY TOP 1",
        "STATS",
        "QUIT",
    ],
)

emit(
    "08_func_query_range",
    "functional",
    "Threat range scans include endpoints, empty ranges and inverted bounds.",
    [
        "INIT 8 500 40",
        "QUERY RANGE 100 120",
        "QUERY RANGE 5 60",
        "QUERY RANGE 120 100",
        "QUERY 9",
        "QUERY 13",
        "QUERY RANGE -5 50",
        "QUERY RANGE 0 200",
        "STATS",
        "QUIT",
    ],
)

emit(
    "09_func_stats_aggregates",
    "functional",
    "Aggregate stats track integer mean hp and totals across mutations.",
    [
        "INIT 4 700 55",
        "STATS",
        "ENGAGE 1 KATANA",
        "ENGAGE 2 STAFF",
        "STATS",
        "MOVE 5",
        "STATS",
        "QUERY TOP 5",
        "STATE",
        "INIT 9 800 20",
        "STATS",
        "QUIT",
    ],
)

emit(
    "10_func_state_cross",
    "functional",
    "Combat, movement and queries share one evolving state across commands.",
    [
        "INIT 6 600 90",
        "ENGAGE 3 SHURIKEN",
        "MOVE 9",
        "ENGAGE 1 KATANA",
        "STATS",
        "STATE",
        "UNDO",
        "QUERY 3",
        "MOVE 4",
        "STATS",
        "QUERY TOP 4",
        "QUIT",
    ],
)

emit(
    "11_edge_empty",
    "boundary",
    "Whitespace-only stdin produces no output and exits zero.",
    ["", "   ", "\t", "  \t  ", ""],
)

emit(
    "12_edge_thresholds",
    "boundary",
    "Exact level, energy, stealth, step and top-K thresholds including equals.",
    [
        "INIT 1 1 0",
        "STATE",
        "MOVE 1",
        "INIT 1 2 100",
        "MOVE 1",
        "STATE",
        "INIT 9 9999 100",
        "STATS",
        "QUERY TOP 13",
        "QUERY TOP 14",
        "INIT 1 1 0",
        "QUERY TOP 5",
        "QUERY TOP 6",
        "INIT 2 9999 0",
        "MOVE 10",
        "MOVE 1",
        "INIT 9 9999 0",
        "ENGAGE 1 SHURIKEN",
        "MOVE 99",
        "QUIT",
    ],
)

emit(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero, negative and oversized inputs are rejected before any mutation.",
    [
        "INIT 1 -5 10",
        "INIT 1 10 -1",
        "INIT 0 10 10",
        "INIT 10 10 10",
        "INIT 1 0 5",
        "INIT 1 abc 5",
        "INIT 1 100 50",
        "MOVE 0",
        "MOVE -3",
        "MOVE 100",
        "ENGAGE 0 KATANA",
        "ENGAGE -1 KATANA",
        "ENGAGE 1 KATANA",
        "STATS",
        "QUIT",
    ],
)

emit(
    "14_edge_single_and_ties",
    "boundary",
    "A single top pick and equal-threat records break ties by ascending id.",
    [
        "INIT 3 400 100",
        "QUERY TOP 7",
        "QUERY TOP 3",
        "QUERY TOP 1",
        "QUERY RANGE 77 77",
        "QUERY 2",
        "ENGAGE 2 KATANA",
        "ENGAGE 2 KATANA",
        "QUERY TOP 7",
        "QUERY 4",
        "QUERY RANGE 108 108",
        "STATS",
        "QUIT",
    ],
)

emit(
    "15_cf_early_exits",
    "control_flow",
    "Guard clauses reject pre-init commands and history drains to an error exit.",
    [
        "ENGAGE 1 KATANA",
        "MOVE 2",
        "UNDO",
        "QUERY TOP 1",
        "STATE",
        "INIT 2 200 30",
        "ENGAGE 1 KATANA",
        "ENGAGE 1 KATANA",
        "ENGAGE 1 KATANA",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "MOVE 4",
        "MOVE 4",
        "QUIT",
    ],
)

lines = ["INIT 5 260 70"]
for step in range(12):
    if step % 3 == 0:
        lines.append("ENGAGE 1 SHURIKEN")
    elif step % 3 == 1:
        lines.append("ENGAGE 2 KATANA")
    else:
        lines.append("UNDO")
    if step % 4 == 3:
        lines.append("QUERY TOP 2")
for step in range(1, 7):
    lines.append("MOVE %d" % step)
    lines.append("UNDO")
lines.extend(["STATE", "STATS", "QUERY RANGE 60 130", "QUIT"])
emit("16_cf_loop_continue_break", "control_flow", "Alternating fight and undo loops leave a stable state.", lines)

emit(
    "17_err_syntax_args",
    "error_handling",
    "Bad arity, bad integers and unknown verbs recover without killing the engine.",
    [
        "STATE",
        "STATS",
        "QUERY X",
        "MOVE",
        "INIT 1 100",
        "INIT 1 100 50 extra",
        "INIT one 100 50",
        "FLY",
        "INIT 1 100 50",
        "MOVE two",
        "ENGAGE 1",
        "ENGAGE abc KATANA",
        "QUERY TOP",
        "QUERY RANGE 5",
        "QUERY BOGUS",
        "UNDO x",
        "STATE",
        "QUIT",
    ],
)

emit(
    "18_err_domain_recovery",
    "error_handling",
    "Domain errors for weapons, dead targets and ranges are followed by valid play.",
    [
        "INIT 3 300 40",
        "ENGAGE 1 BLADE",
        "ENGAGE 0 KATANA",
        "ENGAGE 99 KATANA",
        "MOVE 0",
        "MOVE 100",
        "INIT 3 300 40",
        "ENGAGE 1 KATANA",
        "ENGAGE 1 KATANA",
        "ENGAGE 1 KATANA",
        "ENGAGE 1 KATANA",
        "ENGAGE 1 KATANA",
        "UNDO",
        "QUERY 1",
        "STATS",
        "QUIT",
    ],
)


def stress_scale():
    lines = []
    level = 1
    for index in range(720):
        slot = index % 12
        if slot == 0:
            level = 1 + (index // 12) % 9
            lines.append("INIT %d %d %d" % (level, 400 + (index % 300), (index * 7) % 101))
        elif slot <= 4:
            target = 1 + (index * 3) % (4 + level)
            weapon = ["KATANA", "SHURIKEN", "STAFF"][index % 3]
            lines.append("ENGAGE %d %s" % (target, weapon))
        elif slot <= 7:
            lines.append("MOVE %d" % (1 + (index * 5) % 9))
        elif slot == 8:
            lines.append("UNDO")
        elif slot == 9:
            lines.append("QUERY TOP %d" % (1 + index % (4 + level)))
        elif slot == 10:
            lines.append("QUERY RANGE %d %d" % (60 + index % 30, 100 + index % 50))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


emit("19_stress_scale", "stress", "720 deterministic lifecycle commands across all nine levels.", stress_scale())


def stress_churn():
    lines = []
    for index in range(200):
        slot = index % 10
        if slot == 0:
            lines.append("INIT 4 %d %d" % (300 + index % 100, (index * 11) % 101))
        elif slot == 1:
            lines.append("ENGAGE 1 KATANA")
        elif slot == 2:
            lines.append("MOVE 1")
        elif slot == 3:
            lines.append("UNDO")
        elif slot == 4:
            lines.append("QUERY 1")
        elif slot == 5:
            lines.append("ENGAGE 3 STAFF")
        elif slot == 6:
            lines.append("MOVE 7")
        elif slot == 7:
            lines.append("QUERY TOP 3")
        elif slot == 8:
            lines.append("UNDO")
        else:
            lines.append("STATS")
    lines.extend(["STATE", "QUERY TOP 4", "QUIT"])
    return lines


emit("20_stress_adversarial_churn", "stress", "Interleaved create, fight, move, undo and query churn.", stress_churn())

lines = ["INIT 2 500 100", "ENGAGE 2 KATANA", "ENGAGE 2 KATANA", "QUERY 2", "STATS", "UNDO", "QUERY 2", "STATS", "STATE", "MOVE 4", "UNDO", "STATE", "QUIT"]
emit("21_func_undo_kill_restore", "functional", "Undo restores a killed enemy together with score and counters.", lines)

lines = ["INIT 8 500 40", "QUERY TOP 12", "QUERY TOP 6", "QUERY TOP 1", "QUERY TOP 13", "ENGAGE 3 KATANA", "QUERY TOP 12", "STATS", "QUIT"]
emit("22_func_ranking_ties", "functional", "Full ranking with duplicate threats and a post-kill re-rank.", lines)

manifest_path = os.path.join(ROOT, "manifest.json")
handle = open(manifest_path, "w", encoding="utf-8")
json.dump(manifest, handle, indent=2)
handle.write("\n")
handle.close()
print("generated", len(manifest["cases"]), "cases")
