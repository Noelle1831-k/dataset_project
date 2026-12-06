"""Deterministic generator for the Roleplay Kingdom semantic test suite."""

import json
import os
import random

TASK_ID = "p006_roleplay_kingdom"
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CASES = []


def add(cid, tag, description, lines):
    """Register one case; lines are joined with newlines when written."""
    CASES.append({"id": cid, "tag": tag, "description": description, "lines": lines})


# ---------------------------------------------------------------- smoke
add("01_smoke_basic", "smoke", "Initialize, raise one farm and inspect state", [
    "INIT 1200 800 600 400",
    "BUILD granary FARM 120 80 40 18",
    "REPORT STATE",
    "TICK 2",
    "REPORT STATE",
    "QUIT",
])

add("02_smoke_workflow", "smoke", "Full build/recruit/tick/raid/undo round trip", [
    "INIT 2000 1500 1200 900",
    "BUILD mine1 MINE 200 150 90 35",
    "BUILD wood1 LUMBER 180 120 60 22",
    "RECRUIT 30",
    "TICK 4",
    "RAID 40 30",
    "REPORT STATE",
    "REPORT TOP 3",
    "REPORT STATS",
    "UNDO",
    "REPORT STATE",
])

# ----------------------------------------------------------- functional
add("03_func_init_rebuild", "functional", "INIT resets treasury, structures and history", [
    "INIT 10 20 30 40",
    "REPORT STATE",
    "BUILD alpha MINE 1 1 1 5",
    "INIT 500 400 300 200",
    "REPORT STATE",
    "REPORT TOP 5",
    "INIT 0 0 0 0",
    "REPORT STATE",
    "REPORT STATS",
])

add("04_func_build_resources", "functional", "Construction deducts all three cost currencies", [
    "INIT 400 300 250 200",
    "BUILD b1 MINE 100 80 60 50",
    "BUILD b2 FARM 120 90 70 40",
    "BUILD b3 LUMBER 50 40 30 20",
    "REPORT STATE",
    "BUILD b4 QUARRY 200 150 100 10",
    "REPORT STATE",
    "REPORT STATS",
])

add("05_func_recruit_army", "functional", "Recruitment spends gold and food per unit", [
    "INIT 1000 500 100 100",
    "RECRUIT 10",
    "RECRUIT 30",
    "RECRUIT 100",
    "REPORT STATE",
    "RECRUIT 100000",
    "RECRUIT 0",
    "RECRUIT -5",
    "RECRUIT abc",
    "RECRUIT 1 2",
    "REPORT STATE",
])

add("06_func_raid_win_lose", "functional", "Raids resolve wins, losses and disbanding", [
    "INIT 800 400 100 100",
    "RECRUIT 40",
    "RAID 50 20",
    "RAID 80 20",
    "RAID 0 1",
    "RECRUIT 30",
    "RAID 60 30",
    "REPORT STATE",
    "RAID 400 5",
    "REPORT STATE",
    "REPORT STATS",
])

add("07_func_tick_income", "functional", "Each structure feeds its own resource pool", [
    "INIT 600 200 100 100",
    "BUILD f FARM 0 0 0 40",
    "BUILD m MINE 0 0 0 30",
    "BUILD l LUMBER 0 0 0 20",
    "BUILD q QUARRY 0 0 0 10",
    "REPORT STATE",
    "TICK 3",
    "REPORT STATE",
    "RECRUIT 100",
    "TICK 2",
    "REPORT STATE",
    "REPORT STATS",
])

add("08_func_undo_chain", "functional", "Four journaled steps unwind in strict LIFO order", [
    "INIT 1000 600 400 300",
    "BUILD a MINE 100 50 20 15",
    "BUILD b FARM 80 40 20 12",
    "RECRUIT 20",
    "TICK 2",
    "UNDO",
    "REPORT STATE",
    "UNDO",
    "REPORT STATE",
    "UNDO",
    "REPORT STATE",
    "UNDO",
    "REPORT STATE",
    "UNDO",
    "REPORT TOP 3",
])

add("09_func_report_query_filters", "functional", "QUERY kind filter plus income floor scan", [
    "INIT 3000 1000 800 600",
    "BUILD g1 FARM 100 50 20 12",
    "BUILD g2 FARM 90 40 15 40",
    "BUILD m1 MINE 80 30 10 5",
    "BUILD l1 LUMBER 70 40 20 25",
    "REPORT QUERY ALL 0",
    "REPORT QUERY FARM 5",
    "REPORT QUERY FARM 40",
    "REPORT QUERY MINE 5",
    "REPORT QUERY QUARRY 0",
    "REPORT QUERY ALL 30",
    "REPORT QUERY ALL 999",
    "REPORT QUERY BOGUS 0",
    "REPORT QUERY ALL -1",
    "REPORT QUERY ALL",
])

add("10_func_ranking_ties", "functional", "Equal scores must break ties by ascending id", [
    "INIT 2000 1000 1000 1000",
    "BUILD zz MINE 100 100 100 20",
    "BUILD aa MINE 100 100 100 20",
    "BUILD mm FARM 100 100 100 20",
    "BUILD yy QUARRY 100 100 100 20",
    "REPORT TOP 10",
    "REPORT TOP 2",
    "REPORT TOP 1",
    "TICK 5",
    "REPORT TOP 10",
    "UNDO",
    "REPORT TOP 10",
])

# --- boundary ---
add("11_edge_empty", "boundary", "Whitespace-only input yields no output at all", [
    "",
    "   ",
    "\t",
    "",
])

add("12_edge_thresholds", "boundary", "Equality boundaries for income, cost, k and attack", [
    "INIT 500 500 500 500",
    "BUILD t1 MINE 500 500 500 10",
    "REPORT STATE",
    "REPORT QUERY MINE 10",
    "REPORT QUERY MINE 11",
    "REPORT TOP 1",
    "REPORT TOP 2",
    "REPORT TOP 0",
    "REPORT TOP 257",
    "INIT 500 500 500 500",
    "BUILD t2 FARM 0 0 0 1",
    "RECRUIT 1",
    "RAID 2 1",
    "RAID 3 1",
    "RAID 1 1",
    "REPORT STATS",
])

add("13_edge_zero_neg_extremes", "boundary", "Zero stockpiles, zero income and negative arguments", [
    "INIT 0 0 0 0",
    "REPORT STATE",
    "BUILD z MINE 0 0 0 1",
    "REPORT STATS",
    "REPORT TOP 1",
    "BUILD z2 FARM 0 0 0 0",
    "BUILD z3 FARM -1 0 0 5",
    "RECRUIT 1",
    "RAID 0 1",
    "TICK 0",
    "TICK -3",
    "INIT 20 20 20 20",
    "RECRUIT 1",
    "RAID 0 1",
    "REPORT STATE",
    "REPORT STATS",
])

add("14_edge_single_and_ties", "boundary", "One structure, one row, then exhausted undo stack", [
    "INIT 100 100 100 100",
    "BUILD only MINE 10 10 10 7",
    "REPORT STATE",
    "REPORT TOP 1",
    "REPORT QUERY ALL 7",
    "REPORT STATS",
    "RECRUIT 1",
    "UNDO",
    "REPORT STATE",
    "UNDO",
    "UNDO",
    "REPORT STATE",
])

# --- control_flow ---
add("15_cf_early_exits", "control_flow", "Guard clauses run before numeric parsing and capacity", [
    "INIT 50 50 50 50",
    "BUILD a! MINE 1 1 1 5",
    "BUILD ok CASTLE 1 1 1 5",
    "BUILD ok FARM abc 0 0 5",
    "BUILD x FARM 999999 0 0 5",
    "BUILD ok FARM 10 10 10 5",
    "BUILD ok FARM 10 10 10 5",
    "BUILD ok2 FARM 100 0 0 5",
    "BUILD ok3 FARM 0 0 0 5",
    "REPORT STATE",
])

add("16_cf_loop_continue_break", "control_flow", "Tick loop, starvation branch and QUIT short circuit", [
    "INIT 100 100 100 100",
    "BUILD f FARM 0 0 0 10",
    "RECRUIT 10",
    "TICK 20",
    "RAID 1000 10",
    "REPORT STATE",
    "RECRUIT 90",
    "TICK 5",
    "REPORT STATE",
    "INIT 10000 1000 0 0",
    "RECRUIT 500",
    "TICK 1",
    "TICK 1",
    "TICK 1",
    "REPORT STATE",
    "QUIT",
    "BUILD after_quit MINE 0 0 0 1",
    "REPORT STATE",
])

# --- error_handling ---
add("17_err_syntax_args", "error_handling", "Arity, casing and subcommand syntax errors recover", [
    "INIT",
    "INIT 1 2 3",
    "INIT 1 2 3 4 5",
    "BOGUS 1 2",
    "init 1 2 3 4",
    "INIT 100 100 100 100",
    "BUILD x MINE 1 1 1",
    "BUILD x MINE 1 1 1 5 6",
    "RECRUIT",
    "RAID 1",
    "TICK",
    "TICK 1 2",
    "UNDO 1",
    "REPORT",
    "REPORT BOGUS",
    "REPORT STATE 1",
    "REPORT TOP",
    "REPORT QUERY",
    "REPORT STATS 1",
    "REPORT STATE",
])

add("18_err_domain_recovery", "error_handling", "Domain rejects leave state intact and accept recovery", [
    "INIT 100 100 100 100",
    "BUILD a FARM 10 10 10 5",
    "BUILD a FARM 10 10 10 5",
    "RECRUIT 0",
    "RECRUIT -1",
    "RECRUIT 1 abc",
    "RAID -1 1",
    "RAID 1 0",
    "RAID 1 5",
    "BUILD b FARM +5 0 0 5",
    "REPORT QUERY FARM 5",
    "RECRUIT 3",
    "RAID 5 3",
    "REPORT STATE",
    "UNDO",
    "REPORT STATE",
])

add("22_err_no_init", "error_handling", "Every command but INIT is rejected before initialization", [
    "BUILD a MINE 1 1 1 1",
    "RECRUIT 1",
    "TICK 1",
    "UNDO",
    "RAID 1 1",
    "REPORT STATE",
    "REPORT STATS",
    "REPORT TOP 3",
    "REPORT QUERY ALL 0",
    "INIT 100 100 100 100",
    "BUILD a MINE 1 1 1 1",
    "REPORT STATE",
    "QUIT",
])

# --- stress ---
def stress_scale():
    """600+ generated commands across twelve resets of the kingdom."""
    lines = ["INIT 100000 50000 40000 30000"]
    kinds = ["FARM", "MINE", "LUMBER", "QUARRY"]
    reports = ["STATE", "STATS", "TOP 5", "QUERY ALL 100", "QUERY FARM 50"]
    rng = random.Random(2026)
    counter = 0
    for block in range(12):
        if block > 0:
            lines.append("INIT 100000 50000 40000 30000")
        for _ in range(50):
            counter += 1
            bucket = rng.randrange(100)
            if bucket < 30:
                sid = "s{:03d}".format(counter)
                kind = kinds[rng.randrange(4)]
                lines.append("BUILD {} {} {} {} {} {}".format(
                    sid, kind, rng.randrange(0, 400), rng.randrange(0, 300),
                    rng.randrange(0, 250), rng.randrange(1, 400)))
            elif bucket < 50:
                lines.append("RECRUIT {}".format(rng.randrange(1, 900)))
            elif bucket < 70:
                lines.append("TICK {}".format(rng.randrange(1, 9)))
            elif bucket < 85:
                lines.append("RAID {} {}".format(
                    rng.randrange(0, 5000), rng.randrange(1, 600)))
            elif bucket < 95:
                lines.append("UNDO")
            else:
                lines.append("REPORT " + reports[rng.randrange(len(reports))])
    lines.append("QUIT")
    return lines


add("19_stress_scale", "stress", "612 command scale run with fixed 2026 seed",
    stress_scale())


def stress_churn():
    """Interleaved growth, raids, failed commands and immediate undo repairs."""
    lines = ["INIT 5000 3000 2500 2000"]
    kinds = ["MINE", "FARM", "LUMBER", "QUARRY"]
    for index in range(1, 41):
        lines.append("BUILD c{:02d} {} {} {} {} {}".format(
            index, kinds[index % 4], 20 + index, 15 + index, 10 + index, 5 + index))
        if index % 3 == 0:
            lines.append("RECRUIT {}".format(10 + index))
        if index % 4 == 0:
            lines.append("RAID {} {}".format(100 + index * 5, 20 + index))
        if index % 5 == 0:
            lines.append("TICK {}".format(1 + index % 4))
        if index % 6 == 0:
            lines.append("UNDO")
        if index % 7 == 0:
            lines.append("REPORT TOP 3")
        if index % 8 == 0:
            lines.append("REPORT QUERY FARM {}".format(index))
        if index % 9 == 0:
            lines.append("BUILD c{:02d} MINE 1 1 1 1".format(index))
        if index % 10 == 0:
            lines.append("RAID 999999 1")
        if index % 11 == 0:
            lines.append("UNDO")
    lines.append("REPORT STATE")
    lines.append("REPORT STATS")
    lines.append("QUIT")
    return lines


add("20_stress_adversarial_churn", "stress", "150 interleaved churn commands with error recovery",
    stress_churn())

add("21_func_prestige_state", "functional", "Prestige tracks wins, territory and structures", [
    "INIT 100 100 100 100",
    "BUILD p1 MINE 10 10 10 5",
    "REPORT STATE",
    "RECRUIT 5",
    "RAID 5 5",
    "REPORT STATE",
    "TICK 2",
    "REPORT STATE",
    "REPORT STATS",
    "INIT 7 7 7 7",
    "REPORT STATE",
    "REPORT STATS",
])


def write_all():
    """Materialise every .in file and the manifest with recorded oracle paths."""
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case in CASES:
        name = case["id"]
        text = ""
        for line in case["lines"]:
            text += line + "\n"
        path = os.path.join(CASES_DIR, name + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": name,
            "tag": case["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(entries)))


if __name__ == "__main__":
    write_all()

