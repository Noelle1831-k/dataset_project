"""Deterministic generator for the Speed Master semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p026_speed_master"
CASES = []


def emit(name, tag, description, lines, timeout_ms=2000):
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    body = ""
    for line in lines:
        body += line + "\n"
    with open(os.path.join(CASES_DIR, name + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append(
        {
            "id": name,
            "tag": tag,
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": timeout_ms,
            "description": description,
        }
    )


def case_smoke_basic():
    lines = [
        "CAR comet 320 120 90 2",
        "TRACK alpine 1200 5",
        "QUERY comet",
        "RUN comet alpine 0",
        "BEST alpine",
        "STATS",
        "QUIT",
    ]
    emit("01_smoke_basic", "smoke", "Register, query, single lap, ranking and stats", lines)


def case_smoke_workflow():
    lines = [
        "CAR bolt 280 90 110 1",
        "CAR comet 320 120 90 2",
        "TRACK alpine 1200 5",
        "TRACK city 800 3",
        "",
        "RUN bolt alpine 0",
        "RUN comet alpine 1",
        "RUN bolt city 1",
        "QUERY bolt",
        "QUERY comet",
        "BEST alpine",
        "UNDO",
        "QUERY comet",
        "STATS",
        "QUIT",
    ]
    emit("02_smoke_workflow", "smoke", "Two cars on two tracks with a rollback", lines)


def case_func_registration():
    lines = [
        "CAR roadster 240 70 150 4",
        "CAR gt 380 140 80 0",
        "CAR rally 300 110 130 3",
        "CAR truck 180 40 60 2",
        "TRACK alpine 1200 5",
        "TRACK city 800 3",
        "TRACK desert 5000 12",
        "QUERY roadster",
        "QUERY gt",
        "QUERY rally",
        "QUERY truck",
        "BEST city",
        "STATS",
        "QUIT",
    ]
    emit("03_func_registration", "functional", "All four vehicles and three circuits registered", lines)


def case_func_physics():
    lines = [
        "CAR comet 300 100 100 3",
        "TRACK tiny 100 1",
        "TRACK mid 3600 7",
        "TRACK long 10000 20",
        "RUN comet tiny 0",
        "RUN comet tiny 1",
        "RUN comet mid 0",
        "RUN comet mid 1",
        "RUN comet long 0",
        "RUN comet long 1",
        "QUERY comet",
        "BEST tiny",
        "BEST mid",
        "STATS",
        "QUIT",
    ]
    emit("04_func_physics", "functional", "Lap model across corner counts and boost multipliers", lines)


def case_func_best_ranking():
    lines = [
        "CAR slowpoke 150 30 60 1",
        "CAR comet 320 120 90 2",
        "CAR gt 380 140 80 1",
        "CAR rally 300 110 130 2",
        "CAR roadster 240 70 150 3",
        "CAR mirage 260 95 120 1",
        "TRACK alpine 1200 5",
        "RUN slowpoke alpine 0",
        "RUN comet alpine 0",
        "RUN gt alpine 0",
        "RUN rally alpine 0",
        "RUN roadster alpine 0",
        "RUN mirage alpine 0",
        "BEST alpine",
        "STATS",
        "QUIT",
    ]
    emit("05_func_best_ranking", "functional", "Six ranked cars truncated to the top five", lines)


def case_func_tiebreak():
    lines = [
        "CAR zebra 250 80 100 1",
        "CAR alpha 250 80 100 1",
        "CAR Mike 250 80 100 1",
        "CAR _x 250 80 100 1",
        "CAR 9z 250 80 100 1",
        "TRACK flat 900 4",
        "RUN zebra flat 0",
        "RUN alpha flat 0",
        "RUN Mike flat 0",
        "RUN _x flat 0",
        "RUN 9z flat 0",
        "BEST flat",
        "QUERY 9z",
        "STATS",
        "QUIT",
    ]
    emit("06_func_tiebreak", "functional", "Equal lap times ordered by ascending car id", lines)


def case_func_undo_entities():
    lines = [
        "CAR ghost 260 90 100 2",
        "TRACK phantom 700 4",
        "QUERY ghost",
        "BEST phantom",
        "UNDO",
        "BEST phantom",
        "UNDO",
        "QUERY ghost",
        "UNDO",
        "CAR ghost 260 90 100 2",
        "TRACK phantom 700 4",
        "RUN ghost phantom 0",
        "QUERY ghost",
        "BEST phantom",
        "STATS",
        "QUIT",
    ]
    emit("07_func_undo_entities", "functional", "Undo removes vehicles and circuits then re-registers", lines)


def case_func_undo_run():
    lines = [
        "CAR comet 300 100 100 2",
        "TRACK alpine 1200 5",
        "RUN comet alpine 0",
        "RUN comet alpine 1",
        "RUN comet alpine 1",
        "QUERY comet",
        "UNDO",
        "QUERY comet",
        "UNDO",
        "QUERY comet",
        "BEST alpine",
        "RUN comet alpine 1",
        "QUERY comet",
        "STATS",
        "QUIT",
    ]
    emit("08_func_undo_run", "functional", "Rollback restores boost budget, lap count and best time", lines)


def case_func_stats():
    lines = [
        "CAR a1 200 60 80 1",
        "CAR b1 260 80 90 1",
        "CAR c1 320 120 100 2",
        "TRACK flat 1000 4",
        "TRACK hill 2000 9",
        "RUN a1 flat 0",
        "RUN b1 flat 0",
        "RUN c1 flat 0",
        "RUN a1 hill 0",
        "RUN b1 hill 0",
        "RUN c1 hill 0",
        "RUN a1 flat 1",
        "RUN b1 hill 1",
        "STATS",
        "RUN c1 flat 1",
        "STATS",
        "QUIT",
    ]
    emit("09_func_stats", "functional", "Odd and even lap counts for mean and median", lines)


def case_func_cross_state():
    lines = [
        "CAR comet 320 120 90 2",
        "TRACK alpine 1200 5",
        "RUN comet alpine 1",
        "QUERY comet",
        "UNDO",
        "QUERY comet",
        "RUN comet alpine 0",
        "CAR bolt 280 90 110 1",
        "RUN bolt alpine 1",
        "BEST alpine",
        "UNDO",
        "BEST alpine",
        "RUN comet alpine 1",
        "BEST alpine",
        "STATS",
        "QUERY bolt",
        "QUIT",
    ]
    emit("10_func_cross_state", "functional", "Interleaved runs, rollbacks and rankings", lines)


def case_func_multi_track():
    lines = [
        "CAR comet 320 120 90 2",
        "CAR rally 300 110 130 1",
        "TRACK alpine 1200 5",
        "TRACK city 800 3",
        "TRACK coast 4200 11",
        "RUN comet alpine 0",
        "RUN rally alpine 0",
        "RUN comet city 1",
        "RUN rally city 0",
        "RUN comet coast 0",
        "RUN rally coast 1",
        "BEST alpine",
        "BEST city",
        "BEST coast",
        "STATS",
        "QUIT",
    ]
    emit("11_func_multi_track", "functional", "Per-circuit rankings stay isolated", lines)


def case_edge_empty():
    emit("11_edge_empty", "boundary", "Empty and whitespace-only stdin yields no output", ["", "   ", "\t", "  \t  "])


def case_edge_thresholds():
    lines = [
        "CAR min 50 10 10 0",
        "CAR max 500 200 200 10",
        "CAR low 49 10 10 0",
        "CAR high 501 200 200 10",
        "CAR slow 50 9 10 0",
        "CAR feeble 50 10 9 0",
        "CAR over 50 10 10 11",
        "TRACK tmin 100 1",
        "TRACK tmax 10000 20",
        "TRACK short 99 1",
        "TRACK long 10001 1",
        "TRACK none 100 0",
        "TRACK many 100 21",
        "RUN min tmin 0",
        "RUN min tmax 0",
        "RUN max tmin 1",
        "RUN max tmax 1",
        "BEST tmin",
        "BEST tmax",
        "STATS",
        "QUIT",
    ]
    emit("12_edge_thresholds", "boundary", "Exact 50/500, 100/10000, 1/20 and boost-flag limits", lines)


def case_edge_extremes():
    lines = [
        "CAR signed +250 -80 100 1",
        "CAR neg -50 90 100 2",
        "CAR zero 0 0 0 0",
        "CAR giant 250 80 100 999999999",
        "CAR leading 250 080 00100 02",
        "CAR minuszero 250 80 100 -0",
        "TRACK t1 -100 4",
        "TRACK t2 +200 4",
        "TRACK t3 200 -3",
        "RUN neg t2 0",
        "RUN zero t2 2",
        "RUN leading t2 -1",
        "QUERY leading",
        "STATS",
        "QUIT",
    ]
    emit("13_edge_extremes", "boundary", "Signed, zero, overlong and leading-zero literals", lines)


def case_edge_single_ties():
    lines = [
        "CAR solo 250 80 100 1",
        "CAR twin 250 80 100 1",
        "TRACK flat 900 4",
        "RUN solo flat 0",
        "STATS",
        "BEST flat",
        "RUN twin flat 0",
        "BEST flat",
        "QUERY twin",
        "STATS",
        "QUIT",
    ]
    emit("14_edge_single_ties", "boundary", "Single lap statistics and a two-way tie", lines)


def case_cf_early_exits():
    lines = [
        "HELLO",
        "CAR",
        "STATS",
        "QUERY nope",
        "RUN nope flat 0",
        "CAR comet 320 120 90 1",
        "TRACK flat 900 4",
        "RUN comet flat 1",
        "BEST flat",
        "QUIT",
        "CAR ignored 100 20 20 1",
        "STATS",
    ]
    emit("15_cf_early_exits", "control_flow", "Guard clauses then QUIT short-circuits the tail", lines)


def case_cf_loop_continue():
    lines = [
        "CAR comet 300 100 100 2",
        "TRACK flat 900 4",
        "RUN comet flat 0",
        "RUN comet flat 2",
        "RUN comet flat 0",
        "RUN comet flat 3",
        "RUN comet flat 1",
        "RUN comet flat 1",
        "RUN comet flat 1",
        "RUN bogus flat 0",
        "RUN comet bogus 0",
        "BEST flat",
        "QUERY comet",
        "UNDO",
        "RUN comet flat 1",
        "STATS",
        "QUIT",
    ]
    emit("16_cf_loop_continue", "control_flow", "Invalid runs are skipped, boost budget drains to zero", lines)


def case_cf_alternating():
    lines = [
        "CAR comet 320 120 90 3",
        "TRACK ring 1600 6",
        "RUN comet ring 1",
        "RUN comet ring 0",
        "RUN comet ring 1",
        "UNDO",
        "RUN comet ring 0",
        "UNDO",
        "RUN comet ring 1",
        "BEST ring",
        "QUERY comet",
        "STATS",
        "QUIT",
    ]
    emit("17_cf_alternating", "control_flow", "Alternating boost and clean laps with rollbacks", lines)


def case_err_syntax():
    long_id = "abcdefghijklmnopq"
    lines = [
        "BOGUS a b",
        "CAR onlyid",
        "CAR too many 100 20 20 1 9",
        "CAR bad-id 250 80 100 1",
        "CAR " + long_id + " 250 80 100 1",
        "CAR ok 25x 80 100 1",
        "CAR ok 250 8a 100 1",
        "TRACK t1 100",
        "TRACK t1 100 4 4",
        "TRACK bad.id 100 4",
        "RUN ok",
        "RUN ok t1",
        "QUERY",
        "BEST",
        "STATS extra",
        "UNDO extra",
        "",
        "TRACK t1 100 4",
        "CAR ok 250 80 100 1",
        "RUN ok t1 0",
        "QUERY ok",
        "STATS",
        "QUIT",
    ]
    emit("18_err_syntax", "error_handling", "Malformed verbs, arity, types and identifiers then recovery", lines)


def case_err_domain():
    lines = [
        "QUERY missing",
        "BEST missing",
        "CAR dup 250 80 100 1",
        "CAR dup 250 80 100 1",
        "TRACK ring 1000 4",
        "TRACK ring 900 5",
        "RUN ghost ring 0",
        "RUN dup ghost 0",
        "RUN dup ring 1",
        "RUN dup ring 1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY dup",
        "BEST ring",
        "TRACK ring 900 5",
        "CAR dup 260 90 110 2",
        "RUN dup ring 0",
        "BEST ring",
        "STATS",
        "QUIT",
    ]
    emit("19_err_domain", "error_handling", "Duplicate, missing and empty-history errors with recovery", lines)


def case_stress_scale():
    rng = random.Random(2026)
    cars = ["c%02d" % n for n in range(1, 9)]
    tracks = ["t%02d" % n for n in range(1, 4)]
    lines = []
    for idx, cid in enumerate(cars):
        lines.append("CAR %s %d %d %d %d" % (cid, 140 + idx * 40, 40 + idx * 15, 50 + idx * 12, 3))
    for idx, tid in enumerate(tracks):
        lines.append("TRACK %s %d %d" % (tid, 700 + idx * 1200, 2 + idx * 4))
    for _step in range(600):
        pick = rng.randrange(100)
        if pick < 62:
            cid = cars[rng.randrange(len(cars))]
            tid = tracks[rng.randrange(len(tracks))]
            lines.append("RUN %s %s %d" % (cid, tid, rng.randrange(2)))
        elif pick < 72:
            lines.append("QUERY " + cars[rng.randrange(len(cars))])
        elif pick < 82:
            lines.append("BEST " + tracks[rng.randrange(len(tracks))])
        elif pick < 91:
            lines.append("STATS")
        else:
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    emit("20_stress_scale", "stress", "609 deterministic commands over eight cars and three tracks", lines, 4000)


def case_stress_churn():
    rng = random.Random(2026)
    lines = []
    for step in range(360):
        pick = rng.randrange(100)
        if pick < 30:
            lines.append("CAR k%02d %d %d %d %d" % (step % 25, 150 + step % 300, 30 + step % 150, 40 + step % 140, step % 4))
        elif pick < 40:
            lines.append("TRACK r%02d %d %d" % (step % 12, 400 + step % 9000, 1 + step % 20))
        elif pick < 82:
            lines.append("RUN k%02d r%02d %d" % (rng.randrange(25), rng.randrange(12), rng.randrange(2)))
        elif pick < 90:
            lines.append("UNDO")
        elif pick < 95:
            lines.append("BEST r%02d" % rng.randrange(12))
        else:
            lines.append("QUERY k%02d" % rng.randrange(25))
    lines.append("STATS")
    lines.append("QUIT")
    emit("21_stress_churn", "stress", "360 adversarial add/run/rollback churn commands", lines, 4000)


def main():
    case_smoke_basic()
    case_smoke_workflow()
    case_func_registration()
    case_func_physics()
    case_func_best_ranking()
    case_func_tiebreak()
    case_func_undo_entities()
    case_func_undo_run()
    case_func_stats()
    case_func_cross_state()
    case_func_multi_track()
    case_edge_empty()
    case_edge_thresholds()
    case_edge_extremes()
    case_edge_single_ties()
    case_cf_early_exits()
    case_cf_loop_continue()
    case_cf_alternating()
    case_err_syntax()
    case_err_domain()
    case_stress_scale()
    case_stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(CASES))


if __name__ == "__main__":
    main()

