"""Deterministic test-case generator for p008_schedulecompanion."""
import json
import os
import random

RNG = random.Random(2026)
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p008_schedulecompanion"

def ensure_dir():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)

def w(name, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    with open(os.path.join(CASES, name + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)

def add(i, t, p, d):
    return "ADD {} {} {} {}".format(i, t, p, d)

def gen_01():
    return [add(1, "study", 8, 90), add(2, "jog", 3, 30), "ALLOC", "STATS", "REPORT"]

def gen_02():
    return [add(10, "design", 9, 120), add(11, "review", 6, 45), add(12, "email", 2, 15),
            "ALLOC", "PROGRESS 10 50", "PROGRESS 11 100", "RECOMMEND 2",
            "QUERY done 0 100", "STATS", "UNDO", "STATS", "UNDO", "STATS"]

def gen_03():
    out = []
    for i in range(1, 9):
        out.append(add(i, "task%d" % i, (i * 3) % 11, 10 * i))
    out += ["ALLOC", "ALLOC", "RECOMMEND 4", "RECOMMEND 10", "REPORT"]
    return out

def gen_04():
    # tie-breaks on equal score / priority
    out = []
    for i in (5, 3, 9, 1, 7):
        out.append(add(i, "tie%d" % i, 5, 60))
    out += ["RECOMMEND 5", "ALLOC", "ALLOC"]
    for i in (5, 3, 9, 1, 7):
        out.append("PROGRESS {} 30".format(i))
    out += ["RECOMMEND 3", "QUERY active 30 30"]
    return out

def gen_05():
    # status thresholds sweep via progress deltas
    out = [add(1, "a", 4, 20), add(2, "b", 4, 20), add(3, "c", 4, 20), add(4, "d", 4, 20)]
    steps = [29, 1, 39, 1, 29, 1, -31, -69]
    for d in steps:
        out.append("PROGRESS 1 {}".format(d))
    out += ["QUERY plan 0 29", "QUERY progressing 70 99", "QUERY done 100 100", "STATS"]
    return out

def gen_06():
    out = [add(2, "sort", 5, 200), add(1, "mail", 5, 200), add(3, "write", 5, 200),
           add(4, "call", 7, 60), add(5, "lunch", 1, 30)]
    out += ["SET 2 slot 100", "SET 2 slot 130", "SET 5 slot 130", "ALLOC", "REPORT"]
    out += ["SET 4 duration 90", "SET 4 slot 60", "REPORT", "BUSIEST_CHECK"]
    return out

def gen_07():
    out = [add(i, "proj%d" % i, i % 10, 30 + i) for i in range(1, 11)]
    out += ["ALLOC"]
    for i in range(1, 11):
        out.append("PROGRESS {} {}".format(i, i * 10))
    out += ["STATS", "QUERY active 0 100", "QUERY done 0 100", "RECOMMEND 3", "REPORT"]
    return out

def gen_08():
    out = [add(1, "x", 0, 480), add(2, "y", 10, 480), add(3, "z", 0, 480), "ALLOC", "ALLOC_DONE_check", "REPORT", "STATS"]
    out += ["QUERY plan 0 100", "RECOMMEND 5"]
    return out

def gen_09():
    out = [add(1, "one", 3, 40), "DEL 1", "DEL 1", add(1, "one2", 3, 40), "PROGRESS 1 10", "DEL 1", "UNDO", "UNDO", "STATS"]
    out += ["UNDO", "STATS"]
    return out

def gen_10():
    out = [add(1, "alpha", 9, 30), add(2, "beta", 1, 30), "ALLOC", "SET 2 priority 8", "ALLOC", "UNDO", "ALLOC"]
    out += ["SET 1 title renamed", "UNDO", "RECOMMEND 2", "STATS"]
    return out

def gen_11():
    return ["", "   ", "\t", "STATS", "", "REPORT", "RECOMMEND 3", "", "QUERY plan 0 100"]

def gen_12():
    out = [add(1, "p0", 0, 1), add(2, "p10", 10, 480), add(3, "short", 5, 60), add(4, "long", 5, 61)]
    out += ["SET 1 priority 11", "SET 1 priority -1", "PROGRESS 1 100", "PROGRESS 1 -1", "PROGRESS 1 1",
            "QUERY done 100 100", "QUERY done 99 99", "RECOMMEND 4"]
    return out

def gen_13():
    out = [add(1, "zero", 0, 1), "PROGRESS 1 -5", "PROGRESS 1 -50", "PROGRESS 2 3", "PROGRESS 1 1000",
            "SET 1 slot -1", "SET 1 slot 0", "STATS", "RECOMMEND -1"]
    return out

def gen_14():
    out = [add(1, "sole", 5, 30), "RECOMMEND 1", "RECOMMEND 5", "ALLOC", "ALLOC", "STATS",
           add(2, "dup", 5, 30), "STATS"]
    return out

def gen_15():
    return [add(1, "a", 4, 30), add(2, "b", 4, 30), "UNDO", "UNDO", "UNDO", "PROGRESS Z 1", "QUERY bad 0 10",
            "SET 1 priority x", "SET 1 color red", "SET 9 title q", "UNDO", "STATS"]

def gen_16():
    out = [add(i, "c%d" % i, 6, 20) for i in range(1, 7)]
    out += ["ALLOC", "UNDO", "ALLOC"]
    for i in (1, 2, 3, 4, 5, 6):
        out.append("PROGRESS {} {}".format(i, 25))
    out += ["QUERY active 25 25", "PROGRESS 3 85", "QUERY progressing 70 99", "QUERY active 25 25", "STATS"]
    return out

def gen_17():
    return ["ADD", "ADD 1", "ADD 1 myt 3", "ADD 1 myt 3 4 5", "ADD x title 3 4", "ADD 0 title 3 4", "ADD -2 title 3 4",
            "ADD 1 title x 4", "ADD 1 title 3 y", "QUERY", "QUERY plan", "QUERY plan 0 1 2", "QUERY plan a b",
            "RECOMMEND", "RECOMMEND x", "SET", "SET 1", "DEL", "DEL x", "ALLOC 1", "STATS x", "REPORT x",
            "PROGRESS", "PROGRESS 1", "UNDO x", "FLY", "recommend 2"]

def gen_18():
    out = [add(1, "ok", 5, 30), "ADD 1 dup 1 1", "SET 1 priority 99", "SET 7 title t", "DEL 7", "PROGRESS 7 5",
            "PROGRESS 1 x", "SET 1 slot 2000", "SET 1 duration 500"]
    out += ["RECOMMEND 1", "ADD 2 second 2 45", "ALLOC", "STATS", "UNDO", "STATS", "UNDO", "STATS"]
    return out

def gen_19():
    out = []
    ids = set()
    live = []
    for step in range(700):
        r = RNG.random()
        if r < 0.30:
            i = RNG.randint(1, 200)
            if i in ids:
                out.append(add(i, "s%d" % i, RNG.randint(0, 10), RNG.randint(1, 480)))
            else:
                ids.add(i)
                live.append(i)
                out.append(add(i, "s%d" % i, RNG.randint(0, 10), RNG.randint(1, 120)))
        elif r < 0.50 and live:
            i = RNG.choice(live)
            f, v = RNG.choice([("priority", RNG.randint(0, 10)), ("duration", RNG.randint(1, 480)),
                               ("progress", RNG.randint(0, 100)), ("slot", RNG.randint(0, 1440))])
            out.append("SET {} {} {}".format(i, f, v))
        elif r < 0.65 and live:
            out.append("PROGRESS {} {}".format(RNG.choice(live), RNG.randint(-50, 120)))
        elif r < 0.72 and live:
            i = RNG.choice(live)
            if i in ids:
                ids.discard(i)
                live.remove(i)
            out.append("DEL {}".format(i))
        elif r < 0.80:
            out.append("ALLOC")
        elif r < 0.88:
            out.append("RECOMMEND {}".format(RNG.randint(0, 10)))
        elif r < 0.93:
            out.append("QUERY {} {} {}".format(RNG.choice(["plan", "active", "progressing", "done"]),
                                               RNG.randint(0, 50), RNG.randint(50, 100)))
        elif r < 0.96:
            out.append("REPORT")
        elif r < 0.99:
            out.append("STATS")
        else:
            out.append("UNDO")
    out += ["STATS", "REPORT", "RECOMMEND 5"]
    return out

def gen_20():
    out = []
    live = []
    for step in range(560):
        r = RNG.random()
        if r < 0.35:
            i = step % 97 + 1
            if 1 <= i <= 97 and i not in live and step % 3 == 0:
                live.append(i)
                out.append(add(i, "churn%d" % i, RNG.randint(0, 10), RNG.randint(1, 240)))
            elif live:
                out.append("PROGRESS {} {}".format(RNG.choice(live), RNG.randint(0, 60)))
            else:
                out.append("STATS")
        elif r < 0.50 and live:
            i = RNG.choice(live)
            out.append("SET {} progress {}".format(i, RNG.randint(0, 100)))
        elif r < 0.60 and live:
            out.append("DEL {}".format(RNG.choice(live)))
            if live:
                live.remove(live[-1])
        elif r < 0.75:
            out.append("UNDO")
        elif r < 0.85:
            out.append("ALLOC")
        elif r < 0.93:
            out.append("RECOMMEND {}".format(RNG.randint(0, 8)))
        else:
            out.append("QUERY done 0 100")
    out += ["STATS", "UNDO", "UNDO", "STATS"]
    return out

ALL = [
    ("01_smoke_basic", "smoke", gen_01, "basic add, alloc, stats"),
    ("02_smoke_workflow", "smoke", gen_02, "full workflow with undo"),
    ("03_func_ranking", "functional", gen_03, "recommend ranking and alloc"),
    ("04_func_tiebreak", "functional", gen_04, "tie-breaking determinism"),
    ("05_func_status_sweep", "functional", gen_05, "status thresholds"),
    ("06_func_slot_conflict", "functional", gen_06, "slot conflict resolution + report"),
    ("07_func_progress_stats", "functional", gen_07, "progress and aggregation"),
    ("08_func_extremes", "functional", gen_08, "extreme durations"),
    ("09_func_del_undo", "functional", gen_09, "delete and undo restore"),
    ("10_func_cross_command", "functional", gen_10, "cross-command state"),
    ("11_edge_empty", "boundary", gen_11, "empty/whitespace input"),
    ("12_edge_thresholds", "boundary", gen_12, "exact range thresholds"),
    ("13_edge_zero_neg", "boundary", gen_13, "zero and negatives"),
    ("14_edge_single_ties", "boundary", gen_14, "single task and ties"),
    ("15_cf_early_exits", "control_flow", gen_15, "guard clauses"),
    ("16_cf_loop_branch", "control_flow", gen_16, "loop/branch alternation"),
    ("17_err_syntax", "error_handling", gen_17, "syntax and arg errors"),
    ("18_err_domain_recovery", "error_handling", gen_18, "domain errors then recovery"),
    ("19_stress_scale", "stress", gen_19, "700 randomized commands"),
    ("20_stress_churn", "stress", gen_20, "interleaved churn and undo"),
]

def main():
    ensure_dir()
    manifest = {"schema_version": "2.0", "task_id": TASK_ID, "default_timeout_ms": 2000,
                "float_tol": None, "cases": []}
    for (name, tag, fn, desc) in ALL:
        lines = fn()
        w(name, lines)
        manifest["cases"].append({
            "id": name, "tag": tag, "in_file": "cases/%s.in" % name,
            "out_file": "cases/%s.out" % name, "expected_exit_code": 0,
            "timeout_ms": 2000, "description": desc})
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated", len(manifest["cases"]))

if __name__ == "__main__":
    main()
