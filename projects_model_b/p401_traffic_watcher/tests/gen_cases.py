#!/usr/bin/env python3
"""Deterministic Traffic Watcher case generator (seed 7777, 20 cases)."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
ENTRIES = []


def add(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(segment_id, name, speed, flow, occ):
    return ("REGISTER id=%s name=%s speed=%d flow=%d occ=%d" %
            (segment_id, name, speed, flow, occ))


def upd(segment_id, speed, flow, occ):
    return "UPDATE id=%s speed=%d flow=%d occ=%d" % (segment_id, speed, flow, occ)


def obs():
    return RNG.randint(0, 200), RNG.randint(0, 10000), RNG.randint(0, 10000)


add("01_smoke_basic", "smoke", "Register two segments and inspect reports.",
    [reg("A1", "Main", 100, 0, 0), reg("B2", "Side", 50, 1000, 2000),
     "REPORT", "REPORT id=B2", "EXIT"])

add("02_smoke_workflow", "smoke", "Stateful update, rank, remove and rollback.",
    [reg("W1", "North", 120, 500, 800), reg("W2", "South", 40, 2500, 7000),
     upd("W1", 10, 3000, 9000), "LEADERBOARD top=2", "REMOVE id=W2",
     "ROLLBACK steps=2", "REPORT", "EXIT"])

add("03_func_register_update", "functional", "Register/update validation and status transitions.",
    [reg("F1", "Alpha", 100, 0, 0), reg("F2", "Beta", 80, 1000, 2000),
     upd("F2", 20, 3000, 7000), upd("F2", 100, 0, 0),
     upd("F1", 0, 10000, 10000), "REPORT id=F2", "EXIT"])

add("04_func_filter_scan", "functional", "Inclusive predicate filtering and score ordering.",
    [reg("A", "Avenue", 100, 0, 0), reg("B", "Boulevard", 50, 0, 1000),
     reg("C", "Circle", 50, 0, 5000), reg("D", "Depot", 0, 0, 10000),
     reg("E", "Express", 150, 2000, 6000),
     "FILTER min_speed=40 max_speed=120",
     "FILTER status=BUSY min_occ=2500", "FILTER limit=2", "EXIT"])

add("05_func_leaderboard_ties", "functional", "Score ranking with ascending id tie-break.",
    [reg("Z9", "TieNine", 50, 0, 2000), reg("Z1", "TieOne", 50, 0, 2000),
     reg("Z5", "Leader", 0, 0, 10000), "LEADERBOARD", "LEADERBOARD top=2",
     "ROLLBACK steps=3", "REPORT", "EXIT"])

add("06_func_rollback_updates", "functional", "Nested update rollback replay.",
    [reg("R1", "River", 100, 100, 100), upd("R1", 80, 500, 1000),
     upd("R1", 20, 3000, 8000), "REPORT id=R1", "ROLLBACK steps=1",
     "REPORT id=R1", "ROLLBACK steps=2", "REPORT", "EXIT"])

add("07_func_rollback_remove", "functional", "Remove and register inverses across chains.",
    [reg("K1", "King", 100, 0, 0), reg("K2", "Queen", 0, 0, 10000),
     "REMOVE id=K1", "REPORT id=K1", "ROLLBACK steps=1", "REPORT id=K1",
     "REMOVE id=K2", "ROLLBACK steps=2", "FILTER", "EXIT"])

add("08_func_report_stats", "functional", "Aggregate means, lower median and nearest-rank p90.",
    [reg("S1", "Zero", 0, 0, 0), reg("S2", "Half", 50, 100, 2500),
     reg("S3", "Fast", 100, 2000, 5000), reg("S4", "Max", 200, 10000, 10000),
     "REPORT", "FILTER status=FREE", "LEADERBOARD top=4", "EXIT"])

add("09_func_report_entity", "functional", "Entity report preservation and missing id errors.",
    [reg("P1", "Point", 75, 1200, 3300), "REPORT id=P1", "UPDATE id=P1 speed=75 flow=1200 occ=3300",
     "REPORT id=P1", "REPORT id=NOPE", "REPORT", "EXIT"])

add("10_func_cross_state", "functional", "Commands share state and survive rollback.",
    [reg("C1", "Cedar", 100, 0, 0), reg("C2", "Elm", 50, 0, 8000),
     "FILTER status=GRIDLOCK", upd("C2", 100, 0, 1000),
     "LEADERBOARD top=3", "ROLLBACK steps=1", "FILTER max_occ=1000",
     "REMOVE id=C1", "REPORT", "ROLLBACK steps=2", "REPORT", "EXIT"])

add("11_edge_empty", "boundary", "Empty aggregates and invalid limits on empty state.",
    ["FILTER", "LEADERBOARD top=20", "REPORT", "ROLLBACK steps=1",
     "ROLLBACK steps=3", "REPORT id=missing", "FILTER limit=0",
     "LEADERBOARD top=21", "EXIT"])

add("12_edge_thresholds", "boundary", "Exact score boundaries 2500/5000/7500.",
    [reg("T2499", "BelowFree", 50, 0, 1666),
     reg("T2500", "AtBusy", 50, 0, 1667),
     reg("T4999", "BelowHeavy", 50, 0, 5833),
     reg("T5000", "AtHeavy", 50, 0, 5834),
     reg("T7499", "BelowGrid", 50, 0, 9999),
     reg("T7500", "AtGrid", 50, 0, 10000),
     "FILTER status=FREE", "FILTER status=BUSY", "FILTER status=HEAVY",
     "FILTER status=GRIDLOCK", "REPORT", "EXIT"])

add("13_edge_zero_neg_extremes", "boundary", "Zero, maximum and negative readings with recovery.",
    [reg("E0", "Zero", 0, 0, 0), reg("EM", "Max", 200, 10000, 10000),
     "REGISTER id=EN name=Neg speed=-1 flow=0 occ=0",
     "REGISTER id=EO name=Over speed=201 flow=0 occ=0",
     "REGISTER id=EF name=Flow flow=-1 speed=0 occ=0",
     "REGISTER id=EC name=Occ speed=0 flow=0 occ=10001",
     "FILTER min_speed=200 max_speed=200 limit=1",
     "FILTER min_occ=0 max_occ=0", "REPORT", "EXIT"])

add("14_edge_single_ties", "boundary", "Single segment, equal scores and top-1 truncation.",
    [reg("ZA", "TieA", 100, 0, 5000), reg("ZB", "TieB", 100, 0, 5000),
     "LEADERBOARD top=3", "FILTER limit=1", "REPORT id=ZA", "REPORT", "EXIT"])

add("15_cf_early_exits", "control_flow", "EXIT payload rejection and queued-command short circuit.",
    ["EXIT extra=1", reg("X1", "Early", 100, 0, 1000), "EXIT",
     reg("X2", "Never", 0, 0, 10000), "REPORT"])

CONTROL = [
    "", "BOGUS id=Q", "", "REGISTER id=Q name=Loop", "",
    "FILTER min_speed=50 max_speed=20", "", reg("L1", "LoopOne", 100, 0, 0),
    "UPDATE id=L1 speed=10 flow=1000 occ=2000", "",
    "FILTER status=busy", "ROLLBACK steps=1", "",
    "LEADERBOARD top=1", "FILTER status=FREE limit=1", "",
    "REPORT id=L1", "NOOP a=1 b=2", reg("L2", "LoopTwo", 200, 10000, 10000),
    "REPORT", ""]
add("16_cf_loop_continue_break", "control_flow", "Blank-line continue, guard clauses and EOF exit.", CONTROL)

add("17_err_syntax_args", "error_handling", "Syntax, type, range and semantic argument errors then recovery.",
    ["BADCOMMAND", "REGISTER id=Q", "REGISTER id=Q name=N speed=fast flow=1 occ=1",
     "REGISTER id=Q name=N speed=300 flow=1 occ=1",
     "REGISTER id=Q name=N speed=1 flow=1 occ=1 extra=2",
     "UPDATE id=Q speed=1 flow=1 occ=1", "REMOVE id=Q", "REPORT id=Q",
     "FILTER min_speed=80 max_speed=20", "FILTER status=UNKNOWN",
     "FILTER limit=0", "LEADERBOARD top=0", "ROLLBACK",
     "ROLLBACK steps=01", reg("Q", "Recovered", 100, 100, 100), "REPORT id=Q", "EXIT"])

add("18_err_domain_recovery", "error_handling", "Duplicate, missing and over-deep rollback recovery.",
    [reg("D", "Hub", 100, 0, 0), reg("D", "Hub", 100, 0, 0),
     upd("D", 30, 3000, 7000), "ROLLBACK steps=1",
     "ROLLBACK steps=3", "REMOVE id=D", "ROLLBACK steps=1",
     "UPDATE id=D speed=1 flow=1 occ=1", "REMOVE id=D",
     reg("D", "Hub", 0, 0, 1000), reg("E", "East", 200, 9999, 10000),
     "ROLLBACK steps=2", "REPORT", "FILTER", "EXIT"])

stress_lines = []
known = []
for index in range(150):
    segment_id = "S%03d" % index
    speed, flow, occ = obs()
    stress_lines.append(reg(segment_id, "seg%d" % index, speed, flow, occ))
    known.append(segment_id)
next_id = 150
for _ in range(450):
    pick = RNG.random()
    if pick < 0.18:
        segment_id = "S%03d" % next_id
        next_id += 1
        speed, flow, occ = obs()
        stress_lines.append(reg(segment_id, "churn%d" % next_id, speed, flow, occ))
        known.append(segment_id)
    elif pick < 0.52:
        if not known:
            continue
        segment_id = RNG.choice(known)
        speed, flow, occ = obs()
        stress_lines.append(upd(segment_id, speed, flow, occ))
    elif pick < 0.65:
        if not known:
            continue
        segment_id = RNG.choice(known)
        stress_lines.append("REMOVE id=" + segment_id)
        known.remove(segment_id)
    elif pick < 0.75:
        stress_lines.append("ROLLBACK steps=%d" % RNG.randint(1, 5))
    elif pick < 0.86:
        bounds = ""
        if RNG.random() < 0.6:
            low = RNG.randint(0, 90)
            bounds += " min_speed=%d max_speed=%d" % (low, low + RNG.randint(0, 100))
        if RNG.random() < 0.5:
            low = RNG.randint(0, 7000)
            bounds += " min_occ=%d max_occ=%d" % (low, low + RNG.randint(0, 3000))
        if RNG.random() < 0.4:
            bounds += " status=" + RNG.choice(["FREE", "BUSY", "HEAVY", "GRIDLOCK"])
        stress_lines.append("FILTER" + bounds)
    elif pick < 0.94:
        stress_lines.append("LEADERBOARD top=%d" % RNG.randint(1, 10))
    elif known:
        stress_lines.append("REPORT id=" + RNG.choice(known))
    else:
        stress_lines.append("REPORT")
add("19_stress_scale", "stress", "601-line randomized scale pass with mixed mutations and scans.",
    stress_lines)

churn_lines = []
for cycle in range(30):
    segment_id = "C%02d" % cycle
    base_speed = RNG.randint(0, 200)
    churn_lines.extend([
        reg(segment_id, "cycle%d" % cycle, base_speed, RNG.randint(0, 10000),
            RNG.randint(0, 10000)),
        upd(segment_id, RNG.randint(0, 200), RNG.randint(0, 10000),
            RNG.randint(0, 10000)),
        "LEADERBOARD top=5", "REMOVE id=" + segment_id,
        "ROLLBACK steps=2", "REPORT id=" + segment_id,
        "FILTER status=%s limit=%d" % (RNG.choice(["FREE", "BUSY", "HEAVY", "GRIDLOCK"]),
                                       RNG.randint(1, 8)),
    ])
churn_lines.extend(["ROLLBACK steps=8", "REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress",
    "Interleaved create/update/remove/rollback/query cycles.",
    churn_lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p401_traffic_watcher",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(ENTRIES), "cases")
