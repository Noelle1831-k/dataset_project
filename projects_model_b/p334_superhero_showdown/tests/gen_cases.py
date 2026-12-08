"""Deterministic case generator for the Model-B Superhero Showdown engine."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p334_superhero_showdown"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description):
    """Queue one case and normalise the trailing newline."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "lines": [line for line in lines],
    })


def hero(hid, name, power, agility, energy):
    return "ROSTER hid=%s name=%s power=%d agility=%d energy=%d" % (hid, name, power, agility, energy)


def villain(vid, hp, armor, threat):
    return "SUMMON vid=%s hp=%d armor=%d threat=%d" % (vid, hp, armor, threat)


def strike(hid, vid, combo):
    return "STRIKE hid=%s vid=%s combo=%d" % (hid, vid, combo)


def build_smoke():
    add("01_smoke_basic", "smoke", [
        "",
        hero("aurora", "Aurora", 120, 60, 400),
        villain("nightshade", 900, 1200, 4),
        strike("aurora", "nightshade", 2),
        "REPORT vid=nightshade",
        "REPORT",
        "EXIT",
    ], "Single hero registers, spawns a villain and lands one combo strike.")
    add("02_smoke_workflow", "smoke", [
        hero("aurora", "Aurora", 120, 60, 400),
        hero("titan", "Titan", 200, 30, 300),
        villain("nightshade", 1500, 800, 4),
        villain("brute", 2500, 2500, 7),
        strike("aurora", "nightshade", 1),
        strike("titan", "brute", 6),
        strike("aurora", "nightshade", 4),
        "ROLLBACK n=1",
        "LEADERBOARD k=2",
        "REPORT",
        "EXIT",
    ], "Two-hero squad, two villains, rollback and a ranked leaderboard.")


def build_functional():
    add("03_func_roster_summon", "functional", [
        hero("h1", "H1", 50, 40, 100),
        hero("h1", "H2", 60, 40, 100),
        villain("v1", 500, 500, 2),
        villain("v1", 500, 0, 1),
        hero("h2", "H2", 80, 70, 120),
        villain("v2", 800, 1500, 3),
        "REPORT",
        "LEADERBOARD k=5",
        "EXIT",
    ], "Duplicate hero and villain identifiers are rejected while valid ones register.")
    add("04_func_combo_damage", "functional", [
        hero("combo", "Combo", 100, 50, 1000),
        villain("sandbag", 100000, 0, 1),
        strike("combo", "sandbag", 1),
        strike("combo", "sandbag", 2),
        strike("combo", "sandbag", 3),
        strike("combo", "sandbag", 4),
        strike("combo", "sandbag", 5),
        strike("combo", "sandbag", 6),
        "REPORT vid=sandbag",
        "REPORT",
        "EXIT",
    ], "Combo ladder exercises every raw-power term including critical scaling.")
    add("05_func_armor_sweep", "functional", [
        hero("aegis", "Aegis", 250, 80, 900),
        villain("plate0", 100000, 0, 1),
        villain("plate25", 100000, 2500, 2),
        villain("plate50", 100000, 5000, 3),
        villain("plate75", 100000, 7500, 4),
        villain("plate90", 100000, 9000, 5),
        strike("aegis", "plate0", 3),
        strike("aegis", "plate25", 3),
        strike("aegis", "plate50", 3),
        strike("aegis", "plate75", 3),
        strike("aegis", "plate90", 3),
        "REPORT",
        "EXIT",
    ], "Basis-point armor sweep from zero mitigation to the maximum 9000.")
    add("06_func_crit_threshold", "functional", [
        hero("edge", "Edge", 90, 45, 500),
        villain("dummy", 100000, 1000, 1),
        strike("edge", "dummy", 3),
        strike("edge", "dummy", 4),
        strike("edge", "dummy", 5),
        strike("edge", "dummy", 6),
        strike("edge", "dummy", 7),
        "LEADERBOARD k=1",
        "REPORT vid=dummy",
        "EXIT",
    ], "Combo sizes 4 versus 5 pin the critical-hit threshold exactly.")
    add("07_func_energy_cost", "functional", [
        hero("drain", "Drain", 60, 30, 20),
        villain("target", 100000, 500, 1),
        strike("drain", "target", 8),
        strike("drain", "target", 2),
        strike("drain", "target", 1),
        "ROLLBACK n=1",
        strike("drain", "target", 1),
        "REPORT vid=target",
        "LEADERBOARD k=1",
        "EXIT",
    ], "Energy cost 3+2*combo drains a small pool and blocks a second strike.")
    add("08_func_leaderboard_ties", "functional", [
        hero("beta", "Beta", 50, 50, 50),
        hero("alpha", "Alpha", 50, 50, 50),
        hero("gamma", "Gamma", 80, 10, 10),
        hero("delta", "Delta", 50, 90, 200),
        villain("t1", 100000, 0, 1),
        villain("t2", 100000, 0, 1),
        strike("beta", "t1", 2),
        strike("alpha", "t2", 2),
        "LEADERBOARD k=4",
        "LEADERBOARD k=2 min=1",
        "EXIT",
    ], "Equal damage ties break by power then identifier; min filters zero-damage heroes.")
    add("09_func_rollback_chain", "functional", [
        hero("rewind", "Rewind", 150, 60, 1200),
        villain("boss", 20000, 2000, 6),
        strike("rewind", "boss", 4),
        strike("rewind", "boss", 6),
        strike("rewind", "boss", 2),
        strike("rewind", "boss", 8),
        "ROLLBACK n=2",
        "REPORT vid=boss",
        "ROLLBACK n=2",
        "REPORT",
        "LEADERBOARD k=1",
        "ROLLBACK n=1",
        strike("rewind", "boss", 3),
        "REPORT vid=boss",
        "EXIT",
    ], "Two-stage rollback restores energy and hp, then history empties out.")
    add("10_func_report_metrics", "functional", [
        hero("stat", "Stat", 120, 40, 2000),
        villain("m1", 100000, 0, 1),
        villain("m2", 100000, 3000, 2),
        strike("stat", "m1", 1),
        strike("stat", "m1", 5),
        strike("stat", "m2", 2),
        strike("stat", "m2", 7),
        strike("stat", "m1", 3),
        "REPORT",
        "REPORT vid=m2",
        "EXIT",
    ], "Five uneven damages drive integer mean, lower median and p90 rollups.")
    add("21_func_topk_min_filter", "functional", [
        hero("k1", "K1", 300, 100, 5000),
        hero("k2", "K2", 250, 80, 5000),
        hero("k3", "K3", 200, 60, 5000),
        hero("k4", "K4", 150, 40, 5000),
        villain("p1", 100000, 0, 1),
        villain("p2", 100000, 0, 1),
        villain("p3", 100000, 0, 1),
        villain("p4", 100000, 0, 1),
        strike("k1", "p1", 8),
        strike("k2", "p2", 5),
        strike("k3", "p3", 2),
        strike("k4", "p4", 1),
        "LEADERBOARD k=4 min=0",
        "LEADERBOARD k=2 min=1",
        "LEADERBOARD k=4 min=999999999",
        "LEADERBOARD k=1 min=0",
        "LEADERBOARD k=3 min=-1",
        "EXIT",
    ], "Top-K truncation combined with damage-floor predicate filtering.")
    add("22_func_duplicate_capacity", "functional", [
        *[hero("cap%02d" % i, "Cap%02d" % i, 10 + i, 10, 100) for i in range(64)],
        hero("cap64", "Cap64", 10, 10, 100),
        *[villain("vil%02d" % i, 100, 0, 1) for i in range(32)],
        villain("vil32", 100, 0, 1),
        "REPORT",
        "LEADERBOARD k=3",
        "EXIT",
    ], "Capacity ceilings of 64 heroes and 32 villains reject the next registration.")


def build_boundary():
    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "REPORT",
        "LEADERBOARD k=5",
        "ROLLBACK n=1",
        "",
        "EXIT",
    ], "Empty state answers aggregate queries without fabricating records.")
    add("12_edge_thresholds", "boundary", [
        hero("limit", "Limit", 999, 999, 100000),
        hero("low", "Low", 0, 1, 0),
        hero("over", "Over", 1000, 1, 1),
        villain("vmax", 100000, 9000, 10),
        villain("vbad1", 100001, 0, 1),
        villain("vbad2", 1, 9001, 1),
        villain("vbad3", 1, 0, 11),
        strike("limit", "vmax", 20),
        strike("limit", "vmax", 21),
        strike("limit", "vmax", 0),
        "REPORT vid=vmax",
        "REPORT",
        "EXIT",
    ], "Every inclusive bound sits exactly on its limit or one unit beyond it.")
    add("13_edge_zero_neg_extremes", "boundary", [
        hero("zero", "Zero", 1, 1, 0),
        villain("glass", 1, 0, 1),
        strike("zero", "glass", 1),
        strike("zero", "glass", -1),
        hero("negp", "NegP", -5, 1, 1),
        hero("nega", "NegA", 1, -1, 100),
        villain("negh", 100, -1, 1),
        villain("nega2", 100, -1, 1),
        hero("huge", "Huge", 999999999999, 1, 1),
        villain("hugev", 999999999999, 0, 1),
        "REPORT",
        "LEADERBOARD k=5 min=0",
        "EXIT",
    ], "Zero energy, negative inputs and oversized integers are rejected cleanly.")
    add("14_edge_single_and_ties", "boundary", [
        hero("solo", "Solo", 77, 13, 100),
        villain("only", 100, 0, 1),
        strike("solo", "only", 2),
        "REPORT",
        "LEADERBOARD k=10",
        hero("beta", "Beta", 50, 50, 50),
        hero("alpha", "Alpha", 50, 50, 50),
        hero("gamma", "Gamma", 80, 10, 10),
        "LEADERBOARD k=4",
        "REPORT",
        "EXIT",
    ], "A single entity pair plus three zero-damage heroes exercise tie ordering.")


def build_control():
    add("15_cf_early_exits", "control_flow", [
        "",
        "report",
        "LEADERBOARD k=1",
        "STRIKE hid=x vid=y",
        "STRIKE hid=x vid=y combo=1",
        "QUIT",
        hero("after", "After", 10, 10, 10),
        strike("after", "ghost", 1),
    ], "QUIT short-circuits the loop so trailing commands never execute.")
    add("16_cf_loop_continue_break", "control_flow", [
        hero("a", "A", 300, 100, 1000),
        hero("b", "B", 200, 150, 1000),
        villain("v1", 5000, 1000, 2),
        villain("v2", 5000, 3000, 5),
        strike("a", "v1", 1),
        strike("b", "v1", 2),
        strike("a", "v2", 3),
        strike("b", "v2", 4),
        "REPORT",
        strike("a", "v1", 5),
        strike("b", "v2", 6),
        "LEADERBOARD k=2",
        "ROLLBACK n=1",
        strike("a", "v1", 7),
        strike("a", "v1", 8),
        "ROLLBACK n=2",
        "REPORT",
        "ROLLBACK n=1",
        "REPORT",
        "LEADERBOARD k=2",
        strike("a", "v1", 1),
        "EXIT",
    ], "Alternating branches, chained rollbacks and repeated queries across ticks.")


def build_errors():
    add("17_err_syntax_args", "error_handling", [
        "ROSTER",
        "ROSTER hid=h1",
        "ROSTER hid=h1 name=H1 power=10",
        "ROSTER hid h1 name=H1 power=10 agility=1 energy=1",
        "ROSTER hid=h1 name=H1 power=10 agility=1 energy=1 extra=2",
        "ROSTER hid=h1 hid=h2 name=H power=1 agility=1 energy=1",
        "ROSTER hid=h1 name=H power=abc agility=1 energy=1",
        "ROSTER hid=h1 name=H power=1 agility=1 energy=1.5",
        "STRIKE hid=h1 vid=v1",
        "LEADERBOARD k=0",
        "ROLLBACK n=0",
        "REPORT vid=",
        "LEADERBOARD",
        hero("h1", "H1", 10, 10, 100),
        villain("v1", 1000, 0, 1),
        strike("h1", "v1", 1),
        "REPORT",
        "EXIT",
    ], "Malformed, duplicated and missing arguments are followed by a valid recovery.")
    add("18_err_domain_recovery", "error_handling", [
        hero("h1", "H1", 55, 20, 400),
        villain("v1", 100, 0, 1),
        strike("h1", "v1", 3),
        strike("h1", "v1", 3),
        "STRIKE hid=nope vid=v1 combo=2",
        "STRIKE hid=h1 vid=nope combo=2",
        "ROLLBACK n=2",
        villain("v1", 100, 0, 1),
        "REPORT vid=nope",
        villain("v2", 5000, 1500, 2),
        strike("h1", "v2", 4),
        "ROLLBACK n=1",
        "REPORT vid=v2",
        "LEADERBOARD k=1",
        "EXIT",
    ], "Defeated, missing and short-history errors all recover into live play.")


def build_stress():
    heroes = []
    villains = []
    scale = []
    for i in range(12):
        hid = "h%02d" % i
        heroes.append(hid)
        scale.append(hero(hid, "Hero%02d" % i, RNG.randint(20, 70), RNG.randint(10, 30),
                          RNG.randint(5000, 20000)))
    for j in range(24):
        vid = "v%02d" % j
        villains.append(vid)
        scale.append(villain(vid, 100000, RNG.randint(0, 6000), RNG.randint(1, 10)))
    scale.append("REPORT")
    for tick in range(520):
        if tick % 61 == 60:
            scale.append("STRIKE hid=h99 vid=v00 combo=2")
        elif tick % 53 == 52:
            scale.append("REPORT")
        elif tick % 41 == 40:
            scale.append("ROLLBACK n=3")
        elif tick % 37 == 36:
            scale.append("LEADERBOARD k=5")
        else:
            scale.append(strike(RNG.choice(heroes), RNG.choice(villains), RNG.randint(1, 8)))
    scale.append("REPORT")
    scale.append("EXIT")
    add("19_stress_scale", "stress", scale,
        "Twelve heroes and eight villains absorb a 520-tick deterministic campaign.")

    churn = []
    for cycle in range(26):
        hid = "c%02d" % cycle
        vid = "w%02d" % cycle
        churn.append(hero(hid, "Cycle%02d" % cycle, RNG.randint(50, 500), RNG.randint(20, 200),
                          RNG.randint(300, 2000)))
        churn.append(villain(vid, RNG.randint(800, 6000), RNG.randint(0, 4000), RNG.randint(1, 10)))
        churn.append(strike(hid, vid, RNG.randint(1, 9)))
        churn.append(strike(hid, vid, RNG.randint(1, 9)))
        churn.append("ROLLBACK n=1")
        churn.append(strike(hid, vid, RNG.randint(1, 9)))
        churn.append("REPORT vid=%s" % vid)
        churn.append("LEADERBOARD k=3")
        churn.append("REPORT")
        churn.append("ROLLBACK n=1")
        churn.append("STRIKE hid=%s vid=missing combo=2" % hid)
        churn.append("ROLLBACK n=64")
        churn.append("LEADERBOARD k=1 min=1")
        churn.append("REPORT vid=%s" % vid)
        churn.append(hero("dup", "Dup", 10, 10, 10))
        churn.append("STRIKE hid=dup vid=%s combo=1" % vid)
        churn.append("ROLLBACK n=1")
        churn.append("REPORT")
    churn.append("LEADERBOARD k=8")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", churn,
        "Twenty-six interleaved create, strike, rollback and query cycles.")


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest_cases.append({key: case[key] for key in
                               ("id", "tag", "in_file", "out_file", "expected_exit_code",
                                "timeout_ms", "description")})
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
