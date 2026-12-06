"""Deterministic 21-case semantic-preservation suite generator."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def build_cases():
    cases = []

    def add(name, tag, text, description):
        cases.append((name, tag, text.strip() + "\n", description))

    add("01_smoke_basic", "smoke", """
INIT 5 120 20
ADD 1 Sword 4 7 1 1
ADD 2 Fireball 6 10 2 2
PLAN 1 2
PLAN 2 1
STATS
""", "Initialize, register two skills, allocate points and print statistics.")
    add("02_smoke_workflow", "smoke", """
INIT 10 450 30
ADD 1 Blade 5 8 1 1
ADD 2 Shield 7 4 2 3
ADD 3 Bolt 6 12 3 4
PLAN 1 2
PLAN 2 1
LIST 0 99999
TOP 3
STATS
UNDO
STATS
QUIT
""", "Full create-filter-rank-stat-undo workflow with an explicit quit.")
    add("03_func_catalog_crud", "functional", """
INIT 8 200 40
ADD 10 Alpha 3 4 1 1
ADD 20 Beta 6 9 2 2
ADD 30 Gamma 4 7 3 3
LIST 0 100
PLAN 10 1
LIST 0 6
""", "Catalog creation, duplicate rejection and ascending-id listing.")
    add("04_func_plan_scaling", "functional", """
INIT 12 900 60
ADD 5 Focus 5 6 2 2
ADD 9 Power 8 14 4 5
PLAN 5 1
PLAN 9 2
PLAN 5 3
STATS
PLAN 9 0
STATS
""", "Rank increases, replacement allocation and a full refund to rank zero.")
    add("05_func_undo_catalog", "functional", """
INIT 4 0 20
ADD 1 One 2 3 1 1
UNDO
PLAN 1 1
ADD 2 Two 3 5 2 1
PLAN 2 2
UNDO
UNDO
LIST 0 20
STATS
""", "Undo registration and allocation while preserving earlier state.")
    add("06_func_list_filters", "functional", """
INIT 7 0 100
ADD 1 A 2 4 1 1
ADD 2 B 5 9 2 1
ADD 3 C 8 13 2 2
ADD 4 D 11 17 3 4
PLAN 2 1
PLAN 3 2
PLAN 4 1
LIST 0 5
LIST 2 8
LIST 3 100
LIST 1 0
""", "Inclusive tier and cost filters with empty and multi-row results.")
    add("07_func_top_tiebreak", "functional", """
INIT 20 0 500
ADD 4 Four 10 10 2 1
ADD 2 Two 10 20 1 1
ADD 9 Nine 10 20 1 1
ADD 7 Seven 10 30 2 1
PLAN 4 1
PLAN 2 1
PLAN 9 1
PLAN 7 1
TOP 10
TOP 2
""", "Score ranking with equal-score ascending-id tie-breaks.")
    add("08_func_stats_synergy", "functional", """
INIT 15 321 70
ADD 1 S1 5 7 2 1
ADD 2 S2 6 8 2 1
ADD 3 S3 7 9 3 1
ADD 4 S4 8 10 3 1
PLAN 1 2
PLAN 2 1
PLAN 3 1
PLAN 4 2
STATS
PLAN 1 0
STATS
""", "Tier bonus and set synergy across multiple learned skills.")
    add("09_func_cross_state", "functional", """
INIT 9 50 30
ADD 1 Core 4 6 1 1
PLAN 1 2
STATS
INIT 3 10 8
ADD 2 Fresh 5 12 2 1
PLAN 2 1
LIST 0 10
PLAN 1 1
STATS
""", "A second INIT clears catalog, builds, points and history.")
    add("10_func_multi_undo", "functional", """
INIT 6 0 50
ADD 1 AA 3 5 1 1
ADD 2 BB 7 11 2 2
PLAN 1 2
PLAN 2 1
UNDO
UNDO
UNDO
UNDO
LIST 0 50
STATS
""", "Deep undo chain beyond the registration point and empty recovery.")
    add("11_edge_empty", "boundary", "\n   \n\t\n\n", "Blank and whitespace-only stream terminates at EOF.")
    add("12_edge_thresholds", "boundary", """
INIT 2 0 10
ADD 1 Exact 10 7 1 2
PLAN 1 1
TOP 1
ADD 2 cap Cap 1 1 5 1
PLAN 2 5
PLAN 1 5
STATS
""", "Exact requirement, exact point budget, exact maximum rank and cap.")
    add("13_edge_zero_neg_extremes", "boundary", """
INIT 0 0 0
INIT -1 -2 -3
INIT 100 1000000000 1000000000
ADD 0 Z 1 1 1 1
ADD 1000001 Z 1 1 1 1
ADD 1 negcost Z 0 1 1 1
ADD 1 negpow Z 1 -1 1 1
ADD 1 lowtier Z 1 1 0 1
ADD 1 hightier Z 1 1 6 1
ADD 1 lowreq Z 1 1 1 0
PLAN 1 -1
PLAN 1 0
TOP -1
TOP 201
LIST -1 0
LIST 0 -1
""", "Zero, negative and upper-bound parse failures followed by valid extremes.")
    add("14_edge_single_ties", "boundary", """
INIT 1 0 20
ADD 8 Eight 1 20 1 1
ADD 3 Three 1 20 3 1
ADD 5 Five 1 20 2 1
PLAN 8 1
PLAN 3 1
PLAN 5 1
TOP 0
TOP 9
LIST 3 1
STATS
""", "Single-row filters, k beyond population, k zero and three-way ties.")
    add("15_edge_growth_bounds", "boundary", """
INIT 100 1000000000 1000000
ADD 999999 abcdefghijklmnopqrstuvwxyz12345 100000 100000 5 100
PLAN 999999 5
PLAN 999999 0
PLAN 999999 5
TOP 1
STATS
""", "Maximum legal identifiers, cost and 31-character name at growth bounds.")
    add("16_cf_early_exits", "control_flow", """
INIT 5 0 10
ADD 1 Early 2 4 1 1
QUIT
ADD 2 ignored Ignored 3 8 1 1
PLAN 2 1
STATS
""", "QUIT short-circuits all remaining input after committed work.")
    add("17_cf_recovery_loop", "control_flow", """
INIT 3 0 9
BOGUS
PLAN 9 1
ADD 1 A 3 6 1 1
PLAN 1 9
ADD 1 A 3 6 1 1
PLAN 1 1
TOP 4
UNDO
LIST 0 9
QUIT
""", "Invalid and valid commands alternate before a terminating quit.")
    add("18_err_syntax_args", "error_handling", """
BOGUS
INIT
INIT 1 2
INIT x 2 3
ADD 1 bad! 5 5 1 1
ADD 1 onlyname
ADD x name 1 1 1 1
PLAN
PLAN x 1
LIST x 5
LIST 0
TOP extra
STATS extra
UNDO extra
""", "Unknown verbs, arity errors, malformed integers and invalid names.")
    add("19_err_domain_recovery", "error_handling", """
INIT 1 0 5
UNDO
ADD 1 High 10 5 1 2
PLAN 1 1
ADD 1 Dup 1 1 1 1
PLAN 99 1
PLAN 1 6
ADD 2 Costly 10 8 1 1
PLAN 2 1
ADD 3 Fine 2 3 1 1
PLAN 3 1
UNDO
STATS
""", "Domain failures followed by successful recovery and undo.")
    add("20_stress_scale", "stress", make_scale(), "Five hundred deterministic plan, filter, rank, stats and undo operations.")
    add("21_stress_adversarial_churn", "stress", make_churn(), "Four hundred interleaved adds, up/down allocation, undo and queries.")
    return cases


def make_scale():
    lines = ["INIT 80 500000 1000000000"]
    ids = []
    for i in range(1, 121):
        skill_id = i * 3
        ids.append(skill_id)
        lines.append("ADD %d S%d %d %d %d %d" % (
            skill_id, i, 20 + (i % 9) * 5, 5 + (i * 7) % 80,
            1 + (i % 5), 1 + (i % 70)))
    for _ in range(450):
        pick = RNG.random()
        skill_id = ids[RNG.randrange(len(ids))]
        if pick < 0.55:
            lines.append("PLAN %d %d" % (skill_id, RNG.randint(0, 5)))
        elif pick < 0.67:
            lines.append("UNDO")
        elif pick < 0.80:
            lines.append("LIST %d %d" % (RNG.randint(0, 5), RNG.randint(0, 300)))
        elif pick < 0.91:
            lines.append("TOP %d" % RNG.randint(0, 8))
        else:
            lines.append("STATS")
    return "\n".join(lines)


def make_churn():
    lines = ["INIT 30 0 50000"]
    ids = []
    for i in range(1, 41):
        skill_id = i
        ids.append(skill_id)
        lines.append("ADD %d C%d %d %d %d %d" % (
            skill_id, i, 10 + (i % 7) * 5, 4 + (i * 3) % 40,
            1 + (i % 5), 1 + (i % 25)))
    for _ in range(400):
        pick = RNG.random()
        if pick < 0.34:
            lines.append("PLAN %d %d" % (ids[RNG.randrange(len(ids))],
                                         RNG.randint(0, 3)))
        elif pick < 0.56:
            lines.append("UNDO")
        elif pick < 0.69:
            lines.append("LIST %d %d" % (RNG.randint(0, 5), RNG.randint(0, 60)))
        elif pick < 0.82:
            lines.append("TOP %d" % RNG.randint(0, 5))
        elif pick < 0.94:
            lines.append("STATS")
        else:
            lines.append("ADD %d dup Dup 1 1 1 1" % ids[RNG.randrange(len(ids))])
    return "\n".join(lines)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for name, tag, text, description in cases:
        in_path = CASES / (name + ".in")
        in_path.write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": name, "tag": tag, "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p048_character_development_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
