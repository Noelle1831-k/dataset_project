"""Deterministic FitnessMentor case generator covering all required tags."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASE_DIR = os.path.join(ROOT, "tests", "cases")
MANIFEST_PATH = os.path.join(ROOT, "tests", "manifest.json")
RNG = random.Random(7777)

LIBRARY = [
    "ADDEX ex=pushup name=pushup muscle=upper equipment=none level=1 minutes=10 intensity=3",
    "ADDEX ex=squat name=squat muscle=lower equipment=none level=1 minutes=12 intensity=3",
    "ADDEX ex=plank name=plank muscle=core equipment=none level=1 minutes=8 intensity=2",
    "ADDEX ex=burpee name=burpee muscle=full equipment=none level=2 minutes=15 intensity=5",
    "ADDEX ex=run name=run muscle=cardio equipment=none level=1 minutes=20 intensity=3",
    "ADDEX ex=row name=row muscle=upper equipment=bands level=2 minutes=15 intensity=4",
    "ADDEX ex=curl name=curl muscle=upper equipment=dumbbells level=2 minutes=12 intensity=3",
    "ADDEX ex=deadlift name=deadlift muscle=lower equipment=barbell level=3 minutes=20 intensity=5",
    "ADDEX ex=press name=press muscle=upper equipment=barbell level=3 minutes=18 intensity=4",
    "ADDEX ex=stretch name=stretch muscle=core equipment=none level=1 minutes=5 intensity=1",
    "ADDEX ex=bike name=bike muscle=cardio equipment=none level=2 minutes=25 intensity=3",
    "ADDEX ex=lunge name=lunge muscle=lower equipment=none level=2 minutes=14 intensity=4",
]

CASES = []


def add_case(case_id, tag, description, lines, timeout=2000):
    """Register one input file and its manifest metadata."""
    body = "\n".join(lines)
    if not body.endswith("\n"):
        body += "\n"
    with open(os.path.join(CASE_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def profile(user, goal, level, equipment, minutes):
    """Format a valid REGISTER command."""
    return ("REGISTER user={} goal={} level={} equipment={} "
            "minutes={}").format(user, goal, level, equipment, minutes)


def log(user, ex, reps, effort):
    """Format a valid LOG command."""
    return "LOG user={} ex={} reps={} effort={}".format(user, ex, reps, effort)


def build_manifest():
    """Write the schema-2.0 manifest after all cases exist."""
    manifest = {
        "schema_version": "2.0",
        "task_id": "p473_fitnessmentor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def build_smoke_cases():
    """Create the two broad happy-path cases."""
    lines = [profile("u1", "strength", 2, "dumbbells", 40)] + LIBRARY[:5]
    lines += ["PLAN user=u1", log("u1", "pushup", 15, 4), "REPORT user=u1",
              "LEADERBOARD metric=points limit=5", "EXIT"]
    add_case("01_smoke_basic", "smoke", "Register, add exercises, plan and log.", lines)

    lines = [profile("u1", "strength", 2, "dumbbells", 40),
             profile("u2", "endurance", 3, "none", 60), profile("u3", "mobility", 1, "bands", 30)]
    lines += LIBRARY[:8]
    lines += [log("u1", "pushup", 20, 4), log("u2", "run", 30, 3),
              log("u3", "stretch", 10, 2), log("u3", "plank", 5, 5),
              "REPORT user=u3", "LEADERBOARD metric=sessions limit=3", "ROLLBACK steps=1",
              "REPORT user=u3", "EXIT"]
    add_case("02_smoke_workflow", "smoke", "Multi-profile workflow with rollback.", lines)


def build_functional_cases():
    """Create eight functional cases spanning commands and branches."""
    lines = [profile("u1", "strength", 2, "none", 30), log("u1", "pushup", 10, 3),
             profile("u1", "endurance", 4, "none", 50), "REPORT user=u1",
             profile("u2", "mobility", 1, "none", 10), "REPORT user=u2"]
    lines += LIBRARY[:4] + ["LEADERBOARD metric=minutes limit=2", "EXIT"]
    add_case("03_func_profile_crud", "functional", "Profile upsert preserves totals.", lines)

    lines = [profile("u1", "strength", 3, "dumbbells", 60)] + LIBRARY[:7]
    lines += [LIBRARY[0], LIBRARY[2], "PLAN user=u1", "LEADERBOARD metric=points limit=2", "EXIT"]
    add_case("04_func_exercise_library", "functional", "Exercise additions and duplicates.", lines)

    lines = [profile("str", "strength", 3, "dumbbells", 70)] + LIBRARY
    lines += ["PLAN user=str", "REPORT user=str", "EXIT"]
    add_case("05_func_plan_strength", "functional", "Strength ranking and budget fill.", lines)

    lines = [profile("end", "endurance", 4, "none", 90),
             profile("mob", "mobility", 2, "bands", 45)] + LIBRARY
    lines += ["PLAN user=end", "PLAN user=mob", "EXIT"]
    add_case("06_func_plan_goals", "functional", "Endurance and mobility plan branches.", lines)

    lines = [profile("u1", "endurance", 5, "none", 180), profile("u2", "strength", 1, "none", 20)]
    lines += LIBRARY[:5]
    for index in range(6):
        lines.append(log("u1", "run", 100, 5))
    lines += [log("u1", "burpee", 20, 5), "REPORT user=u1",
              "LEADERBOARD metric=points limit=3", "EXIT"]
    add_case("07_func_log_alerts", "functional", "Point alerts and milestone crossing.", lines)

    lines = [profile("stat", "mobility", 3, "none", 120)] + LIBRARY[:5]
    lines += [log("stat", "stretch", 7, 1), log("stat", "pushup", 11, 2),
              log("stat", "squat", 13, 3), log("stat", "plank", 9, 4),
              log("stat", "run", 21, 5), "REPORT user=stat", "EXIT"]
    add_case("08_func_report_stats", "functional", "Median, average and top muscle rollups.", lines)

    lines = [profile("b", "strength", 1, "none", 30), profile("a", "strength", 1, "none", 30),
             profile("c", "strength", 1, "none", 30)] + LIBRARY[:3]
    lines += [log("b", "pushup", 5, 5), log("a", "pushup", 5, 5)]
    lines += ["LEADERBOARD metric=points limit=9", "LEADERBOARD metric=sessions limit=2",
              "LEADERBOARD metric=minutes limit=1", "EXIT"]
    add_case("09_func_leaderboard_ties", "functional", "Tie-break order across all metrics.", lines)

    lines = [profile("u1", "strength", 2, "none", 40), LIBRARY[0], log("u1", "pushup", 10, 3),
             "ROLLBACK steps=1", "REPORT user=u1", "ROLLBACK steps=1", "PLAN user=u1",
             "ROLLBACK steps=1", "REPORT user=u1", "ROLLBACK steps=9", "EXIT"]
    add_case("10_func_rollback_chain", "functional", "Chained inverse snapshots and exhaustion.", lines)


def build_boundary_cases():
    """Create four threshold and tie-focused cases."""
    lines = ["", "# comment", "LEADERBOARD metric=points limit=5", "REPORT user=ghost",
             "PLAN user=ghost", "EXIT"]
    add_case("11_edge_empty", "boundary", "Empty repository and missing lookups.", lines)

    lines = [profile("lo", "strength", 1, "none", 10),
             profile("hi", "mobility", 5, "bench", 180),
             profile("bad1", "strength", 0, "none", 10),
             profile("bad2", "strength", 6, "none", 10),
             profile("bad3", "strength", 1, "none", 9),
             profile("bad4", "strength", 1, "none", 181)]
    lines += [LIBRARY[0], LIBRARY[9],
              "ADDEX ex=x name=x muscle=upper equipment=none level=1 minutes=4 intensity=1",
              "ADDEX ex=x name=x muscle=upper equipment=none level=1 minutes=61 intensity=1",
              "ADDEX ex=x name=x muscle=upper equipment=none level=1 minutes=5 intensity=0",
              log("lo", "pushup", 1, 1), log("hi", "stretch", 100, 5),
              log("lo", "pushup", 0, 1), log("lo", "pushup", 101, 1),
              log("lo", "pushup", 1, 0), log("lo", "pushup", 1, 6),
              "LEADERBOARD metric=points limit=1", "LEADERBOARD metric=points limit=0",
              "LEADERBOARD metric=points limit=21", "ROLLBACK steps=1", "ROLLBACK steps=0",
              "ROLLBACK steps=101", "EXIT"]
    add_case("12_edge_thresholds", "boundary", "Exact valid and invalid boundary sweeps.", lines)

    lines = [profile("u", "strength", -1, "none", 10),
             profile("u", "strength", 1, "none", -0),
             profile("u", "strength", 999999999, "none", 10),
             "ADDEX ex=e name=e muscle=upper equipment=none level=1 minutes=-5 intensity=2",
             "LOG user=u ex=e reps=-1 effort=1",
             profile("recover", "strength", 1, "none", 10), LIBRARY[0],
             log("recover", "pushup", 1, 1), "REPORT user=recover", "EXIT"]
    add_case("13_edge_zero_neg_extremes", "boundary", "Negative and oversized integer rejection.", lines)

    lines = [profile("solo", "mobility", 2, "none", 10), LIBRARY[0],
             "PLAN user=solo", log("solo", "pushup", 5, 5),
             profile("tie1", "strength", 1, "none", 30), profile("tie2", "strength", 1, "none", 30),
             "LEADERBOARD metric=points limit=3", "LEADERBOARD metric=minutes limit=3", "EXIT"]
    add_case("14_edge_single_and_ties", "boundary", "Single entity and deterministic tie ordering.", lines)


def build_control_cases():
    """Create early-exit and loop-control cases."""
    lines = ["QUIT", "REPORT user=never", "EXIT extra=1", "LEADERBOARD metric=points limit=2",
             "# ignored line", "REPORT user=ghost", "EXIT"]
    add_case("15_cf_early_exits", "control_flow", "Quit, malformed exits, and guards.", lines)

    lines = [profile("u1", "strength", 1, "none", 20)]
    lines += [LIBRARY[0], "ADDEX", "LOG user=u1 ex=pushup reps=5",
              log("u1", "pushup", 5, 2), "", "# between commands",
              "LEADERBOARD metric=sessions limit=3", "REPORT user=u1", "EXIT"]
    add_case("16_cf_loop_continue", "control_flow", "Blank lines and bad records continue the loop.", lines)


def build_error_cases():
    """Create syntax and recoverable domain error cases."""
    lines = ["REGISTER user", "REGISTER user=u goal", "REGISTER user=u goal=strength level=1",
             "REGISTER user=u user=v goal=strength level=1 equipment=none minutes=20",
             "REGISTER user=u goal=strength level=1 equipment=none minutes=20 extra=1",
             "NOPE user=u", "REGISTER user=u goal=strength level=1 equipment=none minutes=20",
             "REPORT user=u", "EXIT"]
    add_case("17_err_syntax_args", "error_handling", "Malformed tokens, duplicates and extras.", lines)

    lines = ["REPORT user=ghost", "PLAN user=ghost", log("ghost", "pushup", 10, 3),
             "ADDEX ex=dup name=dup muscle=upper equipment=none level=1 minutes=10 intensity=2",
             "ADDEX ex=dup name=dup2 muscle=lower equipment=none level=1 minutes=10 intensity=2",
             profile("u1", "strength", 1, "none", 10), "PLAN user=u1",
             LIBRARY[0], "PLAN user=u1", log("u1", "missing", 5, 3),
             log("u1", "pushup", 5, 3), "REPORT user=u1", "EXIT"]
    add_case("18_err_domain_recovery", "error_handling", "Domain failures followed by recovery.", lines)


def build_stress_cases():
    """Create scaled and adversarial churn cases with fixed random seed."""
    lines = []
    for index in range(20):
        lines.append(profile("u{:02d}".format(index), ["strength", "endurance", "mobility"][index % 3],
                             1 + index % 5, ["none", "bands", "dumbbells", "barbell"][index % 4],
                             10 + index * 8))
    for index in range(20):
        lines.append("ADDEX ex=e{:02d} name=n{:02d} muscle={} equipment={} level={} minutes={} intensity={}".format(
            index, index, ["upper", "lower", "core", "full", "cardio"][index % 5],
            ["none", "bands", "dumbbells", "barbell"][index % 4], 1 + index % 5,
            5 + index % 40, 1 + index % 5))
    lines += ["ROLLBACK steps=3", "LEADERBOARD metric=points limit=20"]
    log_count = 0
    while len(lines) < 620:
        user = "u{:02d}".format(RNG.randrange(20))
        ex = "e{:02d}".format(RNG.randrange(20))
        lines.append(log(user, ex, RNG.randint(1, 100), RNG.randint(1, 5)))
        log_count += 1
        if log_count % 70 == 0:
            lines.append("REPORT user=" + user)
        if log_count % 95 == 0:
            lines.append("LEADERBOARD metric=minutes limit=10")
    lines.append("REPORT user=u00")
    lines.append("EXIT")
    add_case("19_stress_scale", "stress", "620+ deterministic mixed commands at scale.", lines, 4000)

    lines = [profile("base", "strength", 2, "none", 45)]
    lines += LIBRARY[:6]
    next_ex = 1000
    for step in range(500):
        user = ["base", "u1", "u2", "u3"][step % 4]
        if step % 9 == 0:
            lines.append(profile(user, ["strength", "endurance", "mobility"][step % 3],
                                 1 + step % 5, ["none", "bands", "dumbbells"][step % 3],
                                 20 + step % 100))
        elif step % 7 == 0:
            lines.append("ADDEX ex=x{} name=x{} muscle={} equipment=none level={} minutes={} intensity={}".format(
                next_ex, next_ex, ["upper", "lower", "core", "full", "cardio"][step % 5],
                1 + step % 5, 5 + step % 30, 1 + step % 5))
            next_ex += 1
        elif step % 11 == 0:
            lines.append("ROLLBACK steps={}".format(1 + step % 4))
        elif step % 13 == 0:
            lines.append("PLAN user=" + user)
        elif step % 17 == 0:
            lines.append("REPORT user=" + user)
        elif step % 19 == 0:
            lines.append("LEADERBOARD metric=sessions limit={}".format(1 + step % 20))
        else:
            exercise = "e{:02d}".format(RNG.randrange(6)) if step % 2 else "x{}".format(next_ex - 1)
            lines.append(log(user, exercise, RNG.randint(1, 100), RNG.randint(1, 5)))
    lines.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress", "Interleaved create/query/rollback churn.", lines, 4000)


def main():
    """Generate every input file and the canonical manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    build_smoke_cases()
    build_functional_cases()
    build_boundary_cases()
    build_control_cases()
    build_error_cases()
    build_stress_cases()
    build_manifest()
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
