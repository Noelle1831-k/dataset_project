"""Deterministic case generator for the Ninja Assassin Model-B cohort."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
rng = random.Random(7777)


def sign(value):
    return f"+{value}" if value >= 0 else str(value)


def reg(ident, zone, threat, stealth, bounty, status=None):
    text = f"REGISTER id={ident} zone={zone} threat={threat} stealth={stealth} bounty={bounty}"
    return [text, f"UPDATE id={ident} status={status}"] if status else [text]


cases = {}


def add(ident, tag, commands, description):
    cases[ident] = {"tag": tag, "commands": commands, "description": description}


add("01_smoke_basic", "smoke", [
    "REGISTER id=T01 zone=dojo threat=650 stealth=400 bounty=5000",
    "UPDATE id=T01 threat=+20 stealth=+30 bounty=+200",
    "FILTER", "LEADERBOARD", "REPORT", "EXIT",
], "Register one target, patch it, then query all read-only views.")

add("02_smoke_workflow", "smoke",
    reg("T01", "dojo", 500, 300, 2000) + reg("T02", "vault", 700, 500, 3000)
    + reg("T03", "market", 300, 800, 1000) + [
        "UPDATE id=T02 status=NEUTRALIZED",
        "FILTER status=ACTIVE",
        "LEADERBOARD metric=bounty k=3",
        "REMOVE id=T03", "ROLLBACK steps=1", "REPORT", "EXIT",
    ], "Full smoke workflow across create, status, filter, remove and undo.")

add("03_func_register_update", "functional",
    reg("A1", "dojo", 500, 400, 2000) + reg("A2", "vault", 600, 300, 3000)
    + reg("A3", "dojo", 700, 200, 4000) + [
        "REGISTER id=A1 zone=dojo threat=100 stealth=100 bounty=100",
        "UPDATE id=A2 threat=+100 stealth=-100 bounty=+500",
        "FILTER sort=id order=desc", "REPORT", "EXIT",
    ], "Registration uniqueness, atomic updates and id ordering.")

add("04_func_update_alerts", "functional",
    reg("A1", "dojo", 750, 850, 500) + [
        "UPDATE id=A1 threat=+49 stealth=+49 bounty=+10",
        "UPDATE id=A1 threat=+1 stealth=+1",
        "UPDATE id=A1 threat=+49 stealth=+49",
        "FILTER zone=dojo", "REPORT", "EXIT",
    ], "Exact 800 threat and 900 stealth alert thresholds.")

add("05_func_remove_restore", "functional",
    reg("R1", "gate", 400, 600, 1500) + reg("R2", "tower", 900, 100, 7000)
    + reg("R3", "river", 200, 900, 2500) + [
        "REMOVE id=R2", "FILTER", "REPORT", "ROLLBACK steps=1",
        "FILTER sort=bounty order=desc", "LEADERBOARD metric=threat k=2", "EXIT",
    ], "Removal, aggregate change and snapshot restoration.")

add("06_func_filter_ranges", "functional",
    reg("F1", "dojo", 300, 500, 1200) + reg("F2", "vault", 450, 600, 2400)
    + reg("F3", "dojo", 600, 700, 3600) + reg("F4", "roof", 700, 800, 4800)
    + reg("F5", "dojo", 950, 200, 6000) + [
        "FILTER zone=dojo min_threat=300 max_threat=700 sort=threat order=desc limit=2",
        "FILTER status=NEUTRALIZED", "FILTER min_threat=601 max_threat=600",
        "FILTER min_threat=0 max_threat=800 order=desc", "EXIT",
    ], "Zone/range/status predicates plus an inverted range error.")

add("07_func_sort_ties", "functional",
    reg("T1", "alpha", 600, 300, 5000) + reg("T2", "beta", 600, 500, 5000)
    + reg("T3", "gamma", 600, 400, 5000) + [
        "FILTER sort=threat order=desc", "FILTER sort=threat order=asc",
        "FILTER sort=bounty order=desc limit=2", "FILTER sort=id order=desc",
        "LEADERBOARD metric=threat k=3", "EXIT",
    ], "Equal primary keys force deterministic ascending-id tie-breaks.")

add("08_func_leaderboard", "functional",
    reg("L1", "west", 400, 300, 1000) + reg("L2", "east", 600, 500, 5000)
    + reg("L3", "north", 800, 700, 2000) + reg("L4", "south", 900, 100, 9000) + [
        "LEADERBOARD", "LEADERBOARD metric=threat k=2",
        "LEADERBOARD metric=stealth k=2", "REPORT", "EXIT",
    ], "Every leaderboard metric and default top-three behavior.")

add("09_func_rollback_chain", "functional",
    reg("C1", "a", 500, 300, 1000) + reg("C2", "b", 600, 400, 2000)
    + reg("C3", "c", 700, 500, 3000) + [
        "UPDATE id=C1 threat=+50", "REMOVE id=C2", "UPDATE id=C3 stealth=+100",
        "ROLLBACK steps=2", "FILTER sort=id", "ROLLBACK steps=2",
        "FILTER", "REPORT", "EXIT",
    ], "Chained inverse replay across update and remove journal entries.")

add("10_func_cross_state", "functional",
    reg("X1", "dock", 500, 200, 1000) + reg("X2", "dock", 600, 300, 2000)
    + reg("X3", "hill", 700, 400, 3000) + [
        "UPDATE id=X1 status=NEUTRALIZED", "FILTER status=NEUTRALIZED",
        "REMOVE id=X1", "FILTER status=ACTIVE", "ROLLBACK steps=2",
        "FILTER", "LEADERBOARD metric=stealth k=2", "REPORT", "EXIT",
    ], "Status, removal and rollback interleave without stale state.")

add("11_edge_empty", "boundary", [
    "REPORT", "FILTER", "LEADERBOARD", "ROLLBACK steps=1",
    "FILTER sort=threat", "EXIT",
], "All read-only commands and undo on an empty registry.")

add("12_edge_thresholds", "boundary",
    reg("E1", "edge", 799, 899, 100) + reg("E2", "edge", 800, 900, 200) + [
        "UPDATE id=E1 threat=+1", "UPDATE id=E1 stealth=+1",
        "UPDATE id=E2 threat=-800", "UPDATE id=E2 stealth=-900",
        "FILTER min_threat=0 max_threat=800",
        "FILTER min_threat=800 max_threat=799", "LEADERBOARD k=20",
        "REPORT", "EXIT",
    ], "Exact 799/800/899/900 threshold sweeps and inclusive filters.")

add("13_edge_zero_neg_extremes", "boundary",
    reg("Z1", "void", 0, 0, 1) + [
        "UPDATE id=Z1 threat=+1000 stealth=+1000 bounty=+999998",
        "UPDATE id=Z1 threat=-1000 stealth=-1000 bounty=-999998",
        "UPDATE id=Z1 threat=-1", "UPDATE id=Z1 bounty=+999999",
        "FILTER min_threat=0 max_threat=0", "REPORT", "EXIT",
    ], "Zero values, maximum values and signed-delta overflow rejection.")

add("14_edge_single_and_ties", "boundary",
    reg("S1", "solo", 500, 500, 500) + [
        "UPDATE id=S1 threat=+0 stealth=+0 bounty=+0",
        "FILTER sort=threat", "LEADERBOARD k=5", "REPORT",
        "FILTER min_threat=500 max_threat=500 limit=2", "EXIT",
    ], "Single-row statistics, zero deltas and oversized K.")

add("15_cf_early_exits", "control_flow", [
    "", "   ", "QUIT", "REGISTER id=IGN zone=dojo threat=1 stealth=1 bounty=1", "REPORT",
], "Blank lines and an early QUIT suppress every following command.")

add("16_cf_loop_continue_break", "control_flow",
    reg("Q1", "loop", 100, 100, 100) + reg("Q2", "loop", 900, 900, 900) + [
        "", "FILTER zone=missing", "", "FILTER zone=loop limit=1",
        "UPDATE id=Q1 threat=+700", "FILTER zone=missing", "",
        "LEADERBOARD metric=threat k=1", "REPORT", "", "EXIT",
    ], "Blank-line continuation, empty scans and early break on EXIT.")

add("17_err_syntax_args", "error_handling", [
    "UNKNOWN", "REGISTER id=T01 zone=dojo threat=100",
    "FILTER zone", "REGISTER id=T01 zone=DOJO threat=100 stealth=100 bounty=100",
    "REGISTER id=T01 zone=dojo threat=0100 stealth=100 bounty=100",
    "REGISTER id=T01 zone=dojo threat=100 stealth=100 bounty=100 extra=1",
    "UPDATE id=T01 threat=abc", "FILTER sort=nope", "EXIT now",
    "REGISTER id=T03 zone=dojo threat=100 stealth=100 bounty=100",
    "UPDATE id=T03 threat=+1", "FILTER", "REPORT", "EXIT",
], "Malformed syntax, unknown keys, types and args followed by recovery.")

add("18_err_domain_recovery", "error_handling",
    reg("D1", "keep", 300, 300, 1000) + reg("D2", "keep", 400, 400, 2000) + [
        "REGISTER id=D1 zone=keep threat=1 stealth=1 bounty=1",
        "UPDATE id=NOPE threat=+1", "UPDATE id=D1 threat=+1001",
        "UPDATE id=D1 status=GHOST", "ROLLBACK steps=5",
        "ROLLBACK steps=1", "FILTER", "REMOVE id=D1", "REMOVE id=D1",
        "ROLLBACK steps=2", "REGISTER id=D3 zone=keep threat=500 stealth=500 bounty=3000",
        "REPORT", "EXIT",
    ], "Exists/not-found/range/status/journal errors then clean recovery.")

scale = []
for i in range(48):
    ident = f"N{i + 1:03d}"
    zone = ["dojo", "vault", "roof", "river", "market", "tower"][i % 6]
    scale += reg(ident, zone, rng.randint(300, 600), rng.randint(300, 600), rng.randint(1000, 9000))
for i in range(240):
    ident = f"N{rng.randint(1, 48):03d}"
    scale.append(f"UPDATE id={ident} threat={sign(rng.randint(-20, 20))} "
                 f"stealth={sign(rng.randint(-20, 20))} bounty={sign(rng.randint(-100, 100))}")
for i in range(20):
    scale.append(f"ROLLBACK steps={rng.randint(1, 3)}")
for i in range(240):
    choice = i % 5
    if choice == 0:
        scale.append("FILTER sort=threat order=desc limit=10")
    elif choice == 1:
        scale.append("LEADERBOARD metric=bounty k=5")
    elif choice == 2:
        scale.append("REPORT")
    elif choice == 3:
        scale.append(f"FILTER zone={['dojo', 'vault', 'roof', 'river'][i % 4]} limit=8")
    else:
        scale.append("LEADERBOARD metric=stealth k=3")
scale.append("EXIT")
assert 500 <= len(scale) <= 800
add("19_stress_scale", "stress", scale,
    "Deterministic 48-target, updater, rollback and query scale run.")

churn = []
for i in range(12):
    churn += reg(f"C{i + 1:02d}", ["yard", "shrine", "alley"][i % 3],
                 rng.randint(200, 500), rng.randint(200, 500), rng.randint(1000, 4000))
for cycle in range(20):
    for slot in range(12):
        ident = f"C{slot + 1:02d}"
        action = (cycle * 7 + slot * 3) % 6
        if action == 0:
            churn.append(f"UPDATE id={ident} threat={sign(rng.randint(-15, 15))} "
                         f"stealth={sign(rng.randint(-15, 15))}")
        elif action == 1:
            churn.append(f"FILTER zone={['yard', 'shrine', 'alley'][(cycle + slot) % 3]} limit=4")
        elif action == 2:
            churn.append("LEADERBOARD metric=threat k=4")
        elif action == 3:
            churn.append("REPORT")
        elif action == 4:
            churn.append(f"REMOVE id={ident}")
        else:
            churn.append(f"ROLLBACK steps={1 + (cycle + slot) % 2}")
churn += ["FILTER sort=id order=asc", "REPORT", "EXIT"]
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create/update/remove/undo/query cycles against a small cast.")

os.makedirs(CASES, exist_ok=True)
manifest_cases = []
for ident, case in cases.items():
    path = os.path.join(CASES, ident + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(case["commands"]) + "\n")
    manifest_cases.append({
        "id": ident,
        "tag": case["tag"],
        "in_file": f"cases/{ident}.in",
        "out_file": f"cases/{ident}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": case["description"],
    })
manifest = {"schema_version": "2.0", "task_id": "p129_ninja_assassin",
            "default_timeout_ms": 2000, "float_tol": None, "cases": manifest_cases}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print(f"generated {len(manifest_cases)} cases")
