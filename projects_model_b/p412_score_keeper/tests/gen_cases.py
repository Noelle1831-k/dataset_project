"""Generate the deterministic 20-case Model-B scorekeeper conformance suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
SEED = 7777


def write_case(case_id, tag, description, text):
    """Write one .in file and return its manifest record."""
    name = case_id + ".in"
    path = os.path.join(CASES_DIR, name)
    body = text.strip("\n") + "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def basic_smoke():
    return """REGISTER team=Alpha
REGISTER team=Beta
UPDATE team=Alpha delta=7 ticks=3
UPDATE team=Beta delta=4 ticks=2
FILTER sort=score order=desc
LEADERBOARD top=2
REPORT
EXIT"""


def workflow_smoke():
    return """REGISTER team=Red
REGISTER team=Blue
UPDATE team=Red delta=12 ticks=5
UPDATE team=Blue delta=9 ticks=4
ROLLBACK steps=1
FILTER sort=ticks order=asc
REPORT
QUIT"""


def functional_register_update():
    return """REGISTER team=A1
REGISTER team=A2
UPDATE team=A1 delta=0 ticks=0
UPDATE team=A2 delta=25 ticks=7
UPDATE team=A1 delta=-3 ticks=2
FILTER team_extra=A1
QUERY team=A1
UPDATE team=A1 delta=6 ticks=1
REPORT"""


def functional_filter_bounds():
    return """REGISTER team=North
REGISTER team=South
REGISTER team=East
UPDATE team=North delta=9 ticks=4
UPDATE team=South delta=2 ticks=8
UPDATE team=East delta=9 ticks=2
FILTER min_score=2 max_score=9 sort=score order=asc limit=2
FILTER min_score=9 max_score=9 sort=name order=desc
FILTER min_score=10 max_score=100 limit=5"""


def functional_sort_ties():
    return """REGISTER team=aa
REGISTER team=ab
REGISTER team=ba
REGISTER team=bb
UPDATE team=aa delta=5 ticks=2
UPDATE team=ab delta=5 ticks=4
UPDATE team=ba delta=5 ticks=2
UPDATE team=bb delta=8 ticks=1
FILTER sort=score order=desc
FILTER sort=score order=asc
FILTER sort=ticks order=desc limit=3"""


def functional_leaderboard():
    return """REGISTER team=One
REGISTER team=Two
REGISTER team=Three
REGISTER team=Four
UPDATE team=One delta=10 ticks=2
UPDATE team=Two delta=10 ticks=5
UPDATE team=Three delta=6 ticks=9
UPDATE team=Four delta=10 ticks=5
LEADERBOARD
LEADERBOARD top=4
LEADERBOARD top=1"""


def functional_rollback_chain():
    return """REGISTER team=A
REGISTER team=B
UPDATE team=A delta=4 ticks=1
UPDATE team=B delta=9 ticks=3
UPDATE team=A delta=8 ticks=2
ROLLBACK steps=1
REPORT
ROLLBACK steps=2
FILTER sort=name order=asc
UPDATE team=B delta=7 ticks=4
ROLLBACK steps=99
REPORT"""


def functional_report_stats():
    return """REGISTER team=T0
REGISTER team=T1
REGISTER team=T2
REGISTER team=T3
REGISTER team=T4
REGISTER team=T5
REGISTER team=T6
REGISTER team=T7
REGISTER team=T8
REGISTER team=T9
UPDATE team=T0 delta=0 ticks=0
UPDATE team=T1 delta=1 ticks=1
UPDATE team=T2 delta=2 ticks=2
UPDATE team=T3 delta=3 ticks=3
UPDATE team=T4 delta=4 ticks=4
UPDATE team=T5 delta=5 ticks=5
UPDATE team=T6 delta=6 ticks=6
UPDATE team=T7 delta=7 ticks=7
UPDATE team=T8 delta=8 ticks=8
UPDATE team=T9 delta=9 ticks=9
REPORT"""


def functional_cross_state():
    return """REGISTER team=Hawks
REGISTER team=Owls
UPDATE team=Hawks delta=3 ticks=2
UPDATE team=Owls delta=6 ticks=1
ROLLBACK steps=1
UPDATE team=Owls delta=2 ticks=3
FILTER min_score=3 sort=ticks order=desc
LEADERBOARD top=2
ROLLBACK steps=1
UPDATE team=Hawks delta=9 ticks=5
REPORT"""


def functional_case_and_bounds():
    return """register TEAM=zeta
ReGiStEr team=alpha
update TEAM=zeta DELTA=6 TICKS=2
FILTER SORT=name ORDER=asc LIMIT=1
FILTER limit=2 sort=ticks order=desc
LEADERBOARD top=2"""


def edge_empty():
    return """

FILTER
LEADERBOARD
REPORT
FILTER limit=0
LEADERBOARD top=64
"""


def edge_thresholds():
    return """REGISTER team=A
REGISTER team=B
REGISTER team=C
UPDATE team=A delta=10 ticks=1
UPDATE team=B delta=5 ticks=1
UPDATE team=C delta=5 ticks=1
FILTER min_score=5 max_score=5
FILTER min_score=6 max_score=5
FILTER min_score=0 max_score=10 limit=0
FILTER min_score=0 max_score=10 limit=3
LEADERBOARD top=0
LEADERBOARD top=1
LEADERBOARD top=64
REPORT"""


def edge_extremes():
    return """REGISTER team=Zero
UPDATE team=Zero delta=0 ticks=0
UPDATE team=Zero delta=-1 ticks=0
UPDATE team=Zero delta=1000 ticks=1000
UPDATE team=Zero delta=-1000 ticks=0
UPDATE team=Zero delta=-1 ticks=1
UPDATE team=Zero delta=abc ticks=1
UPDATE team=Zero delta=1000000000000 ticks=0
UPDATE team=Zero delta=-1001 ticks=0
UPDATE team=Zero delta=0 ticks=1000
REPORT"""


def edge_single_ties():
    return """REGISTER team=Only
UPDATE team=Only delta=1 ticks=1
FILTER
LEADERBOARD top=1
ROLLBACK steps=0
ROLLBACK steps=1
FILTER
REPORT"""


def control_early_exit():
    return """REGISTER team=Keep
UPDATE team=Keep delta=2 ticks=1
EXIT surprise=1
QUIT top=2
NOPE
UPDATE team=Keep delta=3 ticks=2
REPORT
FILTER sort=score order=desc"""


def control_loop_guards():
    return """
REGISTER team=Loop

UPDATE team=Loop delta=5 ticks=2
ROLLBACK steps=9
UPDATE team=Loop delta=6 ticks=3
ROLLBACK steps=1
UPDATE team=Missing delta=4 ticks=2
FILTER
LEADERBOARD top=1
REPORT"""


def error_syntax_args():
    return """REGISTER
REGISTER team=A extra=1
REGISTER team=
REGISTER team=A team=B
UPDATE team=A delta=abc ticks=2
UPDATE team=A delta=2 ticks=abc
FILTER sort=bad
FILTER min_score=x max_score=9
FILTER min_score=4 max_score=3
LEADERBOARD top=0
LEADERBOARD top=65
REPORT extra=1
BOGUS
REGISTER team=A
UPDATE team=A delta=2 ticks=1
REPORT"""


def error_domain_recovery():
    return """REGISTER team=A
REGISTER team=A
ROLLBACK steps=1
UPDATE team=Ghost delta=1 ticks=1
UPDATE team=A delta=-1 ticks=0
UPDATE team=A delta=1001 ticks=0
UPDATE team=A delta=0 ticks=1001
UPDATE team=Bad! delta=1 ticks=0
UPDATE team=A delta=4 ticks=2
UPDATE team=A delta=-2 ticks=1
ROLLBACK steps=1
FILTER
REPORT"""


def stress_scale(rng):
    lines = []
    for index in range(20):
        lines.append("REGISTER team=T%02d" % index)
    for step in range(600):
        team = "T%02d" % rng.randint(0, 19)
        delta = rng.randint(0, 20)
        ticks = rng.randint(0, 4)
        lines.append("UPDATE team=%s delta=%d ticks=%d" % (team, delta, ticks))
        if step % 100 == 99:
            lines.append("FILTER sort=score order=desc limit=5")
        if step % 150 == 149:
            lines.append("LEADERBOARD top=3")
    lines.append("REPORT")
    lines.append("ROLLBACK steps=25")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


def stress_churn(rng):
    lines = []
    for index in range(12):
        lines.append("REGISTER team=C%02d" % index)
    for step in range(420):
        pick = rng.randint(0, 99)
        if pick < 55:
            team = "C%02d" % rng.randint(0, 11)
            lines.append("UPDATE team=%s delta=%d ticks=%d" %
                         (team, rng.randint(0, 9), rng.randint(0, 3)))
        elif pick < 65:
            lines.append("ROLLBACK steps=%d" % rng.randint(0, 6))
        elif pick < 76:
            lines.append("FILTER min_score=%d sort=score order=desc limit=%d" %
                         (rng.randint(0, 20), rng.randint(0, 5)))
        elif pick < 84:
            lines.append("LEADERBOARD top=%d" % rng.randint(1, 5))
        elif pick < 89:
            lines.append("REPORT")
        elif pick < 94:
            lines.append("REGISTER team=C%02d" % rng.randint(0, 11))
        else:
            lines.append("UPDATE team=Ghost delta=%d ticks=1" %
                         rng.randint(0, 4))
    lines.append("FILTER sort=ticks order=desc limit=10")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                  "Register, update, filter, rank and report.",
                  basic_smoke()))
    cases.append(("02_smoke_workflow", "smoke",
                  "Two-team workflow with a rollback and QUIT.",
                  workflow_smoke()))
    cases.append(("03_func_register_update", "functional",
                  "Register/update branches including a rejected extra key.",
                  functional_register_update()))
    cases.append(("04_func_filter_bounds", "functional",
                  "Inclusive filter thresholds and deterministic ordering.",
                  functional_filter_bounds()))
    cases.append(("05_func_sort_ties", "functional",
                  "Equal scores and ticks exercise tie-breaking.",
                  functional_sort_ties()))
    cases.append(("06_func_leaderboard", "functional",
                  "Score, tick and name ranking with top-K cuts.",
                  functional_leaderboard()))
    cases.append(("07_func_rollback_chain", "functional",
                  "Repeated rollback chains and insufficient history.",
                  functional_rollback_chain()))
    cases.append(("08_func_report_stats", "functional",
                  "Ten-team integer mean, median, p90 and outlier rollup.",
                  functional_report_stats()))
    cases.append(("09_func_cross_state", "functional",
                  "Rollback followed by new updates and ranking.",
                  functional_cross_state()))
    cases.append(("10_func_case_insensitive", "functional",
                  "Case-insensitive commands, keys and bounded list output.",
                  functional_case_and_bounds()))
    cases.append(("11_edge_empty", "boundary",
                  "All query/report commands against an empty registry.",
                  edge_empty()))
    cases.append(("12_edge_thresholds", "boundary",
                  "Exact score equality, reversed bounds and top limits.",
                  edge_thresholds()))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "Zero deltas, signed extremes, type errors and tick bounds.",
                  edge_extremes()))
    cases.append(("14_edge_single_ties", "boundary",
                  "Single-team registry plus zero-step and full rollback.",
                  edge_single_ties()))
    cases.append(("15_cf_early_exits", "control_flow",
                  "Guarded EXIT/QUIT variants continue or terminate.",
                  control_early_exit()))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "Blank and guarded lines are skipped before valid recovery.",
                  control_loop_guards()))
    cases.append(("17_err_syntax_args", "error_handling",
                  "Malformed syntax and bad arguments recover on later lines.",
                  error_syntax_args()))
    cases.append(("18_err_domain_recovery", "error_handling",
                  "Duplicate, missing, negative and out-of-range updates recover.",
                  error_domain_recovery()))

    rng = random.Random(SEED)
    cases.append(("19_stress_scale", "stress",
                  "600 deterministic updates with periodic filters and reports.",
                  stress_scale(rng)))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "420 interleaved update, rollback, query and bad-command cycles.",
                  stress_churn(rng)))
    return cases


def main():
    """Create cases and manifest from the fixed seed."""
    os.makedirs(CASES_DIR, exist_ok=True)
    records = []
    for case_id, tag, description, text in build_cases():
        records.append(write_case(case_id, tag, description, text))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p412_score_keeper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(records), "cases")


if __name__ == "__main__":
    main()
