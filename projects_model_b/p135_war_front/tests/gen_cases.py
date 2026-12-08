"""Deterministic War Front case generator (seed 7777, 20 cases, 6 tags)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
SEED = 7777

CASES = []


def add(case_id, tag, description, lines):
    CASES.append({"id": case_id, "tag": tag, "description": description,
                  "lines": lines})


def blank_free(lines):
    return [line for line in lines if line.strip()]


STATIC = {
"01_smoke_basic": (
 "smoke", "Register three units, deploy one and query the board.",
 ["REGISTER A1 INFANTRY 800 300", "REGISTER A2 ARMOR 900 400",
  "REGISTER A3 ARTILLERY 700 200", "MOBILIZE A2 N", "FILTER",
  "STATS", "LEADERBOARD 2", "EXIT"]),
"02_smoke_workflow": (
 "smoke", "Two-front workflow with engagement and one rollback.",
 ["REGISTER B1 ARMOR 1200 600", "REGISTER B2 INFANTRY 900 500",
  "MOBILIZE B1 N", "MOBILIZE B2 S", "ENGAGE N 15",
  "FILTER front=N", "STATS", "ROLLBACK", "STATS", "QUIT"]),
"03_func_register_inspect": (
 "functional", "All kinds registered; id and kind filter paths.",
 ["REGISTER A1 INFANTRY 1000 500", "REGISTER A2 ARMOR 1000 500",
  "REGISTER A3 ARTILLERY 1000 500", "REGISTER A4 RECON 1000 500",
  "REGISTER A5 INFANTRY 0 0", "FILTER id=A3", "FILTER kind=INFANTRY",
  "STATS"]),
"04_func_mobilize_costs": (
 "functional", "Per-kind mobilization supply costs and redeployment.",
 ["REGISTER M1 INFANTRY 800 100", "REGISTER M2 ARMOR 900 100",
  "REGISTER M3 ARTILLERY 950 100", "REGISTER M4 RECON 700 100",
  "MOBILIZE M1 N", "MOBILIZE M2 N", "MOBILIZE M3 S", "MOBILIZE M4 E",
  "MOBILIZE M1 S", "FILTER front=N", "FILTER front=S", "STATS"]),
"05_func_engage_win": (
 "functional", "Pooled attack clears defense threshold and damages units.",
 ["REGISTER W1 ARMOR 2000 1000", "REGISTER W2 ARTILLERY 1500 800",
  "MOBILIZE W1 N", "MOBILIZE W2 N", "ENGAGE N 20",
  "FILTER front=N", "STATS"]),
"06_func_engage_loss": (
 "functional", "Loss destroys a recon unit and removes it from stats.",
 ["REGISTER L1 RECON 10 10", "MOBILIZE L1 S", "ENGAGE S 100",
  "FILTER status=DESTROYED", "FILTER status=DEPLOYED", "STATS",
  "LEADERBOARD 3"]),
"07_func_filter_ranges": (
 "functional", "Combined power range, front and status predicates.",
 ["REGISTER F1 INFANTRY 1200 600", "REGISTER F2 ARMOR 1100 550",
  "REGISTER F3 ARTILLERY 700 300", "REGISTER F4 RECON 500 250",
  "REGISTER F5 INFANTRY 1500 800", "REGISTER F6 ARMOR 300 100",
  "MOBILIZE F1 N", "MOBILIZE F2 N", "MOBILIZE F5 S",
  "FILTER min_power=800", "FILTER max_power=500",
  "FILTER front=N min_power=700 max_power=900",
  "FILTER status=RESERVE", "FILTER front=S", "FILTER id=F6"]),
"08_func_leaderboard_ties": (
 "functional", "Equal-power ties break by id; top-K truncates.",
 ["REGISTER T2 INFANTRY 1020 500", "REGISTER T1 ARMOR 1000 500",
  "REGISTER T3 ARTILLERY 1000 500", "REGISTER T4 RECON 2000 1000",
  "LEADERBOARD 2", "LEADERBOARD 10", "FILTER kind=ARMOR"]),
"09_func_rollback_chain": (
 "functional", "Three sequential rollbacks unwind three mutations.",
 ["REGISTER R1 ARMOR 800 400", "REGISTER R2 INFANTRY 600 300",
  "REGISTER R3 RECON 400 200", "MOBILIZE R1 N", "ENGAGE N 40",
  "FILTER front=N", "ROLLBACK", "FILTER front=N", "ROLLBACK",
  "STATS", "ROLLBACK", "STATS", "ROLLBACK", "LEADERBOARD 3"]),
"10_func_cross_state": (
 "functional", "Register, deploy, fight, rollback, redeploy and re-fight.",
 ["REGISTER C1 ARMOR 1000 500", "REGISTER C2 ARTILLERY 800 300",
  "MOBILIZE C1 W", "MOBILIZE C2 W", "ENGAGE W 25", "FILTER front=W",
  "ROLLBACK", "FILTER front=W", "ENGAGE W 5", "STATS",
  "ROLLBACK", "ROLLBACK", "FILTER"]),
"11_edge_empty": (
 "boundary", "Empty registry queries and empty journal rollback.",
 ["STATS", "FILTER", "LEADERBOARD 1", "FILTER kind=ARMOR",
  "ROLLBACK", "STATS", "LEADERBOARD 100"]),
"12_edge_thresholds": (
 "boundary", "Equality WIN at defense == attack, LOSS one above, k bounds.",
 ["REGISTER T1 INFANTRY 1300 500", "MOBILIZE T1 N",
  "FILTER min_power=1000", "LEADERBOARD 1",
  "ENGAGE N 10", "FILTER id=T1", "ENGAGE N 11",
  "FILTER id=T1", "LEADERBOARD 100", "STATS"]),
"13_edge_zero_neg_extremes": (
 "boundary", "Zero stats, max stats and out-of-range literals.",
 ["REGISTER Z0 INFANTRY 0 0", "REGISTER Z1 ARMOR 10000 10000",
  "REGISTER Z2 RECON 10000 0", "FILTER",
  "MOBILIZE Z1 F1", "ENGAGE F1 1", "FILTER id=Z1",
  "ENGAGE F1 500", "FILTER id=Z1", "STATS",
  "REGISTER N1 INFANTRY -1 5", "REGISTER N2 INFANTRY 5 10001",
  "REGISTER N3 INFANTRY +5 5", "FILTER min_power=0"]),
"14_edge_single_and_ties": (
 "boundary", "Single-unit registry, then three identical-power peers.",
 ["REGISTER S1 RECON 250 125", "LEADERBOARD 1", "FILTER id=S1",
  "STATS", "REGISTER S2 INFANTRY 1020 500", "REGISTER S3 ARMOR 1000 500",
  "REGISTER S4 ARTILLERY 1000 500", "LEADERBOARD 3",
  "LEADERBOARD 5", "FILTER min_power=816 max_power=832"]),
"15_cf_early_exits": (
 "control_flow", "EXIT stops the loop; trailing commands never execute.",
 ["REGISTER E1 ARMOR 700 300", "FILTER id=E1", "EXIT",
  "REGISTER GHOST ARMOR 700 300", "STATS", "BOGUS"]),
"16_cf_loop_continue_break": (
 "control_flow", "Blank lines, case folding and error recovery keep looping.",
 ["", "   ", "register c1 infantry 600 300", "FILTER id=C1",
  "NOPE", "FILTER bogus=1", "MOBILIZE C1 N", "   STATS",
  "MOBILIZE C9 N", "LEADERBOARD 0", "leaderboard 2", "ROLLBACK",
  "register c2 ARMOR 900 400", "MOBILIZE c2 S", "STATS", "QUIT",
  "STATS"]),
"17_err_syntax_args": (
 "error_handling", "Malformed arity, keys, numbers and bounds.",
 ["REGISTER", "REGISTER X1", "REGISTER X1 TANK 5 5",
  "REGISTER x1 INFANTRY 5 5", "REGISTER X2 INFANTRY five 5",
  "REGISTER X3 INFANTRY 5", "FILTER", "FILTER kind", "FILTER kind=",
  "FILTER kind=INFANTRY bogus=1", "LEADERBOARD", "LEADERBOARD 0",
  "LEADERBOARD 101", "LEADERBOARD 2 3", "STATS 1", "ROLLBACK 1",
  "MOBILIZE X1", "ENGAGE", "ENGAGE N abc", "FILTER min_power=900 max_power=100"]),
"18_err_domain_recovery": (
 "error_handling", "Domain errors followed by valid recovery operations.",
 ["REGISTER D1 INFANTRY 100 10", "REGISTER D1 ARMOR 5 5",
  "MOBILIZE D9 N", "REGISTER D2 ARMOR 500 10", "MOBILIZE D2 N",
  "ENGAGE S 10", "REGISTER D3 ARMOR 900 400", "MOBILIZE D3 N",
  "ENGAGE N 500", "MOBILIZE D3 N", "ROLLBACK", "FILTER id=D3",
  "STATS", "ROLLBACK", "STATS", "LEADERBOARD 3"]),
}


def build_static():
    for case_id, (tag, desc, lines) in sorted(STATIC.items()):
        add(case_id, tag, desc, lines)


def build_stress_scale():
    rng = random.Random(SEED)
    lines = []
    ids = []
    fronts = ["N", "S", "E", "W", "F1", "F2"]
    kinds = ["INFANTRY", "ARMOR", "ARTILLERY", "RECON"]
    for i in range(120):
        uid = "P%03d" % i
        ids.append(uid)
        lines.append("REGISTER %s %s %d %d"
                     % (uid, kinds[i % 4], 200 + (i * 37) % 9000,
                        50 + (i * 53) % 4000))
    for i, uid in enumerate(ids):
        lines.append("MOBILIZE %s %s" % (uid, fronts[i % 6]))
    for i in range(120):
        lines.append("ENGAGE %s %d" % (fronts[i % 6], 5 + (i * 7) % 180))
    for i in range(80):
        sel = i % 5
        if sel == 0:
            lines.append("FILTER min_power=%d" % (200 + i * 11))
        elif sel == 1:
            lines.append("FILTER kind=%s" % kinds[i % 4])
        elif sel == 2:
            lines.append("FILTER front=%s status=DEPLOYED" % fronts[i % 6])
        elif sel == 3:
            lines.append("FILTER max_power=%d" % (400 + i * 17))
        else:
            lines.append("FILTER status=%s" % ("RESERVE" if i % 2 else "DESTROYED"))
    for i in range(60):
        lines.append("LEADERBOARD %d" % (1 + (i * 3) % 20))
    for i in range(40):
        lines.append("STATS")
    for i in range(40):
        if i % 10 == 9:
            lines.append("ROLLBACK")
        else:
            lines.append("FILTER id=P%03d" % ((i * 13) % 120))
    for i in range(20):
        pick = rng.randrange(0, 6)
        if pick == 0:
            lines.append("REGISTER P%03d RECON 5 5" % (i * 6))
        elif pick == 1:
            lines.append("MOBILIZE Q%03d N" % i)
        elif pick == 2:
            lines.append("ENGAGE X%d 0" % i)
        elif pick == 3:
            lines.append("FILTER kind=%s" % kinds[i % 4])
        elif pick == 4:
            lines.append("LEADERBOARD %d" % (0 if i % 2 else 4))
        else:
            lines.append("FILTER min_power=9000 max_power=100")
    add("19_stress_scale", "stress", "581 valid scale commands plus 20 probes.",
        lines)
    assert 500 <= len(lines) <= 800, len(lines)


def build_stress_churn():
    rng = random.Random(SEED)
    lines = []
    ids = []
    fronts = ["N", "S", "E", "W"]
    kinds = ["INFANTRY", "ARMOR", "ARTILLERY", "RECON"]
    counter = 0
    for step in range(520):
        pick = rng.randrange(0, 10)
        if pick < 3 or step < 8:
            uid = "C%03d" % counter
            counter += 1
            ids.append(uid)
            lines.append("REGISTER %s %s %d %d"
                         % (uid, kinds[step % 4], 150 + (step * 29) % 5000,
                            20 + (step * 31) % 900))
        elif pick == 3 and ids:
            lines.append("MOBILIZE %s %s"
                         % (ids[rng.randrange(0, len(ids))], fronts[step % 4]))
        elif pick == 4:
            lines.append("ENGAGE %s %d" % (fronts[step % 4], 1 + step % 120))
        elif pick == 5:
            lines.append("ROLLBACK")
        elif pick == 6:
            key = ["kind", "front", "status", "min_power", "max_power"][step % 5]
            value = {"kind": kinds[step % 4], "front": fronts[step % 4],
                     "status": ["RESERVE", "DEPLOYED", "DESTROYED"][step % 3],
                     "min_power": str(step * 3), "max_power": str(200 + step * 5)}[key]
            lines.append("FILTER %s=%s" % (key, value))
        elif pick == 7:
            lines.append("LEADERBOARD %d" % (1 + step % 15))
        elif pick == 8 and ids:
            lines.append("MOBILIZE %s %s"
                         % (ids[rng.randrange(0, len(ids))], fronts[(step + 1) % 4]))
        else:
            lines.append("STATS")
    for probe in range(12):
        if probe % 4 == 0:
            lines.append("REGISTER C%03d ARMOR 5 5" % (probe % 3))
        elif probe % 4 == 1:
            lines.append("MOBILIZE ZZ%d W" % probe)
        elif probe % 4 == 2:
            lines.append("FILTER status=GHOST")
        else:
            lines.append("ENGAGE W 0")
    add("20_stress_adversarial_churn", "stress",
        "Interleaved create/deploy/fight/rollback/query cycles with probes.",
        lines)
    assert 500 <= len(lines) <= 800, len(lines)


def write_cases():
    os.makedirs(CASES_DIR, exist_ok=True)
    for name in os.listdir(CASES_DIR):
        if name.endswith(".in"):
            os.remove(os.path.join(CASES_DIR, name))
    manifest = {"schema_version": "2.0", "task_id": "p135_war_front",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        rel_in = "cases/%s.in" % case["id"]
        with open(os.path.join(BASE, rel_in), "w", encoding="utf-8") as handle:
            handle.write("\n".join(blank_free(case["lines"])) + "\n")
        manifest["cases"].append({
            "id": case["id"], "tag": case["tag"], "in_file": rel_in,
            "out_file": "cases/%s.out" % case["id"], "expected_exit_code": 0,
            "timeout_ms": 2000, "description": case["description"]})
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def main():
    build_static()
    build_stress_scale()
    build_stress_churn()
    assert 20 <= len(CASES) <= 24, len(CASES)
    write_cases()
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
