"""Deterministic generator for the Battlefield Showdown case corpus."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(2026)
CASES_LIST = []


def emit(cid, tag, description, lines):
    """Materialize one .in file and remember its manifest entry."""
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_LIST.append({
        "id": cid, "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


def build_basic():
    emit("01_smoke_basic", "smoke", "Initialise, add three units and print state.", [
        "INIT 4",
        "ADD alpha A 120 25",
        "ADD bravo B 90 30",
        "ADD charlie B 40 10",
        "STATE",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "Full attack, step, rank and stats workflow.", [
        "INIT 5",
        "ADD alpha A 120 25",
        "ADD bravo B 90 30",
        "ADD charlie A 70 18",
        "ADD delta B 55 12",
        "ACT alpha bravo",
        "STEP 2",
        "RANK 4",
        "STATS",
        "LIST B",
    ])


def build_functional():
    emit("03_func_add_list", "functional", "Repeated adds and per-team listings.", [
        "INIT 8",
        "ADD u1 A 200 40", "ADD u2 A 150 35", "ADD u3 A 80 20",
        "ADD v1 B 190 38", "ADD v2 B 160 30", "ADD v3 B 60 15",
        "LIST A", "LIST B", "STATE",
    ])
    emit("04_func_act_basic", "functional", "Sequential attacks including a kill and veteran bonus.", [
        "INIT 4",
        "ADD hero A 300 50", "ADD raider B 70 20",
        "ACT raider hero", "ACT hero raider", "ACT hero raider",
        "ACT hero raider", "ACT raider hero",
        "RANK 2", "STATS",
    ])
    emit("05_func_step_autotarget", "functional", "Tick simulation with dynamic lowest-hp targeting.", [
        "INIT 6",
        "ADD a1 A 140 22", "ADD a2 A 100 18",
        "ADD b1 B 90 16", "ADD b2 B 65 14", "ADD b3 B 40 9",
        "STEP 1", "STATE", "STEP 3", "LIST B", "STATS",
    ])
    emit("06_func_rank_tiebreak", "functional", "Ranking tie-breaks by hp then identifier.", [
        "INIT 6",
        "ADD m3 A 100 20", "ADD m1 A 100 20", "ADD m2 A 50 20",
        "ADD z9 B 100 20", "ADD z5 B 30 20",
        "ACT m1 z9", "ACT m3 z5", "STEP 1", "RANK 3", "RANK 6",
    ])
    emit("07_func_stats_aggregate", "functional", "Mean/median hp and top killer over mixed teams.", [
        "INIT 7",
        "ADD s1 A 210 30", "ADD s2 A 90 22", "ADD s3 A 61 19", "ADD s4 A 40 11",
        "ADD t1 B 180 28", "ADD t2 B 55 17",
        "ACT s1 t2", "ACT s2 t2", "ACT s1 t1", "STEP 2",
        "STATS", "RANK 7",
    ])
    emit("08_func_undo_restore", "functional", "Multi-step undo restores hp, kills and damage totals.", [
        "INIT 5",
        "ADD p1 A 160 30", "ADD p2 B 120 26",
        "ACT p1 p2", "STEP 2", "STATS",
        "UNDO 1", "STATS", "UNDO 2", "STATE", "STATS", "UNDO 9",
    ])
    emit("09_func_cross_state", "functional", "Interleaved add/attack/undo then continued battle.", [
        "INIT 6",
        "ADD k1 A 130 21", "ADD k2 B 110 24", "ADD k3 A 70 13",
        "ACT k2 k1", "UNDO 1", "ADD k4 B 95 19",
        "ACT k1 k2", "STEP 2", "UNDO 1", "ACT k3 k4", "STATE", "STATS",
    ])
    emit("10_func_capacity", "functional", "Capacity ceiling and duplicate identifier rejection.", [
        "INIT 3",
        "ADD a1 A 100 20", "ADD a2 A 100 20", "ADD a3 B 100 20",
        "ADD a4 B 100 20", "ADD a1 B 100 20", "LIST A", "STATE",
        "UNDO 1", "STATE", "UNDO 1", "STATE",
    ])


def build_boundary():
    emit("11_edge_empty", "boundary", "Empty and whitespace-only stdin produces no output.", [
        "   ", "\t", "", "  \t  ", ""])
    emit("12_edge_thresholds", "boundary", "Inclusive hp/atk/ticks/rank boundaries and one-past errors.", [
        "INIT 1",
        "ADD low A 1 1", "ADD high B 1000 500", "ADD over B 1001 500",
        "ADD zero A 0 10", "ADD bigatk A 900 501", "LIST A", "LIST B",
        "ACT low high", "STEP 1", "STEP 1000", "RANK 1", "RANK 500", "RANK 501",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Signed literals, negatives and oversized integers.", [
        "INIT +2",
        "ADD n1 A +100 +20", "ADD n2 B 50 5",
        "ADD n3 A -5 10", "ADD n4 A 10 -10",
        "INIT -5", "INIT 0", "INIT 501",
        "RANK -1", "RANK 0", "UNDO +2",
        "ACT n1 n2", "STEP 1", "STATS",
    ])
    emit("14_edge_single_and_ties", "boundary", "Single-unit arena plus identical-hp tie resolution.", [
        "INIT 4",
        "ADD solo A 100 25", "STATE", "RANK 4", "STEP 5", "STATS", "UNDO 1",
        "ADD b1 B 80 20", "ADD b2 B 80 20", "ADD b0 B 80 20",
        "ACT solo b2", "STEP 1", "STATE", "LIST B", "RANK 2",
    ])


def build_control():
    emit("15_cf_early_exits", "control_flow", "Commands before INIT, empty-team step and QUIT mid stream.", [
        "ADD ghost A 100 20", "STATS", "LIST A", "RANK 5",
        "INIT 3", "ADD only A 90 15", "STEP 4", "STATE",
        "QUIT", "STATE",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Units dying inside a tick are skipped by later rounds.", [
        "INIT 6",
        "ADD f1 A 40 50", "ADD f2 A 30 45", "ADD g1 B 35 8", "ADD g2 B 20 6",
        "STEP 1", "STATE", "STEP 2", "STATE",
        "ADD g3 B 10 1", "ACT f1 g3", "ACT f2 g1", "STEP 1", "STATS", "RANK 6",
    ])


def build_errors():
    emit("17_err_syntax_args", "error_handling", "Bad arity/team/id tokens followed by valid recovery.", [
        "INIT 4", "ADD", "ADD u1", "ADD u1 C 100 20", "ADD u1 A 100",
        "ADD u1 A 100 20 extra", "ADD u@1 A 100 20", "ADD u1 A 100 20",
        "BOGUS", "LIST", "LIST C", "LIST A", "RANK", "RANK x", "STATS now", "STATE", "STATE extra",
    ])
    emit("18_err_domain_recovery", "error_handling", "Unknown target, self/friendly fire, dead attacker, no history.", [
        "INIT 4", "UNDO 1", "ACT u1 u2",
        "ADD u1 A 120 30", "ADD u2 A 90 20", "ADD u3 B 110 25",
        "ACT u1 u3", "ACT u3 u1", "ACT u1 u1", "ACT u1 u2",
        "STEP 1", "ACT u3 u1", "STATE", "UNDO 2", "UNDO 1", "UNDO 5", "STATE",
        "ADD u4 B 200 40", "ACT u4 u1", "ACT u4 u1", "ACT u4 u1", "STATS",
    ])


def build_stress():
    lines = ["INIT 60"]
    ids = []
    for i in range(48):
        uid = "s%03d" % i
        ids.append(uid)
        team = "A" if i % 2 == 0 else "B"
        lines.append("ADD %s %s %d %d" % (uid, team, RNG.randint(40, 400), RNG.randint(6, 70)))
    for _ in range(520):
        kind = RNG.randint(0, 9)
        if kind < 4:
            lines.append("ACT %s %s" % (RNG.choice(ids), RNG.choice(ids)))
        elif kind < 6:
            lines.append("STEP %d" % RNG.randint(1, 4))
        elif kind < 8:
            lines.append("UNDO %d" % RNG.randint(1, 3))
        elif kind == 8:
            lines.append("RANK %d" % RNG.randint(1, 12))
        else:
            lines.append(RNG.choice(["STATS", "STATE", "LIST A", "LIST B"]))
    lines.append("QUIT")
    emit("19_stress_scale", "stress", "573 deterministic commands mixing every mutating path.", lines)

    lines = ["INIT 40"]
    ids = []
    for i in range(28):
        uid = "c%02d" % i
        ids.append(uid)
        lines.append("ADD %s %s %d %d" % (uid, "A" if i % 3 else "B", RNG.randint(30, 260), RNG.randint(5, 45)))
    for step in range(360):
        kind = RNG.randint(0, 11)
        if kind < 3:
            lines.append("ACT %s %s" % (RNG.choice(ids), RNG.choice(ids)))
        elif kind < 6:
            lines.append("STEP %d" % RNG.randint(1, 3))
        elif kind < 8:
            lines.append("UNDO %d" % RNG.randint(1, 4))
        elif kind == 8:
            lines.append("ADD new%02d %s %d %d" % (step, RNG.choice(["A", "B"]),
                                                  RNG.randint(20, 200), RNG.randint(4, 40)))
            ids.append("new%02d" % step)
        elif kind == 9:
            lines.append("RANK %d" % RNG.randint(2, 15))
        elif kind == 10:
            lines.append(RNG.choice(["STATS", "LIST A", "LIST B", "STATE"]))
        else:
            lines.append(RNG.choice(["UNDO 0", "RANK -3", "ADD bad A 0 1", "ACT zz c00"]))
    lines.append("STATS")
    emit("20_stress_adversarial_churn", "stress", "388 commands of churn with seeded valid and invalid ops.", lines)


def main():
    os.makedirs(CASES, exist_ok=True)
    build_basic()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p379_battlefield_showdown",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES_LIST), "cases")


if __name__ == "__main__":
    main()
