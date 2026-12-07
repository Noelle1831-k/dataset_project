"""Deterministic CustomFit conformance-case generator (seed 7777)."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)


def register(user, level, goal, days, minutes, equipment, adherence=None):
    tail = " adherence=%d" % adherence if adherence is not None else ""
    return ("REGISTER user=%s level=%d goal=%s days=%d minutes=%d equipment=%s%s"
            % (user, level, goal, days, minutes, equipment, tail))


def emit(case_id, tag, lines, description):
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_cases():
    cases = []

    cases.append(emit("01_smoke_basic", "smoke", [
        "REGISTER user=ada level=2 goal=strength days=3 minutes=40 equipment=bodyweight adherence=60",
        "GENERATE user=ada",
        "REPORT user=ada",
        "FILTER goal=strength sort=load order=desc",
        "EXIT",
    ], "Register, generate, report, and inspect one profile."))

    cases.append(emit("02_smoke_workflow", "smoke", [
        "REGISTER user=bo level=3 goal=endurance days=4 minutes=50 equipment=basic",
        "REGISTER user=cy level=1 goal=mobility days=2 minutes=25 equipment=bodyweight adherence=30",
        "GENERATE user=bo",
        "UPDATE user=cy adherence=70",
        "LEADERBOARD metric=weekly top=3",
        "FILTER sort=id",
        "REMOVE user=bo",
        "ROLLBACK steps=1",
        "REPORT user=bo",
        "QUIT",
        "REPORT user=cy",
    ], "Full lifecycle including rollback and an ignored post-QUIT line."))

    cases.append(emit("03_func_register_update", "functional", [
        register("fitA", 3, "endurance", 4, 50, "basic", 55),
        "UPDATE user=fitA level=4",
        "UPDATE user=fitA goal=weight_loss",
        "UPDATE user=fitA days=5",
        "UPDATE user=fitA minutes=70",
        "UPDATE user=fitA equipment=gym",
        "UPDATE user=fitA adherence=75",
        "REPORT user=fitA",
        "GENERATE user=fitA",
        "FILTER goal=weight_loss sort=weekly order=desc limit=3",
        "EXIT",
    ], "Exercise every UPDATE field and report before and after plan creation."))

    variants = [
        ("s1", 1, "strength", 2, 20, "bodyweight"),
        ("s2", 5, "strength", 7, 120, "gym"),
        ("e1", 2, "endurance", 3, 55, "bodyweight"),
        ("w1", 4, "weight_loss", 5, 65, "basic"),
        ("m1", 1, "mobility", 2, 30, "bodyweight"),
        ("x1", 3, "mobility", 6, 90, "basic"),
    ]
    lines = [register(*roman) for roman in variants]
    lines += ["GENERATE user=" + roman[0] for roman in variants]
    lines += ["FILTER sort=weekly order=desc", "FILTER goal=mobility",
              "LEADERBOARD metric=load top=4", "EXIT"]
    cases.append(emit("04_func_generate_variants", "functional", lines,
                      "Generate plans across every goal, level, and equipment tier."))

    lines = [
        register("l1", 1, "strength", 2, 20, "bodyweight", 10),
        register("l2", 2, "endurance", 3, 45, "bodyweight", 40),
        register("l3", 3, "weight_loss", 4, 60, "basic", 55),
        register("l4", 4, "mobility", 5, 70, "gym", 70),
        register("l5", 5, "strength", 7, 120, "gym", 90),
        "GENERATE user=l2", "GENERATE user=l3", "GENERATE user=l5",
        "FILTER level=3", "FILTER goal=strength", "FILTER days=4",
        "FILTER equipment=bodyweight", "FILTER min_adherence=55 sort=id",
        "FILTER sort=compact order=asc",
        "FILTER sort=load order=desc limit=2", "EXIT",
    ]
    lines[-2] = "FILTER sort=load order=desc limit=2"
    lines.insert(-2, "FILTER sort=adherence order=desc limit=3")
    cases.append(emit("05_func_filter_predicates", "functional", lines,
                      "Predicate combinations, sort keys, ordering, and limits."))

    lines = [
        register("tieA", 2, "strength", 2, 30, "bodyweight", 50),
        register("tieB", 2, "endurance", 3, 40, "basic", 50),
        register("tieC", 3, "weight_loss", 4, 50, "gym", 50),
        register("tieD", 4, "mobility", 5, 60, "gym", 50),
        "GENERATE user=tieC", "GENERATE user=tieD",
        "LEADERBOARD metric=adherence top=4",
        "UPDATE user=tieB adherence=90",
        "LEADERBOARD metric=adherence top=2",
        "LEADERBOARD metric=load top=4", "EXIT",
    ]
    cases.append(emit("06_func_leaderboard_ties", "functional", lines,
                      "Equal metrics resolve through the ascending-id tie break."))

    lines = [
        register("ra", 2, "strength", 3, 40, "bodyweight"),
        register("rb", 3, "endurance", 4, 50, "basic"),
        "GENERATE user=ra", "UPDATE user=rb adherence=70",
        "ROLLBACK steps=1", "FILTER sort=id", "ROLLBACK steps=2",
        "FILTER", "ROLLBACK steps=9", "REGISTER user=rc level=2 goal=mobility days=2 minutes=25 equipment=bodyweight",
        "GENERATE user=rc", "ROLLBACK steps=2", "FILTER", "EXIT",
    ]
    cases.append(emit("07_func_rollback_chain", "functional", lines,
                      "Nested rollback chains, range rejection, and restored plan ids."))

    lines = [
        register("statA", 3, "strength", 2, 35, "bodyweight", 20),
        register("statB", 2, "endurance", 3, 50, "basic", 65),
        register("statC", 5, "weight_loss", 4, 65, "gym", 80),
        register("statD", 1, "mobility", 7, 30, "bodyweight", 45),
        "GENERATE user=statA", "GENERATE user=statB",
        "GENERATE user=statC", "GENERATE user=statD",
        "REPORT user=statA", "REPORT user=statB",
        "REPORT user=statC", "REPORT user=statD", "EXIT",
    ]
    cases.append(emit("08_func_report_metrics", "functional", lines,
                      "Integer mean, median, p90, score, and threshold alerts."))

    lines = [
        register("rmA", 2, "strength", 3, 45, "bodyweight", 60),
        register("rmB", 3, "endurance", 4, 55, "basic", 70),
        register("rmC", 4, "mobility", 5, 70, "gym", 80),
        "GENERATE user=rmA", "GENERATE user=rmB", "GENERATE user=rmC",
        "REMOVE user=rmB", "REPORT user=rmB", "FILTER sort=load order=desc",
        "LEADERBOARD metric=weekly top=5", "REMOVE user=rmA",
        "ROLLBACK steps=1", "FILTER sort=id", "EXIT",
    ]
    cases.append(emit("09_func_remove_and_restore", "functional", lines,
                      "Removal, not-found reporting, aggregates, and remove rollback."))

    lines = [
        register("csa", 2, "strength", 3, 40, "bodyweight", 50),
        "GENERATE user=csa", "UPDATE user=csa minutes=70",
        "REPORT user=csa", "GENERATE user=csa",
        "UPDATE user=csa adherence=85", "REPORT user=csa",
        "ROLLBACK steps=4", "REPORT user=csa", "GENERATE user=csa",
        "FILTER", "LEADERBOARD metric=load top=2", "EXIT",
    ]
    cases.append(emit("10_func_cross_command_state", "functional", lines,
                      "Staleness, regeneration, allocator restore, and cross-command state."))

    cases.append(emit("11_edge_empty", "boundary", [
        "", "   ", "FILTER", "LEADERBOARD metric=adherence top=5",
        "REPORT user=ghost", "ROLLBACK", "", "FILTER limit=20", "EXIT",
    ], "Empty registry, blank lines, and empty-journal range handling."))

    lines = [
        register("min", 1, "mobility", 2, 20, "bodyweight", 0),
        register("max", 5, "strength", 7, 120, "gym", 100),
        register("low", 2, "strength", 3, 40, "bodyweight", 39),
        register("edge", 2, "strength", 3, 40, "bodyweight", 40),
        register("high", 2, "strength", 3, 40, "bodyweight", 41),
        "GENERATE user=min", "GENERATE user=max",
        "REPORT user=min", "REPORT user=edge", "REPORT user=high",
        "FILTER min_adherence=40 sort=adherence order=asc",
        "FILTER level=1", "FILTER level=5", "FILTER days=2", "FILTER days=7",
        "FILTER limit=1 sort=id", "FILTER limit=20",
        "LEADERBOARD metric=load top=3", "EXIT",
    ]
    cases.append(emit("12_edge_thresholds", "boundary", lines,
                      "Exact lower/upper bounds and strict versus inclusive thresholds."))

    lines = [
        "REGISTER user=neg level=-1 goal=strength days=3 minutes=30 equipment=gym",
        "REGISTER user=zero level=0 goal=strength days=0 minutes=0 equipment=bodyweight",
        "REGISTER user=big level=999 goal=strength days=99 minutes=9999 equipment=gym",
        "UPDATE user=ghost level=-2", "ROLLBACK steps=-1", "ROLLBACK steps=0",
        "ROLLBACK steps=99",
        register("ok", 1, "endurance", 2, 20, "bodyweight", 0),
        "UPDATE user=ok minutes=-20", "UPDATE user=ok adherence=101",
        "FILTER level=-1", "LEADERBOARD metric=adherence top=0",
        "FILTER limit=0", "REPORT user=ok", "EXIT",
    ]
    cases.append(emit("13_edge_zero_neg_extremes", "boundary", lines,
                      "Negative, zero, and oversized integers are rejected without state change."))

    lines = [
        register("aaa", 2, "strength", 2, 20, "bodyweight", 50),
        register("bbb", 2, "strength", 2, 20, "bodyweight", 50),
        register("ccc", 2, "strength", 2, 20, "bodyweight", 50),
        register("ddd", 2, "strength", 2, 20, "bodyweight", 50),
        "GENERATE user=aaa",
        "LEADERBOARD metric=adherence top=4",
        "LEADERBOARD metric=load top=2",
        "FILTER sort=adherence order=asc",
        "FILTER sort=adherence order=desc limit=2",
        "FILTER limit=1", "EXIT",
    ]
    cases.append(emit("14_edge_single_and_ties", "boundary", lines,
                      "Single-plan membership and four-way metric ties."))

    cases.append(emit("15_cf_early_exits", "control_flow", [
        register("early", 2, "strength", 2, 20, "bodyweight"),
        "GENERATE user=early",
        "EXIT",
        register("after", 3, "endurance", 4, 40, "gym"),
        "REPORT user=after",
    ], "EXIT stops immediately; later lines must never be evaluated."))

    lines = [register("u%d" % i, 1 + (i % 5), ("strength", "endurance", "weight_loss", "mobility")[i % 4],
                      2 + (i % 6), 20 + i * 10, ("bodyweight", "basic", "gym")[i % 3],
                      i * 10)
             for i in range(1, 9)]
    lines += ["GENERATE user=u2", "GENERATE user=u5", "GENERATE user=u8"]
    for i in range(18):
        lines.append("FILTER level=%d sort=%s order=%s limit=%d"
                     % (1 + (i % 5), ("id", "adherence", "load", "weekly")[i % 4],
                        ("asc", "desc")[i % 2], 1 + (i % 6)))
    lines += ["FILTER min_adherence=50", "LEADERBOARD metric=weekly top=3", "EXIT"]
    cases.append(emit("16_cf_loop_continue_break", "control_flow", lines,
                      "Repeated filter branches, guard clauses, and alternating sort paths."))

    cases.append(emit("17_err_syntax_args", "error_handling", [
        "REGISTER", "REGISTER user=x level=abc goal=strength days=3 minutes=30 equipment=gym",
        "REGISTER user=x level=1 level=2 goal=strength days=3 minutes=30 equipment=gym",
        "REGISTER user=x level=1 goal=strength days=3 minutes=30 equipment=gym extra=1",
        "REGISTER user=bad! level=1 goal=strength days=3 minutes=30 equipment=gym",
        "REGISTER user=x level=1 goal=strength days=3 minutes=30",
        "BOGUS", "REGISTER user=x=1 level=1 goal=strength days=3 minutes=30 equipment=gym",
        "REGISTER user=x level=1 goal= days=3 minutes=30 equipment=gym",
        "FILTER level", "FILTER level=1 bogus=2",
        register("fresh", 2, "endurance", 3, 40, "basic"),
        "REPORT user=fresh", "EXIT",
    ], "Malformed syntax, duplicate keys, unknown fields, and valid recovery."))

    cases.append(emit("18_err_domain_recovery", "error_handling", [
        "UPDATE user=ghost level=2", "GENERATE user=ghost", "REMOVE user=ghost",
        "ROLLBACK", register("dup", 2, "strength", 3, 40, "bodyweight"),
        register("dup", 4, "mobility", 5, 60, "gym"),
        "UPDATE user=dup goal=cardio", "UPDATE user=dup days=8",
        "GENERATE user=dup", "REMOVE user=dup", "ROLLBACK steps=1",
        "FILTER", "REPORT user=dup", "EXIT",
    ], "Domain failures followed by state-preserving recovery and rollback."))

    lines = [register("u%d" % i, 1 + (i % 5), ("strength", "endurance", "weight_loss", "mobility")[i % 4],
                      2 + (i % 6), 20 + (i % 10) * 10,
                      ("bodyweight", "basic", "gym")[i % 3], (i * 7) % 101)
             for i in range(20)]
    suffix = []
    for i in range(580):
        user = "u%d" % (i % 20)
        kind = i % 12
        if kind == 0:
            suffix.append("UPDATE user=%s level=%d" % (user, 1 + (i % 5)))
        elif kind == 1:
            suffix.append("UPDATE user=%s adherence=%d" % (user, (i * 3) % 101))
        elif kind == 2:
            suffix.append("GENERATE user=" + user)
        elif kind == 3:
            suffix.append("FILTER goal=%s sort=adherence order=desc"
                          % ("strength", "endurance", "weight_loss", "mobility")[i % 4])
        elif kind == 4:
            suffix.append("FILTER level=%d limit=%d" % (1 + (i % 5), 1 + (i % 10)))
        elif kind == 5:
            suffix.append("REPORT user=" + user)
        elif kind == 6:
            suffix.append("LEADERBOARD metric=%s top=%d"
                          % (("adherence", "load", "weekly")[i % 3], 1 + (i % 8)))
        elif kind == 7:
            suffix.append("FILTER sort=%s order=%s limit=3"
                          % (("id", "adherence", "load", "weekly")[i % 4],
                             ("asc", "desc")[i % 2]))
        elif kind == 8:
            suffix.append("UPDATE user=%s minutes=%d" % (user, 20 + (i % 11) * 10))
        elif kind == 9:
            suffix.append("FILTER days=%d min_adherence=%d" % (2 + (i % 6), i % 60))
        elif kind == 10:
            suffix.append("LEADERBOARD metric=weekly top=5")
        else:
            suffix.append("FILTER equipment=%s" % ("bodyweight", "basic", "gym")[i % 3])
    lines += suffix + ["EXIT"]
    assert len(lines) == 601
    cases.append(emit("19_stress_scale", "stress", lines,
                      "601 deterministic commands over twenty profiles and repeated queries."))

    lines = []
    for cycle in range(40):
        user = "c%03d" % cycle
        lines += [
            register(user, 1 + (cycle % 5), ("strength", "endurance", "weight_loss", "mobility")[cycle % 4],
                     2 + (cycle % 6), 20 + (cycle % 6) * 15,
                     ("bodyweight", "basic", "gym")[cycle % 3], (cycle * 9) % 101),
            "UPDATE user=%s adherence=%d" % (user, (cycle * 13) % 101),
            "GENERATE user=" + user,
            "REPORT user=" + user,
            "FILTER sort=load order=desc limit=5",
            "UPDATE user=%s days=%d" % (user, 2 + ((cycle + 2) % 6)),
            "REMOVE user=" + user,
            "ROLLBACK steps=1",
            "REPORT user=" + user,
            "ROLLBACK steps=3",
            "LEADERBOARD metric=load top=3",
            register(user, 2, "strength", 3, 40, "bodyweight"),
            "FILTER sort=id",
        ]
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800
    cases.append(emit("20_stress_adversarial_churn", "stress", lines,
                      "520 interleaved create/update/remove/rollback churn commands."))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p474_customfit",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    target = HERE / "manifest.json"
    target.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
