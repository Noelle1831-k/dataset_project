"""Generate the deterministic Model-B coverage analyzer case suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES_LIST = []


def add_case(case_id, tag, lines, description):
    """Write one normalized input file and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    CASES_LIST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add_case(
    "01_smoke_basic",
    "smoke",
    [
        "REGISTER auth src/auth.c 120 96 9000",
        "REGISTER api src/api.c 80 40 7000",
        "",
        "INSPECT auth",
        "INSPECT api",
        "REPORT",
        "EXIT",
    ],
    "Two registrations, inspection and a basic aggregate report.",
)

add_case(
    "02_smoke_workflow",
    "smoke",
    [
        "REGISTER core src/core.c 200 150 8500",
        "REGISTER util src/util.c 40 40 10000",
        "UPDATE core 200 180 9000",
        "FILTER status=PASS",
        "LEADERBOARD 5",
        "REPORT",
        "ROLLBACK 2",
        "INSPECT core",
        "QUIT",
    ],
    "Register-update-filter-rank-report-rollback workflow.",
)

add_case(
    "03_func_register_inspect",
    "functional",
    [
        "REGISTER zeta src/z.c 7 5 7000",
        "REGISTER alpha src/a.c 9 9 9000",
        "REGISTER Mid_2 lib/m.c 13 0 5000",
        "INSPECT zeta",
        "INSPECT alpha",
        "INSPECT Mid_2",
        "LEADERBOARD 3",
        "EXIT",
    ],
    "Register and inspect mixed identifiers with canonical ordering.",
)

add_case(
    "04_func_update_threshold",
    "functional",
    [
        "REGISTER svc src/svc.c 64 32 6000",
        "UPDATE svc 64 48",
        "UPDATE svc 64 48 7500",
        "INSPECT svc",
        "REGISTER parser src/p.c 25 20 8000",
        "UPDATE parser 30 21 9000",
        "INSPECT parser",
        "EXIT",
    ],
    "Updates preserve paths and support optional threshold replacement.",
)

add_case(
    "05_func_remove_missing",
    "functional",
    [
        "REGISTER keep src/k.c 10 8 8000",
        "REGISTER drop src/d.c 20 5 6000",
        "REMOVE drop",
        "INSPECT drop",
        "FILTER",
        "REPORT",
        "EXIT",
    ],
    "Removal, subsequent missing inspect and post-removal reports.",
)

add_case(
    "06_func_filter_bands",
    "functional",
    [
        "REGISTER a1 a1.c 100 91 9000",
        "REGISTER b2 b2.c 100 82 9000",
        "REGISTER c3 c3.c 100 73 8000",
        "REGISTER d4 d4.c 100 50 8000",
        "REGISTER e5 e5.c 100 0 1000",
        "FILTER min=8000",
        "FILTER max=7999",
        "FILTER min=5000 max=9000 status=WARN",
        "FILTER status=PASS",
        "EXIT",
    ],
    "Inclusive range predicates and status intersections.",
)

add_case(
    "07_func_leaderboard_ties",
    "functional",
    [
        "REGISTER ccc src/c.c 2 1 5000",
        "REGISTER aaa src/a.c 2 1 5000",
        "REGISTER bbb src/b.c 2 1 5000",
        "REGISTER ddd src/d.c 4 3 7000",
        "REGISTER eee src/e.c 10 1 2000",
        "LEADERBOARD 3",
        "LEADERBOARD 10",
        "LEADERBOARD 1",
        "EXIT",
    ],
    "Leaderboard order and lexicographic tie-breaking.",
)

add_case(
    "08_func_report_metrics",
    "functional",
    [
        "REGISTER m1 src/m1.c 10 10 9000",
        "REGISTER m2 src/m2.c 10 8 8000",
        "REGISTER m3 src/m3.c 10 5 6000",
        "REGISTER m4 src/m4.c 10 1 2000",
        "REGISTER m5 src/m5.c 10 0 1000",
        "REPORT",
        "UPDATE m5 10 10 10000",
        "REPORT",
        "EXIT",
    ],
    "Median, p90, weighted total and best/worst rollups.",
)

add_case(
    "09_func_rollback_chain",
    "functional",
    [
        "REGISTER r1 r1.c 10 5 5000",
        "REGISTER r2 r2.c 10 6 6000",
        "REGISTER r3 r3.c 10 7 7000",
        "ROLLBACK 1",
        "INSPECT r3",
        "ROLLBACK 1",
        "INSPECT r2",
        "FILTER",
        "ROLLBACK 3",
        "REPORT",
        "EXIT",
    ],
    "Nested rollback replay with history exhaustion and recovery.",
)

add_case(
    "10_func_cross_command",
    "functional",
    [
        "REGISTER alpha alpha.c 100 70 7000",
        "REGISTER beta beta.c 200 150 7000",
        "UPDATE alpha 100 90 8000",
        "FILTER min=7000 max=8000",
        "LEADERBOARD 2",
        "REMOVE beta",
        "REPORT",
        "ROLLBACK 2",
        "INSPECT beta",
        "LEADERBOARD 2",
        "EXIT",
    ],
    "Cross-command state transitions and rollback restore.",
)

add_case(
    "11_edge_empty",
    "boundary",
    ["", "FILTER", "LEADERBOARD", "LEADERBOARD 2", "REPORT", "INSPECT ghost", "EXIT"],
    "Empty registry behavior for every read command.",
)

add_case(
    "12_edge_thresholds",
    "boundary",
    [
        "REGISTER pass_eq t.c 10000 7000 7000",
        "REGISTER warn_one t.c 10000 6999 7000",
        "REGISTER warn_band t.c 10000 6000 7000",
        "REGISTER gap_one t.c 10000 5999 7000",
        "REGISTER zero_target t.c 10000 0 0",
        "FILTER status=WARN",
        "FILTER min=5999 max=7000",
        "REPORT",
        "EXIT",
    ],
    "Exact PASS/WARN/GAP threshold sweeps.",
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    [
        "REGISTER maxcov e.c 10000000 10000000 10000",
        "REGISTER mincov e.c 10000000 0 0",
        "REGISTER badzero e.c 0 0 5000",
        "REGISTER badneg e.c -1 0 5000",
        "REGISTER ok e.c 3 1 3333",
        "UPDATE ok 3 -1 3333",
        "UPDATE ok 3 3 10000",
        "REPORT",
        "LEADERBOARD 2",
        "EXIT",
    ],
    "Zero coverage, maximum line count, and invalid extremes.",
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    [
        "REGISTER solo s.c 3 2 6666",
        "REPORT",
        "REGISTER t6 f6.c 6 3 5000",
        "REGISTER t1 f1.c 6 3 5000",
        "REGISTER t5 f5.c 6 3 5000",
        "REGISTER t2 f2.c 6 3 5000",
        "REGISTER t4 f4.c 6 3 5000",
        "REGISTER t3 f3.c 6 3 5000",
        "LEADERBOARD 0",
        "LEADERBOARD 4",
        "EXIT",
    ],
    "Single-record statistics and full-order tie stability.",
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    [
        "REGISTER before b.c 20 10 5000",
        "INSPECT before",
        "QUIT",
        "REGISTER after a.c 20 20 10000",
        "REPORT",
    ],
    "QUIT short-circuits the remaining input.",
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    [
        "REGISTER skip1 x.c 100 10 9000",
        "REGISTER keep1 x.c 100 91 9000",
        "REGISTER skip2 x.c 100 20 7000",
        "REGISTER keep2 x.c 100 81 8000",
        "REGISTER skip3 x.c 100 30 6000",
        "FILTER min=8000 max=9200",
        "FILTER status=GAP",
        "LEADERBOARD 1",
        "LEADERBOARD 2",
        "REPORT",
        "EXIT",
    ],
    "Filter continue paths and bounded top-K scan loops.",
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    [
        "NOPE",
        "REGISTER only_two a.c",
        "REGISTER bad1 p.c abc 1 5000",
        "REGISTER bad2 p.c 10 1.5 5000",
        "REGISTER bad3 p.c 10 -1 5000",
        "REGISTER bad4 p.c 10 11 5000",
        "REGISTER bad5 p.c 10 5 10001",
        "UPDATE nope 10 5",
        "FILTER min=9 max=2",
        "FILTER min=x",
        "FILTER status=MAYBE",
        "ROLLBACK 1",
        "REGISTER good p.c 10 9 9000",
        "INSPECT good",
        "REPORT",
        "EXIT",
    ],
    "Syntax, arity, numeric and policy errors followed by recovery.",
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    [
        "REGISTER dup d.c 10 5 5000",
        "REGISTER dup d.c 12 6 6000",
        "INSPECT absent",
        "UPDATE absent 10 5",
        "REMOVE absent",
        "ROLLBACK 2",
        "ROLLBACK -1",
        "ROLLBACK 0",
        "FILTER min=10000",
        "UPDATE dup 10 10",
        "FILTER",
        "REPORT",
        "ROLLBACK 1",
        "INSPECT dup",
        "EXIT",
    ],
    "Duplicate, missing-ID and rollback-bound errors with recovery.",
)


def stress_scale():
    """Build a 600-command mixed workload with deterministic churn."""
    lines = []
    present = []
    serial = 0
    for index in range(40):
        uid = f"mod_{index:03d}"
        total = 100 + (index * 37) % 900
        covered = (total * (20 + (index * 11) % 81)) // 100
        threshold = 5000 + ((index * 7) % 50) * 100
        lines.append(f"REGISTER {uid} src/{uid}.c {total} {covered} {threshold}")
        present.append(uid)
    while len(lines) < 600:
        action = RNG.randrange(100)
        if action < 30 and len(present) < 85:
            serial += 1
            uid = f"new_{serial:03d}"
            total = 40 + (serial * 29) % 960
            covered = (total * (RNG.randrange(0, 101))) // 100
            threshold = RNG.randrange(0, 101) * 100
            lines.append(f"REGISTER {uid} src/{uid}.c {total} {covered} {threshold}")
            present.append(uid)
        elif action < 55 and present:
            uid = RNG.choice(present)
            total = 40 + (RNG.randrange(1, 1000))
            covered = RNG.randrange(0, total + 1)
            threshold = RNG.randrange(0, 101) * 100
            lines.append(f"UPDATE {uid} {total} {covered} {threshold}")
        elif action < 66 and present:
            uid = RNG.choice(present)
            lines.append(f"REMOVE {uid}")
            present.remove(uid)
        elif action < 80:
            low = RNG.randrange(0, 101) * 100
            high = RNG.randrange(0, 101) * 100
            lines.append(f"FILTER min={min(low, high)} max={max(low, high)}")
        elif action < 87:
            lines.append(f"LEADERBOARD {RNG.randrange(1, 12)}")
        elif action < 93:
            lines.append("REPORT")
        elif action < 98 and present:
            lines.append(f"INSPECT {RNG.choice(present)}")
        else:
            lines.append(f"ROLLBACK {RNG.randrange(1, 4)}")
    lines.append("EXIT")
    add_case(
        "19_stress_scale",
        "stress",
        lines,
        "Six hundred deterministic mixed operations over a growing registry.",
    )


def stress_churn():
    """Build an adversarial repeated create/update/remove/rollback workload."""
    lines = []
    ids = [f"churn_{index:02d}" for index in range(24)]
    active = []
    for index, uid in enumerate(ids[:16]):
        total = 50 + index * 3
        covered = total - (index % 7)
        lines.append(f"REGISTER {uid} src/{uid}.c {total} {covered} {6000 + index * 100}")
        active.append(uid)
    for step in range(300):
        uid = ids[RNG.randrange(len(ids))]
        action = RNG.randrange(100)
        if action < 34:
            total = 30 + RNG.randrange(1, 300)
            covered = RNG.randrange(0, total + 1)
            threshold = RNG.randrange(0, 101) * 100
            lines.append(f"REGISTER {uid} src/{uid}.c {total} {covered} {threshold}")
            if uid not in active:
                active.append(uid)
        elif action < 58:
            total = 30 + RNG.randrange(1, 300)
            covered = RNG.randrange(0, total + 1)
            if uid in active:
                lines.append(f"UPDATE {uid} {total} {covered} {RNG.randrange(0, 101) * 100}")
            else:
                lines.append("REPORT")
        elif action < 76:
            lines.append(f"REMOVE {uid}")
            if uid in active:
                active.remove(uid)
        elif action < 86:
            lines.append(f"ROLLBACK {RNG.randrange(1, 5)}")
        elif action < 94:
            lines.append(f"FILTER status={('PASS', 'WARN', 'GAP')[RNG.randrange(3)]}")
        else:
            lines.append(f"LEADERBOARD {RNG.randrange(1, 8)}")
    lines.extend(["REPORT", "EXIT"])
    add_case(
        "20_stress_adversarial_churn",
        "stress",
        lines,
        "Interleaved duplicate creates, deletes, updates and rollback cycles.",
    )


stress_scale()
stress_churn()
manifest = {
    "schema_version": "2.0",
    "task_id": "p219_unit_test_coverage_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES_LIST)} cases")
