"""Generate the deterministic 20-case TimeTrack conformance corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CATEGORIES = ("WORK", "STUDY", "HOME", "HEALTH", "LEISURE")


def case(cases, ident, tag, description, lines):
    cases.append((ident, tag, description, list(lines)))


def base_cases():
    cases = []
    case(cases, "01_smoke_basic", "smoke", "Add, filter, report, and rank a tiny ledger.",
         ["ADD DEEP WORK 90", "ADD READ STUDY 45", "ADD WALK HEALTH 25",
          "QUERY category=WORK", "REPORT", "LEADERBOARD 2", "EXIT"])

    case(cases, "02_smoke_workflow", "smoke", "Mutation followed by two-step rollback.",
         ["ADD ALPHA WORK 30", "ADD BETA HOME 60", "UPDATE ALPHA 55",
          "REMOVE BETA", "ROLLBACK 2", "QUERY sort=minutes order=desc",
          "REPORT", ""])

    case(cases, "03_func_add_query", "functional", "Route every query shape over six entries.",
         ["ADD A1 WORK 80", "ADD B1 HOME 20", "ADD C1 STUDY 65",
          "ADD D1 HEALTH 40", "ADD E1 LEISURE 120", "ADD F1 WORK 15",
          "QUERY category=WORK sort=minutes order=desc limit=2",
          "QUERY sort=category order=desc limit=3",
          "QUERY min=30 max=80 limit=0",
          "QUERY order=desc limit=4", "EXIT"])

    case(cases, "04_func_update_remove", "functional", "Updates, deletes, and state restoration.",
         ["ADD K1 WORK 10", "ADD K2 HOME 50", "UPDATE K1 75", "UPDATE K1 75",
          "REMOVE K2", "REMOVE K2", "QUERY", "REPORT category=WORK",
          "ROLLBACK 1", "REPORT", "EXIT"])

    case(cases, "05_func_filter_bounds", "functional", "Inclusive minute windows and category scans.",
         ["ADD L1 WORK 1", "ADD L2 WORK 59", "ADD L3 HOME 60",
          "ADD L4 STUDY 61", "ADD L5 HEALTH 1440",
          "QUERY min=60 max=60", "QUERY min=1 max=59 sort=minutes",
          "QUERY max=60 limit=3", "QUERY min=61 sort=id order=desc", "EXIT"])

    case(cases, "06_func_sorting_ties", "functional", "Primary keys tie; identifiers break ties.",
         ["ADD T1 WORK 40", "ADD T2 HOME 40", "ADD T3 STUDY 40",
          "ADD T4 HOME 90", "ADD T5 WORK 15", "ADD T6 LEISURE 40",
          "QUERY sort=minutes order=desc", "QUERY sort=category order=desc",
          "QUERY sort=category order=asc", "QUERY sort=id order=desc",
          "REPORT", "EXIT"])

    case(cases, "07_func_report_mixed", "functional", "Odd/even medians and percentile sweeps.",
         ["ADD R1 WORK 5", "ADD R2 WORK 10", "ADD R3 HOME 20",
          "ADD R4 STUDY 100", "ADD R5 HEALTH 1440", "REPORT",
          "ADD R6 LEISURE 30", "REPORT", "REPORT category=WORK",
          "REPORT category=EMPTY", "EXIT"])

    case(cases, "08_func_leaderboard_ties", "functional", "Aggregation ties resolve by category.",
         ["ADD Q1 WORK 45", "ADD Q2 WORK 55", "ADD Q3 HOME 70",
          "ADD Q4 HOME 30", "ADD Q5 STUDY 50", "ADD Q6 HEALTH 5",
          "LEADERBOARD 1", "LEADERBOARD 2", "LEADERBOARD 10", "EXIT"])

    case(cases, "09_func_rollback_chain", "functional", "Layered snapshots across four mutations.",
         ["ADD Z1 WORK 10", "ADD Z2 HOME 20", "UPDATE Z1 30", "REMOVE Z2",
          "ROLLBACK 1", "QUERY", "ROLLBACK 2", "QUERY",
          "ROLLBACK 10", "REPORT", "ROLLBACK 0", "EXIT"])

    case(cases, "10_func_cross_command", "functional", "One stateful chain touching every command.",
         ["ADD M1 WORK 25", "ADD M2 STUDY 35", "ADD M3 HOME 15",
          "QUERY category=WORK sort=minutes", "UPDATE M1 95",
          "REPORT", "LEADERBOARD 3", "REMOVE M3", "ROLLBACK 2",
          "QUERY sort=minutes order=desc limit=2", "REPORT category=WORK",
          "EXIT"])
    return cases


def boundary_cases():
    cases = []
    case(cases, "11_edge_empty", "boundary", "Every read command on an empty store.",
         ["", "QUERY", "QUERY category=WORK limit=0", "REPORT",
          "REPORT category=WORK", "LEADERBOARD 1", "ROLLBACK 0",
          "ROLLBACK 2", "QUIT"])

    case(cases, "12_edge_thresholds", "boundary", "Exact 1 and 1440 minute boundaries.",
         ["ADD E1 WORK 1", "ADD E2 WORK 1440", "ADD E3 HOME 2",
          "ADD E4 HOME 1439", "QUERY min=1 max=1", "QUERY min=1440 max=1440",
          "QUERY min=2 max=1439", "QUERY limit=1",
          "REPORT", "LEADERBOARD 2", "EXIT"])

    case(cases, "13_edge_zero_neg_extremes", "boundary", "Out-of-range scalars then recovery.",
         ["ADD NEG WORK -1", "ADD ZERO WORK 0", "ADD HUGE WORK 1000000000",
          "ADD TINY WORK 0001", "UPDATE NEG -5", "QUERY min=-1",
          "QUERY max=1000001", "ROLLBACK -1", "LEADERBOARD 0",
          "ADD VALID WORK 5", "REPORT", "EXIT"])

    case(cases, "14_edge_single_and_ties", "boundary", "One and two entry edge distributions.",
         ["ADD ONLY WORK 7", "QUERY sort=minutes order=desc",
          "QUERY sort=category order=desc", "REPORT", "LEADERBOARD 4",
          "ADD PAIR HOME 7", "QUERY sort=minutes", "REPORT",
          "LEADERBOARD 2", "ROLLBACK 1", "REPORT", "EXIT"])
    return cases


def control_cases():
    cases = []
    case(cases, "15_cf_early_exits", "control_flow", "Blank lines, an error, then immediate exit.",
         ["", "   ", "ADD C1 WORK 20", "NOPE", "EXIT",
          "ADD NEVER WORK 30", "REPORT", "EXIT"])

    case(cases, "16_cf_loop_continue_break", "control_flow", "Alternating guards and EOF termination.",
         ["ADD V1 HOME 12", "BOGUS ARG", "ADD V2 WORK 88", "UPDATE MISSING 4",
          "UPDATE V1 42", "QUERY min=41", "ADD V3 STUDY 3",
          "REMOVE V1", "QUERY sort=minutes order=desc limit=1",
          "REPORT category=HOME", "LEADERBOARD 1",
          "REMOVE V3", "ROLLBACK 1", "QUERY", "REPORT"])
    return cases


def error_cases():
    cases = []
    case(cases, "17_err_syntax_args", "error_handling", "Malformed arity, tokens, and options recover.",
         ["ADD", "ADD A1", "ADD A1 WORK 12 EXTRA", "ADD bad! HOME 5",
          "ADD A2 work 5", "ADD A3 WORK five", "UPDATE A9",
          "REMOVE A9 EXTRA", "QUERY junk", "QUERY category=WORK junk=1",
          "QUERY category=WORK category=HOME", "QUERY sort=bad",
          "QUERY order=up", "REPORT category=WORK extra=1",
          "LEADERBOARD", "ROLLBACK 1 2", "FROB", "NOPE=1",
          "ADD A4 WORK 12", "QUERY", "REPORT", "EXIT"])

    case(cases, "18_err_domain_recovery", "error_handling", "Duplicate/missing/range errors stay recoverable.",
         ["ADD B1 WORK 30", "ADD B1 WORK 40", "UPDATE GHOST 9",
          "REMOVE GHOST", "QUERY min=20 max=10", "ROLLBACK 10001",
          "ADD B2 HOME 20", "UPDATE B2 41", "QUERY sort=minutes order=desc",
          "REMOVE B2", "ROLLBACK 3", "QUERY", "REPORT", "EXIT"])
    return cases


def stress_cases():
    cases = []
    rng = random.Random(7777)
    lines = []
    active = []
    for index in range(300):
        ident = "X%03d" % index
        category = CATEGORIES[index % len(CATEGORIES)]
        minutes = rng.randint(1, 1440)
        lines.append("ADD %s %s %d" % (ident, category, minutes))
        active.append(ident)
    for _ in range(110):
        ident = rng.choice(active)
        lines.append("UPDATE %s %d" % (ident, rng.randint(1, 1440)))
    for _ in range(80):
        pos = rng.randrange(len(active))
        ident = active.pop(pos)
        lines.append("REMOVE %s" % ident)
    for _ in range(100):
        category = rng.choice(CATEGORIES)
        low = rng.randint(0, 700)
        high = low + rng.randint(0, 700)
        field = rng.choice(("id", "minutes", "category"))
        order = rng.choice(("asc", "desc"))
        lines.append("QUERY category=%s min=%d max=%d sort=%s order=%s limit=5"
                     % (category, low, high, field, order))
    for _ in range(40):
        lines.append("REPORT")
    for _ in range(20):
        lines.append("LEADERBOARD %d" % rng.randint(1, 5))
    lines.append("EXIT")
    case(cases, "19_stress_scale", "stress", "650 commands over a 300-activity ledger.", lines)

    rng = random.Random(7777)
    lines = []
    active = []
    for index in range(120):
        ident = "S%03d" % index
        lines.append("ADD %s %s %d" % (ident, CATEGORIES[index % 5], rng.randint(1, 1440)))
        active.append(ident)
    for _ in range(100):
        lines.append("UPDATE %s %d" % (rng.choice(active), rng.randint(1, 1440)))
    for _ in range(80):
        pos = rng.randrange(len(active))
        lines.append("REMOVE %s" % active.pop(pos))
    for _ in range(100):
        low = rng.randint(1, 500)
        lines.append("QUERY min=%d max=%d sort=%s order=%s limit=4"
                     % (low, low + rng.randint(20, 900),
                        rng.choice(("id", "minutes", "category")),
                        rng.choice(("asc", "desc"))))
    for _ in range(100):
        lines.append("REPORT category=%s" % rng.choice(CATEGORIES))
    for _ in range(100):
        lines.append("LEADERBOARD %d" % rng.randint(1, 8))
    for _ in range(80):
        lines.append("ROLLBACK %d" % rng.randint(1, 5))
    for _ in range(20):
        lines.append("ROLLBACK 0")
    lines.append("EXIT")
    case(cases, "20_stress_adversarial_churn", "stress",
         "700 interleaved creates, edits, deletes, undos, and reads.", lines)
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = base_cases() + boundary_cases() + control_cases()
    cases += error_cases() + stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p084_timetrack",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for ident, tag, description, lines in cases:
        in_name = ident + ".in"
        out_name = ident + ".out"
        text = "\n".join(lines)
        if text:
            text += "\n"
        (CASES / in_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": ident,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
