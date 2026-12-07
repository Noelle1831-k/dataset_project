"""Deterministic generator for the sanctuary semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = []


def add(case_id, tag, description, lines):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "text": "\n".join(lines) + ("\n" if lines else ""),
        }
    )


add("01_smoke_basic", "smoke", "single rescue with list, rank and stats",
    ["INIT 4 40", "RESCUE a1 deer 6 70", "LIST *", "TOP 2", "STATS", "QUIT"])

add("02_smoke_workflow", "smoke", "rescue care move release undo round trip",
    ["INIT 4 60", "RESCUE a1 otter 4 55", "RESCUE a2 heron 9 62 B",
     "CARE a1 12 8", "MOVE a2 D", "RELEASE a2", "UNDO", "LIST *", "STATS", "QUIT"])

add("03_func_rescue_inventory", "functional", "rescue several species and inspect inventory",
    ["INIT 6 90", "RESCUE d1 deer 12 48", "RESCUE f1 fox 7 66",
     "RESCUE o1 owl 3 72 C", "RESCUE b1 bear 20 35", "LIST *", "LIST C",
     "STATS", "QUIT"])

add("04_func_care_clamping", "functional", "care clamps health and animal food at bounds",
    ["INIT 3 80", "RESCUE a1 deer 15 38", "RESCUE a2 fox 6 27",
     "CARE a1 40 25", "CARE a1 40 30", "CARE a2 -18 12", "CARE a1 0 33",
     "LIST *", "STATS", "QUIT"])

add("05_func_move_zones", "functional", "habitat relocation changes zone bonus",
    ["INIT 5 120", "RESCUE m1 owl 8 44 A", "RESCUE m2 otter 11 52 B",
     "RESCUE m3 heron 5 63 C", "MOVE m1 D", "MOVE m2 A", "MOVE m3 D",
     "LIST *", "TOP 3", "STATS", "QUIT"])

add("06_func_release_and_undo", "functional", "release then undo restores the animal",
    ["INIT 4 55", "RESCUE r1 bear 18 40", "RESCUE r2 fox 4 70",
     "CARE r1 9 10", "RELEASE r1", "LIST *", "STATS",
     "UNDO", "LIST *", "STATS", "QUIT"])

add("07_func_list_filtering", "functional", "zone filtered listings across habitats",
    ["INIT 8 100", "RESCUE q1 deer 3 55 A", "RESCUE q2 fox 9 61 B",
     "RESCUE q3 owl 14 47 C", "RESCUE q4 otter 2 72 D",
     "RESCUE q5 heron 11 38 A", "LIST A", "LIST B", "LIST D", "LIST *", "TOP 4", "QUIT"])

add("08_func_top_ranking_ties", "functional", "wellness ranking with id tie-breaks",
    ["INIT 6 90", "RESCUE k2 deer 10 60 A", "RESCUE k1 fox 10 60 A",
     "RESCUE k3 owl 6 80 B", "CARE k2 5 20", "TOP 3", "TOP 6", "TOP 1", "QUIT"])

add("09_func_stats_aggregates", "functional", "integer averages and alert counting",
    ["INIT 7 130", "RESCUE s1 deer 4 90", "RESCUE s2 fox 22 18",
     "RESCUE s3 owl 9 31 D", "RESCUE s4 otter 35 12 B",
     "CARE s3 14 9", "STATS", "RELEASE s2", "STATS", "QUIT"])

add("10_func_cross_command_state", "functional", "undo rewinds care, move and release as a chain",
    ["INIT 4 70", "RESCUE c1 deer 5 45", "RESCUE c2 fox 13 58 B",
     "CARE c2 -20 15", "MOVE c1 C", "UNDO", "LIST *", "TOP 2",
     "UNDO", "LIST *", "STATS", "UNDO", "STATS", "QUIT"])

add("11_edge_empty", "boundary", "empty, blank and whitespace-only input",
    ["", "   ", "\t", ""])

add("12_edge_thresholds", "boundary", "capacity, clamp, food and k boundaries",
    ["INIT 2 10", "RESCUE t1 owl 0 100", "RESCUE t2 bear 40 0",
     "RESCUE t3 deer 5 50", "CARE t1 50 10", "CARE t2 -50 0",
     "CARE t1 1 1", "TOP 2", "TOP 3", "TOP 50", "STATS", "QUIT"])

add("13_edge_zero_neg_extremes", "boundary", "zero capacity-reset, zero food and empty stats",
    ["INIT 1 0", "RESCUE z1 owl 0 0", "CARE z1 -50 0", "STATS",
     "INIT 1 0", "LIST *", "TOP 5", "STATS", "QUIT"])

add("14_edge_single_and_ties", "boundary", "single animal and equal wellness ties",
    ["INIT 3 30", "RESCUE t1 deer 10 50", "RESCUE t2 fox 10 50",
     "TOP 2", "CARE t1 0 0", "TOP 2", "MOVE t2 D", "TOP 2",
     "RELEASE t1", "LIST *", "QUIT"])

add("15_cf_early_exits", "control_flow", "guard clauses, unknown verbs and early QUIT",
    ["INIT 3 30", "UNKNOWN x", "RESCUE a1 deer 5 50", "CARE a1",
     "CARE a1 x 5", "LIST A B", "", "QUIT", "RESCUE a9 fox 1 99"])

add("16_cf_loop_continue_break", "control_flow", "alternating valid and invalid rows with recovery",
    ["INIT 5 45", "RESCUE p1 deer 7 52", "CARE p1 3 4", "CARE p1 -60 4",
     "CARE p1 3 40", "MOVE p1 Q", "MOVE p1 B", "RELEASE p1",
     "CARE p1 5 2", "RESCUE p2 owl 2 66 C", "TOP 4", "STATS",
     "UNDO", "STATS", "QUIT"])

add("17_err_syntax_args", "error_handling", "malformed integers, ids, species and arities",
    ["INIT 2 20", "RESCUE 9abc deer 4 40", "RESCUE a1 moose 4 40",
     "RESCUE a1 deer 4x 40", "RESCUE a1 deer -1 40", "RESCUE a1 deer 4 101",
     "RESCUE a1 deer 4", "CARE", "CARE a1 1", "CARE a1 1.5 2",
     "INIT 0 0", "INIT 2 20", "RESCUE b1 fox 3 55", "LIST *", "QUIT"])

add("18_err_domain_recovery", "error_handling", "domain failures followed by valid recovery",
    ["INIT 2 12", "UNDO", "CARE nope 5 3", "RESCUE d1 deer 6 44",
     "RESCUE d1 fox 3 60", "RESCUE d2 owl 8 71",
     "RESCUE d3 heron 2 65", "CARE d1 100 99", "MOVE d1 E",
     "CARE d1 10 12", "CARE d1 4 5", "LIST *", "STATS", "RELEASE d2",
     "STATS", "QUIT"])

SMOKE_RNG = random.Random(2026)
SPECIES = ["deer", "fox", "owl", "otter", "bear", "heron"]
ZONES = ["A", "B", "C", "D"]


def build_stress(lines_count, capacity, seed):
    rng = random.Random(seed)
    live = []
    out = ["INIT " + str(capacity) + " 460"]
    index = 0
    while index < lines_count:
        roll = rng.randint(0, 99)
        serial = "s%03d" % index
        if roll < 26 or not live:
            out.append(
                "RESCUE " + serial + " " + SPECIES[rng.randint(0, 5)]
                + " " + str(rng.randint(0, 40))
                + " " + str(rng.randint(0, 100))
                + " " + ZONES[rng.randint(0, 3)]
            )
            if len(live) < capacity:
                live.append(serial)
        elif roll < 50:
            target = live[rng.randint(0, len(live) - 1)]
            delta = rng.randint(-50, 50)
            units = rng.randint(0, 60)
            out.append("CARE " + target + " " + str(delta) + " " + str(units))
        elif roll < 64:
            target = live[rng.randint(0, len(live) - 1)]
            out.append("MOVE " + target + " " + ZONES[rng.randint(0, 3)])
        elif roll < 76:
            target = live[rng.randint(0, len(live) - 1)]
            out.append("RELEASE " + target)
            live.remove(target)
        elif roll < 84:
            zone = "*" if rng.randint(0, 2) == 0 else ZONES[rng.randint(0, 3)]
            out.append("LIST " + zone)
        elif roll < 90:
            out.append("TOP " + str(rng.randint(1, 12)))
        elif roll < 95:
            out.append("STATS")
        elif roll < 98:
            out.append("UNDO")
        else:
            out.append("CARE " + serial + " 3 2")
        index += 1
    out.append("QUIT")
    return out


add("19_stress_scale", "stress", "600 deterministic commands over a large population",
    build_stress(600, 30, 2026))

add("20_stress_adversarial_churn", "stress", "interleaved rescue care release undo churn",
    build_stress(420, 6, 77))


def main():
    case_dir = os.path.join(BASE, "cases")
    os.makedirs(case_dir, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        with open(os.path.join(case_dir, in_name), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest_cases.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p169_virtual_animal_sanctuary",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES), "cases")


if __name__ == "__main__":
    main()
