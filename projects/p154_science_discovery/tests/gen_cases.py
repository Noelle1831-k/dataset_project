"""Deterministic generator for the 22 semantic-preservation cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
FIELDS = ["physics", "chem", "bio", "astro", "geo", "quantum"]
STATES = ["OPEN", "LOCKED", "ARCHIVED"]


def j(*lines):
    return "\n".join(lines) + "\n"


def basic_cases():
    return [
        ("01_smoke_basic", "smoke", "add one experiment and read it back", j(
            "ADD_EXP 1 physics 1000 3",
            "LIST_EXP")),
        ("02_smoke_workflow", "smoke", "experiment, trial, stats chain", j(
            "ADD_EXP 7 bio 500 2",
            "ADD_TRIAL 7 70 100 4200",
            "ADD_TRIAL 7 71 200 8100",
            "STATS",
            "LIST_EXP bio",
            "TOP_EXP 2")),
        ("03_func_add_list", "functional", "multiple experiments and duplicate guard", j(
            "ADD_EXP 2 chem 400 5",
            "ADD_EXP 1 physics 900 4",
            "ADD_EXP 3 astro 100 9",
            "ADD_EXP 2 chem 400 5",
            "LIST_EXP",
            "LIST_EXP chem",
            "LIST_EXP nope")),
        ("04_func_trials_budget", "functional", "budget accumulation and remaining math", j(
            "ADD_EXP 5 geo 1000 6",
            "ADD_TRIAL 5 50 250 3000",
            "ADD_TRIAL 5 51 250 6000",
            "ADD_TRIAL 5 52 500 9000",
            "ADD_TRIAL 5 53 1 100",
            "LIST_EXP",
            "STATS")),
        ("05_func_states", "functional", "state machine legal and illegal transitions", j(
            "ADD_EXP 1 physics 500 3",
            "SET_STATE 1 LOCKED",
            "SET_STATE 1 OPEN",
            "SET_STATE 1 LOCKED",
            "SET_STATE 1 ARCHIVED",
            "SET_STATE 1 OPEN",
            "SET_STATE 1 LOCKED",
            "ADD_EXP 2 bio 500 3",
            "SET_STATE 2 ARCHIVED",
            "LIST_EXP")),
        ("06_func_undo", "functional", "undo reverts adds, trials and state changes", j(
            "ADD_EXP 1 physics 800 4",
            "ADD_EXP 2 chem 800 6",
            "ADD_TRIAL 1 10 120 4500",
            "ADD_TRIAL 2 20 220 7800",
            "SET_STATE 1 LOCKED",
            "UNDO 2",
            "LIST_EXP",
            "UNDO 3",
            "UNDO 9",
            "STATS")),
        ("07_func_ranking", "functional", "top-k ordering with tie breaks", j(
            "ADD_EXP 4 astro 900 2",
            "ADD_EXP 3 astro 900 7",
            "ADD_EXP 2 astro 900 1",
            "ADD_EXP 1 astro 900 5",
            "ADD_TRIAL 4 41 10 5000",
            "ADD_TRIAL 4 42 10 4000",
            "ADD_TRIAL 3 31 10 9000",
            "ADD_TRIAL 2 21 10 5000",
            "ADD_TRIAL 2 22 10 4000",
            "ADD_TRIAL 1 11 10 5000",
            "TOP_EXP 4",
            "TOP_EXP 1",
            "TOP_EXP 99")),
        ("08_func_stats", "functional", "median, outliers, avg floor division", j(
            "ADD_EXP 1 bio 300 3",
            "ADD_TRIAL 1 1 10 1000",
            "ADD_TRIAL 1 2 10 2499",
            "ADD_TRIAL 1 3 10 2500",
            "ADD_TRIAL 1 4 10 7500",
            "ADD_TRIAL 1 5 10 7501",
            "ADD_TRIAL 1 6 10 9999",
            "STATS")),
        ("09_func_fields_filter", "functional", "field-level filtering and aggregation", j(
            "ADD_EXP 1 physics 100 1",
            "ADD_EXP 2 physics 100 1",
            "ADD_EXP 3 chem 100 1",
            "ADD_EXP 4 chem 100 1",
            "ADD_TRIAL 1 11 10 2000",
            "ADD_TRIAL 2 21 10 3000",
            "ADD_TRIAL 3 31 10 3000",
            "ADD_TRIAL 4 41 10 1000",
            "LIST_EXP physics",
            "STATS")),
        ("10_func_cross_command", "functional", "undo then re-add then rank again", j(
            "ADD_EXP 9 quantum 600 8",
            "ADD_TRIAL 9 90 60 6000",
            "SET_STATE 9 LOCKED",
            "UNDO 1",
            "ADD_TRIAL 9 91 60 6100",
            "UNDO 1",
            "ADD_TRIAL 9 92 60 6200",
            "LIST_EXP quantum",
            "TOP_EXP 1",
            "STATS")),
    ]


def boundary_cases():
    return [
        ("11_edge_empty", "boundary", "blank and whitespace only stdin", "\n   \n\n\t\n"),
        ("12_edge_thresholds", "boundary", "exact cut points for yield and budget", j(
            "ADD_EXP 1 physics 100 10",
            "ADD_TRIAL 1 1 100 10000",
            "ADD_TRIAL 1 2 0 0",
            "ADD_TRIAL 1 3 1 1",
            "STATS",
            "ADD_EXP 2 physics 100 1",
            "ADD_TRIAL 2 4 0 2500",
            "ADD_TRIAL 2 5 0 7500",
            "ADD_TRIAL 2 6 0 2499",
            "ADD_TRIAL 2 7 0 7501",
            "STATS",
            "LIST_EXP")),
        ("13_edge_zero_neg_extremes", "boundary", "zero budgets and negative/overflow args", j(
            "ADD_EXP 1 physics 0 1",
            "ADD_TRIAL 1 1 0 5000",
            "ADD_TRIAL 1 2 0 5001",
            "ADD_EXP 2 physics -5 1",
            "ADD_EXP 3 physics 100 12",
            "ADD_EXP 4 physics 100 0",
            "ADD_TRIAL 1 3 -1 5",
            "ADD_TRIAL 1 4 1 -5",
            "ADD_TRIAL 1 5 1 10001",
            "ADD_TRIAL 1 6 999999999 1",
            "STATS",
            "LIST_EXP")),
        ("14_edge_single_and_ties", "boundary", "single experiment and all-numeric ties", j(
            "ADD_EXP 1 bio 20 2",
            "ADD_TRIAL 1 1 1 5000",
            "TOP_EXP 1",
            "TOP_EXP 5",
            "ADD_EXP 2 bio 20 2",
            "ADD_EXP 3 bio 20 2",
            "ADD_TRIAL 2 2 1 5000",
            "ADD_TRIAL 3 3 1 5000",
            "TOP_EXP 3",
            "STATS",
            "LIST_EXP")),
    ]


def control_cases():
    return [
        ("15_cf_early_exits", "control_flow", "guard clauses short circuit on bad input", j(
            "ADD_TRIAL 1 1 10 100",
            "UNDO 1 LIST_EXP",
            "TOP_EXP x",
            "STATS extra",
            "ADD_EXP 1 physics 100 5",
            "ADD_TRIAL 1 1 10 5000",
            "ADD_TRIAL 2 1 10 100",
            "ADD_EXP 1 physics 100 5",
            "QUIT",
            "ADD_EXP 99 physics 100 5")),
        ("16_cf_loop_continue_break", "control_flow", "iteration over filtered subsets", j(
            "ADD_EXP 1 a 100 1",
            "ADD_EXP 2 b 100 1",
            "ADD_EXP 3 a 100 1",
            "ADD_EXP 4 c 100 1",
            "ADD_EXP 5 b 100 1",
            "ADD_EXP 6 a 100 1",
            "ADD_TRIAL 1 11 1 1000",
            "ADD_TRIAL 2 22 1 2000",
            "ADD_TRIAL 3 33 1 3000",
            "ADD_TRIAL 4 44 1 4000",
            "ADD_TRIAL 5 55 1 5000",
            "ADD_TRIAL 6 66 1 6000",
            "LIST_EXP a",
            "LIST_EXP b",
            "LIST_EXP c",
            "LIST_EXP d",
            "TOP_EXP 6",
            "STATS")),
    ]


def error_cases():
    return [
        ("17_err_syntax_args", "error_handling", "malformed arities and tokens", j(
            "ADD_EXP",
            "ADD_EXP 1 p 10",
            "ADD_EXP 1 p ten 3",
            "ADD_EXP x p 10 3",
            "ADD_EXP 1 p 10 3 extra",
            "ADD_TRIAL 1 2 3",
            "SET_STATE 1",
            "SET_STATE 1 bogus",
            "UNDO",
            "UNDO 0",
            "UNDO -2",
            "TOP_EXP",
            "TOP_EXP 0",
            "STATS 1",
            "BOGUS 1 2 3")),
        ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", j(
            "ADD_EXP 1 physics 100 5",
            "ADD_EXP 1 physics 100 5",
            "ADD_TRIAL 2 10 10 500",
            "ADD_TRIAL 1 10 200 500",
            "ADD_EXP 2 chem 50 4",
            "ADD_TRIAL 1 20 10 6000",
            "ADD_TRIAL 1 20 10 6000",
            "SET_STATE 2 ARCHIVED",
            "ADD_TRIAL 2 21 10 7000",
            "LIST_EXP",
            "UNDO 1",
            "LIST_EXP",
            "STATS")),
        ("19_err_undo_recovery", "error_handling", "undo past history then continue cleanly", j(
            "ADD_EXP 1 physics 100 5",
            "UNDO 50",
            "ADD_TRIAL 1 1 10 5000",
            "UNDO 5",
            "ADD_TRIAL 1 1 10 5000",
            "UNDO 1",
            "ADD_EXP 2 bio 100 2",
            "LIST_EXP",
            "STATS")),
    ]


def stress_scale(rng):
    lines = []
    n_exp = 40
    for i in range(1, n_exp + 1):
        f = FIELDS[i % len(FIELDS)]
        lines.append("ADD_EXP %d %s %d %d" % (i, f, rng.randint(0, 20000), rng.randint(1, 10)))
    tid = 1000
    for i in range(1, n_exp + 1):
        for _ in range(rng.randint(0, 4)):
            tid += 1
            lines.append("ADD_TRIAL %d %d %d %d" % (
                i, tid, rng.randint(0, 400), rng.randint(0, 10000)))
    for _ in range(120):
        pick = rng.randint(0, 6)
        if pick == 0:
            lines.append("LIST_EXP")
        elif pick == 1:
            lines.append("LIST_EXP " + rng.choice(FIELDS))
        elif pick == 2:
            lines.append("TOP_EXP %d" % rng.randint(1, 12))
        elif pick == 3:
            lines.append("STATS")
        elif pick == 4:
            lines.append("SET_STATE %d %s" % (rng.randint(1, n_exp), rng.choice(STATES)))
        elif pick == 5:
            lines.append("UNDO %d" % rng.randint(1, 4))
        else:
            eid = rng.randint(1, n_exp)
            tid += 1
            lines.append("ADD_TRIAL %d %d %d %d" % (
                eid, tid, rng.randint(0, 300), rng.randint(0, 10000)))
    return j(*lines)


def stress_churn(rng):
    lines = []
    alive = []
    tid = 500
    for step in range(700):
        pick = rng.randint(0, 9)
        if pick <= 2:
            eid = step + 1
            lines.append("ADD_EXP %d %s %d %d" % (
                eid, rng.choice(FIELDS), rng.randint(100, 5000), rng.randint(1, 10)))
            alive.append(eid)
        elif pick <= 5 and len(alive) > 0:
            eid = rng.choice(alive)
            tid += 1
            lines.append("ADD_TRIAL %d %d %d %d" % (
                eid, tid, rng.randint(0, 250), rng.randint(0, 10000)))
        elif pick == 6 and len(alive) > 0:
            lines.append("SET_STATE %d %s" % (rng.choice(alive), rng.choice(STATES)))
        elif pick == 7:
            lines.append("UNDO %d" % rng.randint(1, 6))
        elif pick == 8:
            lines.append("TOP_EXP %d" % rng.randint(1, 8))
        else:
            lines.append(rng.choice(["LIST_EXP", "STATS", "RESET"] + [
                "LIST_EXP " + rng.choice(FIELDS) for _ in range(1)]))
    lines.append("TOP_EXP 10")
    lines.append("STATS")
    return j(*lines)


def main():
    rng = random.Random(2026)
    os.makedirs(CASES, exist_ok=True)
    cases = []
    cases.extend(basic_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(("19_stress_scale", "stress", "600+ deterministic commands at scale",
                  stress_scale(rng)))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "interleaved add/update/undo/query churn", stress_churn(rng)))
    cases.append(("21_func_multi_field_stats", "functional",
                  "per-field sums and lexicographic tie break", j(
                      "ADD_EXP 1 zeta 100 1",
                      "ADD_EXP 2 alpha 100 1",
                      "ADD_EXP 3 zeta 100 1",
                      "ADD_TRIAL 1 11 10 2500",
                      "ADD_TRIAL 2 22 10 2500",
                      "STATS",
                      "TOP_EXP 2",
                      "LIST_EXP zeta")))
    cases.append(("22_cf_mixed_branch", "control_flow",
                  "branchy sequence of failures and successes", j(
                      "ADD_EXP 1 physics 100 1",
                      "SET_STATE 1 ARCHIVED",
                      "ADD_TRIAL 1 1 5 50",
                      "SET_STATE 1 LOCKED",
                      "ADD_TRIAL 1 1 5 50",
                      "UNDO 1",
                      "SET_STATE 1 OPEN",
                      "ADD_TRIAL 1 1 5 50",
                      "ADD_EXP 2 physics 100 1",
                      "SET_STATE 1 LOCKED",
                      "ADD_TRIAL 1 2 5 50",
                      "UNDO 1",
                      "TOP_EXP 3",
                      "STATS")))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p154_science_discovery",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, content in cases:
        inp = os.path.join(CASES, cid + ".in")
        with open(inp, "w", encoding="utf-8") as fh:
            fh.write(content)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
