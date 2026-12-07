import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
CASES = []
RNG = random.Random(2026)
CASES_DIR.mkdir(parents=True, exist_ok=True)


def add_case(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = CASES_DIR / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def plan(pid, mode, base, per_km, per_min, discount):
    return "ADD " + pid + " " + mode + " " + str(base) + " " + str(per_km) + " " + str(per_min) + " " + str(discount)


def trip(tid, distance, duration, passengers):
    return "TRIP " + tid + " " + str(distance) + " " + str(duration) + " " + str(passengers)


def preload():
    return [
        plan("BUS", "PUBLIC", 250, 60, 20, 0),
        plan("METRO", "PUBLIC", 180, 45, 15, 500),
        plan("POOL", "RIDESHARE", 500, 110, 55, 1500),
        plan("CAB", "TAXI", 700, 210, 130, 0),
        plan("LUX", "TAXI", 1200, 280, 180, 1000),
    ]


add_case("01_smoke_basic", "smoke", "Three modes, one trip, ranking and aggregate statistics.", [
    plan("TAXI1", "TAXI", 500, 180, 90, 500),
    plan("BUS1", "PUBLIC", 200, 80, 30, 0),
    plan("RIDE1", "RIDESHARE", 400, 120, 60, 1000),
    trip("S1", 3000, 600, 2),
    "COMPARE S1",
    "STATS",
])

add_case("02_smoke_workflow", "smoke", "Create, update, compare, delete, undo and re-compare.", [
    plan("W1", "PUBLIC", 100, 50, 10, 0),
    plan("W2", "TAXI", 400, 150, 80, 2000),
    "UPDATE W2 300 120 60 1000",
    trip("WT", 2000, 300, 1),
    "COMPARE WT",
    "DEL W1",
    "COMPARE WT",
    "UNDO",
    "STATS",
])

add_case("03_func_add_update", "functional", "Updates replace all numeric terms and immediately affect fares.", [
    plan("F1", "PUBLIC", 300, 40, 10, 0),
    plan("F2", "RIDESHARE", 600, 100, 70, 2500),
    "UPDATE F1 150 90 25 1000",
    trip("FT", 4500, 900, 2),
    "COMPARE FT",
    "UPDATE F2 0 0 0 9000",
    "COMPARE FT PUBLIC",
    "STATS",
])

add_case("04_func_delete_undo", "functional", "Deletion changes rankings and undo restores the exact former plan.", [
    plan("D1", "PUBLIC", 200, 30, 5, 0),
    plan("D2", "RIDESHARE", 350, 90, 40, 1000),
    plan("D3", "TAXI", 500, 160, 75, 500),
    trip("DT", 3200, 480, 1),
    "COMPARE DT",
    "DEL D2",
    "COMPARE DT",
    "UNDO",
    "COMPARE DT",
    "DEL D1",
    "UNDO 2",
    "STATS",
])

add_case("05_func_compare_ranking", "functional", "Full ranking, mode selection and top-k truncation.", [
    *preload(),
    trip("C1", 7000, 1200, 2),
    "COMPARE C1",
    "COMPARE C1 RIDESHARE",
    "COMPARE C1 PUBLIC 2",
    "STATS TAXI",
])

add_case("06_func_tie_break", "functional", "Equal totals are ordered by ascending plan id.", [
    plan("TIE_B", "TAXI", 100, 50, 20, 0),
    plan("TIE_A", "TAXI", 100, 50, 20, 0),
    plan("TIE_C", "PUBLIC", 80, 50, 20, 0),
    plan("TIE_D", "RIDESHARE", 100, 50, 20, 2000),
    trip("TT", 1000, 60, 1),
    "COMPARE TT 10",
    "STATS",
])

add_case("07_func_mode_filter", "functional", "Filters isolate modes while ALL restores the whole plan set.", [
    plan("M1", "PUBLIC", 100, 25, 5, 0),
    plan("M2", "PUBLIC", 180, 20, 8, 1000),
    plan("M3", "RIDESHARE", 300, 60, 20, 500),
    plan("M4", "TAXI", 450, 100, 50, 0),
    trip("MT", 5000, 720, 3),
    "COMPARE MT PUBLIC 1",
    "COMPARE MT TAXI",
    "COMPARE MT ALL 3",
    "STATS PUBLIC",
])

add_case("08_func_multi_trip", "functional", "Statistics aggregate the full cross product of trips and plans.", [
    plan("N1", "PUBLIC", 50, 10, 0, 0),
    plan("N2", "RIDESHARE", 200, 50, 30, 1000),
    plan("N3", "TAXI", 900, 200, 100, 2500),
    trip("NT1", 0, 0, 1),
    trip("NT2", 1000, 60, 4),
    trip("NT3", 9999, 3599, 8),
    "STATS",
    "COMPARE NT2",
    "COMPARE NT3 TAXI",
])

add_case("09_func_undo_chain", "functional", "A chain of mixed mutations unwinds in strict last-in-first-out order.", [
    plan("U1", "PUBLIC", 100, 20, 0, 0),
    plan("U2", "TAXI", 500, 150, 80, 1000),
    "UPDATE U1 120 30 10 500",
    trip("UT", 2500, 300, 2),
    "UPDATE U2 450 140 70 500",
    "DEL U1",
    "COMPARE UT",
    "UNDO 3",
    "COMPARE UT",
    "STATS",
])

add_case("10_func_stats", "functional", "Statistics include zero-distance trips, discounts and mode distributions.", [
    plan("S_A", "PUBLIC", 0, 0, 0, 0),
    plan("S_B", "PUBLIC", 1000, 60, 20, 9000),
    plan("S_C", "RIDESHARE", 300, 90, 50, 500),
    plan("S_D", "TAXI", 600, 150, 100, 0),
    trip("ST1", 0, 0, 1),
    trip("ST2", 1000, 60, 2),
    trip("ST3", 2000, 120, 8),
    "STATS",
    "STATS RIDESHARE",
    "UNDO",
])

add_case("11_edge_empty", "boundary", "Whitespace-only stdin produces no output and exits cleanly.", [
    "",
    "   ",
    "\t",
    "  \t  ",
])

add_case("12_edge_thresholds", "boundary", "Distance and duration rounding boundaries, maximum discount and passenger caps.", [
    plan("ZERO", "PUBLIC", 0, 0, 0, 0),
    plan("MAXP", "TAXI", 100000, 100000, 100000, 9000),
    plan("SMALL", "PUBLIC", 1, 1, 1, 1),
    trip("E0", 0, 0, 1),
    trip("E1", 1000, 60, 1),
    trip("E2", 1001, 61, 2),
    trip("E3", 10000000, 86400, 8),
    "COMPARE E0 ALL 3",
    "COMPARE E1 ALL 3",
    "COMPARE E2 SMALL",
    "COMPARE E3 MAXP",
    "STATS",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero valuations, rejected negatives and maximum accepted values.", [
    plan("Z", "PUBLIC", 0, 0, 0, 0),
    plan("BADNEG", "TAXI", -1, 100, 10, 0),
    plan("BADPASS", "TAXI", 1, 2, 3, 10000),
    trip("ZT", 0, 0, 1),
    "TRIP NEGD -1 100 2",
    "TRIP BIGN 10000001 100 2",
    "COMPARE ZT ALL 3",
    "ADD OKMAX RIDESHARE 100000 100000 100000 9000",
    trip("MAXT", 10000000, 86400, 8),
    "COMPARE MAXT",
    "STATS",
])

add_case("14_edge_single_and_ties", "boundary", "Single-plan state plus several exact ties and duplicate rejection.", [
    plan("ONE", "PUBLIC", 10, 2, 1, 0),
    "ADD ONE TAXI 1 1 1 0",
    trip("OT", 100, 10, 1),
    "COMPARE OT",
    plan("TWO", "PUBLIC", 10, 2, 1, 0),
    plan("THREE", "PUBLIC", 10, 2, 1, 0),
    "COMPARE OT 1",
    "COMPARE OT 3",
    "STATS",
])

add_case("15_cf_early_exits", "control_flow", "Lowercase quit exits before later commands; blank lines are skipped.", [
    plan("E1", "PUBLIC", 25, 5, 2, 0),
    trip("ET", 1000, 60, 2),
    "COMPARE ET",
    "   ",
    "quit",
    plan("NEVER", "TAXI", 1, 1, 1, 0),
    "STATS",
])

add_case("16_cf_loop_continue_break", "control_flow", "Repeated updates and multi-step undo exercise state loops and guard paths.", [
    plan("L1", "PUBLIC", 50, 5, 1, 0),
    plan("L2", "RIDESHARE", 200, 40, 20, 2000),
    plan("L3", "TAXI", 300, 100, 50, 0),
    trip("LT", 3500, 600, 2),
    "UPDATE L1 60 8 2 100",
    "UPDATE L2 180 35 15 1000",
    "UPDATE L3 280 90 45 500",
    "COMPARE LT ALL 4",
    "UNDO 2",
    "COMPARE LT",
    "DEL L2",
    "COMPARE LT",
    "UNDO 2",
    "STATS",
])

add_case("17_err_syntax_args", "error_handling", "Malformed arity, identifiers, modes, numbers and limits recover with valid commands.", [
    "ADD",
    "ADD X",
    "ADD X TAXI 100 1 1",
    "ADD X TAXI 100 1 1 0 extra",
    "ADD bad! TAXI 100 1 1 0",
    "ADD X BOGUS 100 1 1 0",
    "ADD X TAXI -1 1 1 0",
    "TRIP T1 1 1",
    "COMPARE T1 0",
    "STATS BOGUS",
    "UNDO 0",
    "FROB",
    plan("R1", "PUBLIC", 100, 20, 5, 0),
    trip("RT", 2000, 240, 2),
    "COMPARE RT",
    "STATS",
])

add_case("18_err_domain_recovery", "error_handling", "Duplicates, missing ids, absent plans and excessive undo fail without corrupting state.", [
    plan("A", "PUBLIC", 100, 20, 5, 0),
    plan("A", "PUBLIC", 100, 20, 5, 0),
    trip("AT", 1000, 60, 1),
    "UPDATE MISSING 10 10 10 0",
    "DEL MISSING",
    "COMPARE NOPE",
    "UNDO 9",
    "DEL A",
    "COMPARE AT",
    "UNDO 2",
    "COMPARE AT",
    "STATS",
])

scale_lines = [plan("P" + str(i).zfill(2), ["PUBLIC", "RIDESHARE", "TAXI"][i % 3], 100 + i * 7, 20 + i * 3, 10 + i, (i * 137) % 9000) for i in range(20)]
scale_lines += [trip("TS" + str(i), 500 + i * 333, 120 + i * 41, 1 + i % 8) for i in range(10)]
for step in range(690):
    choice = RNG.randrange(100)
    if choice < 38:
        tid = "TS" + str(RNG.randrange(10))
        mode = RNG.choice(["ALL", "PUBLIC", "RIDESHARE", "TAXI"])
        limit = RNG.choice([1, 2, 3, 5, 8, 20])
        scale_lines.append("COMPARE " + tid + " " + mode + " " + str(limit))
    elif choice < 58:
        pid = "P" + str(RNG.randrange(20)).zfill(2)
        scale_lines.append("UPDATE " + pid + " " + str((step * 13) % 100000) + " " + str((step * 7) % 100000) + " " + str((step * 3) % 100000) + " " + str((step * 131) % 9001))
    elif choice < 72:
        scale_lines.append("STATS " + RNG.choice(["ALL", "PUBLIC", "RIDESHARE", "TAXI"]))
    elif choice < 82:
        pid = "NEW" + str(step).zfill(3)
        mode = RNG.choice(["PUBLIC", "RIDESHARE", "TAXI"])
        scale_lines.append(plan(pid, mode, step % 1000, step % 300, step % 200, step % 8000))
    elif choice < 90:
        scale_lines.append("DEL P" + str(RNG.randrange(20)).zfill(2))
    else:
        scale_lines.append("UNDO " + str(RNG.choice([1, 1, 2, 3])))
add_case("19_stress_scale", "stress", "Seven hundred mixed commands over twenty plans and ten trips.", scale_lines)

churn_lines = [plan("C" + str(i).zfill(2), ["PUBLIC", "RIDESHARE", "TAXI"][i % 3], 80 + i * 11, 15 + i * 5, 8 + i * 2, (i * 211) % 8000) for i in range(12)]
churn_lines += [trip("CT" + str(i), 400 + i * 700, 90 + i * 120, 1 + i % 8) for i in range(8)]
churn_lines += [
    "COMPARE CT0 ALL 5",
    "STATS",
    "UPDATE C00 90 20 9 100",
    "DEL C01",
    "TRIP CT8 7777 888 4",
    "UNDO 2",
    "COMPARE CT8",
    "STATS PUBLIC",
]
for step in range(640):
    choice = RNG.randrange(100)
    if choice < 30:
        cid = "C" + str(RNG.randrange(12)).zfill(2)
        churn_lines.append("ADD " + cid + " " + RNG.choice(["PUBLIC", "RIDESHARE", "TAXI"]) + " " + str(step % 1000) + " " + str(step % 300) + " " + str(step % 200) + " " + str(step % 8000))
    elif choice < 55:
        cid = "C" + str(RNG.randrange(12)).zfill(2)
        churn_lines.append("UPDATE " + cid + " " + str((step * 17) % 100000) + " " + str((step * 11) % 100000) + " " + str((step * 5) % 100000) + " " + str((step * 149) % 9001))
    elif choice < 70:
        churn_lines.append("DEL C" + str(RNG.randrange(12)).zfill(2))
    elif choice < 86:
        tid = "CT" + str(RNG.randrange(8))
        churn_lines.append("COMPARE " + tid + " " + RNG.choice(["ALL", "PUBLIC", "TAXI"]) + " " + str(RNG.choice([1, 2, 4, 9])))
    elif choice < 96:
        churn_lines.append("STATS")
    else:
        churn_lines.append("UNDO " + str(RNG.choice([1, 2, 4])))
add_case("20_stress_adversarial_churn", "stress", "Interleaved creates, updates, deletes, undos and queries under churn.", churn_lines)

add_case("21_func_cross_state", "functional", "Plans, trips, ranking and statistics remain consistent across edits.", [
    plan("X1", "PUBLIC", 120, 15, 3, 0),
    plan("X2", "TAXI", 700, 120, 60, 3000),
    trip("XT1", 2500, 300, 1),
    trip("XT2", 0, 0, 4),
    "COMPARE XT1",
    "UPDATE X1 300 25 6 2000",
    "DEL X2",
    "COMPARE XT2",
    "UNDO 2",
    "COMPARE XT1 TAXI 1",
    "STATS",
])

add_case("22_func_ranking_limit", "functional", "Default top-five output and explicit limits preserve total-then-id ordering.", [
    plan("K00", "PUBLIC", 100, 10, 2, 0),
    plan("K01", "PUBLIC", 110, 10, 2, 0),
    plan("K02", "RIDESHARE", 90, 12, 3, 500),
    plan("K03", "TAXI", 300, 30, 8, 1000),
    plan("K04", "PUBLIC", 120, 9, 1, 100),
    plan("K05", "TAXI", 250, 26, 7, 200),
    plan("K06", "RIDESHARE", 200, 20, 5, 0),
    trip("KT", 1200, 180, 2),
    "COMPARE KT",
    "COMPARE KT 2",
    "COMPARE KT TAXI 1",
    "COMPARE KT RIDESHARE",
])

manifest = {
    "schema_version": "2.0",
    "task_id": "p372_fare_comparator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
CASES_DIR.mkdir(parents=True, exist_ok=True)
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
