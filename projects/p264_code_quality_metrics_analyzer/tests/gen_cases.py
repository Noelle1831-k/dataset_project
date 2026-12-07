"""Deterministic generator for the 22-case semantic-preservation suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p264_code_quality_metrics_analyzer"
RNG = random.Random(2026)


def rec(ident, name, loc, cx, dup, cov, style):
    return "ADD %s %s %d %d %d %d %d" % (ident, name, loc, cx, dup, cov, style)


def build_cases():
    cases = []

    cases.append(("01_smoke_basic", "smoke", "Add three modules, inspect one and list all.", [
        rec("core", "engine", 800, 12, 1500, 8800, 3),
        rec("ui", "render", 500, 8, 900, 9200, 2),
        "SHOW core",
        "LIST 0",
        "RANK 1",
        "QUIT",
    ]))

    cases.append(("02_smoke_workflow", "smoke", "Full add-update-stats-report-undo cycle.", [
        rec("alpha", "alpha", 1200, 18, 2500, 8200, 4),
        rec("beta", "beta", 900, 32, 6000, 4500, 18),
        "UPDATE beta cov 9000",
        "STATS cov",
        "REPORT",
        "RECOMMEND beta",
        "UNDO",
        "SHOW beta",
        "RANK 2",
        "QUIT",
    ]))

    cases.append(("03_func_add_show_delete", "functional", "CRUD lifecycle with delete and re-add.", [
        rec("mod_a", "parser", 300, 5, 200, 9700, 1),
        rec("mod_b", "lexer", 450, 9, 800, 8900, 3),
        rec("mod_c", "emitter", 700, 22, 4100, 6200, 9),
        "SHOW mod_a",
        "SHOW mod_c",
        "DEL mod_b",
        "SHOW mod_b",
        "LIST 0",
        rec("mod_b", "lexer", 460, 10, 700, 9000, 3),
        "RANK 3",
        "DEL mod_b",
        "DEL mod_b",
        "QUIT",
    ]))

    cases.append(("04_func_update_fields", "functional", "Every update alias mutates score deterministically.", [
        rec("svc", "service", 1000, 25, 5000, 5000, 20),
        "UPDATE svc lines 2400",
        "UPDATE svc complexity 10",
        "UPDATE svc duplication 1200",
        "UPDATE svc coverage 9900",
        "UPDATE svc violations 0",
        "SHOW svc",
        "UPDATE svc loc 2400",
        "UPDATE svc cx 12",
        "UPDATE svc dup 900",
        "UPDATE svc cov 9800",
        "UPDATE svc style 2",
        "SHOW svc",
        "STATS loc",
        "STATS cx",
        "STATS style",
        "QUIT",
    ]))

    cases.append(("05_func_list_threshold_limit", "functional", "Threshold filtering and limit truncation.", [
        rec("s1", "one", 100, 2, 100, 9900, 0),
        rec("s2", "two", 200, 10, 1000, 9000, 2),
        rec("s3", "three", 300, 20, 2000, 8000, 5),
        rec("s4", "four", 400, 40, 5000, 5000, 15),
        rec("s5", "five", 500, 80, 9000, 1000, 40),
        "LIST 0",
        "LIST 8000",
        "LIST 8000 2",
        "LIST 9500",
        "LIST 10000",
        "LIST 0 1",
        "LIST 10000 0",
        "LIST 0 300",
        "QUIT",
    ]))

    cases.append(("06_func_rank_tiebreak", "functional", "Equal-metric modules break ties by ascending id.", [
        rec("zeta", "tie", 500, 10, 1000, 9000, 2),
        rec("alpha", "tie", 500, 10, 1000, 9000, 2),
        rec("mike", "tie", 500, 10, 1000, 9000, 2),
        rec("bravo", "low", 100, 90, 8000, 3000, 30),
        "RANK 4",
        "RANK 99",
        "RANK 1",
        "LIST 9250",
        "QUIT",
    ]))

    cases.append(("07_func_stats_fields", "functional", "Aggregates across all six numeric fields.", [
        rec("n1", "a", 120, 3, 0, 10000, 0),
        rec("n2", "b", 240, 15, 1500, 7000, 6),
        rec("n3", "c", 360, 44, 3300, 4800, 19),
        rec("n4", "d", 480, 7, 900, 6100, 2),
        rec("n5", "e", 600, 21, 7000, 3000, 33),
        "STATS loc",
        "STATS cx",
        "STATS dup",
        "STATS coverage",
        "STATS style",
        "STATS score",
        "DEL n5",
        "STATS loc",
        "STATS score",
        "QUIT",
    ]))

    cases.append(("08_func_scan_ranges", "functional", "Inclusive range scans per field and bound errors.", [
        rec("r1", "a", 50, 5, 0, 10000, 0),
        rec("r2", "b", 150, 25, 4000, 6000, 10),
        rec("r3", "c", 250, 45, 8000, 2000, 25),
        "SCAN cx 5 25",
        "SCAN dup 4000 8000",
        "SCAN coverage 6000 10000",
        "SCAN score 0 10000",
        "SCAN style 10 10",
        "SCAN cx 30 20",
        "SCAN cx 0 10001",
        "SCAN bogus 0 100",
        "SCAN score 9000 10000",
        "QUIT",
    ]))

    cases.append(("09_func_recommend_gains", "functional", "Remediation priorities from composite deltas.", [
        rec("bad", "legacy", 4000, 60, 7000, 2000, 40),
        rec("mid", "bridge", 1200, 18, 2500, 6500, 8),
        rec("clean", "gem", 300, 4, 100, 9900, 0),
        "RECOMMEND bad",
        "RECOMMEND mid",
        "RECOMMEND clean",
        "RECOMMEND ghost",
        "QUIT",
    ]))

    cases.append(("10_func_undo_chain", "functional", "Three nested mutations replay in reverse order.", [
        rec("u1", "a", 100, 4, 100, 9000, 1),
        rec("u2", "b", 200, 8, 800, 8000, 2),
        "UPDATE u1 coverage 4000",
        "DEL u2",
        "UPDATE u2 cx 50",
        "UNDO",
        "UNDO",
        "SHOW u2",
        "SHOW u1",
        "UNDO",
        "SHOW u1",
        "UNDO",
        "UNDO",
        "QUIT",
    ]))

    cases.append(("11_edge_empty", "boundary", "Whitespace-only input terminates cleanly.", [
        "   ",
        "\t\t",
        "",
        "   \t   ",
    ]))

    cases.append(("12_edge_thresholds", "boundary", "Exact grade and flag threshold sweeps.", [
        rec("g8500", "a", 10, 1, 0, 4100, 0),
        rec("g8499", "a", 10, 1, 0, 4099, 0),
        rec("g7000", "a", 10, 20, 0, 0, 0),
        rec("g6999", "a", 10, 20, 1, 0, 0),
        rec("g5500", "a", 10, 100, 0, 2000, 0),
        rec("g5499", "a", 10, 100, 0, 1999, 0),
        rec("g4000", "a", 10, 100, 4000, 0, 0),
        rec("g3999", "a", 10, 100, 4001, 0, 0),
        rec("f_cx20", "a", 10, 20, 0, 10000, 0),
        rec("f_cx21", "a", 10, 21, 0, 10000, 0),
        rec("f_dup3000", "a", 10, 5, 3000, 10000, 0),
        rec("f_dup3001", "a", 10, 5, 3001, 10000, 0),
        rec("f_cov5999", "a", 10, 5, 0, 5999, 0),
        rec("f_cov6000", "a", 10, 5, 0, 6000, 0),
        rec("f_style12", "a", 10, 5, 0, 10000, 12),
        rec("f_style13", "a", 10, 5, 0, 10000, 13),
        "SHOW g8500",
        "SHOW g8499",
        "SHOW g6999",
        "SHOW g5500",
        "SHOW g5499",
        "SHOW g3999",
        "SHOW f_cx21",
        "SHOW f_dup3001",
        "SHOW f_cov5999",
        "SHOW f_style13",
        "REPORT",
        "QUIT",
    ]))

    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero floors, maxima, signs and overflow rejection.", [
        rec("zero", "z", 1, 1, 0, 0, 0),
        rec("maxv", "m", 100000, 1000, 10000, 10000, 1000),
        "ADD nloc n 0 5 0 10000 0",
        "ADD negd n 100 5 -1 10000 0",
        "ADD bigd n 100 5 10001 10000 0",
        "ADD huge n 99999999999999 5 0 10000 0",
        "ADD plus p +50 5 0 10000 0",
        "ADD plusloc p 100 +500 0 10000 0",
        "SHOW zero",
        "SHOW maxv",
        "STATS loc",
        "STATS dup",
        "RANK 2",
        "QUIT",
    ]))

    cases.append(("14_edge_single_and_ties", "boundary", "One record, then duplicate metrics tied by id.", [
        rec("solo", "only", 700, 13, 2200, 8800, 5),
        "LIST 0",
        "RANK 1",
        "STATS score",
        "STATS cx",
        rec("dup_one", "twin", 700, 13, 2200, 8800, 5),
        rec("dup_two", "twin", 700, 13, 2200, 8800, 5),
        "RANK 3",
        "LIST 0",
        "STATS score",
        "QUIT",
    ]))

    cases.append(("15_cf_early_exits", "control_flow", "QUIT short-circuits the stream, blanks ignored.", [
        "",
        rec("keep", "k", 10, 2, 0, 10000, 0),
        "   ",
        "SHOW keep",
        "QUIT now please",
        rec("never", "n", 10, 2, 0, 10000, 0),
        "LIST 0",
    ]))

    cases.append(("16_cf_loop_continue_break", "control_flow", "Mixed case verbs, aliases and invalid noise.", [
        "add c1 alpha 100 3 0 10000 0",
        "ADD c2 beta 200 9 900 8000 4",
        "bogus line here",
        "Show c1",
        "show c2",
        "REMOVE c2",
        "show c2",
        "add c2 beta 200 9 900 8000 4",
        "list 0",
        "  ",
        "Update c2 cov 9500",
        "update c2 bogus 5",
        "STATS cov",
        "undo",
        "stats coverage",
        "rank 3",
        "recommend c1",
        "quit",
    ]))

    cases.append(("17_err_syntax_args", "error_handling", "Malformed verbs and arities never abort the loop.", [
        "NOPE arg",
        "ADD only_three fields here",
        "ADD",
        "SHOW",
        "SHOW a b",
        "UPDATE u1 cov",
        "UPDATE u1 cov 100 extra",
        "DEL",
        "DEL a b",
        "UNDO extra",
        "REPORT extra",
        "SCAN cx 0",
        "SCAN cx 0 10 extra",
        "RANK",
        "LIST",
        rec("ok", "ok", 10, 2, 0, 10000, 0),
        "SHOW ok",
        "QUIT",
    ]))

    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery traffic.", [
        "ADD bad$id n 10 2 0 10000 0",
        "ADD good n 10 2 0 10000 0",
        "ADD good n 10 2 0 10000 0",
        "ADD x bad$name 10 2 0 10000 0",
        "UPDATE ghost cov 5000",
        "UPDATE good nope 5000",
        "UPDATE good cov 20000",
        "DEL ghost",
        "RECOMMEND ghost",
        "SHOW ghost",
        "UNDO",
        "ADD good2 n 20 4 100 9000 1",
        "UPDATE good cov 5000",
        "LIST 0",
        "STATS cov",
        "UNDO",
        "UNDO",
        "LIST 0",
        "QUIT",
    ]))

    churn = []
    for step in range(120):
        key = "churn%d" % (step % 17)
        action = step % 6
        if action == 0:
            churn.append(rec(key, "m%d" % (step % 17), 100 + step, 3 + step % 40,
                             200 * (step % 9), 10000 - 40 * (step % 25), step % 14))
        elif action == 1:
            churn.append("UPDATE %s cov %d" % (key, 1000 + (step * 37) % 9000))
        elif action == 2:
            churn.append("DEL %s" % key)
        elif action == 3:
            churn.append("UNDO")
        elif action == 4:
            churn.append("LIST %d 4" % ((step * 211) % 10000))
        else:
            churn.append("RANK 3")
    churn.append("REPORT")
    churn.append("QUIT")
    cases.append(("20_stress_adversarial_churn", "stress", "120-step add/update/del/undo/query churn.", churn))

    scale = []
    live = []
    for i in range(160):
        ident = "m%03d" % i
        live.append(ident)
        scale.append(rec(ident, "mod%03d" % i, RNG.randint(20, 5000), RNG.randint(1, 120),
                         RNG.randint(0, 10000), RNG.randint(0, 10000), RNG.randint(0, 40)))
    for i in range(120):
        ident = live[RNG.randrange(len(live))]
        field = RNG.choice(["loc", "cx", "dup", "cov", "style"])
        value = RNG.randint(1, 8000)
        scale.append("UPDATE %s %s %d" % (ident, field, value))
    for i in range(60):
        verb = RNG.choice(["LIST", "RANK", "STATS", "SCAN", "RECOMMEND", "REPORT"])
        if verb == "LIST":
            scale.append("LIST %d %d" % (RNG.randint(0, 9000), RNG.randint(1, 20)))
        elif verb == "RANK":
            scale.append("RANK %d" % RNG.randint(1, 15))
        elif verb == "STATS":
            scale.append("STATS %s" % RNG.choice(["loc", "cx", "dup", "cov", "style", "score"]))
        elif verb == "SCAN":
            low = RNG.randint(0, 6000)
            scale.append("SCAN %s %d %d" % (RNG.choice(["cx", "dup", "cov", "score"]), low, low + RNG.randint(0, 4000)))
        elif verb == "RECOMMEND":
            scale.append("RECOMMEND %s" % live[RNG.randrange(len(live))])
        else:
            scale.append("REPORT")
    for i in range(40):
        scale.append("DEL %s" % live[RNG.randrange(len(live))])
    for i in range(20):
        scale.append("UNDO")
    scale.append("REPORT")
    scale.append("QUIT")
    cases.append(("19_stress_scale", "stress", "Deterministic 500+ command mixed workload.", scale))

    overflow = [rec("cap%03d" % i, "cap", 100, 5, 0, 10000, 0) for i in range(256)]
    overflow.append(rec("over", "one", 100, 5, 0, 10000, 0))
    overflow.append(rec("cap000", "dup", 100, 5, 0, 10000, 0))
    overflow.append("DEL cap000")
    overflow.append(rec("over", "one", 100, 5, 0, 10000, 0))
    overflow.append("STATS loc")
    overflow.append("QUIT")
    cases.append(("21_edge_capacity_overflow", "boundary", "256-module ceiling, overflow and slot reuse.", overflow))

    cross = [
        rec("x1", "a", 800, 14, 2600, 7600, 7),
        rec("x2", "b", 640, 9, 1100, 8300, 3),
        "STATS score",
        "SCAN score 0 10000",
        "UPDATE x1 cov 9800",
        "STATS score",
        "SCAN coverage 9000 10000",
        "LIST 8000",
        "RANK 2",
        "DEL x2",
        "STATS score",
        "UNDO",
        "STATS score",
        "LIST 8000",
        "REPORT",
        "QUIT",
    ]
    cases.append(("22_func_cross_command_state", "functional", "Mutations observed through every read command.", cross))

    cases.sort(key=lambda entry: entry[0])
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for case_id, tag, desc, lines in build_cases():
        body = "\n".join(lines)
        with open(os.path.join(CASES, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write(body + "\n")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
