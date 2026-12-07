#!/usr/bin/env python3
"""Deterministic generator for the Speed Racer semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TRACKS = ("PLAIN", "ALPINE", "COASTAL", "URBAN")
WEATHERS = ("CLEAR", "WET", "STORM")
MODES = ("S", "T", "M")


def text_of(lines):
    return "\n".join(lines) + "\n"


def buggy_and_recover():
    return [
        "INIT recovery",
        "ADD_CAR ghost 500 abc 5000 S",
        "ADD_CAR ghost2 500 1000 5000 X",
        "ADD_CAR ok 500 1000 5000 S",
        "RACE 1 ok MOON 10 1",
        "RACE 2 nope PLAIN 10 1",
        "RACE 3 ok PLAIN 10 1",
        "TUNE ok 99",
        "TUNE ok 51",
        "RACE 3 ok PLAIN 10 1",
        "RACE 4 ok PLAIN 10 1",
        "ADD_CAR ghost 500 1000 5000 S",
        "QUERY CAR ghost",
        "QUERY SCORE ghost",
        "QUERY RACES ghost",
        "STATS",
        "QUIT",
    ]


def build_scale():
    rng = random.Random(2026)
    lines = ["INIT stress_scale"]
    cars = []
    for i in range(9):
        cid = "s%02d" % i
        hp = rng.randrange(180, 1150)
        mass = rng.randrange(850, 2600)
        grip = rng.randrange(3900, 9950)
        lines.append("ADD_CAR %s %d %d %d %s" % (cid, hp, mass, grip, MODES[i % 3]))
        cars.append(cid)
    rid = 0
    for step in range(400):
        if step % 2 == 0:
            rid += 1
            ticks = 4 + (step * 7) % 61
            laps = 1 + step % 5
            lines.append("RACE %d %s %s %d %d" % (rid, cars[step % len(cars)],
                                                  TRACKS[step % 4], ticks, laps))
        if step % 5 == 1:
            lines.append("TUNE %s %d" % (cars[(step + 2) % len(cars)], 1 + step % 41))
        if step % 7 == 3:
            lines.append("WEATHER %s %s" % (TRACKS[step % 4], WEATHERS[step % 3]))
        elif step % 19 == 5:
            lines.append("WEATHER %s" % WEATHERS[step % 3])
        if step % 11 == 4:
            lines.append("UNDO")
        if step % 3 == 2:
            pick = step % 3
            if pick == 0:
                lines.append("QUERY SCORE %s" % cars[step % len(cars)])
            elif pick == 1:
                lines.append("QUERY CAR %s" % cars[(step + 1) % len(cars)])
            else:
                lines.append("QUERY RACES %s" % cars[(step + 4) % len(cars)])
        if step % 40 == 7:
            lines.append("RANK")
        if step % 50 == 9:
            lines.append("STATS")
        if step % 80 == 11:
            lines.append("QUERY CARS")
    lines.append("STATS")
    lines.append("RANK")
    lines.append("QUIT")
    return lines


def build_churn():
    lines = ["INIT churn"]
    cars = []
    rid = 0
    for step in range(470):
        slot = step % 6
        if slot == 0:
            cid = "k%d" % (step % 13)
            if cid in cars:
                lines.append("ADD_CAR %s 520 1050 6100 S" % cid)
            else:
                hp = 380 + (step * 13) % 700
                mass = 900 + (step * 29) % 1500
                grip = 4200 + (step * 31) % 5600
                lines.append("ADD_CAR %s %d %d %d %s" % (cid, hp, mass, grip, MODES[step % 3]))
                cars.append(cid)
        elif slot == 1 and cars:
            lines.append("TUNE %s %d" % (cars[step % len(cars)], 3 + step % 33))
        elif slot == 2 and cars:
            rid += 1
            lines.append("RACE %d %s %s 18 2" % (rid, cars[(step // 6) % len(cars)],
                                                 TRACKS[step % 4]))
            lines.append("QUERY SCORE %s" % cars[(step // 6) % len(cars)])
        elif slot == 3:
            lines.append("UNDO")
        elif slot == 4:
            lines.append("QUERY CARS")
            lines.append("RANK")
        else:
            lines.append("STATS")
            lines.append("QUERY RACES %s" % ("k%d" % (step % 13)))
        if step % 37 == 15:
            lines.append("INIT churn")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def cases():
    out = []

    def add(cid, tag, desc, lines):
        out.append((cid, tag, desc, lines))

    add("01_smoke_basic", "smoke", "Bootstrap two cars, run two races, rank and summarise.",
        ["INIT GRID",
         "ADD_CAR comet 620 1400 7400 S",
         "ADD_CAR bolt 480 1200 6600 T",
         "RACE 1 comet PLAIN 20 2",
         "RACE 2 bolt PLAIN 20 2",
         "QUERY SCORE comet",
         "QUERY SCORE bolt",
         "RANK",
         "STATS",
         "QUIT"])
    add("02_smoke_workflow", "smoke", "End-to-end session with tune, weather, races and undo.",
        ["INIT season",
         "ADD_CAR apex 700 1500 8000 M",
         "TUNE apex 10",
         "WEATHER WET",
         "RACE 1 apex ALPINE 30 3",
         "RACE 2 apex COASTAL 45 1",
         "WEATHER COASTAL STORM",
         "RACE 3 apex COASTAL 45 1",
         "QUERY RACES apex",
         "QUERY CAR apex",
         "STATS apex",
         "UNDO",
         "QUERY RACES apex",
         "STATS",
         "QUIT"])
    add("03_func_add_query", "functional", "Car creation, duplicate rejection and listing order.",
        ["INIT garage",
         "ADD_CAR zed 300 900 5000 S",
         "ADD_CAR amy 400 1100 6000 T",
         "ADD_CAR mid 500 1300 7000 M",
         "QUERY CARS",
         "QUERY CAR amy",
         "ADD_CAR amy 200 800 4000 S",
         "ADD_CAR bad 1300 1000 5000 S",
         "QUERY CAR ghost",
         "QUERY CARS",
         "QUIT"])
    add("04_func_tune_caps", "functional", "Tuning accumulation, the 100 cap and rejected amounts.",
        ["INIT pit",
         "ADD_CAR wrench 550 1250 6800 S",
         "TUNE wrench 20",
         "TUNE wrench 25",
         "TUNE wrench 40",
         "TUNE wrench 50",
         "TUNE wrench 0",
         "TUNE wrench 51",
         "QUERY CAR wrench",
         "TUNE ghost 5",
         "STATS",
         "QUIT"])
    add("05_func_race_physics", "functional", "Mode/track physics branches produce distinct totals.",
        ["INIT physics",
         "ADD_CAR sprinter 800 1200 9000 S",
         "ADD_CAR tourer 800 1200 9000 T",
         "ADD_CAR multi 800 1200 9000 M",
         "WEATHER CLEAR",
         "RACE 1 sprinter PLAIN 10 1",
         "RACE 2 tourer PLAIN 10 1",
         "RACE 3 multi PLAIN 10 1",
         "RACE 4 sprinter ALPINE 10 1",
         "RACE 5 sprinter COASTAL 10 1",
         "RACE 6 sprinter URBAN 10 1",
         "QUERY RACES sprinter",
         "QUERY SCORE sprinter",
         "RANK",
         "QUIT"])
    add("06_func_weather_override", "functional", "Global vs per-track weather precedence and undo.",
        ["INIT storm",
         "ADD_CAR rain 900 1400 9500 T",
         "WEATHER STORM",
         "RACE 1 rain PLAIN 25 2",
         "WEATHER PLAIN CLEAR",
         "RACE 2 rain PLAIN 25 2",
         "WEATHER ALPINE WET",
         "RACE 3 rain ALPINE 25 2",
         "WEATHER COASTAL BAD",
         "RACE 4 rain COASTAL 25 2",
         "QUERY RACES rain",
         "STATS rain",
         "UNDO",
         "STATS rain",
         "QUIT"])
    add("07_func_undo_chain", "functional", "Five stacked mutations unwound one snapshot at a time.",
        ["INIT rewind",
         "ADD_CAR one 500 1200 6000 S",
         "ADD_CAR two 600 1200 6000 T",
         "TUNE one 15",
         "RACE 1 one PLAIN 12 1",
         "WEATHER WET",
         "UNDO",
         "QUERY RACES one",
         "UNDO",
         "UNDO",
         "QUERY CARS",
         "UNDO",
         "UNDO",
         "UNDO",
         "STATS",
         "QUIT"])
    add("08_func_rank_ties", "functional", "Equal scores break ties by ascending identifier.",
        ["INIT ladder",
         "ADD_CAR alpha 600 1300 7000 S",
         "ADD_CAR bravo 600 1300 7000 S",
         "ADD_CAR charlie 600 1290 7000 S",
         "ADD_CAR delta 600 1310 7000 S",
         "RACE 1 alpha PLAIN 16 1",
         "RACE 2 bravo PLAIN 16 1",
         "RACE 3 charlie PLAIN 16 1",
         "RACE 4 delta PLAIN 16 1",
         "RANK",
         "RACE 5 bravo URBAN 16 1",
         "RANK",
         "QUERY SCORE charlie",
         "STATS",
         "QUIT"])
    add("09_func_stats_aggregate", "functional", "Global and per-car aggregates over many races.",
        ["INIT ledger",
         "ADD_CAR v1 500 1000 6000 S",
         "ADD_CAR v2 700 1600 8200 M",
         "ADD_CAR v3 900 2000 4400 T",
         "TUNE v2 12",
         "RACE 1 v1 PLAIN 14 2",
         "RACE 2 v2 ALPINE 22 3",
         "RACE 3 v3 URBAN 9 1",
         "RACE 4 v1 COASTAL 17 1",
         "RACE 5 v2 PLAIN 22 3",
         "STATS",
         "STATS v1",
         "STATS v2",
         "STATS v3",
         "QUERY SCORE v2",
         "QUIT"])
    add("10_func_cross_state", "functional", "Undo across entities then rebuild a deleted car.",
        ["INIT rebuild",
         "ADD_CAR comet 700 1400 8200 S",
         "RACE 1 comet ALPINE 40 2",
         "ADD_CAR luna 500 1100 6000 T",
         "RACE 2 luna COASTAL 30 3",
         "UNDO",
         "UNDO",
         "QUERY RACES comet",
         "RANK",
         "ADD_CAR luna 620 1150 7100 M",
         "RACE 3 luna PLAIN 30 1",
         "RANK",
         "STATS",
         "QUIT"])
    add("11_edge_empty", "boundary", "Whitespace-only stdin terminates cleanly at EOF.",
        ["", "   ", "\t", ""])
    add("12_edge_thresholds", "boundary", "Exact min/max limits and one-step-outside values.",
        ["INIT limits",
         "ADD_CAR floor 0 100 0 S",
         "ADD_CAR ceil 1200 3000 10000 M",
         "ADD_CAR over_hp 1201 1000 5000 S",
         "ADD_CAR under_mass 500 99 5000 S",
         "ADD_CAR over_mass 500 3001 5000 S",
         "ADD_CAR over_grip 500 1000 10001 S",
         "RACE 1 floor PLAIN 1 1",
         "RACE 2 ceil ALPINE 600 9",
         "RACE 3 ceil PLAIN 601 1",
         "RACE 4 ceil PLAIN 1 10",
         "RACE 5 ceil PLAIN 0 1",
         "QUERY CARS",
         "RANK",
         "STATS",
         "QUIT"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero and negative operands across every parser.",
        ["INIT zero",
         "ADD_CAR nil 0 3000 0 S",
         "ADD_CAR neg -5 1000 5000 S",
         "RACE 0 nil PLAIN 5 1",
         "RACE -3 nil PLAIN 5 1",
         "TUNE nil -2",
         "WEATHER",
         "QUERY SCORE nil",
         "STATS",
         "RANK",
         "QUERY RACES nil",
         "QUIT"])
    add("14_edge_single_and_ties", "boundary", "Single-car session with repeated equal totals.",
        ["INIT solo",
         "ADD_CAR only 500 1000 5000 T",
         "RACE 1 only PLAIN 1 1",
         "RANK",
         "STATS only",
         "STATS",
         "QUERY CARS",
         "QUERY CAR only",
         "QUERY RACES only",
         "QUIT"])
    add("15_cf_early_exits", "control_flow", "QUIT short-circuits the loop and ignores trailing lines.",
        ["INIT gate",
         "HELLO world",
         "ADD_CAR fast 800 1000 8000 S",
         "RACE 1 fast PLAIN 5 1",
         "QUIT",
         "ADD_CAR dead 400 1000 4000 T",
         "RACE 2 dead PLAIN 5 1",
         "STATS"])
    add("16_cf_loop_continue_break", "control_flow", "Blank lines skipped, undo drain hits empty history.",
        ["INIT flow",
         "",
         "ADD_CAR spin 640 1280 7400 S",
         "ADD_CAR surge 720 1340 7900 M",
         "",
         "TUNE spin 12",
         "TUNE surge 7",
         "",
         "WEATHER WET",
         "RACE 1 spin ALPINE 18 2",
         "RACE 2 surge ALPINE 18 2",
         "UNDO",
         "UNDO",
         "UNDO",
         "UNDO",
         "QUERY CARS",
         "RANK",
         "UNDO",
         "UNDO",
         "STATS",
         "RACE 3 spin PLAIN 9 1",
         "RACE 4 surge PLAIN 9 1",
         "STATS",
         "QUIT"])
    add("17_err_syntax_args", "error_handling", "Unknown verbs and wrong arity never mutate state.",
        ["INIT errors",
         "FOO bar",
         "RACE",
         "RACE 1",
         "QUERY",
         "QUERY WAT",
         "STATS a b",
         "INIT",
         "WEATHER CLEAR WET STORM",
         "UNDO 5",
         "STATS",
         "QUIT"])
    add("18_err_domain_recovery", "error_handling", "Domain violations followed by valid recovery ops.",
        buggy_and_recover())
    add("19_stress_scale", "stress", "520+ deterministic commands over nine cars and four tracks.",
        build_scale())
    add("20_stress_adversarial_churn", "stress", "Interleaved add/tune/race/undo/query churn, 500+ lines.",
        build_churn())

    manifest = {
        "schema_version": "2.0",
        "task_id": "p080_speed_racer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    os.makedirs(CASE_DIR, exist_ok=True)
    for cid, tag, desc, lines in out:
        body = text_of(lines)
        with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(out)


if __name__ == "__main__":
    total = cases()
    print("generated %d cases" % total)
