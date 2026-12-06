"""Deterministic case generator for the Headline Trends protocol."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CASES = []


def add(name, tag, description, lines):
    os.makedirs(CASES_DIR, exist_ok=True)
    text = "\n".join(lines) + "\n"
    with open(os.path.join(CASES_DIR, name + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    CASES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def base_block():
    return [
        "ADD n1 tech 2500 1000 Chip Rally",
        "ADD n2 tech -1500 200 Chip Gloom",
        "ADD n3 world 0 500 Summit Talks",
        "VIEW n1 40",
        "REACT n2 300",
        "TREND 3",
        "LIST * 0",
        "SCORE n1",
        "STATS",
    ]


def build_cases():
    add("01_smoke_basic", "smoke", "Add three stories and read ranking, listing, detail and stats.",
        base_block())

    add("02_smoke_workflow", "smoke", "Full happy path: add, view, react, filter, relate, stats, undo.",
        [
            "ADD s1 health 1200 300 Vaccine Drive",
            "ADD s2 health 400 120 Vaccine Booster Push",
            "VIEW s1 90",
            "REACT s2 -300",
            "LIST health 0",
            "SCORE s2",
            "RELATE s1 2",
            "STATS",
            "UNDO",
            "STATS",
            "TREND 2",
        ])

    add("03_func_add_view", "functional", "CRUD basics plus duplicate/no-id/negative-view guards.",
        [
            "ADD f1 tech 800 100 Alpha Launch",
            "ADD f2 tech 1100 250 Beta Launch",
            "VIEW f1 60",
            "VIEW f2 0",
            "VIEW f1 40",
            "SCORE f1",
            "SCORE f2",
            "VIEW f1 7",
            "ADD f1 tech 800 100 Alpha Launch",
            "ADD f3 Tech 10 5 Caps Category",
            "VIEW zz 5",
            "VIEW f2 -3",
            "SCORE f2",
        ])

    add("04_func_react_sentiment", "functional", "Sentiment deltas, clamping at both rails and reaction counting.",
        [
            "ADD r1 tech 0 10 Neutral Wire",
            "REACT r1 2500",
            "REACT r1 2500",
            "REACT r1 2500",
            "REACT r1 2500",
            "REACT r1 2500",
            "REACT r1 -3000",
            "REACT r1 -10000",
            "REACT r1 -10000",
            "SCORE r1",
            "REACT r1 -10001",
            "SCORE r1",
            "REACT r2 100",
            "REACT r1 abc",
            "REACT r1 1 2",
            "STATS",
        ])

    add("05_func_delete_recreate", "functional", "Delete, re-create with a later clock and undo both transitions.",
        [
            "ADD d1 world 0 100 First Report",
            "ADD d2 world 500 200 Second Report",
            "DEL d1",
            "TREND 5",
            "STATS",
            "DEL d1",
            "ADD d1 world 900 50 First Report Again",
            "SCORE d1",
            "UNDO",
            "SCORE d1",
            "UNDO",
            "SCORE d1",
            "STATS",
        ])

    add("06_func_trend_ranking", "functional", "Top-K truncation, K larger than store and K validation branches.",
        [
            "ADD k1 tech 900 700 Alpha One",
            "ADD k2 tech 100 900 Beta Two",
            "ADD k3 tech -800 300 Gamma Three",
            "ADD k4 world 2000 50 Delta Four",
            "VIEW k3 100",
            "REACT k2 800",
            "TREND 2",
            "TREND 4",
            "TREND 99",
            "TREND 0",
            "TREND -1",
            "TREND abc",
            "TREND 1 2",
            "LIST tech 0",
        ])

    add("07_func_list_filters", "functional", "Category filter, wildcard filter and inclusive min-score floor.",
        [
            "ADD l1 tech 0 500 Tech Lead Story",
            "ADD l2 tech 0 0 Tech Zero Story",
            "ADD l3 world 0 900 World Lead Story",
            "ADD l4 health -900 20 Health Slump Story",
            "LIST tech 0",
            "LIST world 0",
            "LIST * 0",
            "LIST tech 1000000",
            "LIST nope 0",
            "LIST tech abc",
            "LIST * -5",
            "LIST tech 0 extra",
            "STATS",
        ])

    add("08_func_relate_keywords", "functional", "Keyword Jaccard in basis points, punctuation stripping and K limits.",
        [
            "ADD q1 tech 0 10 Big Chip Rally, Today!",
            "ADD q2 tech 0 20 Big Chip Rally",
            "ADD q3 tech 0 30 Chip Rally Today",
            "ADD q4 world 0 40 Chip Rally Today Abroad",
            "ADD q5 tech 0 50 Tiny AI Chip",
            "RELATE q1 5",
            "RELATE q2 2",
            "RELATE q5 5",
            "RELATE q3 1",
            "RELATE q1 0",
            "RELATE nope 2",
            "RELATE q1 1 extra",
        ])

    add("09_func_undo_chain", "functional", "Mixed add/view/react/delete history drained to empty.",
        [
            "ADD u1 tech 0 100 Undo Alpha",
            "ADD u2 tech 0 200 Undo Beta",
            "VIEW u1 55",
            "REACT u2 1200",
            "DEL u2",
            "TREND 2",
            "UNDO",
            "SCORE u2",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
        ])

    add("10_func_stats_aggregates", "functional", "Median for odd/even counts, negative mean and category tie-break.",
        [
            "ADD g1 tech 1200 100 Tech A",
            "ADD g2 tech -400 300 Tech B",
            "ADD g3 world 900 400 World C",
            "ADD g4 health -2000 0 Health D",
            "ADD g5 health 0 0 Health E",
            "STATS",
            "DEL g5",
            "STATS",
            "REACT g1 -600",
            "STATS",
        ])

    add("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.",
        ["   ", "\t", "", "  \t  "])

    add("12_edge_thresholds", "boundary", "Exact sentiment rails, over-range rejection and min-score equality.",
        [
            "ADD e1 tech 10000 0 Max Positive",
            "ADD e2 tech -10000 0 Max Negative",
            "ADD e3 tech 9999 0 Near Positive",
            "ADD e4 tech 10001 0 Over Rail",
            "ADD e5 tech -10001 0 Under Rail",
            "VIEW e1 0",
            "VIEW e1 1",
            "REACT e1 1",
            "REACT e2 -1",
            "SCORE e1",
            "SCORE e2",
            "TREND 1",
            "LIST tech 0",
            "LIST tech 1",
            "STATS",
        ])

    add("13_edge_zero_neg_extremes", "boundary", "Zero views, negative extremes, -0 and leading-zero integers.",
        [
            "ADD z1 tech -10000 0 Deep Gloom",
            "ADD z2 tech 0 0 Flat Line",
            "VIEW z2 0",
            "REACT z1 10000",
            "SCORE z1",
            "REACT z1 -10000",
            "SCORE z1",
            "SCORE z2",
            "ADD z3 tech 0 0 Trim Title",
            "VIEW z3 000",
            "VIEW z3 -0",
            "VIEW z3 0",
            "TREND 5",
            "LIST tech -999999",
            "STATS",
        ])

    add("14_edge_single_and_ties", "boundary", "Freshness decay to zero creates a stable id tie-break.",
        ["ADD t1 misc 0 0 Alpha Story", "ADD t2 misc 0 0 Beta Story"]
        + ["VIEW t1 0"] * 720
        + ["ADD t3 misc 0 0 Gamma Story", "TREND 3", "LIST misc 0", "SCORE t2",
           "REACT t2 100", "TREND 3", "STATS"])

    add("15_cf_early_exits", "control_flow", "Guard clauses short-circuit then QUIT stops the stream.",
        [
            "ADD c1 tech 0 10 Early Bird",
            "VIEW missing 5",
            "SCORE c1",
            "SCORE bad!id",
            "QUIT",
            "ADD c2 tech 0 20 Never Added",
            "STATS",
        ])

    add("16_cf_loop_continue_break", "control_flow", "History cap drops oldest frames; undos drain to empty.",
        ["ADD a1 tech 0 0 Keep Alive"]
        + ["VIEW a1 0"] * 300
        + ["UNDO"] * 258
        + ["STATS", "TREND 1", "UNDO"])

    add("17_err_syntax_args", "error_handling", "Every error code with exact arity and domain diagnostics.",
        [
            "UNDO",
            "ADD",
            "ADD a 1 2",
            "ADD bad!id tech 0 5 Tagged",
            "ADD a1 Tech 0 5 Tagged",
            "ADD a1 tech abc 5 Tagged",
            "ADD a1 tech 0 -5 Tagged",
            "ADD a1 tech 0 x Tagged",
            "ADD a1 tech 0 5 Tagged",
            "ADD a1 tech 0 5 Tagged",
            "VIEW",
            "VIEW a1",
            "VIEW a1 1 2",
            "VIEW nope 1",
            "REACT a1",
            "REACT nope 5",
            "REACT a1 q",
            "DEL",
            "DEL nope",
            "TREND",
            "TREND 0",
            "TREND x",
            "LIST",
            "LIST zz 0",
            "LIST * x",
            "SCORE",
            "SCORE bad!id",
            "SCORE nope",
            "RELATE",
            "RELATE a1",
            "RELATE nope 1",
            "RELATE a1 0",
            "STATS extra",
            "UNDO extra",
            "NOPE 1",
            "STATS",
        ])

    add("18_err_domain_recovery", "error_handling", "Invalid mutations leave state intact and valid work resumes.",
        [
            "ADD v1 tech 5000 100 Valid One",
            "ADD v1 world 0 1 Duplicate Attempt",
            "VIEW v1 -10",
            "REACT ghost 400",
            "ADD v2 tech 200 50 Valid Two",
            "DEL ghost",
            "TREND 0",
            "LIST tech -100",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "DEL v2",
            "ADD v3 tech -100 10 Recovered Three",
            "TREND 2",
            "STATS",
        ])

    add("19_stress_scale", "stress", "650 mixed commands over 60 stories with periodic aggregates.",
        stress_scale())

    add("20_stress_adversarial_churn", "stress", "460 interleaved add/update/delete/undo/query churn.",
        stress_churn())


def stress_scale():
    cats = ["tech", "world", "health", "sports", "business", "science"]
    out = []
    for i in range(60):
        ident = "n%02d" % i
        cat = cats[i % len(cats)]
        out.append("ADD %s %s %d %d Story %d %s" % (
            ident, cat, RNG.randint(-9000, 9000), RNG.randint(0, 5000), i, cat))
    for step in range(590):
        pick = RNG.randint(0, 9)
        ident = "n%02d" % RNG.randint(0, 59)
        if pick == 0:
            out.append("VIEW %s %d" % (ident, RNG.randint(0, 300)))
        elif pick == 1:
            out.append("REACT %s %d" % (ident, RNG.randint(-4000, 4000)))
        elif pick == 2:
            out.append("TREND %d" % RNG.randint(1, 8))
        elif pick == 3:
            cat = cats[RNG.randint(0, 5)]
            out.append("LIST %s %d" % (cat, RNG.randint(-1000, 100000)))
        elif pick == 4:
            out.append("LIST * %d" % RNG.randint(0, 50000))
        elif pick == 5:
            out.append("STATS")
        elif pick == 6:
            out.append("UNDO")
        elif pick == 7:
            out.append("SCORE %s" % ident)
        elif pick == 8:
            out.append("RELATE %s %d" % (ident, RNG.randint(1, 4)))
        else:
            out.append("ADD %s %s %d %d Fresh %d Story" % (
                ident, cats[RNG.randint(0, 5)], RNG.randint(-5000, 5000),
                RNG.randint(0, 400), step))
    return out


def stress_churn():
    cats = ["tech", "world", "health", "sports"]
    out = []
    for step in range(460):
        pick = RNG.randint(0, 8)
        ident = "c%02d" % RNG.randint(0, 24)
        if pick == 0:
            out.append("ADD %s %s %d %d Churn %d Report" % (
                ident, cats[RNG.randint(0, 3)], RNG.randint(-8000, 8000),
                RNG.randint(0, 900), step))
        elif pick == 1:
            out.append("VIEW %s %d" % (ident, RNG.randint(0, 120)))
        elif pick == 2:
            out.append("REACT %s %d" % (ident, RNG.randint(-6000, 6000)))
        elif pick == 3:
            out.append("DEL %s" % ident)
        elif pick == 4:
            out.append("UNDO")
        elif pick == 5:
            out.append("UNDO")
        elif pick == 6:
            out.append("TREND %d" % RNG.randint(1, 6))
        elif pick == 7:
            out.append("LIST %s %d" % (cats[RNG.randint(0, 3)], RNG.randint(0, 40000)))
        else:
            out.append("STATS")
    out.append("TREND 4")
    out.append("STATS")
    return out


def main():
    build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p490_headline_trends",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
