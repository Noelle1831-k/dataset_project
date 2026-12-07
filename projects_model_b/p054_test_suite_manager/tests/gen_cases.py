"""Generate deterministic protocol cases and the manifest for the suite manager."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(7777)
SUITES = ("core", "api", "ui", "auth", "data", "perf")


def render(lines):
    """Join protocol lines with trailing newlines."""
    return "\n".join(lines) + "\n"


def stress_scale():
    """Five hundred plus commands hitting every stateful path."""
    lines = []
    ids = []
    for index in range(60):
        case_id = "c%03d" % index
        lines.append("CREATE %s %s %d %d"
                     % (case_id, SUITES[index % 6], RNG.randint(1, 5), RNG.randint(0, 5000)))
        ids.append(case_id)
    for index in range(240):
        case_id = ids[RNG.randrange(len(ids))]
        status = ("PASS", "FAIL", "SKIP", "BLOCK", "PENDING")[index % 5]
        lines.append("UPDATE %s %s %d" % (case_id, status, RNG.randint(0, 5000)))
    for index in range(150):
        lines.append("FILTER suite=%s" % SUITES[index % 6])
    for index in range(30):
        lines.append("RUN %s" % SUITES[index % 6])
    for index in range(20):
        lines.append("REPORT")
    for index in range(40):
        lines.append("REMOVE %s" % ids[RNG.randrange(len(ids))])
    for index in range(30):
        lines.append("ROLLBACK %d" % RNG.randint(1, 8))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleaved create/update/remove/rollback/query cycles."""
    lines = []
    ids = []
    for turn in range(30):
        case_id = "x%02d" % turn
        lines.append("CREATE %s churn %d %d" % (case_id, 1 + turn % 5, 10 + turn))
        ids.append(case_id)
        status = "PASS" if turn % 2 == 0 else "FAIL"
        lines.append("UPDATE %s %s %d" % (case_id, status, 10 + turn))
        if turn % 3 == 0 and ids:
            lines.append("REMOVE %s" % ids[RNG.randrange(len(ids))])
        if turn % 4 == 0:
            lines.append("ROLLBACK %d" % RNG.randint(1, 3))
        lines.append("FILTER suite=churn")
        if turn % 5 == 0:
            lines.append("RUN churn")
    for index in range(20):
        lines.append("CREATE dup%d churn 2 %d" % (index, 50 + index))
        lines.append("RUN churn")
        lines.append("REMOVE dup%d" % index)
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def build():
    """Assemble (id, tag, description, lines) tuples for every case."""
    cases = []

    cases.append(("01_smoke_basic", "smoke", "Triple create then run and report", [
        "CREATE alpha core 2 120",
        "CREATE beta core 4 30",
        "CREATE gamma ui 1 200",
        "UPDATE alpha PASS 110",
        "RUN core",
        "REPORT",
        "EXIT",
    ]))

    cases.append(("02_smoke_workflow", "smoke", "Auth workflow with rollback and quit", [
        "CREATE login auth 1 250",
        "CREATE token auth 3 180",
        "UPDATE login PASS 240",
        "UPDATE token FAIL 400",
        "FILTER suite=auth",
        "RUN auth",
        "ROLLBACK 2",
        "REPORT",
        "QUIT",
    ]))

    cases.append(("03_func_create_update", "functional", "Duplicate create and attempt counter", [
        "CREATE a1 api 1 10",
        "CREATE a1 api 1 10",
        "UPDATE a1 PASS 15",
        "UPDATE a1 FAIL 20",
        "UPDATE a1 PASS 25",
        "FILTER priority=1",
        "EXIT",
    ]))

    cases.append(("04_func_remove_reindex", "functional", "Removal prunes and allows recreation", [
        "CREATE r1 regress 2 50",
        "CREATE r2 regress 3 60",
        "REMOVE r1",
        "REMOVE r1",
        "FILTER suite=regress",
        "REMOVE r2",
        "REPORT",
        "CREATE r2 regress 5 70",
        "FILTER suite=regress",
        "EXIT",
    ]))

    cases.append(("05_func_run_order", "functional", "Priority and duration packing with id ties", [
        "CREATE c1 s 2 100",
        "CREATE c2 s 2 100",
        "CREATE c3 s 1 500",
        "CREATE c4 s 2 50",
        "CREATE c5 s 5 0",
        "UPDATE c1 PASS 100",
        "UPDATE c4 SKIP 50",
        "RUN s",
        "EXIT",
    ]))

    cases.append(("06_func_filter_status", "functional", "Suite and status filter combinations", [
        "CREATE p1 s1 1 100",
        "CREATE p2 s1 2 200",
        "CREATE p3 s2 1 300",
        "CREATE p4 s2 4 400",
        "UPDATE p1 PASS 100",
        "UPDATE p2 FAIL 200",
        "UPDATE p3 PASS 300",
        "UPDATE p4 SKIP 400",
        "FILTER status=PASS",
        "FILTER suite=s1 status=PASS",
        "FILTER suite=s2 status=PASS",
        "FILTER suite=s9",
        "EXIT",
    ]))

    cases.append(("07_func_filter_ranges", "functional", "Inclusive duration range scans", [
        "CREATE d0 zero 3 0",
        "CREATE d1 mid 3 100",
        "CREATE d2 mid 3 250",
        "CREATE d3 slow 3 60000",
        "UPDATE d0 BLOCK 0",
        "FILTER min_duration=100 max_duration=250",
        "FILTER min_duration=60000",
        "FILTER max_duration=0",
        "FILTER min_duration=250 max_duration=100",
        "EXIT",
    ]))

    cases.append(("08_func_rollback_chain", "functional", "Repeated rollbacks restore older states", [
        "CREATE k1 chain 1 10",
        "CREATE k2 chain 2 20",
        "CREATE k3 chain 3 30",
        "UPDATE k1 PASS 11",
        "UPDATE k2 FAIL 21",
        "REMOVE k3",
        "ROLLBACK 3",
        "REPORT",
        "FILTER suite=chain",
        "ROLLBACK 2",
        "REPORT",
        "ROLLBACK 1",
        "FILTER suite=chain",
        "EXIT",
    ]))

    cases.append(("09_func_report_ranking", "functional", "Six suites and top five ranking", [
        "CREATE a1 alpha 1 100",
        "CREATE a2 alpha 2 100",
        "CREATE b1 beta 3 100",
        "CREATE b2 beta 4 100",
        "CREATE g1 gamma 1 100",
        "CREATE g2 gamma 1 100",
        "CREATE d1 delta 5 100",
        "CREATE e1 echo 2 100",
        "CREATE z1 zeta 2 100",
        "UPDATE a1 PASS 100",
        "UPDATE a2 PASS 100",
        "UPDATE g1 PASS 100",
        "UPDATE g2 PASS 100",
        "UPDATE b2 SKIP 100",
        "UPDATE d1 BLOCK 100",
        "UPDATE e1 PASS 100",
        "UPDATE z1 SKIP 100",
        "REPORT",
        "EXIT",
    ]))

    cases.append(("10_func_cross_state", "functional", "Mixed state transitions across commands", [
        "CREATE q1 mix 1 10",
        "CREATE q2 mix 1 10",
        "CREATE q3 other 2 20",
        "UPDATE q1 PASS 12",
        "UPDATE q2 PASS 14",
        "RUN mix",
        "REMOVE q3",
        "FILTER suite=other",
        "ROLLBACK 2",
        "FILTER status=PASS",
        "ROLLBACK 3",
        "UPDATE q1 SKIP 9",
        "REPORT",
        "EXIT",
    ]))

    cases.append(("11_edge_empty", "boundary", "Empty input, empty registry, exit stops input", [
        "",
        "   ",
        "REPORT",
        "\t",
        "FILTER",
        "RUN ghost",
        "UPDATE nobody PASS 10",
        "",
        "EXIT",
        "CREATE late late 1 10",
        "REPORT",
    ]))

    cases.append(("12_edge_thresholds", "boundary", "Exact priority, duration and status boundaries", [
        "CREATE t1 band 1 0",
        "CREATE t2 band 5 60000",
        "CREATE t3 band 0 10",
        "CREATE t4 band 6 10",
        "CREATE t5 band 1 60001",
        "UPDATE t1 PASS 0",
        "UPDATE t2 BLOCK 60000",
        "UPDATE t3 SKIP 60000",
        "UPDATE t4 SKIP 60000",
        "UPDATE t5 SKIP 60000",
        "FILTER min_duration=0",
        "FILTER max_duration=60000",
        "FILTER priority=1",
        "RUN band",
        "EXIT",
    ]))

    cases.append(("13_edge_zero_neg_extremes", "boundary", "Negative, zero padded and huge numeric tokens", [
        "CREATE n1 neg 1 0",
        "CREATE n2 neg 2 -5",
        "CREATE n3 neg 3 +000",
        "CREATE n4 neg 4 1e3",
        "CREATE n5 neg 5 999999999999999999999",
        "UPDATE n1 PASS 000",
        "UPDATE n1 PASS +0",
        "FILTER min_duration=0 max_duration=0",
        "REPORT",
        "EXIT",
    ]))

    cases.append(("14_edge_single_and_ties", "boundary", "Single case plus identical sort tuples", [
        "CREATE solo solo 3 30",
        "UPDATE solo PASS 30",
        "RUN solo",
        "FILTER priority=3",
        "CREATE u1 tie 2 40",
        "CREATE u2 tie 2 40",
        "CREATE u3 tie 2 40",
        "UPDATE u2 PASS 40",
        "UPDATE u3 SKIP 40",
        "RUN tie",
        "ROLLBACK 1",
        "RUN tie",
        "EXIT",
    ]))

    cases.append(("15_cf_early_exits", "control_flow", "Exit short-circuits all trailing commands", [
        "CREATE e1 flow 1 5",
        "UPDATE e1 PASS 5",
        "ROLLBACK 1",
        "EXIT",
        "CREATE e2 flow 2 6",
        "REPORT",
    ]))

    cases.append(("16_cf_loop_continue_break", "control_flow", "Blank lines skipped and errors do not stop the loop", [
        "",
        "CREATE ctl a 1 10",
        "",
        "BADCMD",
        "   ",
        "CREATE ctl b 2 20",
        "UPDATE ctl NOPE 5",
        "FILTER suite=none",
        "\t\t",
        "FILTER suite=ctl",
        "RUN a",
        "REPORT",
    ]))

    cases.append(("17_err_syntax_args", "error_handling", "Syntax and arity errors with recovery", [
        "CREATE",
        "CREATE only",
        "CREATE only one 2",
        "UPDATE",
        "UPDATE x PASS",
        "REMOVE",
        "ROLLBACK",
        "RUN",
        "FILTER =",
        "FILTER suite",
        "FILTER suite=a suit=b",
        "REPORT extra",
        "LIST",
        "create ok api 1 10",
        "FILTER suite=api",
        "EXIT",
    ]))

    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "ROLLBACK 1",
        "CREATE r1 dom 1 10",
        "CREATE r1 dom 1 10",
        "UPDATE ghost PASS 10",
        "REMOVE ghost",
        "ROLLBACK 65",
        "ROLLBACK 3",
        "FILTER bogus=1",
        "UPDATE r1 BOGUS 10",
        "CREATE r2 dom 2 20",
        "UPDATE r2 PASS 22",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ]))

    cases.append(("19_stress_scale", "stress", "Deterministic 570 command scale run", stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", "Interleaved churn with rollbacks", stress_churn()))
    return cases


def main():
    """Write every .in file and the manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in build():
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(render(lines))
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p054_test_suite_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
