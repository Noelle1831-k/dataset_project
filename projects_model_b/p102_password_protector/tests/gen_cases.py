"""Deterministic case generator for the Password Protector protocol.

Run from anywhere: python3 tests/gen_cases.py
It writes tests/cases/*.in and tests/manifest.json using random.Random(7777).
"""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
RECORDS = []


def add_case(case_id, tag, description, lines):
    """Register one case and keep its input lines for the writer."""
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    })


def reg(ident, service="mail", upper=0, lower=0, digits=0, symbols=10, age=45):
    """Format one canonical registration command."""
    return ("REGISTER id=%s service=%s upper=%d lower=%d digits=%d "
            "symbols=%d age=%d" % (ident, service, upper, lower, digits,
                                   symbols, age))


def build_cases():
    """Create the complete fixed 20-case suite across all six tags."""
    add_case("01_smoke_basic", "smoke", "Register two accounts then inspect inventory", [
        reg("mail1", "mail", 4, 8, 2, 2, 7),
        reg("bank1", "bank", 10, 10, 10, 10, 12),
        "FILTER service=mail",
        "LEADERBOARD k=3",
        "REPORT",
        "EXIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Update, remove, rollback and audit", [
        reg("vault1", "cloud", 8, 12, 6, 4, 30),
        "UPDATE id=vault1 age=75",
        "LEADERBOARD",
        "REMOVE id=vault1",
        "FILTER",
        "ROLLBACK n=2",
        "REPORT",
    ])
    add_case("03_func_register_variants", "functional", "Mixed-case verbs and labels", [
        "  register id=Acct_1 service=Mail-One upper=3 lower=9 digits=2 symbols=2 age=11  ",
        "Register id=Acct_2 service=bank upper=0 lower=4 digits=2 symbols=4 age=22",
        "FILTER",
        "REPORT",
    ])
    add_case("04_func_update_policy", "functional", "Incremental updates cross policy borders", [
        reg("rotate", "cloud", 2, 6, 2, 1, 50),
        "UPDATE id=rotate lower=12",
        "UPDATE id=rotate symbols=3",
        "UPDATE id=rotate age=20",
        "FILTER id=rotate",
        "UPDATE id=rotate service=archive age=91",
        "FILTER id=rotate",
    ])
    add_case("05_func_remove_lifecycle", "functional", "Archive, re-register, and undo registration", [
        reg("gone", "social", 4, 8, 2, 2, 10),
        "REMOVE id=gone",
        "FILTER id=gone",
        "REGISTER id=gone service=social upper=6 lower=6 digits=4 symbols=4 age=5",
        "FILTER id=gone",
        "ROLLBACK n=1",
        "FILTER id=gone",
        "ROLLBACK n=1",
        "FILTER id=gone",
    ])
    add_case("06_func_rollback_chain", "functional", "Newest-first replay across mixed mutations", [
        reg("a", "one", 5, 5, 1, 1, 5),
        reg("b", "two", 6, 6, 2, 2, 15),
        reg("c", "three", 7, 7, 3, 3, 25),
        "UPDATE id=b age=80",
        "UPDATE id=a symbols=9",
        "REMOVE id=c",
        "ROLLBACK n=3",
        "REPORT",
        "ROLLBACK n=2",
        "ROLLBACK n=1",
        "FILTER",
    ])
    add_case("07_func_filter_predicates", "functional", "Inclusive ranges and exact predicates", [
        reg("a", "mail", 0, 2, 2, 6, 52),
        reg("b", "bank", 6, 6, 6, 6, 52),
        reg("c", "mail", 0, 0, 8, 20, 45),
        reg("d", "cloud", 0, 0, 0, 10, 45),
        "FILTER status=FAIR",
        "FILTER service=mail",
        "FILTER min=3500 max=7000",
        "FILTER id=c",
        "FILTER min=9999 max=10000",
    ])
    add_case("08_func_leaderboard_ties", "functional", "Score-age-ID deterministic ordering", [
        reg("zeta", "mail", 10, 10, 10, 10, 20),
        reg("alpha", "bank", 10, 10, 10, 10, 10),
        reg("middle", "cloud", 10, 10, 10, 10, 10),
        "LEADERBOARD k=3",
        "LEADERBOARD k=2 min=10000",
        "LEADERBOARD k=1 status=STRONG",
    ])
    add_case("09_func_report_statistics", "functional", "Mean, lower median, P90, and risk rollup", [
        reg("a", "one", 0, 0, 0, 10, 45),
        reg("b", "two", 0, 2, 2, 6, 52),
        reg("c", "three", 6, 6, 6, 6, 52),
        reg("d", "four", 10, 10, 10, 10, 0),
        reg("e", "five", 10, 10, 10, 10, 91),
        reg("f", "six", 2, 8, 2, 1, 10),
        "REPORT",
    ])
    add_case("10_func_cross_command_state", "functional", "Versions survive rollback then advance", [
        reg("state", "vault", 4, 9, 3, 2, 14),
        "UPDATE id=state age=30",
        "UPDATE id=state symbols=8",
        "REMOVE id=state",
        "ROLLBACK n=2",
        "FILTER id=state",
        "UPDATE id=state service=locked",
        "FILTER id=state",
        "LEADERBOARD k=5",
    ])
    add_case("11_edge_empty", "boundary", "Empty-state commands remain defined", [
        "",
        "   ",
        "REPORT",
        "FILTER",
        "LEADERBOARD",
        "FILTER status=STRONG",
        "ROLLBACK n=1",
        "EXIT",
    ])
    add_case("12_edge_thresholds", "boundary", "Exact WEAK/FAIR/STRONG and EXPIRED boundaries", [
        reg("s3498", "edge", 0, 2, 2, 6, 52),
        reg("s3500", "edge", 0, 0, 0, 10, 45),
        reg("s6998", "edge", 6, 6, 6, 6, 52),
        reg("s7000", "edge", 0, 0, 8, 20, 45),
        reg("age90", "edge", 10, 10, 10, 10, 90),
        reg("age91", "edge", 10, 10, 10, 10, 91),
        "FILTER status=WEAK",
        "FILTER status=FAIR",
        "FILTER status=STRONG",
        "FILTER status=EXPIRED",
        "REPORT",
    ])
    add_case("13_edge_zero_negative_extremes", "boundary", "Zero totals, signed fields, max scale", [
        "REGISTER id=bad service=x upper=0 lower=0 digits=0 symbols=0 age=0",
        "REGISTER id=bad service=x upper=-1 lower=4 digits=2 symbols=2 age=0",
        "REGISTER id=maxlen service=fat upper=0 lower=0 digits=0 symbols=255 age=36500",
        "REGISTER id=old service=old upper=2 lower=8 digits=2 symbols=2 age=36501",
        "FILTER id=maxlen",
        "REPORT",
        "ROLLBACK n=1",
        "FILTER",
    ])
    add_case("14_edge_single_and_ties", "boundary", "Single row and duplicate score ties", [
        reg("solo", "one", 1, 2, 3, 4, 1),
        "FILTER",
        "LEADERBOARD k=5",
        "REGISTER id=solo service=clash upper=1 lower=1 digits=1 symbols=1 age=1",
        reg("zeta", "tie", 10, 10, 10, 10, 20),
        reg("alpha", "tie", 10, 10, 10, 10, 10),
        "LEADERBOARD k=3",
        "ROLLBACK n=1",
        "LEADERBOARD k=3",
    ])
    add_case("15_cf_early_exits", "control_flow", "EXIT stops before unreachable commands", [
        reg("early", "mail", 5, 8, 2, 2, 8),
        "LEADERBOARD",
        "  EXIT  ",
        reg("unreachable", "never", 1, 1, 1, 1, 1),
        "REPORT",
    ])
    add_case("16_cf_loop_continue_break", "control_flow", "Bad lines skip while valid recovery continues", [
        reg("loop1", "mail", 2, 9, 2, 1, 6),
        "UPDATE nope=1",
        "REGISTER id=x service=y upper=1 lower=1 digits=1 symbols=1",
        "FILTER",
        "UPDATE id=loop1 age=40",
        "LEADERBOARD k=0",
        "REPORT",
        "QUIT",
        "FILTER",
    ])
    add_case("17_err_syntax_args", "error_handling", "Syntax, duplicate key, type, and argument errors", [
        "ADD id=x",
        "REGISTER id=only",
        "REGISTER id=a id=b service=x upper=1 lower=1 digits=1 symbols=1 age=1",
        "REGISTER id=a service=x upper=1x lower=1 digits=1 symbols=1 age=1",
        "REGISTER id=a service=x upper=1 lower=1 digits=1 symbols=1 age=1 extra=2",
        "REGISTER id=! service=x upper=1 lower=1 digits=1 symbols=1 age=1",
        "FILTER min=9000 max=1000",
        "LEADERBOARD k=0",
        "REPORT extra=1",
        "FILTER",
    ])
    add_case("18_err_domain_recovery", "error_handling", "Entity errors followed by valid commands", [
        reg("live", "bank", 4, 9, 3, 2, 8),
        reg("live", "bank", 5, 5, 5, 5, 5),
        "REMOVE id=missing",
        "UPDATE id=missing age=1",
        "REGISTER id=zero service=x upper=0 lower=0 digits=0 symbols=0 age=1",
        "REGISTER id=big service=x upper=200 lower=100 digits=1 symbols=1 age=1",
        "ROLLBACK n=2",
        "FILTER id=live",
        "UPDATE id=live age=92",
        "REPORT",
    ])
    build_stress()
    for index, item in enumerate(RECORDS, start=1):
        assert index <= 24


def build_stress():
    """Add scale and adversarial churn cases from the fixed RNG."""
    lines = []
    for i in range(230):
        counts = [RNG.randint(0, 12) for _ in range(4)]
        if sum(counts) == 0:
            counts[0] = 1
        lines.append(reg("s%03d" % i, "scale", counts[0], counts[1], counts[2],
                         counts[3], RNG.randint(0, 120)))
    for i in range(120):
        lines.append("UPDATE id=s%03d age=%d" % (i, RNG.randint(0, 100)))
    for i in range(80):
        lines.append("REMOVE id=s%03d" % (150 + i))
    for i in range(30):
        lines.append("FILTER status=%s" % ("STRONG" if i % 2 == 0 else "FAIR"))
    for i in range(30):
        lines.append("LEADERBOARD k=%d min=%d" % (RNG.randint(1, 12),
                                                  RNG.randint(0, 5000)))
    for _ in range(20):
        lines.append("REPORT")
    for _ in range(10):
        lines.append("ROLLBACK n=%d" % RNG.randint(1, 6))
    lines.append("EXIT")
    add_case("19_stress_scale", "stress", "520 mixed operations over a growing registry", lines)

    lines = []
    for i in range(24):
        ident = "c%02d" % i
        lines.append(reg(ident, "churn", 2 + i % 5, 6, 2, 2, 10 + i))
        lines.append("UPDATE id=%s age=%d" % (ident, 40 + i))
        lines.append("FILTER id=%s" % ident)
        lines.append("REMOVE id=%s" % ident)
        lines.append("ROLLBACK n=2" % ())
        lines.append("UPDATE id=%s symbols=%d" % (ident, 3 + i % 4))
        if i % 4 == 0:
            lines.append("REPORT")
        if i % 3 == 0:
            lines.append("LEADERBOARD k=3")
    lines.append("FILTER")
    lines.append("REPORT")
    lines.append("ROLLBACK n=7")
    lines.append("REPORT")
    add_case("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles", lines)


def write_outputs():
    """Materialize inputs and the exact manifest schema."""
    CASES.mkdir(parents=True, exist_ok=True)
    for old in CASES.glob("*.in"):
        old.unlink()
    cases = []
    for item in RECORDS:
        name = item["id"]
        with (CASES / (name + ".in")).open("w", encoding="utf-8", newline="\n") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        cases.append({
            "id": name,
            "tag": item["tag"],
            "in_file": "cases/%s.in" % name,
            "out_file": "cases/%s.out" % name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p102_password_protector",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with (ROOT / "manifest.json").open("w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    build_cases()
    write_outputs()
    print("generated %d cases" % len(RECORDS))
