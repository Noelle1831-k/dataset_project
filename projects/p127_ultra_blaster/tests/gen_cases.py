"""Deterministic generator for the Ultra Blaster semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CASES = []


def add(cid, tag, lines, description):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    CASES.append((cid, tag, text, description))


# ---------------------------------------------------------------- smoke
add("01_smoke_basic", "smoke", [
    "INIT 12 12 40",
    "",
    "STATE",
    "STATS",
], "Minimal init and state inspection.")

add("02_smoke_workflow", "smoke", [
    "INIT 10 10 50",
    "SPAWN X 4 4 3 15",
    "STATE",
    "MOVE 1 1",
    "FIRE X",
    "STATS",
    "QUIT",
], "Basic spawn, move, fire, stats workflow.")

# ----------------------------------------------------------- functional
add("03_func_spawn_state", "functional", [
    "INIT 16 16 120",
    "SPAWN S1 2 2 4 10",
    "SPAWN S2 9 9 7 25",
    "SPAWN S3 14 1 2 5",
    "SPAWN S4 5 12 9 0",
    "STATE",
    "STATS",
], "Spawn four ships and verify aggregate state.")

add("04_func_move_bounds", "functional", [
    "INIT 6 6 100",
    "MOVE 10 10",
    "STATE",
    "MOVE -10 -10",
    "STATE",
    "MOVE 2 -1",
    "MOVE 1 0",
    "MOVE -4 2",
    "STATE",
    "STATS",
], "Clamping to sector edges and fuel debit per move.")

add("05_func_fire_scoring", "functional", [
    "INIT 20 20 100",
    "SPAWN K1 1 0 2 4",
    "SPAWN K2 2 0 3 6",
    "SPAWN K3 3 0 4 8",
    "SPAWN K4 2 2 5 10",
    "SPAWN K5 1 1 6 12",
    "SPAWN K6 6 6 7 14",
    "FIRE K1",
    "FIRE K2",
    "FIRE K3",
    "FIRE K4",
    "FIRE K5",
    "FIRE K6",
    "STATS",
    "FIRE K1",
    "STATE",
], "Scoring, five-kill level-up and dead-target guard.")

add("06_func_upgrade_path", "functional", [
    "INIT 12 12 20",
    "SPAWN V1 1 0 5 200",
    "FIRE V1",
    "UPGRADE HULL 2",
    "STATE",
    "UPGRADE FUEL 3",
    "UPGRADE BLASTER 1",
    "STATE",
    "UPGRADE BLASTER 1",
    "UPGRADE HULL 10",
    "STATS",
], "Upgrade costs, caps and credit exhaustion.")

add("07_func_undo_chain", "functional", [
    "INIT 12 12 80",
    "SPAWN U1 1 0 3 10",
    "MOVE 1 0",
    "STATE",
    "UNDO",
    "MOVE 0 1",
    "FIRE U1",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
], "Snapshot replay restores hull, fuel, score and tick.")

add("08_func_query_scan", "functional", [
    "INIT 20 20 100",
    "SPAWN Q1 3 3 5 10",
    "SPAWN Q2 3 4 7 20",
    "SPAWN Q3 0 0 2 0",
    "SPAWN Q4 9 9 4 30",
    "QUERY 3 3 0",
    "QUERY 3 3 2",
    "QUERY 0 0 2",
    "QUERY 10 10 30",
    "QUERY 5 5 1",
], "Chebyshev range scans with distance-then-id ordering.")

add("09_func_rank_ties", "functional", [
    "INIT 24 24 100",
    "SPAWN A 5 0 5 0",
    "SPAWN B 4 0 4 2",
    "SPAWN C 3 0 3 4",
    "SPAWN D 10 0 10 0",
    "SPAWN E 1 0 1 8",
    "SPAWN F 2 0 9 20",
    "RANK 10",
    "RANK 2",
    "RANK 0",
    "RANK 50",
], "Threat ordering with ascending id tie-breaks.")

add("10_func_cross_state", "functional", [
    "INIT 18 18 60",
    "SPAWN M1 2 2 2 10",
    "SPAWN M2 7 7 6 30",
    "MOVE 1 1",
    "FIRE M1",
    "QUERY 1 1 3",
    "UPGRADE HULL 1",
    "RANK 3",
    "STATE",
    "UNDO",
    "STATE",
    "STATS",
], "Interleaved mutation, query and rollback sequence.")

add("11_func_full_campaign", "functional", [
    "INIT 32 32 200",
    "SPAWN C1 1 0 2 5",
    "SPAWN C2 2 1 3 7",
    "SPAWN C3 0 2 1 9",
    "SPAWN C4 3 3 4 11",
    "SPAWN C5 1 1 2 13",
    "FIRE C1",
    "FIRE C2",
    "FIRE C3",
    "FIRE C4",
    "FIRE C5",
    "SPAWN C6 5 5 8 40",
    "MOVE 2 2",
    "FIRE C6",
    "UPGRADE FUEL 2",
    "QUERY 2 2 4",
    "RANK 4",
    "STATE",
    "STATS",
], "Campaign arc covering kills, level-up and upgrades.")

# ------------------------------------------------------------- boundary
add("12_edge_empty", "boundary", [
    "", "   ", "\t", "",
], "Whitespace-only stdin produces no output.")

add("13_edge_thresholds", "boundary", [
    "INIT 4 4 300",
    "MOVE 0 0",
    "SPAWN T1 3 3 1 0",
    "FIRE T1",
    "SPAWN T2 3 0 1 0",
    "FIRE T2",
    "QUERY 0 0 3",
    "QUERY 0 0 2",
    "SPAWN T3 1 0 1 9999",
    "FIRE T3",
    "UPGRADE HULL 10",
    "UPGRADE HULL 1",
    "UPGRADE FUEL 10",
    "UPGRADE BLASTER 5",
    "STATE",
], "Exact inclusive range, radius and cap boundaries.")

add("14_edge_zero_neg_extremes", "boundary", [
    "INIT 3 3 0",
    "STATE",
    "MOVE 0 0",
    "MOVE 1 0",
    "SPAWN Z1 0 0 1 0",
    "FIRE Z1",
    "UNDO",
    "MOVE 0 0",
    "MOVE -1 -1",
    "INIT 2 2 300",
    "QUERY 0 0 0",
    "RANK 0",
    "STATS",
], "Zero fuel, zero cost moves and signed origin clamps.")

add("15_edge_single_and_ties", "boundary", [
    "INIT 2 2 10",
    "SPAWN ONLY 1 1 1 1",
    "QUERY 0 0 0",
    "QUERY 0 0 1",
    "RANK 1",
    "RANK 2",
    "FIRE ONLY",
    "STATS",
    "STATE",
    "UNDO",
    "STATE",
], "Singleton sector with identical coordinates.")

add("16_edge_sector_limits", "boundary", [
    "INIT 2 2 300",
    "SPAWN E1 1 1 1 1",
    "STATE",
    "INIT 64 64 300",
    "SPAWN E2 63 63 9 9",
    "SPAWN E3 64 0 1 1",
    "STATE",
    "INIT 1 1 10",
    "INIT 65 65 10",
    "INIT 2 2 301",
    "INIT 2 2 300",
], "Sector dimension and fuel ceiling sweep.")

# --------------------------------------------------------- control flow
add("17_cf_early_exits", "control_flow", [
    "INIT 8 8 30",
    "SPAWN A 1 1 2 3",
    "STATE",
    "QUIT",
    "SPAWN B 2 2 2 3",
    "MOVE 1 1",
    "STATS",
    "FIRE A",
], "QUIT terminates the stream before trailing commands.")

add("18_cf_loop_continue_break", "control_flow", [
    "INIT 9 9 40",
    "",
    "MOVE 0 0",
    "   ",
    "SPAWN L1 0 1 4 6",
    "MOVE 0 -1",
    "FIRE NOPE",
    "",
    "MOVE 0 0",
    "FIRE L1",
    "BADCMD",
    "QUERY 0 0 1",
    "RANK 1",
    "STATE",
    "STATS",
], "Blank-line continues and alternating error/valid commands.")

# ------------------------------------------------------- error handling
add("19_err_syntax_args", "error_handling", [
    "INIT 10 10 50",
    "INIT",
    "INIT a b c",
    "SPAWN",
    "SPAWN X 1",
    "SPAWN X 1 1 5 5 extra",
    "MOVE x 1",
    "FIRE",
    "UPGRADE HULL",
    "SPAWN X 2 2 3 4",
    "STATE",
    "FIRE X",
    "STATS",
], "Malformed arity and non-numeric tokens followed by recovery.")

add("20_err_domain_recovery", "error_handling", [
    "INIT 10 10 50",
    "SPAWN D1 10 0 3 4",
    "SPAWN D2 0 0 0 4",
    "SPAWN D3 0 0 3 10000",
    "MOVE 11 0",
    "QUERY 0 0 31",
    "UPGRADE HULL 11",
    "UPGRADE BAD 1",
    "SPAWN OKAY 4 4 3 4",
    "MOVE 0 0",
    "FIRE OKAY",
    "STATE",
], "Out-of-domain arguments then a clean recovery path.")

add("21_err_unknown_duplicate", "error_handling", [
    "INIT 8 8 30",
    "UNDO",
    "FOO 1 2",
    "ZAP",
    "SPAWN P 1 1 2 5",
    "SPAWN P 2 2 2 5",
    "FIRE P",
    "FIRE P",
    "MOVE 30 30",
    "MOVE 1 0",
    "UNDO",
    "STATE",
], "Unknown verbs, duplicates, dead targets and empty undo.")

# --------------------------------------------------------------- stress
rng = random.Random(2026)
stress = ["INIT 64 64 300"]
for i in range(90):
    stress.append("SPAWN S%d %d %d %d %d" % (i, i % 4, (i // 4) % 4, 1 + i % 3, i))
for i in range(90):
    stress.append("FIRE S%d" % i)
stress.append("STATS")
stress.append("STATE")
stress.append("QUERY 0 0 7")
stress.append("RANK 20")
for step in range(120):
    if step % 4 == 0:
        stress.append("MOVE 1 1")
    elif step % 4 == 1:
        stress.append("MOVE -2 0")
    elif step % 4 == 2:
        stress.append("QUERY 3 3 30")
    else:
        stress.append("RANK 5")
for step in range(300):
    stress.append("STATE")
    if step % 3 == 0:
        stress.append("STATS")
add("22_stress_scale", "stress", stress, "Large sector with 90 kills and 500+ commands.")

churn = ["INIT 48 48 300"]
for step in range(240):
    kind = step % 5
    eid = "H%d" % (step % 37)
    if kind == 0:
        churn.append("SPAWN %s %d %d %d %d" % (eid, 10 + rng.randrange(30), 10 + rng.randrange(30), 1 + step % 5, step))
    elif kind == 1:
        churn.append("MOVE 0 0")
    elif kind == 2:
        churn.append("QUERY %d %d 6" % (step % 40, step % 40))
    elif kind == 3:
        churn.append("UNDO")
    else:
        churn.append("FIRE %s" % eid)
churn.append("RANK 8")
churn.append("STATS")
churn.append("STATE")
add("23_stress_adversarial_churn", "stress", churn, "Interleaved spawn, undo, fire and query churn.")

# ----------------------------------------------------------------- emit
def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p127_ultra_blaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, text, description in CASES:
        in_file = "cases/" + cid + ".in"
        path = os.path.join(HERE, in_file)
        handle = open(path, "w")
        handle.write(text)
        handle.close()
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": in_file,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    handle = open(os.path.join(HERE, "manifest.json"), "w")
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
    handle.close()
    print("wrote %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
