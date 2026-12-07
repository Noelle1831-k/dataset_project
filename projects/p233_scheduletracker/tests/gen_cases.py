"""Deterministic semantic-preservation case generator (20-24 cases)."""

import json
import pathlib
import random

ROOT = pathlib.Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(2026)
FIELDS = ["TITLE", "DAY", "START", "DUR", "PRIO", "STATUS"]


def block(commands):
    return "\n".join(commands) + "\n"


def add(task_id, title, day, start, dur, prio):
    return "ADD %s %s %d %d %d %d" % (task_id, title, day, start, dur, prio)


def basic_commands():
    cmds = [
        add("a1", "standup", 0, 480, 30, 70),
        add("a2", "review", 0, 540, 45, 90),
        add("a3", "lunch", 0, 720, 60, 40),
        add("b1", "deploy", 1, 600, 120, 100),
        "QUERY 0",
        "RANK 3",
        "PLAN 0",
        "STATS",
    ]
    return cmds


def workflow_commands():
    cmds = [
        add("w1", "plan", 0, 60, 60, 50),
        add("w2", "build", 0, 120, 90, 80),
        add("w3", "test", 1, 300, 45, 60),
        "UPDATE w2 STATUS DONE",
        "UPDATE w3 START 240",
        "QUERY 0 60",
        "RANK 2 0",
        "PLAN 1",
        "UNDO 2",
        "QUERY 1",
        "STATS",
    ]
    return cmds


def add_update_commands():
    cmds = [
        add("u1", "alpha", 2, 100, 30, 10),
        add("u2", "beta", 2, 200, 40, 20),
        add("u3", "gamma", 3, 300, 50, 30),
        "UPDATE u1 TITLE omega",
        "UPDATE u1 PRIO 95",
        "UPDATE u2 DAY 4",
        "UPDATE u3 STATUS DONE",
        "QUERY 2",
        "QUERY 4",
        "STATS",
    ]
    return cmds


def delete_dup_commands():
    cmds = [
        add("d1", "first", 1, 100, 20, 5),
        add("d2", "second", 1, 200, 20, 6),
        "DEL d1",
        "DEL d1",
        add("d1", "again", 1, 300, 10, 7),
        "QUERY 1",
        "DEL d2",
        "STATS",
        "UNDO 2",
        "STATS",
    ]
    return cmds


def query_filter_commands():
    cmds = []
    for i in range(10):
        tid = "q%02d" % i
        cmds.append(add(tid, "task", i % 3, 600 - i * 30, 15 + (i % 4) * 5, 10 + i * 10))
    cmds += [
        "QUERY 0",
        "QUERY 1 50",
        "QUERY 2 100",
        "QUERY 0 101",
        "QUERY 6",
        "QUERY 0 0",
    ]
    return cmds


def rank_tie_commands():
    cmds = [
        add("r1", "aa", 0, 100, 60, 30),
        add("r2", "bb", 0, 160, 60, 40),
        add("r3", "cc", 1, 220, 60, 40),
        add("r4", "dd", 1, 280, 30, 40),
        add("r5", "ee", 2, 340, 45, 40),
        "RANK 6",
        "RANK 3 0",
        "RANK 0",
        "RANK 2 1",
        "RANK 9 2",
    ]
    return cmds


def plan_gap_commands():
    cmds = [
        add("p1", "long", 0, 0, 120, 10),
        add("p2", "short", 0, 60, 30, 20),
        add("p3", "mid", 0, 100, 50, 30),
        add("p4", "late", 0, 150, 40, 40),
        add("p5", "done", 0, 200, 30, 50),
        "UPDATE p5 STATUS DONE",
        "PLAN 0",
        "UPDATE p3 DUR 120",
        "PLAN 0",
        "PLAN 5",
    ]
    return cmds


def stats_median_commands():
    cmds = []
    for i in range(6):
        cmds.append(add("s%d" % i, "job", i % 2, 60 + i * 100, 20 + i, 10 + i))
    cmds += ["STATS", "DEL s0", "DEL s1", "STATS"]
    return cmds


def undo_chain_commands():
    cmds = [
        add("h1", "one", 0, 10, 20, 10),
        add("h2", "two", 1, 20, 20, 20),
        add("h3", "three", 2, 30, 20, 30),
        "UPDATE h1 START 500",
        "UPDATE h2 PRIO 99",
        "DEL h3",
        "UNDO 1",
        "QUERY 2",
        "UNDO 2",
        "QUERY 1",
        "UNDO 3",
        "STATS",
        "UNDO",
        "UNDO 10",
    ]
    return cmds


def cross_command_commands():
    cmds = [
        add("c1", "early", 0, 30, 30, 55),
        add("c2", "later", 0, 400, 60, 45),
        add("c3", "night", 6, 1300, 60, 65),
        "RANK 3",
        "DEL c2",
        "RANK 3",
        "UNDO",
        "RANK 2 0",
        "UPDATE c1 STATUS DONE",
        "STATS",
        "PLAN 0",
        "UNDO 2",
        "STATS",
    ]
    return cmds


def edge_threshold_commands():
    cmds = [
        add("t1", "full", 0, 0, 1440, 1),
        add("t2", "last", 0, 1439, 1, 100),
        add("t3", "week", 6, 0, 1, 1),
        add("t4", "noon", 3, 720, 720, 50),
        "UPDATE t1 DUR 1441",
        "UPDATE t2 START 1440",
        "UPDATE t3 PRIO 101",
        "UPDATE t4 DAY 7",
        "QUERY 0",
        "QUERY 6",
        "STATS",
    ]
    return cmds


def edge_extreme_commands():
    cmds = [
        add("z0", "neg", 0, -5, 10, 10),
        add("z1", "zero", 0, 10, 0, 10),
        add("z2", "big", 0, 999999999999, 10, 10),
        add("z3", "day", -1, 0, 10, 10),
        add("z4", "prio", 0, 0, 10, 0),
        add("z5", "plus", 0, +30, 30, +50),
        add("z6", "max", 6, 1400, 40, 100),
        "QUERY 0",
        "RANK 1",
        "STATS",
    ]
    return cmds


def single_tie_commands():
    cmds = [
        add("o1", "only", 4, 100, 30, 60),
        "QUERY 4",
        "RANK 5",
        "PLAN 4",
        "STATS",
        add("o2", "twin", 4, 100, 30, 60),
        "QUERY 4",
        "RANK 2",
        "UPDATE o1 STATUS DONE",
        "STATS",
    ]
    return cmds


def cf_early_exit_commands():
    cmds = [
        add("e1", "before", 0, 10, 10, 10),
        "QUERY 0",
        "QUIT",
        add("e2", "after", 0, 20, 10, 10),
        "STATS",
    ]
    return cmds


def cf_loop_commands():
    cmds = [
        "ADD f1 t 0 10 10 10",
        "ADD f1 t 0 20 10 10",
        "ADD f2 kind 0 30 10 20",
        "ADD f3 kind 0 bad 10 20",
        "UPDATE f2 START 40",
        "UPDATE f3 START 50",
        "DEL f9",
        "DEL f1",
        "ADD f1 fresh 0 60 10 30",
        "QUERY 0 20",
        "EOF",
        add("f4", "ignored", 0, 100, 10, 10),
    ]
    return cmds


def err_syntax_commands():
    cmds = [
        add("a1", "good", 0, 100, 30, 50),
        "ADD",
        "ADD a2 t 0 10",
        "ADD a3 t x 10 10 10",
        "ADD a4 bad! 0 10 10 10",
        "ADD a5 t 0 10 10 101x",
        "UPDATE ghost START 10",
        "UPDATE a1 FIELD 3",
        "UPDATE a1 STATUS MAYBE",
        "QUERY",
        "QUERY 0 50 9",
        "RANK -1",
        "UNDO x",
        "UNDO 0",
        "STATS extra",
        "FROB a1",
        "QUERY 0",
        "STATS",
    ]
    return cmds


def err_domain_recovery_commands():
    cmds = [
        add("g1", "ok", 0, 100, 30, 50),
        add("g2", "dur", 0, 100, 0, 50),
        add("g3", "over", 0, 1400, 100, 50),
        add("g4", "day", 7, 100, 30, 50),
        add("g5", "prio", 0, 100, 30, 101),
        "UPDATE g1 START 1420",
        "UPDATE g1 DAY 9",
        "UPDATE g1 PRIO -1",
        "DEL g1",
        "ADD g1 back 1 200 30 60",
        "QUERY 1",
        "UNDO",
        "QUERY 0",
        "STATS",
    ]
    return cmds


def stress_scale_commands():
    cmds = []
    live = []
    for i in range(560):
        step = i % 7
        if step == 0 or len(live) < 4:
            tid = "s%03d" % i
            day = RNG.randrange(0, 7)
            start = RNG.randrange(0, 1300)
            dur = RNG.randrange(1, 120)
            prio = RNG.randrange(1, 101)
            cmds.append(add(tid, "auto" + str(i % 17), day, start, dur, prio))
            live.append(tid)
        elif step == 1:
            tid = RNG.choice(live)
            cmds.append("UPDATE %s START %d" % (tid, RNG.randrange(0, 1400)))
        elif step == 2:
            tid = RNG.choice(live)
            cmds.append("UPDATE %s PRIO %d" % (tid, RNG.randrange(1, 101)))
        elif step == 3:
            cmds.append("QUERY %d %d" % (RNG.randrange(0, 7), RNG.randrange(1, 101)))
        elif step == 4:
            cmds.append("RANK %d %d" % (RNG.randrange(0, 8), RNG.randrange(0, 7)))
        elif step == 5:
            cmds.append("PLAN %d" % RNG.randrange(0, 7))
        elif step == 6 and len(live) > 12:
            tid = live.pop(RNG.randrange(0, len(live)))
            cmds.append("DEL %s" % tid)
        if i % 53 == 0:
            cmds.append("STATS")
    cmds.append("RANK 10")
    return cmds


def stress_churn_commands():
    cmds = []
    known = []
    order = ["ADD", "UPDATE", "DEL", "UNDO", "QUERY", "RANK", "PLAN", "STATS"]
    for i in range(300):
        choice = order[RNG.randrange(0, len(order))]
        if choice == "ADD" or len(known) < 3:
            tid = "c%03d" % i
            cmds.append(add(tid, "job", RNG.randrange(0, 7), RNG.randrange(0, 1400),
                            RNG.randrange(1, 60), RNG.randrange(1, 101)) if RNG.randrange(0, 2) == 0
                        else add(tid, "job", 0, 60 + i % 600, 15, 50))
            known.append(tid)
        elif choice == "UPDATE":
            tid = RNG.choice(known)
            field = RNG.choice(["START", "DUR", "PRIO", "STATUS", "DAY"])
            if field == "STATUS":
                value = RNG.choice(["OPEN", "DONE"])
            elif field == "DAY":
                value = RNG.randrange(0, 7)
            elif field == "START":
                value = RNG.randrange(0, 1300)
            elif field == "DUR":
                value = RNG.randrange(1, 90)
            else:
                value = RNG.randrange(1, 101)
            cmds.append("UPDATE %s %s %s" % (tid, field, value))
        elif choice == "DEL":
            tid = known.pop(RNG.randrange(0, len(known)))
            cmds.append("DEL %s" % tid)
        elif choice == "UNDO":
            cmds.append("UNDO %d" % RNG.randrange(1, 4))
        elif choice == "QUERY":
            cmds.append("QUERY %d" % RNG.randrange(0, 7))
        elif choice == "RANK":
            cmds.append("RANK %d" % RNG.randrange(0, 5))
        elif choice == "PLAN":
            cmds.append("PLAN %d" % RNG.randrange(0, 7))
        else:
            cmds.append("STATS")
    return cmds


def history_cap_commands():
    cmds = []
    for i in range(260):
        cmds.append(add("c%03d" % i, "cap", 0, (i * 5) % 1400, 5, 1 + i % 100))
    cmds += ["UNDO 300", "STATS", "UNDO", "UNDO 2", "STATS"]
    return cmds


CASES = [
    ("01_smoke_basic", "smoke", "basic adds, query, rank and stats", basic_commands),
    ("02_smoke_workflow", "smoke", "update, plan and undo workflow", workflow_commands),
    ("03_func_add_update", "functional", "all editable fields across days", add_update_commands),
    ("04_func_delete_dup", "functional", "delete, duplicate id and undo restore", delete_dup_commands),
    ("05_func_query_filter", "functional", "priority filters and day ordering", query_filter_commands),
    ("06_func_rank_ties", "functional", "score ties, dur ties and id tie-break", rank_tie_commands),
    ("07_func_plan_gaps", "functional", "greedy non-overlap selection", plan_gap_commands),
    ("08_func_stats_median", "functional", "median with even and odd sizes", stats_median_commands),
    ("09_func_undo_chain", "functional", "multi-step undo with reindex", undo_chain_commands),
    ("10_func_cross_command", "functional", "state changes across rank/plan/stats", cross_command_commands),
    ("11_edge_empty", "boundary", "blank and whitespace-only input", lambda: ["", "   ", "\t"]),
    ("12_edge_thresholds", "boundary", "exact day and slot limits", edge_threshold_commands),
    ("13_edge_zero_neg_extremes", "boundary", "zero, negative and huge integers", edge_extreme_commands),
    ("14_edge_single_and_ties", "boundary", "single task followed by an exact twin", single_tie_commands),
    ("15_cf_early_exits", "control_flow", "QUIT stops the stream early", cf_early_exit_commands),
    ("16_cf_loop_continue_break", "control_flow", "invalid lines skipped, EOF token exit", cf_loop_commands),
    ("17_err_syntax_args", "error_handling", "syntax and arity errors with recovery", err_syntax_commands),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", err_domain_recovery_commands),
    ("19_stress_scale", "stress", "560 mixed commands", stress_scale_commands),
    ("20_stress_adversarial_churn", "stress", "300 interleaved churn commands", stress_churn_commands),
    ("21_edge_history_cap", "boundary", "undo stack capped at 256 inverses", history_cap_commands),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p233_scheduletracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, builder in CASES:
        commands = builder()
        text = block(commands) if commands else "\n"
        path = CASES_DIR / (case_id + ".in")
        path.write_text(text)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
