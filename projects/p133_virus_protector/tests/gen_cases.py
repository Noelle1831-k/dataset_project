"""Generate the deterministic semantic-preservation corpus."""

import json
import pathlib
import random

ROOT = pathlib.Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
CASES_DIR.mkdir(parents=True, exist_ok=True)


def write_case(case_id, tag, content, description, cases):
    body = content
    if not body.endswith("\n"):
        body += "\n"
    (CASES_DIR / (case_id + ".in")).write_text(body, encoding="utf-8")
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def plain(text):
    return text.strip("\n") + "\n"


def build_fixed(cases):
    write_case("01_smoke_basic", "smoke", plain("""
SCAN t1 Trojan 4 1200
STATS
AUDIT ALL
QUIT
"""), "Single scan plus stats and audit.", cases)

    write_case("02_smoke_workflow", "smoke", plain("""
SCAN alpha Adware 3 800
ISOLATE alpha
PURGE alpha
AUDIT ALL
STATS
UNDO 2
AUDIT ALL
"""), "Create, quarantine, purge and rollback workflow.", cases)

    write_case("03_func_scan_update", "functional", plain("""
SCAN t1 Alpha 4 100
SCAN t2 Beta 2 50
UPDATE t1 5 900
AUDIT ALL 2
STATS
UPDATE t2 3 70
AUDIT DETECTED
STATS
"""), "Create and update commands with recomputed statistics.", cases)

    write_case("04_func_lifecycle", "functional", plain("""
SCAN a First 3 10
SCAN b Second 5 20
ISOLATE a
PURGE a
ISOLATE b
PURGE b
AUDIT ALL
STATS
UNDO 4
AUDIT ALL
STATS
"""), "Full lifecycle transitions and four-step rollback.", cases)

    write_case("05_func_undo_create", "functional", plain("""
SCAN one One 2 15
SCAN two Two 4 25
UNDO
AUDIT ALL
SCAN three Three 5 35
UNDO 2
AUDIT ALL
STATS
"""), "Undo removes created records and preserves older state.", cases)

    write_case("06_func_undo_update", "functional", plain("""
SCAN a Alpha 2 100
UPDATE a 5 999
UNDO
AUDIT ALL
UPDATE a 4 500
UPDATE a 1 5
UNDO 2
AUDIT ALL
STATS
"""), "Consecutive updates replayed backward with inverse snapshots.", cases)

    write_case("07_func_undo_transition", "functional", plain("""
SCAN a Alpha 3 40
ISOLATE a
UNDO
AUDIT ALL
PURGE a
UNDO 2
AUDIT ALL
STATS
"""), "Transition rollback restores status and numeric fields.", cases)

    write_case("08_func_audit_filter", "functional", plain("""
SCAN det1 One 4 10
SCAN det2 Two 2 20
SCAN q Three 5 30
ISOLATE q
SCAN rem Four 1 40
PURGE rem
AUDIT DETECTED
AUDIT QUARANTINED
AUDIT REMOVED
AUDIT ALL 2
AUDIT ALL 0
"""), "Every audit status branch and zero/partial limits.", cases)

    write_case("09_func_ranking_ties", "functional", plain("""
SCAN zeta Zeta 5 100
SCAN alpha Alpha 5 900
SCAN beta Beta 4 900
SCAN gamma Gamma 5 100
SCAN delta Delta 4 50
AUDIT ALL
AUDIT ALL 3
STATS
"""), "Severity-size-id ordering with duplicate keys.", cases)

    write_case("10_func_cross_command_stats", "functional", plain("""
SCAN a Alpha 3 120
SCAN b Beta 5 300
SCAN c Gamma 4 80
ISOLATE a
PURGE b
UPDATE c 2 900
AUDIT ALL
STATS
UNDO 3
AUDIT ALL
STATS
"""), "Cross-command state, active-only analytics and rollback.", cases)

    write_case("11_edge_empty", "boundary", "   \n\n\t\n", "Whitespace-only input exits cleanly with no output.", cases)

    write_case("12_edge_thresholds", "boundary", plain("""
SCAN a A 1 0
SCAN b B 5 1000000000
UPDATE a 5 1000000000
UPDATE a 1 0
AUDIT ALL 100
AUDIT ALL 0
STATS
"""), "Severity, size and limit boundary values.", cases)

    write_case("13_edge_zero_neg_extremes", "boundary", plain("""
SCAN zero Zero 1 0
SCAN huge Huge 5 1000000000
SCAN bad Bad 0 5
SCAN neg Neg 2 -1
UPDATE huge 1 0
AUDIT ALL
STATS
"""), "Zero and extreme integers plus negative-domain rejection.", cases)

    write_case("14_edge_single_and_ties", "boundary", plain("""
SCAN solo Solo 3 42
AUDIT ALL
AUDIT ALL 1
STATS
UNDO
STATS
SCAN b Bee 3 100
SCAN a Aye 3 100
AUDIT ALL
AUDIT ALL 1
"""), "Single-record state, empty rollback and ascending id ties.", cases)

    write_case("15_cf_early_exits", "control_flow", plain("""
SCAN ok Okay 2 10
SCAN
ISOLATE ok
ISOLATE ok
PURGE ok
PURGE ok
UNDO 0
UNDO 101
AUDIT ALL
STATS
QUIT
STATS
"""), "Guard clauses, invalid transitions and QUIT early exit.", cases)

    write_case("16_cf_loop_continue_break", "control_flow", plain("""
SCAN a A 2 10
SCAN b B 4 20
SCAN c C 1 30
ISOLATE b
AUDIT ALL 2
UNDO 1
AUDIT ALL 2
SCAN d D 5 40
PURGE d
AUDIT REMOVED
STATS
"""), "Iterative filtering, bounded listing and break/undo paths.", cases)

    write_case("17_err_syntax_args", "error_handling", plain("""
SCAN
SCAN a
SCAN a A 2
SCAN a A 2 5 extra
UPDATE
UPDATE a
UPDATE a 2
ISOLATE
ISOLATE a b
PURGE
UNDO 1 2
AUDIT
AUDIT BAD
AUDIT ALL 101
AUDIT ALL -1
STATS extra
NOPE
SCAN 12345678901234567890 Long 2 5
SCAN bad! Bad 2 5
SCAN z Z 2 5
"""), "Malformed arity, identifiers, names and numeric arguments.", cases)

    write_case("18_err_domain_recovery", "error_handling", plain("""
UPDATE ghost 2 5
ISOLATE ghost
PURGE ghost
UNDO 1
UNDO 2
SCAN t1 Threat 3 50
SCAN t1 Threat 3 50
UPDATE t1 0 5
UPDATE t1 6 5
UPDATE t1 2 -1
ISOLATE t1
ISOLATE t1
PURGE t1
PURGE t1
AUDIT REMOVED
SCAN t2 Other 2 7
UNDO 3
AUDIT ALL
STATS
"""), "Duplicate, missing, range and transition errors followed by recovery.", cases)


def stress_scale(cases):
    rng = random.Random(2026)
    ids = ["s%03d" % i for i in range(240)]
    lines = []
    for i in range(700):
        choice = rng.randint(0, 99)
        ident = ids[rng.randrange(len(ids))]
        if choice < 35:
            sev = rng.randint(1, 5)
            size = rng.randint(0, 1000000000)
            lines.append("SCAN %s Threat%d %d %d" % (ident, i, sev, size))
        elif choice < 55:
            lines.append("UPDATE %s %d %d" % (ident, rng.randint(1, 5), rng.randint(0, 500000)))
        elif choice < 70:
            lines.append("ISOLATE " + ident)
        elif choice < 80:
            lines.append("PURGE " + ident)
        elif choice < 86:
            lines.append("UNDO %d" % rng.randint(1, 3))
        elif choice < 97:
            lines.append("AUDIT ALL %d" % rng.randint(0, 8))
        else:
            lines.append("STATS")
    lines.append("AUDIT ALL 10")
    lines.append("STATS")
    write_case("19_stress_scale", "stress", "\n".join(lines) + "\n",
               "Seven hundred randomized but fixed-seed registry operations.", cases)


def stress_churn(cases):
    rng = random.Random(2026)
    lines = []
    for i in range(540):
        ident = "c%02d" % (i % 19)
        cycle = i % 9
        if cycle == 0:
            lines.append("SCAN %s Churn%d %d %d" % (ident, i, rng.randint(1, 5), rng.randint(0, 999999)))
        elif cycle == 1:
            lines.append("UPDATE %s %d %d" % (ident, rng.randint(1, 5), rng.randint(0, 700000)))
        elif cycle == 2:
            lines.append("ISOLATE " + ident)
        elif cycle == 3:
            lines.append("PURGE " + ident)
        elif cycle == 4:
            lines.append("UNDO 1")
        elif cycle == 5:
            lines.append("UNDO 2")
        elif cycle == 6:
            lines.append("AUDIT ALL 3")
        elif cycle == 7:
            lines.append("AUDIT QUARANTINED")
        else:
            lines.append("STATS")
    lines.append("AUDIT ALL 5")
    lines.append("QUIT")
    write_case("20_stress_adversarial_churn", "stress", "\n".join(lines) + "\n",
               "Interleaved mutation, rollback and query churn over a small id pool.", cases)


def main():
    cases = []
    build_fixed(cases)
    stress_scale(cases)
    stress_churn(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p133_virus_protector",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
