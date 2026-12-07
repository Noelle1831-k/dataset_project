"""Deterministic generator for the tempo-visualizer semantic test suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TAGS = {}


def add(case_id, tag, description, lines):
    TAGS[case_id] = (tag, description)
    body = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")


def build_smoke():
    add("01_smoke_basic", "smoke", "Load one track, append samples, read stats.",
        ["LOAD t1 120", "SAMPLE t1 0 120", "SAMPLE t1 400 132",
         "SAMPLE t1 800 108", "STATS t1", "QUIT"])
    add("02_smoke_workflow", "smoke", "Two tracks, range scan, ranking, undo.",
        ["LOAD alpha 100", "LOAD beta 140", "SAMPLE alpha 0 90",
         "SAMPLE alpha 300 110", "SAMPLE beta 100 150", "SAMPLE beta 600 130",
         "QUERY alpha 0 400", "RANK 2", "UNDO", "STATS beta", "QUIT"])


def build_functional():
    add("03_func_load_sample", "functional",
        "Creation, duplicate detection, monotonic sample appends.",
        ["LOAD a1 118", "SAMPLE a1 0 96", "SAMPLE a1 250 118",
         "SAMPLE a1 500 132", "SAMPLE a1 750 120", "LOAD a1 100",
         "SAMPLE a1 900 128", "SAMPLE a1 900 128", "STATS a1",
         "LOAD b2 96", "SAMPLE b2 10 96", "SAMPLE b2 20 108", "QUERY b2 0 100"])
    add("04_func_set_del", "functional",
        "Updates and deletions with inverse restoration.",
        ["LOAD a1 100", "SAMPLE a1 0 100", "SAMPLE a1 400 140",
         "SAMPLE a1 900 120", "SET a1 400 90", "SET a1 400 150",
         "DEL a1 900", "STATS a1", "UNDO", "UNDO", "STATS a1",
         "DEL a1 0", "UNDO", "QUERY a1 0 1000"])
    add("05_func_query_ranges", "functional",
        "Inclusive range scans, empty results, span limits.",
        ["LOAD a1 110", "SAMPLE a1 0 80", "SAMPLE a1 200 95",
         "SAMPLE a1 400 110", "SAMPLE a1 600 130", "SAMPLE a1 800 100",
         "QUERY a1 0 0", "QUERY a1 200 600", "QUERY a1 401 599",
         "QUERY a1 0 800", "QUERY a1 801 900", "QUERY a1 600 800"])
    add("06_func_stats", "functional",
        "Aggregates, deviations, peak selection and median.",
        ["LOAD a1 100", "SAMPLE a1 0 60", "SAMPLE a1 100 140",
         "SAMPLE a1 200 140", "SAMPLE a1 300 55", "SAMPLE a1 400 210",
         "STATS a1", "SAMPLE a1 500 980", "STATS a1"])
    add("07_func_ranking_tiebreak", "functional",
        "Ranking by delta, avg, then lexicographic id.",
        ["LOAD b2 100", "LOAD a1 100", "LOAD c3 120",
         "SAMPLE b2 0 100", "SAMPLE b2 10 120", "SAMPLE a1 0 100",
         "SAMPLE a1 10 120", "SAMPLE c3 0 90", "SAMPLE c3 10 130",
         "RANK 3", "RANK 1", "RANK 900"])
    add("08_func_undo_chain", "functional",
        "Deep undo chain draining to empty history.",
        ["LOAD a1 120", "SAMPLE a1 0 100", "SAMPLE a1 300 140",
         "SET a1 300 90", "DEL a1 0", "UNDO", "UNDO", "UNDO",
         "STATS a1", "UNDO", "UNDO", "STATS a1", "UNDO"])
    add("09_func_cross_command", "functional",
        "Interleaved mutations observed by later queries.",
        ["LOAD t1 90", "SAMPLE t1 5 70", "SAMPLE t1 105 95",
         "STATS t1", "SET t1 105 50", "QUERY t1 0 200", "STATS t1",
         "DEL t1 5", "QUERY t1 0 200", "SAMPLE t1 205 120", "RANK 1"])
    add("10_func_multi_track", "functional",
        "Independent per-track state and id ordering.",
        ["LOAD z9 200", "LOAD m5 60", "LOAD q7 150",
         "SAMPLE z9 0 190", "SAMPLE m5 0 65", "SAMPLE q7 0 140",
         "SAMPLE z9 50 210", "SAMPLE m5 80 55", "SAMPLE q7 20 160",
         "QUERY m5 0 100", "STATS z9", "RANK 3", "UNDO", "RANK 3"])
    add("21_func_peak_deviation", "functional",
        "Peak ms tie goes to earliest sample; deviation sums.",
        ["LOAD p1 100", "SAMPLE p1 0 140", "SAMPLE p1 100 140",
         "SAMPLE p1 200 30", "SAMPLE p1 300 140", "STATS p1",
         "LOAD p2 200", "SAMPLE p2 0 10", "SAMPLE p2 10 300",
         "STATS p2", "RANK 2"])
    add("22_func_median_even", "functional",
        "Even-count lower median and floored averages.",
        ["LOAD e1 100", "SAMPLE e1 0 90", "SAMPLE e1 10 91",
         "SAMPLE e1 20 92", "SAMPLE e1 30 93", "STATS e1",
         "LOAD e2 40", "SAMPLE e2 0 41", "SAMPLE e2 10 42",
         "STATS e2", "QUERY e1 0 30"])


def build_boundary():
    add("11_edge_empty", "boundary", "Blank and whitespace-only stdin.",
        ["", "   ", "\t", "QUIT"])
    add("12_edge_thresholds", "boundary",
        "Exact bpm/ms/k boundaries and one-past values.",
        ["LOAD lo 40", "LOAD hi 240", "SAMPLE lo 0 20", "SAMPLE lo 1 300",
         "SAMPLE lo 2 19", "SAMPLE lo 3 301", "SAMPLE hi 1000000000 300",
         "STATS lo", "QUERY hi 0 1000000000", "RANK 1000", "RANK 1001",
         "LOAD mid 39", "LOAD mid2 241", "UNDO"])
    add("13_edge_zero_neg_extremes", "boundary",
        "Zero offsets, negative inputs, huge values and zero k.",
        ["LOAD a1 40", "SAMPLE a1 0 20", "SAMPLE a1 2000000000 300",
         "SAMPLE a1 -5 90", "SAMPLE a1 5 -90", "QUERY a1 -3 4",
         "QUERY a1 0 2000000000", "RANK 0", "RANK -7", "UNDO",
         "SET a1 0 -1", "DEL a1 -1", "LOAD 0bad 100", "LOAD toolongidentifier_xx 100"])
    add("14_edge_single_and_ties", "boundary",
        "Single-sample tracks with identical metrics.",
        ["LOAD aa 100", "LOAD bb 100", "LOAD cc 100",
         "SAMPLE aa 7 100", "SAMPLE bb 7 100", "SAMPLE cc 7 100",
         "RANK 3", "STATS aa", "STATS bb", "QUERY cc 7 7",
         "SET bb 7 100", "RANK 3"])


def build_control():
    add("15_cf_early_exits", "control_flow",
        "QUIT stops the stream before trailing commands.",
        ["LOAD a1 120", "SAMPLE a1 0 100", "STATS a1", "QUIT",
         "SAMPLE a1 10 200", "LOAD b2 90", "RANK 5"])
    add("16_cf_loop_continue_break", "control_flow",
        "Alternating valid and invalid lines; errors never abort the loop.",
        ["LOAD a1 100", "BAD 1", "SAMPLE a1 0 100", "SAMPLE a1 0 100",
         "SAMPLE a1 50 140", "SET a1 50 90", "SET a1 51 90",
         "QUERY a1 0 50", "QUERY a1 60 60", "STATS a1", "UNDO",
         "DEL a1 0", "UNDO", "UNDO", "STATS a1", "RANK 1", "", "QUIT"])


def build_errors():
    add("17_err_syntax_args", "error_handling",
        "Arity, numeric syntax, id charset, command case.",
        ["LOAD", "LOAD a1", "LOAD a1 100 5", "LOAD 1a 100",
         "LOAD a_very_long_identifier_here 100", "SAMPLE", "SAMPLE a1 1",
         "SAMPLE a1 1 1.5", "SAMPLE a1 1x 90", "SET", "SET a1",
         "DEL", "DEL a1", "QUERY", "QUERY a1 0", "QUERY a1 0 x",
         "RANK", "RANK 1 2", "UNDO 5", "quit", "load q1 80",
         "SAMPLE q1 0 88", "stats q1", "rank 1"])
    add("18_err_domain_recovery", "error_handling",
        "Every domain error followed by a valid recovery command.",
        ["LOAD a1 120", "LOAD a1 130", "SAMPLE a1 0 90",
         "SAMPLE a1 0 95", "SAMPLE a1 100 500", "SET a1 50 110",
         "DEL a1 50", "QUERY a1 10 5", "QUERY nope 0 100", "RANK 0",
         "UNDO", "UNDO", "UNDO", "UNDO", "STATS a1",
         "SAMPLE a1 100 150", "QUERY a1 0 100", "SET a1 100 90",
         "STATS a1", "LOAD b2 90", "RANK 2"])


def build_stress():
    rng = random.Random(2026)
    ids = ["t%d" % i for i in range(1, 9)]
    lines = []
    bases = {}
    live = {}
    for tid in ids:
        bases[tid] = rng.randint(40, 240)
        live[tid] = []
        lines.append("LOAD %s %d" % (tid, bases[tid]))
    total = 0
    while total < 640:
        tid = ids[rng.randrange(len(ids))]
        roll = rng.random()
        if roll < 0.44:
            last = live[tid][-1] if live[tid] else -1
            ms = last + rng.randint(1, 40) if last >= 0 else rng.randint(0, 30)
            bpm = rng.randint(20, 300)
            lines.append("SAMPLE %s %d %d" % (tid, ms, bpm))
            live[tid].append(ms)
        elif roll < 0.60 and live[tid]:
            ms = live[tid][rng.randrange(len(live[tid]))]
            lines.append("SET %s %d %d" % (tid, ms, rng.randint(20, 300)))
        elif roll < 0.70 and live[tid]:
            pos = rng.randrange(len(live[tid]))
            ms = live[tid].pop(pos)
            lines.append("DEL %s %d" % (tid, ms))
        elif roll < 0.82:
            low = rng.randint(0, 500)
            lines.append("QUERY %s %d %d" % (tid, low, low + rng.randint(0, 400)))
        elif roll < 0.90:
            lines.append("STATS %s" % tid)
        elif roll < 0.96:
            lines.append("RANK %d" % rng.randint(1, 9))
        else:
            lines.append("UNDO")
        total += 1
    lines.append("STATS t1")
    lines.append("RANK 8")
    add("19_stress_scale", "stress",
        "640 deterministic mixed commands across eight tracks.", lines)

    rng2 = random.Random(777)
    lines2 = ["LOAD c1 100", "LOAD c2 160", "LOAD c3 90"]
    state = {"c1": [0, 40, 90], "c2": [5, 60], "c3": [0]}
    for tid in state:
        for ms in state[tid]:
            lines2.append("SAMPLE %s %d %d" % (tid, ms, rng2.randint(30, 280)))
    total = 0
    while total < 420:
        tid = ["c1", "c2", "c3"][rng2.randrange(3)]
        roll = rng2.random()
        if roll < 0.30:
            last = state[tid][-1] if state[tid] else -1
            ms = last + rng2.randint(1, 25) if last >= 0 else 0
            lines2.append("SAMPLE %s %d %d" % (tid, ms, rng2.randint(25, 295)))
            state[tid].append(ms)
        elif roll < 0.48 and state[tid]:
            ms = state[tid][rng2.randrange(len(state[tid]))]
            lines2.append("SET %s %d %d" % (tid, ms, rng2.randint(25, 295)))
        elif roll < 0.62 and state[tid]:
            pos = rng2.randrange(len(state[tid]))
            ms = state[tid].pop(pos)
            lines2.append("DEL %s %d" % (tid, ms))
        elif roll < 0.76:
            lines2.append("UNDO")
        elif roll < 0.88:
            lines2.append("STATS %s" % tid)
        elif roll < 0.95:
            lines2.append("QUERY %s 0 %d" % (tid, rng2.randint(0, 900)))
        else:
            lines2.append("SAMPLE %s %d 999" % (tid, rng2.randint(0, 400)))
        total += 1
    lines2.append("RANK 3")
    lines2.append("STATS c2")
    add("20_stress_adversarial_churn", "stress",
        "420 interleaved add/set/del/undo churn commands.", lines2)


def write_manifest():
    order = sorted(TAGS.keys())
    cases = []
    for case_id in order:
        tag, desc = TAGS[case_id]
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p297_music_tempo_visualizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    write_manifest()
    print("generated %d cases" % len(TAGS))


if __name__ == "__main__":
    main()
