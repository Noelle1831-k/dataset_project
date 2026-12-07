import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CATS = ["adventure", "culture", "cuisine", "wellness", "nature"]
cases = []


def emit(cid, tag, desc, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def add(eid, name, cat, loc, dur, cost, seats, rating):
    return "ADD %s %s %s %s %d %d %d %d" % (
        eid, name, cat, loc, dur, cost, seats, rating)


emit("01_smoke_basic", "smoke", "Add two experiences, filter and summarize.",
     [add("E1", "Old_Town", "culture", "Kyoto", 90, 3200, 8, 8700),
      add("E2", "Reef", "adventure", "Cairns", 240, 15000, 6, 9100),
      "FIND ALL 20000 0 5", "STATS", "QUIT"])

emit("02_smoke_workflow", "smoke", "Review, preference, book and rollback.",
     [add("E1", "Tea_Ceremony", "culture", "Uji", 120, 4500, 10, 8000),
      "REVIEW E1 9000", "PREF culture 4000", "REC ALL 2", "BOOK E1 2",
      "STATS", "CANCEL B1", "UNDO", "STATS", "QUIT"])

emit("03_func_add_query", "functional", "Every category and query branch.",
     [add("E1", "Trek", "adventure", "Nepal", 300, 12000, 5, 9200),
      add("E2", "Museum", "culture", "Paris", 60, 2000, 20, 8500),
      add("E3", "Market", "cuisine", "Osaka", 45, 1500, 30, 8900),
      add("E4", "Spring", "wellness", "Hakone", 180, 9000, 4, 7800),
      add("E5", "Forest", "nature", "Yakushima", 240, 5000, 12, 8600),
      "FIND ALL 20000 0 10", "FIND culture 2000 0 5",
      "FIND ALL 0 10000 5", "FIND ALL 20000 8500 2", "STATS", "QUIT"])

emit("04_func_update", "functional", "All update fields and validation.",
     [add("E1", "Old", "culture", "Kyoto", 90, 3200, 8, 8000),
      "UPD E1 cost 999", "UPD E1 duration 5", "UPD E1 seats 2",
      "UPD E1 name New_Name", "UPD E1 category wellness",
      "UPD E1 locality New_Place", "UPD E1 rating 10000",
      "FIND wellness 1000 0 5", "STATS", "UPD E1 seats 0",
      "UPD E1 seats 5", "UPD E1 bogus 1", "UPD NOPE cost 5", "QUIT"])

emit("05_func_booking_cancel", "functional", "Booking limits, cancel and delete guard.",
     [add("E1", "Workshop", "cuisine", "Lisbon", 90, 700, 3, 8800),
      "BOOK E1 2", "BOOK E1 2", "BOOK E1 1", "STATS", "CANCEL B1",
      "STATS", "CANCEL B1", "BOOK E1 3", "STATS", "DEL E1", "QUIT"])

emit("06_func_review", "functional", "Integer running-mean review aggregation.",
     [add("E1", "Village", "culture", "Tuscany", 120, 3000, 10, 0),
      "REVIEW E1 8000", "REVIEW E1 9000", "REVIEW E1 10000",
      "REVIEW E1 0", "REVIEW E1 10001", "REVIEW E2 5000",
      "STATS", "FIND ALL 5000 8000 5", "QUIT"])

emit("07_func_pref_rec", "functional", "Preference-weighted ranking and tie breaks.",
     [add("E1", "Tea", "culture", "Uji", 60, 1000, 5, 8000),
      add("E2", "Climb", "adventure", "Nepal", 300, 2000, 5, 8000),
      add("E3", "Dinner", "cuisine", "Osaka", 90, 1500, 5, 9500),
      add("E4", "Spa", "culture", "Hakone", 120, 4000, 0, 9500),
      "REC ALL 3", "PREF culture 10000", "REC culture 3",
      "PREF adventure 10000", "REC ALL 4", "STATS", "UNDO", "QUIT"])

emit("08_func_undo", "functional", "Reverse every mutating command in order.",
     [add("E1", "Walk", "nature", "Alps", 150, 2500, 6, 7000),
      "UPD E1 cost 100", "BOOK E1 1", "REVIEW E1 9000",
      "PREF culture 5000", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
      "UNDO", "STATS", "QUIT"])

emit("09_func_delete", "functional", "Delete, restore and cancellation interplay.",
     [add("E1", "Boat", "adventure", "Fjord", 100, 100, 5, 7500),
      add("E2", "Gallery", "culture", "Oslo", 60, 200, 4, 8600),
      "BOOK E1 1", "DEL E1", "CANCEL B1", "DEL E1", "FIND ALL 9999 0 5",
      "UNDO", "FIND ALL 9999 0 5", "STATS", "DEL E2", "UNDO", "QUIT"])

emit("10_func_workflow", "functional", "Cross-command state journey.",
     [add("E1", "Safari", "nature", "Serengeti", 360, 25000, 8, 8300),
      add("E2", "Pottery", "culture", "Oaxaca", 120, 3000, 12, 9100),
      add("E3", "Dive", "adventure", "Palau", 180, 18000, 4, 9400),
      add("E4", "Bistro", "cuisine", "Lyon", 90, 6000, 10, 8700),
      "REVIEW E2 9500", "REVIEW E2 8500", "PREF culture 3000",
      "REC ALL 3", "FIND ALL 10000 8000 10", "BOOK E3 2", "STATS",
      "CANCEL B1", "UNDO", "UPD E3 cost 16000", "REC adventure 2",
      "STATS", "DEL E1", "UNDO", "FIND nature 30000 0 5", "QUIT"])

emit("11_edge_empty", "boundary", "Whitespace-only stdin exits cleanly.",
     ["", "   ", "\t", ""])

emit("12_edge_thresholds", "boundary", "Exact boundary values and limits.",
     [add("T1", "Zero", "culture", "X", 1, 0, 0, 0),
      add("T2", "Max", "nature", "Y", 100000, 100000000, 100000, 10000),
      "FIND ALL 0 0 5", "FIND ALL 0 1 5", "FIND ALL 100000000 10000 5",
      "FIND ALL 100000000 10000 0", "REC ALL 50", "BOOK T2 100000",
      "STATS", "UPD T2 seats 100000", "UPD T2 seats 99999", "CANCEL B1",
      "UPD T2 seats 0", "STATS", "QUIT"])

emit("13_edge_zero_neg_extremes", "boundary", "Zeros, negatives and overflow guards.",
     ["ADD Z1 Z adventure A 0 0 0 0", "ADD Z2 Z adventure A -1 0 0 0",
      "ADD Z3 Z adventure A 1 -5 0 0", "ADD Z4 Z adventure A 1 0 0 -1",
      "ADD Z5 Z adventure A 100001 0 0 0", "ADD Z6 Z adventure A 1 100000001 0 0",
      "ADD Z7 Z adventure A 1 0 100001 0", "ADD Z8 Z adventure A 1 0 0 10001",
      "ADD Z9 Signed adventure A +5 +0 +0 +0",
      "FIND ALL -1 0 5", "BOOK Z9 -1", "REVIEW Z9 10001",
      "PREF adventure -1", "PREF ALL 5", "STATS", "FIND ALL 0 0 5",
      "REC ALL 1", "QUIT"])

emit("14_edge_single_and_ties", "boundary", "Single-entity and deterministic ties.",
     [add("A", "Alpha", "culture", "X", 10, 500, 2, 8000),
      add("B", "Beta", "adventure", "Y", 20, 500, 2, 8000),
      add("C", "Gamma", "cuisine", "Z", 30, 400, 2, 8000),
      "FIND ALL 1000 0 10", "REC ALL 3", "PREF culture 10000",
      "REC ALL 3", "STATS", "UNDO", "STATS", "QUIT"])

emit("15_cf_early_exits", "control_flow", "QUIT stops the loop immediately.",
     ["", add("E1", "First", "culture", "A", 10, 100, 2, 5000),
      "QUIT", add("E2", "Ignored", "nature", "B", 20, 200, 2, 6000),
      "FIND ALL 999 0 5", "STATS"])

emit("16_cf_loop_continue_break", "control_flow", "Blank lines, lowercase, EOF and reversals.",
     ["", "   ", "add E1 Lower nature X 10 100 2 6000", "ADD E1 Dup nature X 1 1 1 1",
      "FIND ALL 999 0 1", "REC culture 1", "STATS", "DEL E1", "UNDO",
      "REVIEW E1 5000", "FIND ALL 999 8000 5", "REC ALL 1", "STATS"])

emit("17_err_syntax_args", "error_handling", "Unknown commands, arity and token errors.",
     ["FROB x", "ADD", "ADD E1 bad! adventure X 1 1 1 1",
      "ADD E1 N adventure X nope 1 1 1", "UPD", "UPD E1",
      add("E9", "Good", "culture", "Y", 10, 100, 2, 5000),
      "UPD E9 color red", "UPD E9 duration 0", "BOOK", "BOOK E9",
      "CANCEL", "REVIEW", "PREF", "PREF ALL 10", "QUIT"])

emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.",
     ["ADD E1 First culture X 10 100 2 5000", "ADD E1 Again culture X 10 100 2 5000",
      "UPD X cost 5", "DEL X", "BOOK E1 0", "BOOK E1 100", "CANCEL B9",
      "REVIEW X 5000", "PREF X 5",
      add("E2", "Second", "nature", "Y", 20, 300, 3, 7000),
      "BOOK E2 1", "STATS", "CANCEL B1", "UNDO", "STATS", "DEL E2",
      "UNDO", "FIND ALL 500 0 5", "QUIT"])

scale = [add("S%d" % i, "Spot_%d" % i, CATS[i % 5], "Loc_%d" % (i % 17),
             30 + i, 1000 + i * 37, 5 + i % 20, 5000 + (i * 97) % 5000)
         for i in range(80)]
rs = random.Random(2026)
for step in range(570):
    r = rs.randrange(100)
    if r < 10:
        scale.append("UPD S%d cost %d" % (rs.randrange(80), 1000 + rs.randrange(9000)))
    elif r < 18:
        scale.append("REVIEW S%d %d" % (rs.randrange(80), rs.randrange(10001)))
    elif r < 36:
        scale.append("BOOK S%d %d" % (rs.randrange(80), rs.randrange(1, 4)))
    elif r < 46:
        scale.append("CANCEL B%d" % rs.randrange(1, 260))
    elif r < 54:
        scale.append("PREF %s %d" % (rs.choice(CATS), rs.randrange(10001)))
    elif r < 72:
        scale.append("FIND %s %d %d %d" % (
            rs.choice(CATS + ["ALL"]), rs.randrange(0, 30000),
            rs.randrange(0, 10001), rs.randrange(0, 9)))
    elif r < 86:
        scale.append("REC %s %d" % (rs.choice(CATS + ["ALL"]), rs.randrange(1, 8)))
    elif r < 94:
        scale.append("STATS")
    else:
        scale.append("UNDO")
scale.append("QUIT")
emit("19_stress_scale", "stress", "650 deterministic commands at scale.", scale)

churn = [add("C%d" % i, "Churn_%d" % i, CATS[i % 5], "Loc_%d" % (i % 9),
             20 + i, 500 + i * 11, 2 + i % 7, 4000 + (i * 131) % 6000)
         for i in range(30)]
rc = random.Random(2026)
for step in range(720):
    r = rc.randrange(100)
    if r < 12:
        eid = "C%d" % rc.randrange(60)
        churn.append(add(eid, "Churn_%d" % rc.randrange(60), rc.choice(CATS),
                         "Loc_%d" % rc.randrange(9), 20 + rc.randrange(400),
                         500 + rc.randrange(9000), 1 + rc.randrange(12),
                         rc.randrange(10001)))
    elif r < 28:
        churn.append("UPD C%d cost %d" % (rc.randrange(60), rc.randrange(100, 9000)))
    elif r < 40:
        churn.append("REVIEW C%d %d" % (rc.randrange(60), rc.randrange(10001)))
    elif r < 55:
        churn.append("BOOK C%d %d" % (rc.randrange(60), rc.randrange(1, 5)))
    elif r < 64:
        churn.append("CANCEL B%d" % rc.randrange(1, 400))
    elif r < 72:
        churn.append("DEL C%d" % rc.randrange(60))
    elif r < 80:
        churn.append("UNDO")
    elif r < 88:
        churn.append("FIND ALL %d %d %d" % (rc.randrange(0, 20000),
                                            rc.randrange(0, 10001),
                                            rc.randrange(0, 7)))
    elif r < 94:
        churn.append("REC %s %d" % (rc.choice(CATS + ["ALL"]), rc.randrange(1, 6)))
    else:
        churn.append("STATS")
churn.append("QUIT")
emit("20_stress_adversarial_churn", "stress", "751 interleaved churn commands.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p482_travel_experiences",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                    encoding="utf-8")
print("generated", len(cases), "cases")
