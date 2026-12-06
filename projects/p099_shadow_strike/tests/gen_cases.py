"""Generate the deterministic Shadow Strike semantic-preservation suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
TASK_ID = "p099_shadow_strike"


def add_case(case_id, tag, description, lines):
    """Register one input case with a stable file stem."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_control_case(rng):
    """Build a command mix that repeatedly exercises filters and guards."""
    lines = ["INIT"]
    for i in range(36):
        lines.append("ADD f%d zone%d %d %d" % (i, i % 4, 1 + (i * 17) % 100, (i * 73) % 10001))
    for i in range(0, 36, 3):
        lines.append("UPDATE f%d value %d" % (i, (i * 211) % 10001))
    for i in range(0, 18, 2):
        lines.append("STRIKE f%d %d %d" % (i, 60 + (i % 41), 40 + (i % 61)))
    for i in range(12):
        zone = "zone%d" % (i % 4)
        status = ("active", "down", "-")[i % 3]
        minimum = (i * 317) % 10001
        lines.append("QUERY %s %s %d" % (zone, status, minimum))
    for i in range(6):
        lines.append("RANK %d" % (1 + (i * 7) % 12))
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_stress_scale():
    """Generate a broad workload of inserts, updates, strikes and scans."""
    lines = ["INIT"]
    for i in range(260):
        lines.append("ADD t%d z%d %d %d" % (i, i % 5, 1 + (i * 37) % 100, (i * 91) % 10001))
    for i in range(120):
        lines.append("UPDATE t%d value %d" % (i, (i * 53 + 17) % 10001))
    for i in range(120):
        lines.append("STRIKE t%d 100 100" % i)
    for i in range(80):
        lines.append("QUERY z%d %s %d" % (i % 5, ("-", "active", "down")[i % 3], (i * 401) % 10001))
    for i in range(20):
        lines.append("RANK %d" % (1 + (i * 13) % 40))
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_stress_churn():
    """Generate interleaved churn with rollback and aggregate checks."""
    lines = ["INIT"]
    for i in range(130):
        lines.append("ADD c%d z%d %d %d" % (i, i % 5, 1 + (i * 29) % 100, (i * 97) % 10001))
        lines.append("UPDATE c%d difficulty %d" % (i, 1 + (i * 43) % 100))
        lines.append("STRIKE c%d 100 100" % i)
        lines.append("QUERY z%d active 0" % (i % 5))
        if i % 5 == 0:
            lines.append("UNDO")
        if i % 9 == 0:
            lines.append("REMOVE c%d" % i)
        if i % 7 == 0:
            lines.append("STATS")
    lines.append("RANK 20")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_cases():
    """Create all 20 handcrafted and generated cases."""
    rng = random.Random(2026)
    cases = []
    cases.append(add_case(
        "01_smoke_basic", "smoke",
        "Blank input lines are ignored; empty-state statistics remain stable.",
        ["", "   ", "\t", "STATS", "  ", "QUIT"],
    ))
    cases.append(add_case(
        "02_smoke_workflow", "smoke",
        "Happy-path target insertion, ranking, strike, rollback and reporting.",
        [
            "INIT", "ADD alpha vault 40 900", "ADD beta yard 55 1200",
            "QUERY - - 0", "RANK 5", "STATS", "UPDATE beta value 1500",
            "STRIKE beta 85 60", "STATS", "UNDO", "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "03_func_add_update_list", "functional",
        "Target insertion and every UPDATE field with filtered listings.",
        [
            "INIT", "ADD n1 north 20 300", "ADD n2 north 35 450",
            "UPDATE n1 zone south", "UPDATE n2 difficulty 75",
            "UPDATE n1 value 350", "QUERY north - 0", "QUERY south - 0",
            "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "04_func_remove_and_query", "functional",
        "Removal shrinks indexes and status/value queries handle empty sets.",
        [
            "INIT", "ADD r1 east 10 100", "ADD r2 east 20 200",
            "ADD r3 west 30 300", "REMOVE r2", "REMOVE r3", "REMOVE r1",
            "QUERY - - 0", "QUERY - down 0", "RANK 5", "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "05_func_strike_hit_branch", "functional",
        "Successful strikes award score, clear alert and mark targets down.",
        [
            "INIT", "ADD h1 lab 40 800", "ADD h2 lab 90 1500",
            "STRIKE h1 70 50", "STRIKE h2 60 20", "STRIKE h2 90 30",
            "STATS", "QUERY - active 0", "QUERY - down 0", "QUIT",
        ],
    ))
    cases.append(add_case(
        "06_func_strike_miss_branch", "functional",
        "Misses apply integer penalties and alert growth before a later hit.",
        [
            "INIT", "ADD m1 bunker 100 500", "STRIKE m1 1 0",
            "STRIKE m1 10 10", "STRIKE m1 100 100", "STATS",
            "UNDO", "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "07_func_undo_chain", "functional",
        "Five snapshots are restored in exact reverse order, then exhausted.",
        [
            "INIT", "ADD u1 one 10 100", "ADD u2 two 20 200",
            "UPDATE u1 value 999", "REMOVE u2", "STRIKE u1 90 80",
            "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "STATS",
            "ADD v1 vault 50 500", "QUERY - - 0", "QUIT",
        ],
    ))
    cases.append(add_case(
        "08_func_rank_ties", "functional",
        "Ranking uses priority, value and identifier tie breakers.",
        [
            "INIT",
            "ADD a z 40 1000", "ADD b z 40 1000", "ADD c z 80 2000",
            "ADD d z 90 2000", "ADD e z 10 0", "RANK 10", "RANK 2",
            "UPDATE c value 500", "RANK 10", "STRIKE a 100 100",
            "RANK 10", "QUIT",
        ],
    ))
    cases.append(add_case(
        "09_func_stats_aggregate", "functional",
        "Aggregate value, status counts, floor mean difficulty and scores.",
        [
            "INIT", "ADD s1 a 10 100", "ADD s2 a 20 200",
            "ADD s3 b 31 400", "ADD s4 b 40 0", "STRIKE s1 100 100",
            "STRIKE s2 1 0", "UPDATE s3 value 800", "STATS",
            "QUERY - - 100", "QUERY a down 0", "QUIT",
        ],
    ))
    cases.append(add_case(
        "10_func_cross_state", "functional",
        "Strike, update and remove interactions followed by selective rollback.",
        [
            "INIT", "ADD x z1 50 600", "ADD y z1 50 600",
            "STRIKE x 90 80", "QUERY z1 active 0", "UPDATE y zone z2",
            "REMOVE x", "QUERY - - 0", "UNDO", "QUERY - - 0",
            "UNDO", "QUERY - - 0", "ADD w z2 10 50", "RANK 5",
            "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "11_edge_empty", "boundary",
        "Whitespace-only stdin reaches EOF without producing output.",
        ["", "   ", "\t", "  \t  "],
    ))
    cases.append(add_case(
        "12_edge_thresholds", "boundary",
        "Difficulty, value, effort, power and stealth boundaries are swept.",
        [
            "INIT", "ADD lo low 1 0", "ADD hi high 100 10000",
            "UPDATE hi difficulty 1", "ADD t1 mid 50 10",
            "ADD t2 mid 50 10", "STRIKE t1 63 0", "STRIKE t1 63 1",
            "STRIKE t2 62 2", "STRIKE lo 1 0", "STRIKE hi 100 100",
            "ADD top final 1 10000", "STRIKE top 100 100", "RANK 10",
            "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "13_edge_zero_neg_extremes", "boundary",
        "Zero values, negative accumulated score and clamped alert extremes.",
        [
            "INIT", "ADD z zero 100 0", "STRIKE z 1 0", "STRIKE z 2 0",
            "STRIKE z 3 0", "STRIKE z 100 100", "ADD q quad 100 0",
            "STRIKE q 1 0", "ADD zero zone 1 0", "QUERY - - 0",
            "RANK 5", "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "14_edge_single_and_ties", "boundary",
        "A one-target mission with status transitions and single-slot ranking.",
        [
            "INIT", "ADD only solo 100 0", "RANK 5", "QUERY solo active 0",
            "STRIKE only 100 100", "RANK 5", "QUERY solo active 0",
            "QUERY solo down 0", "UNDO", "RANK 1", "STATS", "QUIT",
        ],
    ))
    cases.append(add_case(
        "15_cf_early_exits", "control_flow",
        "Validation guards run before mutation and valid commands recover.",
        [
            "STRIKE ghost 1 0", "STRIKE ghost 0 0", "ADD a z 0 10",
            "ADD a z 10 10001", "ADD a z 10 10", "STRIKE a 0 0",
            "STRIKE a 63 0", "QUERY - active -1", "QUERY - active 0",
            "RANK 0", "RANK 1", "STATS", "QUIT extra", "QUIT",
        ],
    ))
    cases.append(add_case(
        "16_cf_loop_continue_break", "control_flow",
        "Many alternating filters, predicates and rank limits drive loop paths.",
        build_control_case(rng),
    ))
    cases.append(add_case(
        "17_err_syntax_args", "error_handling",
        "Malformed arity and numeric syntax are reported before valid recovery.",
        [
            "ADD", "ADD a z 1", "ADD a z x 10", "ADD a z 10 10 extra",
            "UPDATE", "UPDATE a", "UPDATE a difficulty", "REMOVE",
            "REMOVE a b", "STRIKE", "STRIKE a", "STRIKE a 1",
            "QUERY", "QUERY - active", "RANK", "RANK 1 2",
            "STATS now", "INIT", "ADD good z 5 10", "STATS",
            "QUIT extra", "QUIT",
        ],
    ))
    cases.append(add_case(
        "18_err_domain_recovery", "error_handling",
        "Domain, identifier and lookup failures are followed by successful work.",
        [
            "INIT", "ADD a z 0 10", "ADD a z 101 10", "ADD a z 50 -1",
            "ADD a z 50 10001", "ADD bad! z 50 10", "ADD a bad! 50 10",
            "ADD a z 50 10", "ADD a z 50 20", "UPDATE missing value 5",
            "UPDATE a color 5", "UPDATE a zone bad!", "UPDATE a difficulty 101",
            "UPDATE a value -1", "STRIKE missing 10 10", "ADD b z 90 100",
            "STRIKE b 1 0", "STRIKE b 1 0", "STRIKE c 1 0",
            "REMOVE missing", "REMOVE b", "UNDO", "STRIKE b 100 100",
            "UNDO", "STATS", "QUERY - - 0", "QUIT",
        ],
    ))
    cases.append(add_case(
        "19_stress_scale", "stress",
        "A 600-command scale run mixes 260 inserts, updates, hits and scans.",
        build_stress_scale(),
    ))
    cases.append(add_case(
        "20_stress_adversarial_churn", "stress",
        "Interleaved adds, updates, strikes, undos, removals and reports.",
        build_stress_churn(),
    ))
    return cases


def main():
    """Write inputs and the canonical manifest."""
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, ensure_ascii=False) + "\n",
        encoding="utf-8",
    )
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
