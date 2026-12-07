"""Deterministic case generator: writes tests/cases/*.in and tests/manifest.json."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
SPORTS = ["run", "swim", "jump", "lift"]
rng = random.Random(2026)


def build_scale():
    lines = []
    ids = list(range(1, 81))
    for _ in range(600):
        pick = rng.randint(0, 11)
        rid = rng.choice(ids)
        if pick < 4:
            lines.append("ADD %d ath%d run %d %d" % (rid, rng.randint(1, 20), rng.randint(0, 1000), rng.randint(0, 5000)))
        elif pick < 6:
            lines.append("UPDATE %d %d %d" % (rid, rng.randint(0, 1000), rng.randint(0, 5000)))
        elif pick < 7:
            lines.append("DEL %d" % rid)
        elif pick < 9:
            lines.append("UNDO")
        elif pick < 10:
            lo = rng.randint(0, 500)
            lines.append("QUERY %s %d %d" % (rng.choice(SPORTS), lo, lo + rng.randint(0, 500)))
        elif pick < 11:
            lines.append("RANK %d %s" % (rng.randint(1, 10), rng.choice(SPORTS)))
        else:
            lines.append("DRILL %s %d" % (rng.choice(SPORTS), rng.randint(0, 300)))
        if pick % 5 == 0:
            lines.append("STATS %s" % rng.choice(SPORTS))
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_churn():
    lines = []
    ids = list(range(100, 160))
    for step in range(440):
        pick = rng.randint(0, 9)
        rid = rng.choice(ids)
        if pick < 3:
            lines.append("ADD %d a%d %s %d %d" % (rid, rid % 10, rng.choice(SPORTS), rng.randint(0, 1000), rng.randint(0, 6000)))
        elif pick < 5:
            lines.append("UPDATE %d %d %d" % (rid, rng.randint(0, 1000), rng.randint(0, 6000)))
        elif pick < 6:
            lines.append("DEL %d" % rid)
        elif pick < 8:
            lines.append("UNDO")
        elif pick < 9:
            lines.append("QUERY %s %d 1000" % (rng.choice(SPORTS), rng.randint(0, 900)))
        else:
            lines.append("RANK %d" % rng.randint(1, 8))
        if step % 37 == 0:
            lines.append("ADD 999999 x run 5 5")
        if step % 53 == 0:
            lines.append("ADD 12 a run 500 100")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


CASES = []


def case(cid, tag, desc, lines):
    CASES.append({"id": cid, "tag": tag, "description": desc, "lines": lines})


case("01_smoke_basic", "smoke", "Minimal add/query/stats/rank round trip",
     ["ADD 1 alice run 780 1200", "ADD 2 bob swim 640 800",
      "QUERY run 0 1000", "STATS", "RANK 2", "QUIT"])

case("02_smoke_workflow", "smoke", "Add, update, delete and undo across one sport",
     ["ADD 1 alice run 700 600", "ADD 2 bob jump 800 900",
      "UPDATE 1 750 640", "DEL 2", "UNDO", "STATS", "QUERY jump 0 1000", "QUIT"])

case("03_func_add_query", "functional", "Range scans per sport with descending score order",
     ["ADD 10 zoe run 500 100", "ADD 11 yuan run 900 200", "ADD 12 xena swim 900 300",
      "ADD 13 wade lift 300 400", "QUERY run 400 1000", "QUERY swim 900 900",
      "QUERY lift 0 299", "QUERY jump 0 1000", "STATS run", "QUIT"])

case("04_func_update_del", "functional", "Update to extremes then delete and restore",
     ["ADD 5 alpha run 100 1000", "UPDATE 5 950 1500", "UPDATE 5 0 0", "STATS run",
      "DEL 5", "STATS", "UNDO", "STATS", "UNDO", "QUERY run 0 1000", "QUIT"])

case("05_func_undo_replay", "functional", "Inverse replay of add, update and delete",
     ["ADD 1 alpha run 100 100", "ADD 2 beta run 200 200", "UPDATE 1 300 300",
      "DEL 2", "UNDO", "UNDO", "UNDO", "STATS", "UNDO", "UNDO", "STATS", "QUIT"])

case("06_func_rank_sport", "functional", "Global versus sport-filtered top-K ranking",
     ["ADD 1 a run 500 100", "ADD 2 b swim 900 100", "ADD 3 c run 900 100",
      "ADD 4 d swim 100 100", "RANK 3", "RANK 2 run", "RANK 5 swim", "RANK 1 lift", "QUIT"])

case("07_func_rank_ties", "functional", "Equal scores resolved by ascending id",
     ["ADD 28 h run 700 100", "ADD 21 a run 700 100", "ADD 24 d run 701 100",
      "ADD 26 f run 700 100", "ADD 22 b swim 700 100", "ADD 23 c run 699 100",
      "RANK 4", "RANK 10", "RANK 3 swim", "QUIT"])

case("08_func_stats_median_even", "functional", "Even-count median floor and outlier count",
     ["ADD 1 a run 100 1000", "ADD 2 b run 201 2000", "ADD 3 c run 500 3000",
      "ADD 4 d run 1000 4000", "STATS", "STATS run", "STATS swim", "QUIT"])

case("09_func_drill_knapsack", "functional", "Budgeted knapsack drill selection",
     ["ADD 1 a run 100 400", "ADD 2 b run 300 900", "ADD 3 c run 400 500",
      "ADD 4 d run 350 200", "DRILL run 16", "DRILL run 1000", "DRILL run 0",
      "DRILL swim 50", "DRILL run 5", "QUIT"])

case("10_func_cross_state", "functional", "Cross-command state carried through every op",
     ["ADD 100 a run 400 900", "ADD 101 b swim 800 1500", "ADD 102 c jump 650 300",
      "QUERY run 0 1000", "UPDATE 100 900 1200", "RANK 2", "DEL 102", "STATS",
      "UNDO", "UNDO", "DRILL run 40", "STATS jump", "QUIT"])

case("11_edge_empty", "boundary", "Whitespace-padded empty store statistics",
     ["", "   ", "\t", "STATS", "", "STATS run", "QUERY run 0 1000", "", "QUIT"])

case("12_edge_thresholds", "boundary", "Exact 0/1000 score, id and budget boundaries",
     ["ADD 1 a run 0 0", "ADD 100000 b run 1000 100000", "QUERY run 0 0",
      "QUERY run 1000 1000", "QUERY run 0 1000", "RANK 128", "STATS",
      "DRILL run 1000", "DRILL run 0", "UNDO", "QUIT"])

case("13_edge_zero_neg_extremes", "boundary", "Negative and out-of-range integer tokens",
     ["ADD -1 a run 500 100", "ADD 0 a run 500 100", "ADD 1 a run -5 100",
      "ADD 2 a run 500 -1", "ADD 3 a run 0 0", "ADD 4 b run 0 100",
      "STATS", "RANK 2", "ADD 5 c run +5 10", "UNDO", "STATS", "QUIT"])

case("14_edge_single_and_ties", "boundary", "Single record and tie-heavy undo drain",
     ["ADD 7 solo lift 555 777", "STATS", "RANK 1", "QUERY lift 555 555",
      "DRILL lift 8", "DRILL lift 9", "UNDO", "STATS", "UNDO", "STATS", "UNDO", "QUIT"])

case("15_cf_early_exits", "control_flow", "Guard clauses reject malformed arity before QUIT",
     ["ADD 1 a run 500 100", "ADD 1 b run 500 100 extra", "QUERY run 0",
      "RANK", "STATS run extra", "DEL", "DRILL run", "ADD 2 c run 600 200",
      "QUIT", "ADD 9 late run 100 100", "STATS", "QUIT"])

case("16_cf_loop_continue_break", "control_flow", "Blank-line continue, unknown words, EOF exit",
     ["", "   ", "ADD 1 a run 500 100", "", "NOPE", "", "ADD 2 b run 500 200",
      "QUERY run 0 1000", "\t", "STATS", "", "QUIT", "STATS"])

case("17_err_syntax_args", "error_handling", "Syntax and arity faults then clean stats",
     ["ADD", "ADD one a run 10 10", "ADD 1 a run ten 10", "ADD 1 a run 10 abc",
      "UPDATE 1", "UPDATE one 1 1", "DEL 1 2", "QUERY run 10 5", "QUERY run abc 5",
      "RANK abc", "RANK 0", "STATS badsport", "DRILL run abc", "DRILL badsport 5",
      "FOO", "STATS", "QUIT"])

case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
     ["ADD 1 a run 100 100", "ADD 1 b run 200 100", "UPDATE 9 500 100",
      "DEL 9", "ADD 2 b swim 300 200", "QUERY swim 200 400", "UPDATE 2 500 250",
      "STATS swim", "ADD 200000 c run 1 1", "ADD 3 c run 1001 1",
      "ADD 4 d moon 100 1", "ADD 5 this_athlete_name_is_far_too_long run 10 10",
      "ADD 6 ok run 600 600", "RANK 2 swim", "STATS", "QUIT"])

case("19_stress_scale", "stress", "600 deterministic mixed commands over 80 ids", build_scale())

case("20_stress_adversarial_churn", "stress", "440 interleaved mutations, undos and faults", build_churn())

CAP_IDS = list(range(1, 130))
case("21_func_capacity", "functional", "Store capacity 128 rejects overflow then recovers",
     ["ADD %d a%d run %d %d" % (rid, rid % 7, rid % 1001, rid * 3) for rid in CAP_IDS]
     + ["STATS", "DEL 1", "ADD 130 extra run 900 100", "STATS", "RANK 3", "QUIT"])

case("22_func_history_cap", "functional", "History cap 64 drops the oldest inverse ops",
     ["ADD %d a%d run %d %d" % (rid, rid % 5, rid * 7, rid * 11) for rid in range(1, 71)]
     + ["UNDO"] * 70 + ["STATS", "QUIT"])


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    for item in CASES:
        path = os.path.join(CASES_DIR, item["id"] + ".in")
        body = "\n".join(item["lines"]) + "\n"
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(body)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p350_motion_analysis_trainer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [
            {
                "id": item["id"],
                "tag": item["tag"],
                "in_file": "cases/" + item["id"] + ".in",
                "out_file": "cases/" + item["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": item["description"],
            }
            for item in CASES
        ],
    }
    manifest_path = os.path.join(ROOT, "tests", "manifest.json")
    with open(manifest_path, "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    tags = {}
    for item in CASES:
        tags[item["tag"]] = tags.get(item["tag"], 0) + 1
    print("cases=%d tags=%s" % (len(CASES), sorted(tags.items())))


if __name__ == "__main__":
    main()
