"""Deterministic SecureScan case generator (fixed seed 7777)."""
import json
import pathlib
import random

ROOT = pathlib.Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CATS = ["malware", "ransomware", "pup", "integrity", "suspicious"]
CASES.mkdir(exist_ok=True)
RECORDS = []


def add(case_id, tag, lines, description, timeout=2000):
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    RECORDS.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": timeout, "description": description,
    })


def reg(scan_id, risk, category, size=100, target=None):
    return "REGISTER %s %s %d %s %d" % (
        scan_id, target or (scan_id + ".bin"), risk, category, size)


def case_smoke_basic():
    return [reg("a1", 780, "malware", 512), reg("b2", 120, "suspicious", 64),
            reg("c3", 0, "pup", 8), "", "REPORT a1", "FILTER",
            "LEADERBOARD 2", "EXIT"]


def case_smoke_workflow():
    return [reg("w1", 910, "ransomware", 4096), reg("w2", 640, "malware", 900),
            reg("w3", 300, "integrity", 33),
            "UPDATE w2 status=QUARANTINED", "UPDATE w3 risk=750",
            "FILTER status=QUARANTINED", "REPORT w1", "REPORT",
            "REMOVE w1", "REPORT", "ROLLBACK 2", "REPORT", "LEADERBOARD 3",
            "QUIT"]


def case_func_register_update():
    lines = [reg("r1", 250, "pup", 10), reg("r2", 480, "integrity", 900),
             reg("r3", 870, "ransomware", 2048),
             "UPDATE r1 risk=660", "UPDATE r2 status=IGNORED",
             "UPDATE r3 status=QUARANTINED",
             "UPDATE r2 status=OPEN risk=410",
             reg("r1", 300, "malware", 5),
             "REPORT r1", "REPORT r2", "REPORT r3", "FILTER risk>=410"]
    return lines + ["EXIT"]


def case_func_filter_predicates():
    lines = [reg("f1", 100, "pup", 40), reg("f2", 450, "malware", 80),
             reg("f3", 600, "integrity", 120), reg("f4", 800, "suspicious", 200),
             reg("f5", 1000, "ransomware", 400), reg("f6", 0, "pup", 1)]
    for term in ["risk>=600", "risk>600", "risk<=100", "risk<100",
                 "risk=600", "category=malware", "category=pup",
                 "status=OPEN", "target=f3.bin"]:
        lines.append("FILTER " + term)
    return lines + ["EXIT"]


def case_func_remove_lookup():
    return [reg("d1", 700, "malware", 10), reg("d2", 200, "pup", 20),
            reg("d3", 950, "ransomware", 30), reg("d4", 350, "integrity", 40),
            "REMOVE d2", "REMOVE d4", "REPORT d2", "FILTER",
            "REMOVE d2", "LEADERBOARD 4", "REPORT",
            "ROLLBACK 1", "REPORT d4", "ROLLBACK 2", "REPORT", "EXIT"]


def case_func_leaderboard_order():
    return [reg("x1", 500, "malware", 10), reg("x2", 400, "ransomware", 20),
            reg("x3", 1000, "pup", 30), reg("x4", 500, "malware", 40),
            reg("x5", 400, "ransomware", 50), reg("x6", 250, "suspicious", 60),
            "LEADERBOARD 6", "LEADERBOARD 1", "LEADERBOARD", "EXIT"]


def case_func_rollback_chain():
    return [reg("c1", 300, "pup", 5), reg("c2", 720, "malware", 6),
            reg("c3", 880, "ransomware", 7),
            "UPDATE c1 status=QUARANTINED risk=610",
            "REMOVE c2", "ROLLBACK 1", "REPORT c2",
            "ROLLBACK 2", "REPORT", "ROLLBACK 2",
            "REPORT c1", "ROLLBACK 1", "REPORT", "ROLLBACK 9", "REPORT", "EXIT"]


def case_func_stats_rollup():
    lines = []
    for i in range(1, 11):
        category = "malware" if i <= 5 else "integrity"
        lines.append(reg("m%02d" % i, i * 100, category, i * 11))
    lines += ["REPORT", "LEADERBOARD 4", "UPDATE m10 risk=999", "REPORT",
              "REMOVE m01", "REMOVE m02", "REPORT", "EXIT"]
    return lines


def case_func_status_policy():
    return [reg("p1", 450, "malware", 10), reg("p2", 780, "ransomware", 20),
            "UPDATE p1 status=QUARANTINED", "UPDATE p1 risk=600",
            "UPDATE p1 status=QUARANTINED", "UPDATE p2 status=CLEARED",
            "UPDATE p2 status=OPEN", "UPDATE p2 risk=700",
            "UPDATE p2 status=CLEARED", "UPDATE p2 status=IGNORED",
            "UPDATE p1 status=IGNORED", "UPDATE p1 status=OPEN",
            "REPORT p1", "REPORT p2", "FILTER status=OPEN", "EXIT"]


def case_func_report_percentile():
    return [reg("q1", 300, "pup", 1), reg("q2", 300, "pup", 2),
            reg("q3", 500, "malware", 3), reg("q4", 400, "ransomware", 4),
            reg("q5", 0, "integrity", 5), "REPORT q1", "REPORT q3",
            "REPORT q4", "REPORT q5", "REPORT", "EXIT"]


def case_edge_empty():
    return ["", "   ", "FILTER", "LEADERBOARD", "REPORT",
            "REPORT ghost", "ROLLBACK", "ROLLBACK 0", "", "FILTER risk=0"]


def case_edge_thresholds():
    lines = []
    for risk in [99, 100, 399, 400, 599, 600, 799, 800, 1000]:
        lines.append(reg("t%d" % risk, risk, "malware", risk))
    lines += ["REPORT t599", "REPORT t600", "REPORT t800",
              "FILTER risk>=600", "FILTER risk>600", "FILTER risk<=600",
              "FILTER risk=600", "UPDATE t599 status=QUARANTINED",
              "UPDATE t600 status=QUARANTINED", "UPDATE t1000 status=QUARANTINED",
              "EXIT"]
    return lines


def case_edge_zero_neg_extremes():
    return [reg("z0", 0, "pup", 0), reg("z1", 1000, "ransomware", 1048576),
            reg("z2", 1, "integrity", 0), "REGISTER z3 z3.bin -1 malware 5",
            "REGISTER z4 z4.bin 1001 malware 5", "REGISTER z5 z5.bin abc pup 5",
            "REGISTER z6 z6.bin 50 malware 1048577",
            "REGISTER z7 z7.bin 50 malware +5",
            "REGISTER this_id_is_far_too_long x.bin 5 pup 1",
            "LEADERBOARD 0", "LEADERBOARD 51", "LEADERBOARD 50",
            "REPORT z1", "REPORT z0", "FILTER", "EXIT"]


def case_edge_single_and_ties():
    return [reg("s1", 600, "integrity", 77), "REPORT s1", "REPORT",
            "LEADERBOARD 5", "LEADERBOARD 1", "UPDATE s1 risk=600",
            "ROLLBACK 1", "REPORT s1", "REMOVE s1", "REPORT",
            "LEADERBOARD 1", "ROLLBACK 1", "REPORT", "EXIT"]


def case_cf_early_exits():
    return [reg("e1", 500, "pup", 3), "EXIT now", "FILTER", "EXIT"]


def case_cf_loop_continue_break():
    lines = ["", reg("l1", 200, "pup", 1), "   ", "REPORT l1",
             "FILTER risk>999", "", "UPDATE l1 risk=900",
             "UPDATE l1 status=QUARANTINED", "ROLLBACK 1", "ROLLBACK 1",
             "REPORT l1", reg("l2", 100, "suspicious", 2), "FILTER",
             "REMOVE l2", "REMOVE l1", "REPORT", "", "LEADERBOARD 3", "EXIT"]
    return lines


def case_err_syntax_args():
    return ["REGISTER", "REGISTER solo", "REGISTER a b c d e f g",
            "UPDATE", "UPDATE u1", "UPDATE u1 risk", "UPDATE u1 risk=5 bogus=1",
            "REMOVE", "REMOVE r1 extra", "FILTER risk>=1 category=malware",
            "FILTER risk!5", "REPORT r1 extra", "LEADERBOARD 1 2",
            "ROLLBACK 1 2", "EXIT now", "FROBNICATE x", "register x y 1 pup 2",
            reg("ok1", 100, "pup", 4), "REPORT ok1", "EXIT"]


def case_err_domain_recovery():
    return [reg("g1", 400, "pup", 9), reg("g1", 400, "pup", 9),
            "UPDATE g1 status=QUARANTINED", "UPDATE missing risk=700",
            "ROLLBACK 20", "ROLLBACK 0", "UPDATE g1 risk=-4",
            "UPDATE g1 status=BOGUS", "REMOVE g1", "REMOVE g1",
            "UPDATE g1 risk=1", reg("g2", 700, "malware", 12),
            "UPDATE g2 status=QUARANTINED", "REPORT", "ROLLBACK 2",
            "REPORT g2", "FILTER", "EXIT"]


def case_stress_scale():
    lines = []
    for i in range(200):
        lines.append(reg("sc%03d" % i, RNG.randint(0, 1000),
                         CATS[i % len(CATS)], RNG.randint(0, 9000)))
    for i in range(200):
        lines.append("UPDATE sc%03d risk=%d" % (i, RNG.randint(0, 1000)))
    for _ in range(100):
        lines.append("FILTER risk%s%d" % (
            RNG.choice([">=", ">", "<=", "<", "="]),
            RNG.choice([100, 400, 600, 800])))
    for i in range(60):
        lines.append("REMOVE sc%03d" % i)
    for _ in range(30):
        lines.append("ROLLBACK %d" % RNG.randint(1, 5))
    for _ in range(30):
        lines.append("LEADERBOARD %d" % RNG.randint(1, 20))
    for _ in range(30):
        lines.append("REPORT sc%03d" % RNG.randint(60, 199))
    lines += ["REPORT", "EXIT"]
    return lines


def case_stress_adversarial_churn():
    lines = []
    live = []
    depth = 0
    seq = 0
    for _ in range(600):
        roll = RNG.random()
        if roll < 0.34 or not live:
            seq += 1
            scan_id = "h%04d" % seq
            live.append(scan_id)
            lines.append(reg(scan_id, RNG.randint(0, 1000),
                             CATS[seq % len(CATS)], RNG.randint(0, 5000)))
            depth += 1
        elif roll < 0.58:
            target = RNG.choice(live)
            lines.append("UPDATE %s risk=%d" % (target, RNG.randint(0, 1000)))
            depth += 1
        elif roll < 0.70:
            target = live.pop(RNG.randrange(len(live)))
            lines.append("REMOVE " + target)
            depth += 1
        elif roll < 0.82 and depth > 0:
            take = RNG.randint(1, min(6, depth))
            lines.append("ROLLBACK %d" % take)
            depth -= take
        elif roll < 0.91:
            lines.append("FILTER risk>=%d" % RNG.choice([0, 300, 600, 900]))
        elif roll < 0.96:
            lines.append("LEADERBOARD %d" % RNG.randint(1, 10))
        else:
            lines.append("REPORT")
    lines += ["REPORT", "REPORT", "LEADERBOARD 10", "EXIT"]
    return lines


BUILDERS = [
    ("01_smoke_basic", "smoke", case_smoke_basic, "basic register, report and filter"),
    ("02_smoke_workflow", "smoke", case_smoke_workflow, "stateful update, rollback and stats"),
    ("03_func_register_update", "functional", case_func_register_update, "register/update branch coverage"),
    ("04_func_filter_predicates", "functional", case_func_filter_predicates, "all filter operators and fields"),
    ("05_func_remove_lookup", "functional", case_func_remove_lookup, "remove, lookup and undo of removal"),
    ("06_func_leaderboard_order", "functional", case_func_leaderboard_order, "threat ties, risk ties, id tie-break"),
    ("07_func_rollback_chain", "functional", case_func_rollback_chain, "nested rollback chains and empty journal"),
    ("08_func_stats_rollup", "functional", case_func_stats_rollup, "mean, median, p90 and category aggregation"),
    ("09_func_status_policy", "functional", case_func_status_policy, "quarantine threshold and cleared terminal state"),
    ("10_func_report_percentile", "functional", case_func_report_percentile, "percentile ranks with duplicate threats"),
    ("11_edge_empty", "boundary", case_edge_empty, "empty session and empty registry queries"),
    ("12_edge_thresholds", "boundary", case_edge_thresholds, "severity and auto-quarantine threshold sweeps"),
    ("13_edge_zero_neg_extremes", "boundary", case_edge_zero_neg_extremes, "zero, maximum and malformed extremes"),
    ("14_edge_single_and_ties", "boundary", case_edge_single_and_ties, "single entity lifecycle and self ties"),
    ("15_cf_early_exits", "control_flow", case_cf_early_exits, "early exit guards and trailing commands"),
    ("16_cf_loop_continue_break", "control_flow", case_cf_loop_continue_break, "blank lines, guards and repeated rollback"),
    ("17_err_syntax_args", "error_handling", case_err_syntax_args, "arity and token syntax errors with recovery"),
    ("18_err_domain_recovery", "error_handling", case_err_domain_recovery, "domain errors followed by valid recovery"),
    ("19_stress_scale", "stress", case_stress_scale, "650 deterministic mixed scale commands"),
    ("20_stress_adversarial_churn", "stress", case_stress_adversarial_churn, "602 churn commands with rollback interleaving"),
]

for case_id, tag, builder, description in BUILDERS:
    timeout = 3000 if tag == "stress" else 2000
    add(case_id, tag, builder(), description, timeout)

manifest = {
    "schema_version": "2.0",
    "task_id": "p076_securescan",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": RECORDS,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(RECORDS))
