import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p310_science_analyzer"


def joined(lines):
    return "\n".join(lines) + "\n"


def build_cases():
    cases = []

    basic = [
        "ADD a1 alpha 10",
        "ADD a2 alpha 20",
        "ADD b1 beta 5",
        "LIST alpha",
        "STATS alpha",
        "REPORT",
        "QUIT",
    ]
    cases.append(("01_smoke_basic", "smoke", basic,
                  "Basic inserts, metric listing, statistics and report."))

    workflow = [
        "ADD x1 temp 7",
        "ADD x2 temp 3",
        "UPDATE x1 9",
        "RANK temp 2",
        "DEL x2",
        "UNDO",
        "STATS temp",
    ]
    cases.append(("02_smoke_workflow", "smoke", workflow,
                  "CRUD workflow with rank and delete undo."))

    crud = [
        "ADD m1 mass 12",
        "ADD m2 mass 8",
        "ADD m3 mass 15",
        "UPDATE m2 99",
        "LIST mass",
        "DEL m1",
        "LIST mass",
        "ADD m1 mass 4",
        "STATS mass",
    ]
    cases.append(("03_func_crud", "functional", crud,
                  "Create, update, delete and reinsert measurements."))

    undo = [
        "ADD u1 ph 7",
        "ADD u2 ph 8",
        "UPDATE u1 3",
        "DEL u2",
        "UNDO",
        "UNDO",
        "LIST ph",
        "UNDO",
        "LIST ph",
        "UNDO",
        "UNDO",
        "STATS ph",
    ]
    cases.append(("04_func_undo_chain", "functional", undo,
                  "Nested undo replay of delete, update and add actions."))

    ties = [
        "ADD t9 rate 50",
        "ADD t1 rate 50",
        "ADD t5 rate 50",
        "ADD t3 rate 10",
        "ADD t7 rate 90",
        "RANK rate 4",
        "RANK rate 0",
        "RANK rate 20",
        "STATS rate",
        "OUTLIERS rate 1",
    ]
    cases.append(("05_func_ranking_ties", "functional", ties,
                  "Tie breaking by identifier and top-k clamping."))

    outliers = [
        "ADD o1 signal 10",
        "ADD o2 signal 11",
        "ADD o3 signal 12",
        "ADD o4 signal 13",
        "ADD o5 signal 95",
        "ADD o6 signal -40",
        "ADD o7 signal 13",
        "STATS signal",
        "OUTLIERS signal 2",
        "OUTLIERS signal 0",
        "OUTLIERS signal 100",
    ]
    cases.append(("06_func_outliers", "functional", outliers,
                  "Median/MAD robust outlier branches and extremes."))

    report = [
        "ADD r1 pressure 40",
        "ADD r2 pressure 60",
        "ADD r3 pressure 80",
        "ADD t1 temperature -5",
        "ADD t2 temperature 5",
        "ADD v1 volume 0",
        "REPORT",
        "STATS pressure",
        "STATS temperature",
        "STATS volume",
        "STATS absent",
    ]
    cases.append(("07_func_report_multi", "functional", report,
                  "Cross-metric summaries including signed and empty data."))

    cross = [
        "ADD c1 alpha 5",
        "ADD c2 beta 5",
        "ADD c3 alpha 9",
        "UPDATE c2 100",
        "RANK beta 1",
        "LIST alpha",
        "DEL c3",
        "UNDO",
        "STATS alpha",
        "UPDATE c3 -7",
        "REPORT",
    ]
    cases.append(("08_func_cross_command", "functional", cross,
                  "Interleaved state transitions across metrics."))

    restore = [
        "ADD q1 energy 1",
        "UPDATE q1 2",
        "UPDATE q1 3",
        "UPDATE q1 4",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST energy",
        "UPDATE q1 100",
        "UNDO",
        "LIST energy",
    ]
    cases.append(("09_func_update_restore", "functional", restore,
                  "Repeated update snapshots and reverse replay."))

    metric_filter = [
        "ADD f1 heat 7",
        "ADD f2 cold 7",
        "ADD f3 heat 8",
        "ADD f4 warm 3",
        "LIST heat",
        "LIST cold",
        "LIST warm",
        "LIST missing",
        "RANK heat 1",
        "OUTLIERS heat 1",
        "REPORT",
    ]
    cases.append(("10_func_metric_filter", "functional", metric_filter,
                  "Exact metric filtering, absent metrics and small ranking."))

    cases.append(("11_edge_empty", "boundary", ["", "   ", "\t", ""],
                  "Empty and whitespace-only input."))

    thresholds = [
        "ADD b1 sensor 0",
        "ADD b2 sensor 100",
        "ADD b3 sensor 50",
        "OUTLIERS sensor 0",
        "OUTLIERS sensor 1",
        "OUTLIERS sensor 2",
        "RANK sensor 3",
        "RANK sensor 2",
        "RANK sensor 4",
        "RANK sensor 0",
        "UPDATE b1 100",
        "UNDO",
        "OUTLIERS sensor 100",
    ]
    cases.append(("12_edge_thresholds", "boundary", thresholds,
                  "Strict inequality and top-k threshold sweeps."))

    extremes = [
        "ADD n1 span -1000000",
        "ADD n2 span 1000000",
        "ADD n3 span 0",
        "ADD n4 span -1",
        "ADD n5 span 1",
        "STATS span",
        "OUTLIERS span 1",
        "UPDATE n3 1000000",
        "STATS span",
        "UNDO",
        "ADD n6 span -999999",
        "STATS span",
    ]
    cases.append(("13_edge_zero_neg_extremes", "boundary", extremes,
                  "Signed extremes, zero median and negative deviations."))

    single = [
        "ADD s1 one 7",
        "STATS one",
        "OUTLIERS one 0",
        "RANK one 0",
        "RANK one 1",
        "ADD s2 two 7",
        "ADD s3 two 7",
        "STATS two",
        "RANK two 2",
        "OUTLIERS two 0",
        "DEL s1",
        "LIST one",
        "UNDO",
        "STATS one",
    ]
    cases.append(("14_edge_single_and_ties", "boundary", single,
                  "Singleton distributions, all-equal ties and empty metrics."))

    early = [
        "ADD e1 early 10",
        "LIST",
        "LIST early extra",
        "STATS early",
        "STATS",
        "RANK early -1",
        "RANK early 0",
        "OUTLIERS early -2",
        "OUTLIERS early 0",
        "UNDO",
        "UNDO",
        "ADD e1 early 10",
        "ADD bad-id early 3",
        "ADD e2 early 3",
        "UNDO",
        "LIST early",
    ]
    cases.append(("15_cf_early_exits", "control_flow", early,
                  "Guard clauses, arity exits and empty-history short circuits."))

    loopcase = [
        "ADD l1 wave 5",
        "ADD l2 wave 4",
        "ADD l3 wave 3",
        "ADD l4 wave 2",
        "ADD l5 wave 1",
        "ADD l6 wave 0",
        "RANK wave 5",
        "RANK wave 3",
        "STATS wave",
        "OUTLIERS wave 1",
        "OUTLIERS wave 2",
        "OUTLIERS wave 5",
        "OUTLIERS wave 20",
        "REPORT",
        "DEL l3",
        "UNDO",
        "REPORT",
    ]
    cases.append(("16_cf_loop_continue_break", "control_flow", loopcase,
                  "Loop-heavy scans, skipped values and alternating branches."))

    syntax = [
        "ADD",
        "ADD only",
        "ADD only metric",
        "ADD only metric 5 extra",
        "UPDATE",
        "UPDATE only",
        "DEL",
        "LIST",
        "RANK wave",
        "OUTLIERS wave",
        "UNDO extra",
        "REPORT extra",
        "FROBNICATE wave 1",
        "QUIT now",
    ]
    cases.append(("17_err_syntax_args", "error_handling", syntax,
                  "Malformed arity and unknown commands."))

    recovery = [
        "ADD 1bad metric 5",
        "ADD ok 1metric 5",
        "ADD ok metric nope",
        "ADD ok metric 1000001",
        "UPDATE absent 7",
        "DEL absent",
        "RANK metric -1",
        "OUTLIERS metric 101",
        "ADD ok metric 5",
        "ADD ok metric 6",
        "UPDATE ok 8",
        "UNDO",
        "DEL ok",
        "UNDO",
        "LIST metric",
        "STATS metric",
        "RANK metric 1",
        "OUTLIERS metric 2",
        "REPORT",
    ]
    cases.append(("18_err_domain_recovery", "error_handling", recovery,
                  "Domain failures followed by successful recovery commands."))

    rng = random.Random(2026)
    identifiers = ["p" + str(i) for i in range(1, 31)]
    metrics = ["mass", "temp", "rate"]
    stress = []
    for i in range(650):
        pick = rng.randrange(100)
        ident = rng.choice(identifiers)
        metric = rng.choice(metrics)
        value = rng.randrange(-100, 101)
        if pick < 38:
            stress.append("ADD " + ident + " " + metric + " " + str(value))
        elif pick < 60:
            stress.append("UPDATE " + ident + " " + str(value))
        elif pick < 72:
            stress.append("DEL " + ident)
        elif pick < 82:
            stress.append("UNDO")
        elif pick < 88:
            stress.append("LIST " + metric)
        elif pick < 92:
            stress.append("STATS " + metric)
        elif pick < 96:
            stress.append("RANK " + metric + " " + str(rng.randrange(0, 8)))
        elif pick < 99:
            stress.append("OUTLIERS " + metric + " " + str(rng.randrange(0, 8)))
        else:
            stress.append("REPORT")
    stress.append("REPORT")
    cases.append(("19_stress_scale", "stress", stress,
                  "Six hundred fifty mixed operations plus a final report."))

    churn = []
    for i in range(500):
        ident = "ch" + str(i % 40)
        metric = metrics[i % 3]
        value = (i * 37) % 201 - 100
        churn.append("ADD " + ident + " " + metric + " " + str(value))
        if i % 5 == 0:
            churn.append("UPDATE " + "ch" + str((i + 7) % 40) + " " + str(-value))
        if i % 7 == 0:
            churn.append("DEL " + "ch" + str((i + 11) % 40))
        if i % 3 == 0:
            churn.append("UNDO")
        if i % 11 == 0:
            churn.append("OUTLIERS " + metric + " 2")
        if i % 13 == 0:
            churn.append("RANK " + metric + " 5")
        if i % 17 == 0:
            churn.append("LIST " + metric)
    churn.extend(["REPORT", "UNDO", "UNDO", "REPORT"])
    cases.append(("20_stress_adversarial_churn", "stress", churn,
                  "Interleaved add/update/delete/undo/query churn."))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case_id, tag, lines, description in cases:
        in_file = "cases/" + case_id + ".in"
        out_file = "cases/" + case_id + ".out"
        (CASES / (case_id + ".in")).write_text(joined(lines), encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    main()
