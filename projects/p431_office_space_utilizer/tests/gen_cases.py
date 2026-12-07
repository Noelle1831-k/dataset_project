"""Deterministic generator for the office-space utilizer case suite (22 cases)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)

CASES = []


def add_case(case_id, tag, body, description):
    text = body
    if text and not text.endswith("\n"):
        text = text + "\n"
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "_text": text,
        }
    )


def join(*blocks):
    return "\n".join(blocks)


def case_smoke_basic():
    body = join(
        "ADD R1 A 10 30",
        "ADD R2 A 20 55",
        "OCC R1 6",
        "OCC R2 18",
        "UTIL",
        "STATS",
        "QUIT",
        "STATS",
    )
    add_case("01_smoke_basic", "smoke", body, "Add two rooms, occupy them, aggregate util and stats.")


def case_smoke_workflow():
    body = join(
        "ADD R1 HQ 12 40",
        "ADD R2 HQ 8 22",
        "ADD R3 LAB 6 18",
        "OCC R1 9",
        "OCC R2 8",
        "OCC R3 2",
        "RANK 3",
        "UTIL HQ",
        "OVER 6000",
        "STATS",
        "DEL R2",
        "UNDO",
        "ZONE LAB",
        "STATS",
        "QUIT",
    )
    add_case("02_smoke_workflow", "smoke", body, "Full lifecycle: add, occupy, rank, delete, undo, stats.")


def case_func_add_occ():
    body = join(
        "ADD R1 OPS 4 12",
        "ADD R2 OPS 8 24",
        "ADD R3 LAB 2 9",
        "OCC R1 0",
        "OCC R2 3",
        "OCC R3 2",
        "UTIL OPS",
        "UTIL LAB",
        "ZONE OPS",
        "STATS",
    )
    add_case("03_func_add_occ", "functional", body, "Create rooms across zones and record zero/full occupancy.")


def case_func_delete_undo():
    body = join(
        "ADD R1 A 10 20",
        "ADD R2 B 20 40",
        "ADD R3 C 30 60",
        "ADD R4 D 40 80",
        "OCC R1 5",
        "OCC R2 10",
        "OCC R3 30",
        "DEL R2",
        "DEL R3",
        "UNDO",
        "UNDO",
        "STATS",
        "RANK 4",
        "UTIL",
        "UNDO",
        "UTIL",
    )
    add_case("04_func_delete_undo", "functional", body, "Two deletions, two undos and a third undo restoring occupancy.")


def case_func_util_zones():
    body = join(
        "ADD R1 NORTH 7 21",
        "ADD R2 NORTH 9 27",
        "ADD R3 SOUTH 5 15",
        "ADD R4 SOUTH 11 33",
        "ADD R5 EAST 3 8",
        "OCC R1 7",
        "OCC R2 4",
        "OCC R3 5",
        "OCC R4 2",
        "UTIL NORTH",
        "UTIL SOUTH",
        "UTIL EAST",
        "UTIL ALL",
        "UTIL WEST",
    )
    add_case("05_func_util_zones", "functional", body, "Per-zone and all-zone utilization aggregation with unknown zone.")


def case_func_rank_tiebreak():
    body = join(
        "ADD R9 A 10 20",
        "ADD R3 A 20 20",
        "ADD R1 A 10 10",
        "ADD R7 B 10 20",
        "ADD R2 B 4 4",
        "OCC R9 5",
        "OCC R3 10",
        "OCC R1 5",
        "OCC R7 5",
        "OCC R2 2",
        "RANK 5",
        "RANK 2",
        "RANK 10",
    )
    add_case("06_func_rank_tiebreak", "functional", body, "Equal bps values resolve by ascending id and top-K truncation.")


def case_func_over_threshold():
    body = join(
        "ADD R1 A 3 9",
        "ADD R2 A 6 12",
        "ADD R3 A 7 14",
        "ADD R4 B 9 18",
        "OCC R1 0",
        "OCC R2 3",
        "OCC R3 7",
        "OCC R4 6",
        "OVER 0",
        "OVER 3333",
        "OVER 3334",
        "OVER 6666",
        "OVER 10000",
    )
    add_case("07_func_over_threshold", "functional", body, "Threshold scan exactly on and beside room bps values.")


def case_func_zone_listing():
    body = join(
        "ADD R5 FLOOR 5 10",
        "ADD R2 FLOOR 6 12",
        "ADD R9 FLOOR 7 14",
        "ADD R1 ANNEX 8 16",
        "OCC R5 5",
        "OCC R2 1",
        "OCC R9 0",
        "OCC R1 8",
        "ZONE FLOOR",
        "ZONE ANNEX",
        "ZONE EMPTY",
        "RANK 4",
        "STATS",
    )
    add_case("08_func_zone_listing", "functional", body, "Zone listing sorted by id plus an empty-zone lookup.")


def case_func_stats_median():
    body = join(
        "ADD R1 A 10 10",
        "ADD R2 B 10 20",
        "ADD R3 C 10 30",
        "ADD R4 D 10 40",
        "OCC R1 1",
        "OCC R2 4",
        "OCC R3 7",
        "OCC R4 9",
        "STATS",
        "DEL R4",
        "STATS",
        "DEL R3",
        "STATS",
        "DEL R2",
        "STATS",
        "DEL R1",
        "STATS",
    )
    add_case("09_func_stats_median", "functional", body, "Median occupancy across even, odd and empty populations.")


def case_func_cross_state():
    body = join(
        "ADD R1 A 12 36",
        "ADD R2 A 8 20",
        "OCC R1 12",
        "STATS",
        "ADD R3 B 6 15",
        "OCC R3 6",
        "UTIL A",
        "UTIL B",
        "RANK 3",
        "OCC R1 3",
        "UTIL A",
        "STATS",
        "OVER 5000",
        "UNDO",
        "OVER 5000",
        "DEL R2",
        "ZONE A",
        "STATS",
    )
    add_case("10_func_cross_state", "functional", body, "Queries interleaved with mutations, undo and delete.")


def case_edge_empty():
    body = "\n   \n\t\n \n\n"
    add_case("11_edge_empty", "boundary", body, "Whitespace-only stdin yields no output and exit 0.")


def case_edge_thresholds():
    body = join(
        "ADD R1 A 10 20",
        "ADD R2 A 3 9",
        "ADD R3 B 7 7",
        "OCC R1 5",
        "OCC R2 1",
        "OCC R3 7",
        "OVER 0",
        "OVER 1",
        "OVER 3333",
        "OVER 3334",
        "OVER 5000",
        "OVER 7142",
        "OVER 7143",
        "OVER 9999",
        "OVER 10000",
        "OVER 10001",
        "RANK 1",
        "RANK 3",
    )
    add_case("12_edge_thresholds", "boundary", body, "Threshold and rank sweeps just below, on and above exact bps.")


def case_edge_zero_neg_extremes():
    body = join(
        "ADD R0 Z 1 1",
        "ADD BIG Z 100000 1000000",
        "OCC R0 0",
        "OCC BIG 100000",
        "UTIL Z",
        "STATS",
        "OCC R0 -1",
        "OCC BIG -5",
        "ADD NEG Z -5 10",
        "ADD ZERO Z 0 10",
        "ADD LEAD Z 007 10",
        "ADD TOOLONGNAME0123456789 Z 1 1",
        "OVER -1",
        "OVER 10001",
        "RANK 0",
        "RANK -2",
        "STATS",
    )
    add_case("13_edge_zero_neg_extremes", "boundary", body, "Zero occupancy, max capacity and rejected negative or zero args.")


def case_edge_single_and_ties():
    body = join(
        "ADD S1 ONLY 1 1",
        "OCC S1 0",
        "UTIL",
        "STATS",
        "RANK 1",
        "OVER 0",
        "OCC S1 1",
        "UTIL",
        "STATS",
        "OVER 10000",
        "ADD S2 ONLY 2 2",
        "OCC S2 2",
        "RANK 2",
        "STATS",
    )
    add_case("14_edge_single_and_ties", "boundary", body, "Single-room edge cases at 0 and 100 percent plus a tie.")


def case_cf_early_exits():
    body = join(
        "ADD R1 A 4 8",
        "OCC R1 4",
        "UTIL A",
        "QUIT",
        "ADD R2 A 5 9",
        "STATS",
    )
    add_case("15_cf_early_exits", "control_flow", body, "QUIT terminates the loop and later commands are ignored.")


def case_cf_loop_continue_break():
    rows = []
    rows.append("ADD R1 A 5 10")
    rows.append("")
    rows.append("OCC R1 2")
    rows.append("   ")
    rows.append("ADD R2 A 5 10")
    rows.append("\t")
    rows.append("OCC R2 5")
    rows.append("")
    rows.append("STATS")
    rows.append("DEL R1")
    rows.append("")
    rows.append("DEL R2")
    rows.append("UNDO")
    rows.append("UNDO")
    rows.append("STATS")
    rows.append("")
    body = "\n".join(rows)
    add_case("16_cf_loop_continue_break", "control_flow", body, "Blank-line skipping across mutations and undo drain.")


def case_err_syntax_args():
    body = join(
        "NOPE",
        "add R1 A 5 5",
        "ADD R1 A 5",
        "ADD R1 A 5 5 5",
        "ADD R! A 5 5",
        "ADD R1 A five 5",
        "ADD R1 A 5 five",
        "UTIL A B",
        "ZONE",
        "ZONE A B",
        "RANK",
        "RANK 1 2",
        "OVER",
        "OVER 1 2",
        "STATS extra",
        "UNDO extra",
        "ADD R1 A 5 5",
        "STATS",
    )
    add_case("17_err_syntax_args", "error_handling", body, "Unknown commands and malformed arities recover into a valid add.")


def case_err_domain_recovery():
    body = join(
        "ADD R1 A 5 10",
        "ADD R1 A 5 10",
        "OCC R1 6",
        "OCC R1 5",
        "OCC R9 1",
        "DEL R9",
        "UNDO",
        "ADD R2 B 3 6",
        "OCC R2 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "ZONE B",
        "RANK 2",
    )
    add_case("18_err_domain_recovery", "error_handling", body, "Duplicate, overflow, missing-id errors then undo drain and recovery.")


def build_stress_churn():
    rng = random.Random(2026)
    lines = []
    live = {}
    zones = ["Z1", "Z2", "Z3", "Z4"]
    serial = 0
    while len(lines) < 760:
        roll = rng.randrange(100)
        if roll < 40 and len(live) < 55:
            serial += 1
            rid = "R%03d" % serial
            zone = zones[serial % 4]
            cap = 4 + (serial * 7) % 41
            area = 12 + (serial * 13) % 88
            live[rid] = cap
            lines.append("ADD %s %s %d %d" % (rid, zone, cap, area))
        elif roll < 74 and live:
            keys = sorted(live.keys())
            rid = rng.choice(keys)
            lines.append("OCC %s %d" % (rid, rng.randrange(0, live[rid] + 1)))
        elif roll < 84 and live:
            keys = sorted(live.keys())
            rid = rng.choice(keys)
            del live[rid]
            lines.append("DEL " + rid)
        elif roll < 92:
            lines.append(rng.choice(["UTIL", "UTIL Z2", "STATS", "RANK 6", "OVER 5000", "ZONE Z1"]))
        else:
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def case_stress_scale():
    body = build_stress_churn()
    add_case("19_stress_scale", "stress", body, "760 deterministic add/occ/del/query commands with final stats.")


def case_stress_churn():
    rows = []
    rows.append("ADD R1 A 10 30")
    rows.append("ADD R2 B 20 40")
    rows.append("ADD R3 C 30 60")
    rows.append("OCC R1 5")
    rows.append("UTIL")
    rows.append("ADD R4 D 40 80")
    rows.append("OCC R4 40")
    rows.append("DEL R2")
    rows.append("OVER 5000")
    rows.append("UNDO")
    rows.append("ZONE B")
    rows.append("OCC R3 15")
    rows.append("RANK 4")
    rows.append("UNDO")
    rows.append("STATS")
    rows.append("DEL R1")
    rows.append("ADD R5 A 10 30")
    rows.append("OCC R5 9")
    rows.append("UTIL A")
    rows.append("STATS")
    rows.append("UNDO")
    rows.append("UNDO")
    rows.append("UNDO")
    rows.append("UTIL A")
    rows.append("RANK 3")
    rows.append("MINOR") 
    rows.append("OVER 0")
    rows.append("ZONE A")
    rows.append("STATS")
    add_case("20_stress_adversarial_churn", "stress", join(*rows), "Interleaved add/update/delete/undo/query churn.")


def case_edge_repeat_undo():
    body = join(
        "ADD R1 A 5 10",
        "ADD R2 B 6 12",
        "OCC R1 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "ADD R3 C 7 14",
        "OCC R3 7",
        "UNDO",
        "UNDO",
        "ZONE C",
        "STATS",
    )
    add_case("21_edge_repeat_undo", "boundary", body, "Undo until the journal empties, then re-use the store.")


def case_cf_guard_clauses():
    body = join(
        "ADD R1 A 2 4",
        "ADD R1 A 2 4",
        "OCC R1 2",
        "OCC R1 3",
        "OCC R1 2",
        "ADD R2 A 3 6",
        "OCC R2 0",
        "OVER 6666",
        "OVER 6667",
        "STATS",
        "UTIL A",
        "DEL R1",
        "DEL R1",
        "ADD R1 A 2 4",
        "UTIL A",
        "STATS",
        "QUIT",
    )
    add_case("22_cf_guard_clauses", "control_flow", body, "Guard clauses with duplicate, cap and missing-id alternation.")


def write_cases():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    entries = []
    for case in CASES:
        path = os.path.join(BASE, case["in_file"])
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["_text"])
        entry = {key: case[key] for key in case if not key.startswith("_")}
        entries.append(entry)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p431_office_space_utilizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


BUILDERS = (
    case_smoke_basic,
    case_smoke_workflow,
    case_func_add_occ,
    case_func_delete_undo,
    case_func_util_zones,
    case_func_rank_tiebreak,
    case_func_over_threshold,
    case_func_zone_listing,
    case_func_stats_median,
    case_func_cross_state,
    case_edge_empty,
    case_edge_thresholds,
    case_edge_zero_neg_extremes,
    case_edge_single_and_ties,
    case_cf_early_exits,
    case_cf_loop_continue_break,
    case_err_syntax_args,
    case_err_domain_recovery,
    case_stress_scale,
    case_stress_churn,
    case_edge_repeat_undo,
    case_cf_guard_clauses,
)


def build_all():
    for builder in BUILDERS:
        builder()
    return write_cases()


if __name__ == "__main__":
    total = build_all()
    print("generated %d cases" % total)
