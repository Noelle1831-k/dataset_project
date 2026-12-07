#!/usr/bin/env python3
"""Deterministic generator for the Speed Shift semantic-preservation suite.

Writes tests/cases/*.in plus tests/manifest.json. Expected outputs are
produced separately by `smoke_runner.py --record-oracle`.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

CASES_SPEC = []


def emit(case_id, tag, description, lines):
    """Register one case: id, tag, description and the raw command lines."""
    CASES_SPEC.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "lines": lines,
        }
    )


def build_fixed_cases():
    """Hand-authored cases covering commands, boundaries and control flow."""
    emit(
        "01_smoke_basic",
        "smoke",
        "garage plus single race and stats",
        [
            "CAR comet 320 85 72",
            "TRACK alpine 4200 9",
            "RUN comet alpine 1 2 3 4 5 6",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        "two cars, two tracks, ranking and aggregate stats",
        [
            "CAR viper 280 70 60",
            "CAR comet 340 90 80",
            "TRACK alpine 4200 9",
            "TRACK coast 8000 20",
            "RUN viper alpine 1 3 5 6",
            "RUN comet coast 2 4 6 6 5",
            "RUN viper coast 1 2 3",
            "TOP 5",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "03_func_garage_management",
        "functional",
        "car and track registration validation, duplicates and capacity of names",
        [
            "CAR a1 30 1 1",
            "CAR a1 300 50 50",
            "CAR bad!id 100 10 10",
            "CAR verylongidentifier9 100 10 10",
            "CAR a2 400 100 100",
            "CAR a3 29 50 50",
            "CAR a4 401 50 50",
            "CAR a5 200 0 50",
            "CAR a6 200 101 50",
            "CAR only three",
            "TRACK t1 100 0",
            "TRACK t1 500 10",
            "TRACK t2 20000 60",
            "TRACK t3 99 5",
            "TRACK t4 20001 5",
            "TRACK t5 1000 -1",
            "TRACK t6 1000 61",
            "STATE",
            "QUIT",
        ],
    )
    emit(
        "04_func_race_physics",
        "functional",
        "segment splitting, speed changes and curve penalties across gear plans",
        [
            "CAR pulse 300 60 80",
            "TRACK ridge 6000 15",
            "RUN pulse ridge 1",
            "RUN pulse ridge 1 6",
            "RUN pulse ridge 1 2 3 4 5 6",
            "RUN pulse ridge 6 6 6 6",
            "RUN pulse ridge 1 6 1 6 1 6 1 6",
            "RUN pulse ridge 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1",
            "TOP 10",
            "STATS",
            "STATE",
            "QUIT",
        ],
    )
    emit(
        "05_func_top_ranking",
        "functional",
        "score first, time second, creation order third in TOP",
        [
            "CAR a 250 60 60",
            "CAR b 400 100 100",
            "TRACK t 3000 0",
            "TRACK u 9000 30",
            "RUN a t 6 6",
            "RUN a t 6 6",
            "RUN b t 1 2 3 4 5 6",
            "RUN b u 6 6 6",
            "RUN a u 2 3 4",
            "TOP 1",
            "TOP 3",
            "TOP 50",
            "QUIT",
        ],
    )
    emit(
        "06_func_list_filter",
        "functional",
        "track scoped listing with optional score threshold",
        [
            "CAR a 300 70 70",
            "TRACK flat 2000 0",
            "TRACK curve 2000 40",
            "RUN a flat 6 6",
            "RUN a flat 1 1",
            "RUN a curve 6 6 6",
            "RUN a curve 1 2",
            "LIST flat",
            "LIST curve 0",
            "LIST flat 0",
            "LIST curve 100000",
            "LIST missing 0",
            "LIST flat -1",
            "LIST flat 0 extra",
            "QUIT",
        ],
    )
    emit(
        "07_func_undo_chain",
        "functional",
        "undo unwinds runs, track and car while counters roll back",
        [
            "CAR a 300 70 70",
            "TRACK t 4000 10",
            "RUN a t 1 2 3",
            "RUN a t 6 6",
            "UNDO",
            "STATE",
            "UNDO",
            "STATE",
            "UNDO",
            "STATE",
            "UNDO",
            "UNDO",
            "TOP 3",
            "QUIT",
        ],
    )
    emit(
        "08_func_cross_command_state",
        "functional",
        "undo then rerun reuses the reserved race slot deterministically",
        [
            "CAR a 320 90 75",
            "TRACK t 5000 12",
            "RUN a t 1 2 3 4",
            "RUN a t 4 5 6",
            "UNDO",
            "RUN a t 6 5 4",
            "LIST t",
            "STATS",
            "TOP 2",
            "QUIT",
        ],
    )
    emit(
        "09_func_gear_shift_effect",
        "functional",
        "shift counts drive score penalty, wear and car aggregates",
        [
            "CAR a 360 95 65",
            "TRACK t 7200 8",
            "RUN a t 1 1 1 1",
            "RUN a t 1 2 3 4 5 6",
            "RUN a t 6 1 6 1 6 1",
            "RUN a t 3 3 3 3 3 3 3 3",
            "STATE",
            "STATS",
            "TOP 4",
            "QUIT",
        ],
    )
    emit(
        "10_func_stats_median",
        "functional",
        "odd and even archive sizes exercise integer median and means",
        [
            "CAR a 300 80 70",
            "TRACK t 4000 10",
            "RUN a t 1 2",
            "RUN a t 3 4",
            "RUN a t 5 6",
            "STATS",
            "RUN a t 6 6 6",
            "RUN a t 1",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "11_edge_empty",
        "boundary",
        "whitespace only stream produces no output and exit zero",
        ["", "   ", "\t", "  \t  ", ""],
    )
    emit(
        "12_edge_thresholds",
        "boundary",
        "inclusive numeric bounds and just-outside values on every command",
        [
            "CAR min 30 1 1",
            "CAR max 400 100 100",
            "TRACK lo 100 0",
            "TRACK hi 20000 60",
            "CAR under 29 100 100",
            "CAR over 401 100 100",
            "CAR zeroacc 200 0 100",
            "CAR highacc 200 101 100",
            "TRACK small 99 0",
            "TRACK big 20001 0",
            "TRACK neg -1 0",
            "TRACK many 1000 61",
            "RUN min lo 1",
            "RUN max hi 6",
            "RUN min lo 0",
            "RUN min lo 7",
            "TOP 1",
            "TOP 50",
            "TOP 0",
            "TOP 51",
            "LIST lo 999999",
            "LIST lo 1000000",
            "QUIT",
        ],
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        "zero corners, minimum car stats and negative arguments",
        [
            "CAR a 30 1 1",
            "TRACK z 100 0",
            "RUN a z 1",
            "RUN a z 1",
            "TRACK neg 1000 -5",
            "CAR b -100 10 10",
            "CAR c 100 -10 10",
            "CAR d 100 10 -10",
            "TRACK big 19999 60",
            "RUN a big 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1",
            "LIST z",
            "TOP 10",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        "identical runs tie on score and time, broken by creation order",
        [
            "CAR solo 300 100 100",
            "TRACK t 2000 0",
            "RUN solo t 6",
            "RUN solo t 6",
            "RUN solo t 6",
            "TOP 5",
            "LIST t 0",
            "LIST t 1000000",
            "STATE",
            "TOP 2",
            "QUIT",
        ],
    )
    emit(
        "15_cf_early_exits",
        "control_flow",
        "mixed-case commands then QUIT stops the stream immediately",
        [
            "car a 300 80 70",
            "Track t 3000 5",
            "run a t 1 2 3",
            "QuIt",
            "RUN a t 1 2 3",
            "CAR b 200 50 50",
        ],
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        "errors interleaved with valid commands, filtered listings and undo",
        [
            "CAR a1 300 80 70",
            "BOGUS",
            "RUN a1 ghost 1",
            "TRACK t1 3000 5",
            "RUN ghost t1 1",
            "RUN a1 t1 1 2",
            "CAR a1 300 80 70",
            "TRACK t2 6000 25",
            "RUN a1 t2 6 6 6",
            "RUN a1 t2 1 1 1",
            "LIST t2 0",
            "LIST t2 90000",
            "TOP 10",
            "UNDO",
            "LIST t2",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "17_err_syntax_args",
        "error_handling",
        "wrong arity, unknown verbs, bad identifiers and non numeric fields",
        [
            "CAR",
            "CAR a",
            "CAR a 300",
            "CAR a 300 50",
            "CAR a b c d",
            "CAR a 300 50 50 extra",
            "TRACK",
            "TRACK t 3000",
            "TRACK t abc 5",
            "TRACK t 3000 5 9",
            "RUN",
            "RUN a",
            "RUN a t",
            "UNDO extra",
            "TOP",
            "TOP abc",
            "TOP 2 3",
            "LIST",
            "STATS 1",
            "STATE x",
            "HELLO",
            "CAR ok 300 50 50",
            "TRACK t 3000 5",
            "RUN ok t 1 2",
            "TOP 1",
            "QUIT",
        ],
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        "missing entities, exhausted undo and duplicate ids followed by recovery",
        [
            "CAR a 300 80 70",
            "RUN a missing 1",
            "RUN missing t 1",
            "TRACK t 4000 8",
            "RUN a t 1",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "RUN a t 2 3",
            "TOP 1",
            "CAR a 300 80 70",
            "TRACK t 2000 0",
            "LIST nope",
            "STATS",
            "STATE",
            "QUIT",
        ],
    )


def build_stress_cases(rng):
    """Two long deterministic streams: scale soak and adversarial churn."""
    lines = []
    cars = []
    tracks = []
    for i in range(1, 41):
        car_id = "car" + str(i)
        top = 120 + (i * 7) % 281
        accel = 20 + (i * 13) % 81
        handling = 15 + (i * 17) % 86
        lines.append("CAR " + car_id + " " + str(top) + " " + str(accel) + " " + str(handling))
        cars.append(car_id)
    for j in range(1, 16):
        track_id = "trk" + str(j)
        length = 400 + (j * 977) % 19601
        corners = (j * 11) % 61
        lines.append("TRACK " + track_id + " " + str(length) + " " + str(corners))
        tracks.append(track_id)
    for step in range(500):
        kind = rng.randrange(0, 100)
        if kind < 84:
            car_id = cars[rng.randrange(0, len(cars))]
            track_id = tracks[rng.randrange(0, len(tracks))]
            count = 1 + rng.randrange(0, 8)
            gears = [str(1 + rng.randrange(0, 6)) for _ in range(count)]
            lines.append("RUN " + car_id + " " + track_id + " " + " ".join(gears))
        elif kind < 90:
            lines.append("UNDO")
        elif kind < 94:
            lines.append("TOP " + str(1 + rng.randrange(0, 12)))
        elif kind < 98:
            track_id = tracks[rng.randrange(0, len(tracks))]
            lines.append("LIST " + track_id + " " + str(rng.randrange(0, 100001)))
        else:
            missing = "car" + str(rng.randrange(41, 60))
            lines.append("RUN " + missing + " trk1 3")
        if step % 61 == 0:
            lines.append("STATS")
        if step % 97 == 0:
            lines.append("STATE")
    lines.append("STATS")
    lines.append("TOP 20")
    lines.append("QUIT")
    emit(
        "19_stress_scale",
        "stress",
        "640+ commands across 40 cars, 15 tracks, ranking and aggregates",
        lines,
    )

    lines2 = []
    fleet = ["apex", "bolt", "comet", "dash", "ember", "flux"]
    circuits = ["alpha", "beta", "gamma"]
    for name in fleet:
        top = 150 + (len(name) * 41) % 240
        lines2.append("CAR " + name + " " + str(top) + " 60 60")
    for name in circuits:
        lines2.append("TRACK " + name + " " + str(2500 + len(name) * 700) + " 18")
    for step in range(700):
        roll = rng.randrange(0, 100)
        if roll < 62:
            car_id = fleet[rng.randrange(0, len(fleet))]
            track_id = circuits[rng.randrange(0, len(circuits))]
            count = 1 + rng.randrange(0, 6)
            gears = [str(1 + rng.randrange(0, 6)) for _ in range(count)]
            lines2.append("RUN " + car_id + " " + track_id + " " + " ".join(gears))
        elif roll < 78:
            lines2.append("UNDO")
        elif roll < 84:
            lines2.append("LIST " + circuits[rng.randrange(0, 3)])
        elif roll < 90:
            lines2.append("TOP " + str(1 + rng.randrange(0, 20)))
        elif roll < 94:
            lines2.append("STATS")
        elif roll < 97:
            lines2.append("CAR " + fleet[rng.randrange(0, 2)] + " 200 50 50")
        else:
            lines2.append("RUN ghost " + circuits[rng.randrange(0, 3)] + " 6")
        if step % 130 == 0:
            lines2.append("STATE")
    lines2.append("STATS")
    lines2.append("QUIT")
    emit(
        "20_stress_adversarial_churn",
        "stress",
        "interleaved runs, undo, duplicate adds, failures and queries",
        lines2,
    )


def main():
    """Write all input files and the manifest consumed by the runner."""
    os.makedirs(CASES, exist_ok=True)
    build_fixed_cases()
    build_stress_cases(random.Random(2026))
    cases = []
    for spec in CASES_SPEC:
        in_name = spec["id"] + ".in"
        path = os.path.join(CASES, in_name)
        body = "\n".join(spec["lines"])
        if body:
            body += "\n"
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append(
            {
                "id": spec["id"],
                "tag": spec["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + spec["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": spec["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p019_speed_shift",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated " + str(len(cases)) + " cases")


if __name__ == "__main__":
    main()
