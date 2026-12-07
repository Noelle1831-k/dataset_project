#!/usr/bin/env python3
"""Generate the deterministic Model-B traffic protocol corpus (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def make(entries):
    rng = RNG if entries is None else None


def build():
    cases = []

    def add(cid, tag, description, body):
        cases.append({
            "id": cid, "tag": tag, "description": description,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0, "timeout_ms": 2000, "body": body,
        })

    add("01_smoke_basic", "smoke", "Blank lines, lowercase command, forecast, report, exit.",
        ["", "register h1 c1 1000 60 2000 1200", "", "PREDICT h1 8",
         "report 8", "EXIT", "PREDICT h1 9"])
    add("02_smoke_workflow", "smoke", "Register, update, predict, filter, rank, report, undo.",
        ["REGISTER w1 c1 1000 60 2000 1800", "REGISTER w2 c1 1500 50 1500 1200",
         "REGISTER w3 c2 800 45 900 1000", "UPDATE w1 volume 2400",
         "PREDICT w1 8", "FILTER c1 8 200", "LEADERBOARD 8 3",
         "REPORT 8", "ROLLBACK 1", "REPORT 8", "QUIT"])

    add("03_func_crud_state", "functional", "Every update field followed by partial rollback.",
        ["REGISTER s1 c 1000 60 2000 1000", "REGISTER s2 c 1200 50 1500 1200",
         "UPDATE s1 capacity 4000", "UPDATE s1 freeflow 80", "UPDATE s1 volume 3600",
         "UPDATE s2 status CLOSED", "PREDICT s1 12", "FILTER c 12 1000",
         "ROLLBACK 3", "PREDICT s1 12", "UPDATE s2 status OPEN", "REPORT 12"])
    add("04_func_predict_levels", "functional", "All five congestion levels at hour 8.",
        ["REGISTER l1 c 1000 60 4000 1000", "REGISTER l2 c 1000 60 4000 2000",
         "REGISTER l3 c 1000 60 4000 2500", "REGISTER l4 c 1000 60 4000 3000",
         "REGISTER l5 c 1000 60 4000 3500",
         "PREDICT l1 8", "PREDICT l2 8", "PREDICT l3 8", "PREDICT l4 8",
         "PREDICT l5 8", "REPORT 8"])
    add("05_func_filter_scan", "functional", "Corridor scan, open-only policy, inclusive bound.",
        ["REGISTER n1 north 1000 60 10000 1000", "REGISTER n2 north 5000 40 2000 3000",
         "REGISTER n3 north 1000 30 1000 3000", "UPDATE n3 status CLOSED",
         "REGISTER s1 south 2000 55 3000 2000",
         "FILTER north 8 0", "FILTER north 8 834", "FILTER north 8 835",
         "FILTER north 8 1000", "FILTER south 8 0", "FILTER west 8 0"])
    add("06_func_leaderboard_ties", "functional", "Delay-descending ranking with id tie-break.",
        ["REGISTER m5 c 1000 60 2000 2000", "REGISTER z9 c 1000 60 2000 2000",
         "REGISTER a2 c 1000 60 2000 2000", "REGISTER low c 1000 60 10000 100",
         "LEADERBOARD 8 2", "LEADERBOARD 8 50", "LEADERBOARD 0 2", "REPORT 8"])
    add("07_func_report_stats", "functional", "Even-count median, p90, mean tenths, closed count.",
        ["REGISTER r1 c 1000 60 10000 100", "REGISTER r2 c 1000 60 2000 2000",
         "REGISTER r3 c 2000 60 2000 2000", "REGISTER r4 c 3000 60 2000 2000",
         "REGISTER r5 c 1000 60 2000 2000", "UPDATE r5 status CLOSED",
         "REPORT 8", "FILTER c 8 1000", "LEADERBOARD 8 10", "REPORT 0"])
    add("08_func_rollback_chain", "functional", "Two-step undo, overshoot undo, then re-register.",
        ["REGISTER a c 1000 60 2000 1000", "UPDATE a volume 3000",
         "UPDATE a capacity 2000", "REGISTER b d 800 50 1500 900",
         "ROLLBACK 2", "PREDICT a 8", "REPORT 8", "ROLLBACK 1000",
         "REPORT 8", "REGISTER a c 500 40 1000 500", "ROLLBACK 0", "REPORT 8"])
    add("09_func_cross_state_alerts", "functional", "Severe forecasts accumulate rollback-aware alerts.",
        ["REGISTER x c 1000 60 1000 2000", "PREDICT x 8", "PREDICT x 8",
         "PREDICT x 8", "REPORT 8", "UPDATE x status CLOSED", "REPORT 8",
         "ROLLBACK 1", "PREDICT x 8", "REPORT 8", "ROLLBACK 4", "REPORT 8"])
    add("10_func_update_volume_effect", "functional", "Volume and capacity updates alter forecasts.",
        ["REGISTER u c 2500 50 3000 500", "PREDICT u 8", "UPDATE u volume 5000",
         "PREDICT u 8", "FILTER c 8 1000", "UPDATE u capacity 10000",
         "PREDICT u 8", "REPORT 8", "ROLLBACK 2", "PREDICT u 8"])

    add("11_edge_empty", "boundary", "Queries and rollback against an empty registry.",
        ["", "REPORT 0", "", "FILTER c 0 0", "LEADERBOARD 0 5",
         "ROLLBACK 1", "ROLLBACK 0", "EXIT"])
    add("12_edge_thresholds", "boundary", "Exact 6000/9000/11000/14000 basis-point boundaries.",
        ["REGISTER t1 c 1000 60 10000 10910", "REGISTER t2 c 1000 60 10000 16364",
         "REGISTER t3 c 1000 60 10000 20000", "REGISTER t4 c 1000 60 10000 25455",
         "PREDICT t1 0", "PREDICT t2 0", "PREDICT t3 0", "PREDICT t4 0",
         "FILTER c 0 0", "FILTER c 0 1", "REPORT 0"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero demand, maximum demand, and rejected extremes.",
        ["REGISTER z c 100 5 100 0", "PREDICT z 0", "UPDATE z volume 0",
         "UPDATE z volume 50000", "PREDICT z 8", "UPDATE z volume -1",
         "UPDATE z volume 9999999999999", "UPDATE z capacity 99",
         "REGISTER l c 99 60 100 1000", "REGISTER l2 c 100 121 100 1000",
         "REGISTER l3 c 100 60 99 1000", "REGISTER l4 c 100 60 100 50001",
         "REPORT 0"])
    add("14_edge_single_and_ties", "boundary", "Single segment and identical tie rows.",
        ["REGISTER solo c 1000 60 10000 100", "PREDICT solo 0", "FILTER c 0 0",
         "LEADERBOARD 0 50", "REPORT 0", "UPDATE solo volume 100",
         "ROLLBACK 1", "REGISTER tie c 1000 60 2000 2000",
         "REGISTER tie2 c 1000 60 2000 2000", "LEADERBOARD 8 50"])

    add("15_cf_early_exits", "control_flow", "EXIT breaks the loop before trailing commands.",
        ["REGISTER e c 1000 60 2000 1000", "REPORT 8", "EXIT",
         "REGISTER ghost c 1000 60 2000 1000", "REPORT 8", "BAD trailing"])
    add("16_cf_loop_continue_break", "control_flow", "Blank-line continues, guarded errors, QUIT break.",
        ["", "", "NOPE one", "REGISTER k c 1000 60 2000 1500", "",
         "PREDICT k", "PREDICT k 24", "", "PREDICT k 8",
         "UPDATE k status NOPE", "FILTER c 8 0", "REPORT 8",
         "", "QUIT", "REPORT 9"])

    add("17_err_syntax_args", "error_handling", "Arity, type, field, status, duplicate, and range errors recover.",
        ["REGISTER", "REGISTER x", "REGISTER x c no 60 100 100",
         "REGISTER x c 100 60 100 100", "REGISTER x c 100 60 100 100",
         "UPDATE x", "UPDATE x nope 1", "UPDATE x status BAD",
         "UPDATE x capacity 99", "UPDATE x volume -3", "UPDATE x volume 1.5",
         "PREDICT x", "PREDICT x 24", "PREDICT missing 8",
         "FILTER", "FILTER c 8 x", "LEADERBOARD 8 0", "REPORT",
         "ROLLBACK nope", "ROLLBACK 999", "FLOO",
         "REGISTER y c 5000 40 5000 3000", "PREDICT y 8", "REPORT 8"])
    add("18_err_domain_recovery", "error_handling", "Missing ids, closed segment, no history, then recovery.",
        ["UPDATE ghost volume 1", "PREDICT ghost 8", "ROLLBACK 5",
         "REGISTER q c 1000 50 2000 1500", "UPDATE q status CLOSED",
         "PREDICT q 8", "ROLLBACK 1", "PREDICT q 8",
         "UPDATE q capacity 100", "PREDICT q 8", "FILTER c 8 500",
         "REPORT 8", "UPDATE q status OPEN", "REPORT 8"])

    scale = random.Random(7777)
    body = []
    for i in range(200):
        cap = scale.randint(500, 8000)
        body.append("REGISTER u%03d C%d %d %d %d %d" % (
            i, i % 4, scale.randint(300, 12000), scale.randint(20, 100),
            cap, scale.randint(0, cap * 2)))
    for i in range(200):
        field = ("volume", "capacity", "freeflow")[i % 3]
        if field == "volume":
            value = scale.randint(0, 20000)
        elif field == "capacity":
            value = scale.randint(200, 10000)
        else:
            value = scale.randint(20, 120)
        body.append("UPDATE u%03d %s %d" % (i % 200, field, value))
    for i in range(150):
        body.append("PREDICT u%03d %d" % (scale.randrange(200), scale.randrange(24)))
    for i in range(50):
        kind = i % 3
        if kind == 0:
            body.append("FILTER C%d %d %d" % (i % 4, scale.randrange(24),
                                               scale.randint(0, 2000)))
        elif kind == 1:
            body.append("LEADERBOARD %d %d" % (scale.randrange(24),
                                                scale.randint(1, 20)))
        else:
            body.append("REPORT %d" % scale.randrange(24))
    add("19_stress_scale", "stress", "Six hundred deterministic registry/compute commands.",
        body)

    churn = random.Random(7777)
    body = []
    ids = []
    for i in range(600):
        mode = i % 9
        if mode == 0 or i < 3:
            sid = "x%03d" % i
            ids.append(sid)
            body.append("REGISTER %s C%d %d %d %d %d" % (
                sid, i % 3, churn.randint(200, 9000), churn.randint(20, 110),
                churn.randint(500, 6000), churn.randint(0, 12000)))
        elif mode in (1, 2) and ids:
            body.append("UPDATE %s volume %d" % (
                churn.choice(ids), churn.randint(0, 20000)))
        elif mode == 3 and ids:
            body.append("UPDATE %s status %s" % (
                churn.choice(ids), churn.choice(("OPEN", "CLOSED"))))
        elif mode == 4 and ids:
            body.append("PREDICT %s %d" % (churn.choice(ids), churn.randrange(24)))
        elif mode == 5:
            body.append("FILTER C%d %d %d" % (i % 3, churn.randrange(24),
                                               churn.randint(0, 1000)))
        elif mode == 6:
            body.append("LEADERBOARD %d %d" % (churn.randrange(24),
                                                churn.randint(1, 10)))
        elif mode == 7:
            body.append("REPORT %d" % churn.randrange(24))
        else:
            body.append("ROLLBACK %d" % churn.randint(1, 4))
    add("20_stress_adversarial_churn", "stress", "Interleaved mutations, queries, and rollback churn.",
        body)

    return cases


def emit():
    cases = build()
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in cases:
        body = case.pop("body")
        path = ROOT / case["in_file"]
        path.write_text("\n".join(body).rstrip() + "\n", encoding="utf-8")
        manifest_cases.append(case)
    tags = {"smoke": 0, "functional": 0, "boundary": 0,
            "control_flow": 0, "error_handling": 0, "stress": 0}
    for case in manifest_cases:
        tags[case["tag"]] += 1
    assert 20 <= len(manifest_cases) <= 24
    assert all(tags.values())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p181_traffic_predictor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases: %s" % (len(manifest_cases), tags))


if __name__ == "__main__":
    emit()
