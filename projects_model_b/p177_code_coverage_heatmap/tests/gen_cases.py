"""Deterministic case generator for the coverage heatmap protocol."""
import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
MANIFEST = ROOT / "manifest.json"


def add_case(cases, case_id, tag, body, description):
    """Register one case body; a trailing newline is always present."""
    cases.append((case_id, tag, body.strip("\n") + "\n", description))


def stress_scale():
    """Build a 680-command deterministic register/update/query workload."""
    rng = random.Random(SEED)
    ids = ["f%03d" % number for number in range(1, 81)]
    commands = []
    for number in range(60):
        total = rng.randint(20, 5000)
        covered = rng.randint(0, total)
        commands.append(
            "REGISTER %s ./src/module_%03d.py %d %d" % (ids[number], number, total, covered)
        )
    for step in range(610):
        choice = rng.randrange(10)
        file_id = ids[rng.randrange(len(ids))]
        total = rng.randint(20, 5000)
        covered = rng.randint(0, total)
        if choice < 2:
            commands.append("REGISTER %s ./src/%s.py %d %d" % (file_id, file_id, total, covered))
        elif choice < 5:
            commands.append("UPDATE %s %d %d" % (file_id, total, covered))
        elif choice == 5:
            commands.append("REMOVE %s" % file_id)
        elif choice == 6:
            commands.append("ROLLBACK %d" % rng.randint(1, 3))
        elif choice < 8:
            lower = rng.randint(0, 7000)
            commands.append("FILTER %d %d" % (lower, lower + rng.randint(0, 3000)))
        elif choice == 8:
            commands.append("LEADERBOARD %d" % rng.randint(1, 12))
        else:
            commands.append("REPORT")
    commands.extend(["FILTER 0 10000", "LEADERBOARD 15", "REPORT", "EXIT"])
    return "\n".join(commands)


def stress_churn():
    """Build 550 interleaved create/update/remove/rollback/query cycles."""
    commands = []
    for cycle in range(50):
        first = "c%02d_a" % cycle
        second = "c%02d_b" % cycle
        base = 700 + cycle * 11
        commands.extend(
            [
                "REGISTER %s ./churn/%s.py 1000 %d" % (first, first, base % 1001),
                "UPDATE %s 1000 %d" % (first, (base + 250) % 1001),
                "REGISTER %s ./churn/%s.py 800 %d" % (second, second, (base + 100) % 801),
                "REMOVE %s" % second,
                "FILTER %d %d" % (base % 9000, base % 9000 + 1000),
                "LEADERBOARD 5",
                "ROLLBACK 2",
                "UPDATE %s 1200 %d" % (first, base % 1201),
                "REMOVE %s" % first,
                "ROLLBACK 1",
                "REPORT" if cycle % 4 == 0 else "LEADERBOARD 3",
            ]
        )
    commands.extend(["FILTER 0 10000", "REPORT", "ROLLBACK 4", "QUIT"])
    return "\n".join(commands)


def build_cases():
    """Return all twenty case tuples in manifest order."""
    cases = []
    add_case(cases, "01_smoke_basic", "smoke", """
REGISTER auth ./src/auth.py 120 96
REGISTER api ./src/api.py 200 80
REPORT
LEADERBOARD 2
FILTER 5000 10000
EXIT
""", "Two registrations followed by report, ranking, and filter.")
    add_case(cases, "02_smoke_workflow", "smoke", """
REGISTER core core.c 500 250
UPDATE core 500 400
REMOVE core
ROLLBACK 1
ROLLBACK 1
REPORT
FILTER 0 10000
QUIT
""", "Mutation chain unwinds cleanly through two rollbacks.")
    add_case(cases, "03_func_heat_bands", "functional", """
REGISTER dead ./lib/dead.py 400 0
REGISTER weak ./lib/weak.py 200 80
REGISTER mid ./lib/mid.py 100 60
REGISTER strong ./lib/strong.py 50 47
REPORT
FILTER 0 4999
FILTER 5000 6999
FILTER 7000 8499
FILTER 8500 10000
""" , "Every heat band and each disjoint filter window.")
    add_case(cases, "04_func_update_alert", "functional", """
REGISTER core ./core.c 100 80
UPDATE core 100 40
UPDATE core 100 70
UPDATE core 100 100
REPORT
""" , "Update crosses critical, low, mode, and full bands.")
    add_case(cases, "05_func_remove_lookup", "functional", """
REGISTER temp ./tmp.py 10 5
REGISTER temp ./other.py 20 10
REMOVE temp
REMOVE temp
FILTER 0 10000
LEADERBOARD 1
""" , "Duplicate register, lookup miss, removal, then empty ranking.")
    add_case(cases, "06_func_filter_order", "functional", """
REGISTER alpha ./z.py 100 50
REGISTER beta ./a.py 100 50
REGISTER gamma ./m.py 100 50
REGISTER high ./high.py 100 90
FILTER 5000 5000
FILTER 0 10000
""" , "Equal coverage sorts by path and id deterministically.")
    add_case(cases, "07_func_leaderboard_ties", "functional", """
REGISTER alpha ./z.py 100 10
REGISTER beta ./a.py 100 10
REGISTER gamma ./m.py 100 10
REGISTER worse ./first.py 100 1
LEADERBOARD 10
LEADERBOARD 2
""" , "Top-K ranking exercises all tie-break keys and truncation.")
    add_case(cases, "08_func_rollback_chain", "functional", """
REGISTER a ./a.py 100 30
REGISTER b ./b.py 100 60
UPDATE a 200 150
REMOVE b
ROLLBACK 2
REPORT
ROLLBACK 1
LEADERBOARD 2
""" , "Multi-step undo restores update and removal snapshots.")
    add_case(cases, "09_func_report_stats", "functional", """
REGISTER one ./one.py 100 10
REGISTER two ./two.py 200 60
REGISTER three ./three.py 300 150
REGISTER four ./four.py 400 280
REGISTER five ./five.py 500 450
REPORT
""" , "Weighted coverage plus integer mean median and p90 statistics.")
    add_case(cases, "10_func_cross_command", "functional", """
register zeta ./z.py 80 20
REGISTER alpha ./a.py 80 64
UPDATE zeta 160 80
FILTER 4000 5000
LEADERBOARD 1
ROLLBACK 1
REMOVE alpha
ROLLBACK 1
REPORT
""" , "Cross-command state with mixed command case.")
    add_case(cases, "11_edge_empty", "boundary", """

REPORT
FILTER 0 10000
LEADERBOARD 1
ROLLBACK
ROLLBACK 2
REMOVE ghost
EXIT
""" , "Blank lines, empty repository queries, and empty rollback.")
    add_case(cases, "12_edge_thresholds", "boundary", """
REGISTER c4999 ./x.py 10000 4999
REGISTER c5000 ./x.py 10000 5000
REGISTER c6999 ./x.py 10000 6999
REGISTER c7000 ./x.py 10000 7000
REGISTER c8499 ./x.py 10000 8499
REGISTER c8500 ./x.py 10000 8500
REGISTER full ./x.py 10000 10000
FILTER 4999 4999
FILTER 5000 7000
FILTER 5001 5000
""" , "Exact less-than boundaries for all heat bands.")
    add_case(cases, "13_edge_zero_neg_extremes", "boundary", """
REGISTER zero ./zero.py 1 0
REGISTER full ./huge.py 1000000 1000000
REGISTER almost ./huge.py 1000000 999999
REGISTER bad ./bad.py 0 0
REGISTER bad2 ./bad.py 100 101
UPDATE zero 100 -1
UPDATE zero 1000001 1
REPORT
""" , "Zero coverage, maximum totals, and rejected extremes.")
    add_case(cases, "14_edge_single_and_ties", "boundary", """
REGISTER solo ./solo.py 7 3
LEADERBOARD 1
LEADERBOARD 999
FILTER 4285 4285
UPDATE solo 7 3
REMOVE solo
ROLLBACK 1
REPORT
""" , "Single-record repository, oversize K, and exact match.")
    add_case(cases, "15_cf_early_exits", "control_flow", """
REGISTER a ./a.py 10 10
FILTER 0 10000
EXIT now
REGISTER b ./b.py 20 0
REPORT
QUIT
""" , "Malformed exit is rejected before the real early exit.")
    add_case(cases, "16_cf_loop_continue_break", "control_flow", """
REGISTER a ./a.py 10 4

bogus
filter 0 10000
INSPECT a
REGISTER b ./b.py 20 18
LEADERBOARD 2
REPORT
QUIT
""" , "Blank lines continue, unknown commands recover, quit breaks the loop.")
    add_case(cases, "17_err_syntax_args", "error_handling", """
REGISTER onlyid
REGISTER id path
REGISTER id path 10
REGISTER id path 10 5 extra
REGISTER bad!id ./x.py 10 5
REGISTER ok bad@path 10 5
REGISTER ok ./x.py ten 5
UPDATE
UPDATE id 10
UPDATE id ten 2
REMOVE
REMOVE one two
FILTER
FILTER 0
FILTER a b
LEADERBOARD
LEADERBOARD 0
LEADERBOARD 1001
REPORT extra
REGISTER good ./good.py 10 5
""" , "Every arity, lexical, numeric, and range error class.")
    add_case(cases, "18_err_domain_recovery", "error_handling", """
REGISTER dup ./d.py 10 5
REGISTER dup ./d.py 20 6
UPDATE missing 10 5
REMOVE missing
ROLLBACK
ROLLBACK 3
FILTER 9000 8000
UPDATE dup 1000 400
ROLLBACK 99
REMOVE dup
ROLLBACK 1
REPORT
""" , "Domain failures leave state and journal intact for recovery.")
    add_case(cases, "19_stress_scale", "stress", stress_scale(), "Six hundred eighty deterministic mixed operations.")
    add_case(cases, "20_stress_adversarial_churn", "stress", stress_churn(), "Fifty churn cycles with interleaved undo and queries.")
    return cases


def main():
    """Write all input files and the schema-v2 manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    entries = []
    for case_id, tag, body, description in cases:
        path = CASES_DIR / (case_id + ".in")
        path.write_text(body, encoding="utf-8")
        entries.append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": "cases/" + case_id + ".in",
                "out_file": "cases/" + case_id + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p177_code_coverage_heatmap",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases with seed %d" % (len(entries), SEED))


if __name__ == "__main__":
    main()
