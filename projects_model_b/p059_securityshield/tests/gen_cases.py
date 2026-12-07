#!/usr/bin/env python3
"""Generate deterministic SecurityShield semantic-preservation cases."""
from __future__ import annotations

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST_CASES: list[dict[str, object]] = []


def emit(case_id: str, tag: str, description: str, lines: list[str],
         timeout_ms: int = 2000) -> None:
    """Write one input case and its manifest record."""
    body = "\n".join(lines) + "\n"
    (CASES / f"{case_id}.in").write_text(body, encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


emit("01_smoke_basic", "smoke", "register, update, scan, filter and summary",
     ["REGISTER cam1 camera 840", "REGISTER sens1 sensor 620",
      "UPDATE cam1 900 active", "SCAN cam1 5", "FILTER class=camera",
      "REPORT", "EXIT"])
emit("02_smoke_workflow", "smoke", "multi-command workflow with rollback and quit",
     ["REGISTER gw gateway 700", "REGISTER hub1 hub 880", "SCAN hub1 4",
      "SCAN gw 3", "UPDATE gw 650 offline", "FILTER status=active sort=score order=desc limit=2",
      "REPORT mode=leaderboard top=3", "ROLLBACK 2", "REPORT", "QUIT"])
emit("03_func_register_update", "functional", "registration and status mutation",
     ["REGISTER cam_a camera 720", "REGISTER cam_b camera 880",
      "REGISTER hub_a hub 500", "UPDATE cam_a 650 offline",
      "UPDATE cam_b 930 active", "UPDATE hub_a 600 quarantined",
      "FILTER class=camera sort=score order=desc", "REPORT"])
emit("04_func_remove_scan", "functional", "scan accumulation, removal and restore",
     ["REGISTER door sensor 640", "REGISTER cctv camera 910", "SCAN door 1",
      "SCAN door 5", "SCAN cctv 4", "REMOVE cctv", "REPORT",
      "ROLLBACK 1", "FILTER status=quarantined"])
emit("05_func_filter_predicates", "functional", "class, status, and score predicates",
     ["REGISTER a camera 100", "REGISTER b sensor 500", "REGISTER c gateway 900",
      "REGISTER d hub 300", "REGISTER e thermostat 700", "UPDATE b 500 offline",
      "UPDATE c 900 quarantined", "FILTER class=sensor", "FILTER status=active",
      "FILTER min=300 max=750", "FILTER class=camera status=active min=50 max=200"])
emit("06_func_filter_sort_limit", "functional", "every sort key, order and limit",
     ["REGISTER a sensor 400", "REGISTER b gateway 800", "REGISTER c camera 600",
      "REGISTER d hub 200", "SCAN a 5", "SCAN b 3", "SCAN c 4", "SCAN d 2",
      "FILTER sort=score order=asc limit=3", "FILTER sort=score order=desc limit=2",
      "FILTER sort=risk order=desc limit=3", "FILTER sort=id order=desc limit=2"])
emit("07_func_rollback_chain", "functional", "nested rollback chains and replay",
     ["REGISTER a sensor 400", "REGISTER b gateway 500", "SCAN a 3",
      "UPDATE b 700 active", "REMOVE b", "ROLLBACK 2", "FILTER", "REPORT",
      "ROLLBACK 3", "REPORT"])
emit("08_func_report_summary", "functional", "mean, median and p90 over four scores",
     ["REGISTER a sensor 100", "REGISTER b sensor 300", "REGISTER c sensor 500",
      "REGISTER d sensor 700", "UPDATE a 100 quarantined", "UPDATE c 500 offline",
      "REPORT", "REPORT mode=leaderboard top=2"])
emit("09_func_leaderboard_ties", "functional", "risk and score ties break by id",
     ["REGISTER z sensor 800", "REGISTER a sensor 800", "REGISTER m sensor 800",
      "REGISTER q hub 950", "SCAN z 4", "SCAN z 2", "SCAN a 4", "SCAN a 2",
      "SCAN m 4", "SCAN m 2", "UPDATE q 950 offline",
      "REPORT mode=leaderboard top=5"])
emit("10_func_scans_policy", "functional", "severity alerts and automatic quarantine",
     ["REGISTER a sensor 700", "REGISTER b gateway 700", "REGISTER c camera 700",
      "REGISTER d hub 700", "SCAN a 1", "SCAN a 3", "SCAN a 5",
      "UPDATE b 700 offline", "SCAN b 5", "UPDATE c 700 quarantined", "SCAN c 1",
      "SCAN d 2", "SCAN d 2", "SCAN d 2", "REPORT mode=leaderboard top=4"])
emit("11_edge_empty", "boundary", "empty registry queries and unavailable rollback",
     ["", "   ", "FILTER", "REPORT", "REPORT mode=leaderboard top=3",
      "ROLLBACK 1", "", "EXIT"])
emit("12_edge_thresholds", "boundary", "exact score and risk boundaries",
     ["REGISTER low sensor 0", "REGISTER high camera 1000", "REGISTER mid hub 500",
      "SCAN mid 1", "SCAN mid 1", "SCAN mid 1", "SCAN mid 1", "SCAN mid 1",
      "SCAN mid 1", "SCAN high 4", "SCAN high 1", "SCAN high 1",
      "FILTER min=0 max=0", "FILTER min=500 max=1000 limit=1",
      "FILTER min=501", "REPORT top=1", "ROLLBACK 1"])
emit("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized values",
     ["REGISTER a camera 0", "UPDATE a -1 active", "UPDATE a 1001 active",
      "SCAN a 0", "SCAN a 6", "FILTER min=-1", "FILTER limit=0",
      "ROLLBACK -1", "REPORT mode=leaderboard top=0",
      "REGISTER b sensor 1000", "SCAN b 5", "REPORT"])
emit("14_edge_single_and_ties", "boundary", "single entity ranking and percentile",
     ["REGISTER solo sensor 1000", "FILTER", "FILTER sort=score order=desc limit=1",
      "FILTER sort=risk order=desc limit=1", "REPORT",
      "REPORT mode=leaderboard top=1"])
emit("15_cf_early_exits", "control_flow", "EXIT short-circuits the input loop",
     ["", "REGISTER keep camera 300", "FILTER", "EXIT",
      "REGISTER ignored camera 999", "REPORT"])
emit("16_cf_loop_continue_break", "control_flow", "blank lines and error guards continue",
     ["", "REGISTER r1 sensor 250", "", "UPDATE r1", "FILTER min=20 max=10",
      "SCAN r1 0", "REPORT mode=weird", "FILTER class=sensor", "",
      "UPDATE r1 260 offline", "REMOVE absent", "REPORT", "EXIT"])
emit("17_err_syntax_args", "error_handling", "malformed command families and recoveries",
     ["REGISTER", "REGISTER x camera", "REGISTER x camera 10 extra",
      "REGISTER UP camera 10", "REGISTER x router 10", "REGISTER x camera -1",
      "REGISTER x camera 1001", "REGISTER x camera 007", "lowercase x camera 10",
      "UPDATE x 10", "REMOVE", "SCAN x", "ROLLBACK", "REPORT top=2",
      "FLITER", "REGISTER ok camera 400", "FILTER"])
emit("18_err_domain_recovery", "error_handling", "duplicate, missing id and rollback errors recover",
     ["REGISTER dup sensor 500", "REGISTER dup sensor 600", "UPDATE ghost 700 active",
      "SCAN ghost 4", "REMOVE ghost", "ROLLBACK 99", "FILTER dup",
      "UPDATE dup 550 offline", "SCAN dup 2", "REMOVE dup", "ROLLBACK 1",
      "FILTER", "REPORT"])

scale: list[str] = []
kinds = ["camera", "sensor", "gateway", "hub", "thermostat"]
for i in range(400):
    scale.append(f"REGISTER scale_{i:03d} {kinds[i % 5]} {RNG.randrange(0, 1001)}")
for _ in range(40):
    scale.append(f"SCAN scale_{RNG.randrange(0, 400):03d} {RNG.randrange(1, 6)}")
for i in range(30):
    scale.append(f"UPDATE scale_{RNG.randrange(0, 400):03d} "
                 f"{RNG.randrange(0, 1001)} {['active', 'offline', 'quarantined'][i % 3]}")
sorts = ["score", "risk", "id", "score", "risk"]
for i in range(20):
    scale.append(f"FILTER sort={sorts[i % 5]} order={'desc' if i % 2 else 'asc'} "
                 f"limit={1 + i % 8}")
for i in range(10):
    scale.append(f"REPORT mode=leaderboard top={1 + i % 10}")
scale.append("EXIT")
emit("19_stress_scale", "stress", "hundreds of entities and interleaved queries",
     scale, timeout_ms=4000)

churn: list[str] = []
for i in range(80):
    churn.append(f"REGISTER churn_{i:03d} {kinds[i % 5]} {RNG.randrange(0, 1001)}")
for cycle in range(55):
    target = f"churn_{cycle % 80:03d}"
    victim = f"victim_{cycle:03d}"
    churn.append(f"UPDATE {target} {RNG.randrange(0, 1001)} "
                 f"{['active', 'offline', 'quarantined'][cycle % 3]}")
    churn.append(f"SCAN {target} {RNG.randrange(1, 6)}")
    churn.append(f"FILTER class={kinds[cycle % 5]} limit=5")
    churn.append(f"REPORT mode=leaderboard top=4")
    churn.append("ROLLBACK 2")
    churn.append(f"REGISTER {victim} sensor {RNG.randrange(0, 1001)}")
    churn.append(f"REMOVE {victim}")
    churn.append("FILTER status=active limit=4")
    churn.append("ROLLBACK 1")
churn.append("REPORT")
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress",
     "interleaved create, update, remove, rollback and report cycles", churn, timeout_ms=4000)

manifest = {
    "schema_version": "2.0",
    "task_id": "p059_securityshield",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST_CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(MANIFEST_CASES)} cases")
