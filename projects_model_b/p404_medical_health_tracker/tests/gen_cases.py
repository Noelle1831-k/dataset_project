#!/usr/bin/env python3
"""Generate deterministic Model-B CLI cases and manifest (seed 7777)."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
ENTRIES = []

METRICS = ("steps", "sleep", "nutrition", "stress", "exercise")
USERS = (
    ("u1", "Alice", 34, "F"),
    ("u2", "Bob_7", 51, "M"),
    ("u3", "Cy-X", 19, "X"),
)


def add(case_id, tag, lines, description):
    """Write one input file and register its manifest entry."""
    name = case_id + ".in"
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / name).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(uid, name, age, sex):
    return "REGISTER id=%s name=%s age=%s sex=%s" % (uid, name, age, sex)


def log(uid, metric, value):
    return "LOG id=%s metric=%s value=%s" % (uid, metric, value)


def seed_users():
    return [register(*row) for row in USERS]


# smoke
add("01_smoke_basic", "smoke", [
    register("alice", "Alice", 34, "F"),
    "LOG id=alice metric=steps value=8200",
    "REPORT id=alice",
    "EXIT",
], "register, log one metric, report, and clean exit")

add("02_smoke_workflow", "smoke", seed_users() + [
    log("u1", "steps", 7000), log("u2", "steps", 9000),
    log("u3", "steps", 12000), "FILTER metric=steps min=7000 max=9000",
    "LEADERBOARD metric=steps top=2", "LOG id=u1 metric=stress value=35",
    "REPORT id=u1", "ROLLBACK n=1", "REPORT id=u1",
], "multi-user filter, leaderboard, and one-step rollback")

# functional
add("03_func_registration", "functional", [
    register("a1", "Ann", 0, "F"), register("b-2", "Ben_2", 120, "M"),
    register("c_3", "Cal", 45, "X"), register("a1", "Again", 30, "F"),
    register("bad!", "Name", 20, "F"), register("long", "n", 20, "M"),
    register("d4", "Dee", 121, "F"), register("e5", "Eve", 30, "Z"),
    register("f6", "Fay", 30, "F"), "REGISTER id=f6 name=Fay age=30 sex=F extra=1",
    "REPORT id=a1", "REPORT id=b-2",
], "valid identities, duplicate, malformed IDs, age and enum bounds, unknown key")

add("04_func_logging", "functional", [
    register("m1", "Mia", 41, "F"), log("m1", "steps", 0),
    log("m1", "sleep", 1440), log("m1", "nutrition", 10000),
    log("m1", "stress", 100), log("m1", "exercise", 1440),
    log("m1", "steps", 50000), log("m1", "steps", 12345),
    "LOG id=none metric=steps value=10", "LOG id=m1 metric=pulse value=70",
    log("m1", "steps", -1), "LOG id=m1 metric=sleep value=1441",
    "LOG id=m1 metric=steps value=abc", "REPORT id=m1",
    "FILTER metric=steps min=0 max=50000 sort=desc",
], "all metric ranges, repeated latest value, unknown user/metric, and bad types")

add("05_func_update_remove", "functional", [
    register("x1", "Xena", 29, "F"), log("x1", "steps", 4000),
    log("x1", "steps", 5000), "UPDATE id=x1 metric=steps value=7777",
    "UPDATE id=x1 metric=sleep value=480", "REPORT id=x1",
    "REMOVE id=x1", "REPORT id=x1", "REGISTER id=x1 name=Xena age=29 sex=F",
    "LOG id=x1 metric=sleep value=420", "REPORT id=x1",
    "REMOVE id=ghost", "UPDATE id=ghost metric=steps value=1",
], "latest-record update, absent metric, remove, re-register, and missing IDs")

add("06_func_filter_sort", "functional", seed_users() + [
    log("u1", "steps", 9000), log("u2", "steps", 7000),
    log("u3", "steps", 9000), "FILTER metric=steps min=7000 max=9000 sort=asc",
    "FILTER metric=steps min=7000 max=9000 sort=desc",
    "FILTER metric=steps min=9001 max=50000",
    "FILTER metric=steps min=1000 max=2000",
    "FILTER metric=steps min=7000 max=9000 sort=sideways",
    "FILTER metric=steps min=9000 max=8000",
    "FILTER metric=sleep min=0 max=1440",
], "inclusive ranges, tied values, both sort orders, empty result, and bad filters")

add("07_func_leaderboard", "functional", seed_users() + [
    log("u1", "steps", 6000), log("u1", "steps", 8000),
    log("u2", "steps", 7000), log("u3", "steps", 9000),
    log("u3", "steps", 9001), "LEADERBOARD metric=steps",
    "LEADERBOARD metric=steps top=1", "LEADERBOARD metric=steps top=10",
    "LEADERBOARD metric=stress", "LEADERBOARD metric=pulse",
    "LEADERBOARD metric=steps top=0", "LEADERBOARD metric=steps top=11",
    "LEADERBOARD metric=steps top=abc",
], "floor-average ties, default and capped top-K, absent metric, and bounds")

add("08_func_report", "functional", [
    register("r1", "Rae", 62, "F"), "REPORT id=r1",
    log("r1", "sleep", 300), log("r1", "steps", 2000),
    log("r1", "stress", 80), "REPORT id=r1",
    register("r2", "Rio", 38, "M"), log("r2", "stress", 100),
    log("r2", "sleep", 0), log("r2", "steps", 0), "REPORT id=r2",
    log("r2", "sleep", 600), log("r2", "steps", 12000),
    "REPORT id=r2", "REPORT id=missing",
], "ideal defaults, sleep/steps penalties, risk clamp, and missing user")

add("09_func_rollback", "functional", [
    register("a", "Ana", 30, "F"), register("b", "Bo", 31, "M"),
    log("a", "steps", 1000), "ROLLBACK n=1", "REPORT id=a",
    "ROLLBACK n=1", "REPORT id=b", "ROLLBACK n=3",
    log("a", "steps", 9000), log("b", "steps", 8000),
    "ROLLBACK n=2", "FILTER metric=steps min=0 max=50000",
    "ROLLBACK n=0", "ROLLBACK n=abc", "ROLLBACK n=64",
], "single and chained rollback, replayed state, and invalid histories")

add("10_func_cross_state", "functional", [
    register("p1", "Pia", 44, "F"), register("p2", "Quinn", 23, "X"),
    log("p1", "steps", 3000), log("p2", "steps", 3000),
    log("p1", "stress", 20), log("p2", "stress", 60),
    "FILTER metric=steps min=3000 max=3000 sort=desc",
    "LEADERBOARD metric=steps top=5", "UPDATE id=p1 metric=steps value=11000",
    "FILTER metric=steps min=5000 max=20000", "LEADERBOARD metric=stress",
    "REPORT id=p1", "REMOVE id=p2", "ROLLBACK n=1",
    "LEADERBOARD metric=stress top=2", "REPORT id=p2",
], "cross-command state after update, remove, and rollback")

# boundary
add("11_edge_empty", "boundary", [
    "", "   ", "FILTER metric=steps min=0 max=50000",
    "LEADERBOARD metric=steps", "REPORT id=nobody", "REMOVE id=nobody",
    "ROLLBACK n=1", "", "QUIT",
], "empty repository query behavior, blank-line skipping, and QUIT")

add("12_edge_thresholds", "boundary", [
    register("t0", "Zero", 0, "M"), register("t120", "Max", 120, "F"),
    register("t121", "Over", 121, "F"),
    log("t0", "steps", 0), log("t0", "steps", 50000),
    log("t0", "sleep", 0), log("t0", "sleep", 1440),
    log("t0", "stress", 0), log("t0", "stress", 100),
    "FILTER metric=steps min=0 max=0", "FILTER metric=steps min=50000 max=50000",
    "FILTER metric=steps min=0 max=50001", "FILTER metric=stress min=100 max=100",
    "LEADERBOARD metric=steps top=10", "ROLLBACK n=1", "ROLLBACK n=2",
], "inclusive min/max boundaries, exact age limits, and top-K limits")

add("13_edge_zero_neg_extremes", "boundary", [
    register("z", "Zed", 1, "X"), log("z", "steps", 0),
    log("z", "stress", 0), "REPORT id=z",
    log("z", "steps", -1), log("z", "stress", -1),
    "LOG id=z metric=steps value=999999999999999999999999",
    "FILTER metric=steps min=-5 max=10", "LEADERBOARD metric=steps top=-1",
    "LEADERBOARD metric=stress top=010", "REPORT id=z",
    "ROLLBACK n=-1", "REMOVE id=z", "REPORT id=z",
], "zero values, negatives, huge integers, signed options, and recovery")

add("14_edge_single_and_ties", "boundary", [
    register("one", "Solo", 50, "F"), "LEADERBOARD metric=steps",
    "FILTER metric=steps min=0 max=50000", "REPORT id=one",
    log("one", "exercise", 30), log("one", "exercise", 31),
    log("one", "sleep", 479), log("one", "sleep", 481),
    "REPORT id=one", "LEADERBOARD metric=exercise top=1",
    "FILTER metric=exercise min=30 max=31 sort=desc",
    "UPDATE id=one metric=exercise value=0", "FILTER metric=exercise min=0 max=30",
], "single user, odd/even averages, and one-value ties")

# control flow
add("15_cf_early_exits", "control_flow", [
    register("e1", "Eve", 20, "F"), "EXIT",
    "LOG id=e1 metric=steps value=10", "REPORT id=e1", "QUIT",
], "EXIT stops the loop immediately despite trailing commands")

add("16_cf_loop_continue_break", "control_flow", [
    "", "", "REGISTER id=k1 name=Kim age=33 sex=F", "",
    "LOG id=k1 metric=steps value=100", "   ",
    "LOG id=k1 metric=stress value=55", "REPORT id=k1", "",
    "BADCOMMAND", "LEADERBOARD metric=steps", "",
    "LOG id=k1 metric=sleep value=500", "EXIT",
    "LOG id=k1 metric=sleep value=999",
], "blank-line continue, alternating valid/invalid lines, and loop break")

# errors
add("17_err_syntax_args", "error_handling", [
    "REGISTER id=a1", "REGISTER id=a1 name=Ann age=20 sex=F extra=1",
    "REGISTER id=a1 name=Ann name=Other age=20 sex=F",
    "REGISTER id=a1 name=Ann age=x sex=F", "register id=a1 name=Ann age=20 sex=F",
    "REGISTER id=a1 name=Ann age=20 sex=F junk",
    "LOG id=a1 metric=steps value=10 extra=1", "LOG id=a1 metric=steps",
    "FILTER metric=steps min=0", "NOPE id=a1", "EXIT trailing=1",
    register("a1", "Ann", 20, "F"), "LOG id=a1 metric=steps value=10",
    "REPORT id=a1", "QUIT",
], "malformed tokens, wrong key sets, unknown command, and valid recovery")

add("18_err_domain_recovery", "error_handling", [
    seed_users()[0], "LOG id=ghost metric=steps value=100",
    "LOG id=u1 metric=sleep value=-1", "UPDATE id=u1 metric=steps value=5",
    "REGISTER id=u1 name=Other age=20 sex=M", "LOG id=u1 metric=pulse value=1",
    "FILTER metric=steps min=8 max=1", "LEADERBOARD metric=steps top=12",
    "ROLLBACK n=9", "REPORT id=ghost", "REMOVE id=ghost",
    "LOG id=u1 metric=steps value=5000", "UPDATE id=u1 metric=steps value=6000",
    "REPORT id=u1", "LEADERBOARD metric=steps top=1", "ROLLBACK n=1",
    "FILTER metric=steps min=0 max=50000", "REPORT id=u1",
], "domain errors followed by recovery mutations and rollback replay")

# stress
def build_stress_scale():
    rng = random.Random(7777)
    lines = [register("s%d" % i, "User%d" % i, 18 + i, "MFX"[i % 3])
             for i in range(1, 9)]
    for step in range(620):
        uid = "s%d" % rng.randint(1, 12)
        metric = METRICS[rng.randrange(len(METRICS))]
        value = rng.randint(0, 100)
        choice = rng.randrange(100)
        if choice < 62:
            lines.append(log(uid, metric, value))
        elif choice < 72:
            lines.append("UPDATE id=%s metric=%s value=%d" % (uid, metric, value))
        elif choice < 80:
            lines.append("REPORT id=" + uid)
        elif choice < 87:
            lines.append("FILTER metric=%s min=%d max=%d" %
                         (metric, value, value + 25))
        elif choice < 93:
            lines.append("LEADERBOARD metric=%s top=%d" %
                         (metric, rng.randint(1, 10)))
        elif choice < 96:
            lines.append("REMOVE id=" + uid)
        elif choice < 99:
            lines.append("ROLLBACK n=" + str(rng.randint(1, 3)))
        else:
            lines.append("LOG id=%s metric=%s value=-1" % (uid, metric))
    lines.append("REPORT id=s1")
    lines.append("EXIT")
    return lines


add("19_stress_scale", "stress", build_stress_scale(),
    "620 deterministic mixed commands over eight users and all queries")


def build_stress_churn():
    rng = random.Random(7777)
    lines = []
    for cycle in range(18):
        uid = "c%d" % ((cycle % 5) + 1)
        name = "Cycle%d" % ((cycle % 5) + 1)
        lines.append(register(uid, name, 20 + (cycle % 40), "MFX"[cycle % 3]))
        lines.append(log(uid, "steps", rng.randint(0, 20000)))
        lines.append(log(uid, "sleep", rng.randint(240, 720)))
        lines.append(log(uid, "stress", rng.randint(0, 100)))
        lines.append("UPDATE id=%s metric=steps value=%d" %
                     (uid, rng.randint(0, 30000)))
        lines.append("FILTER metric=sleep min=300 max=600 sort=desc")
        lines.append("LEADERBOARD metric=steps top=3")
        lines.append("REPORT id=" + uid)
        if cycle % 4 == 0:
            lines.append("ROLLBACK n=2")
        elif cycle % 7 == 0:
            lines.append("REMOVE id=" + uid)
        else:
            lines.append("ROLLBACK n=1")
        lines.append("LOG id=c1 metric=exercise value=" + str(cycle * 3))
    lines.append("LEADERBOARD metric=exercise top=10")
    lines.append("REPORT id=c1")
    lines.append("QUIT")
    return lines


add("20_stress_adversarial_churn", "stress", build_stress_churn(),
    "interleaved create/log/update/filter/rollback/remove cycles")

manifest = {
    "schema_version": "2.0",
    "task_id": "p404_medical_health_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(BASE / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(ENTRIES))
