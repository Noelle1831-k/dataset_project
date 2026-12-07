"""Deterministic case generator (seed 7777) for the Cross Country Challenge CLI."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CASES = []
RNG = random.Random(7777)
CLASSES = ["buggy", "truck", "rally"]
STAGES = ["gravel", "mud", "rock", "sand", "snow"]


def rig(index):
    """Stable vehicle identifier."""
    return "rig%02d" % index


def add(cid, tag, desc, lines):
    """Register one test case with its command stream."""
    CASES.append({"id": cid, "tag": tag, "description": desc,
                  "lines": [line for line in lines if line is not None]})


def smoke_cases():
    """Two end-to-end warm-up sessions."""
    add("01_smoke_basic", "smoke", "register three rigs, run three stages, board and report", [
        "REGISTER rig01 buggy 58 66 72",
        "REGISTER rig02 truck 74 48 55",
        "REGISTER rig03 rally 64 60 44",
        "RUN rig01 gravel",
        "RUN rig02 rock",
        "RUN rig03 sand",
        "STATE rig01",
        "BOARD gravel 2",
        "REPORT",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "tune, dual stage runs, filter, rollback and quit", [
        "REGISTER rig01 rally 55 60 70",
        "TUNE rig01 12 -6",
        "RUN rig01 mud",
        "RUN rig01 rock",
        "BOARD mud 3",
        "FILTER rally 1000000",
        "ROLLBACK 1",
        "REPORT",
        "STATE rig01",
        "QUIT",
    ])


def functional_cases():
    """Eight deep functional sessions covering every command branch."""
    add("03_func_register_tune", "functional", "duplicate guard, clamp sweeps and missing id", [
        "REGISTER r_a buggy 30 40 60",
        "REGISTER r_b truck 0 0 100",
        "REGISTER r_c rally 100 100 0",
        "REGISTER r_a truck 10 10 10",
        "TUNE r_a 50 50",
        "TUNE r_b -50 -50",
        "TUNE r_c -50 -50",
        "TUNE r_c 60 60",
        "TUNE zz 10 10",
        "STATE r_a",
        "TUNE r_b 40 0",
        "STATE r_b",
    ])
    add("04_func_stage_matrix", "functional", "all five terrains plus improved-best detection", [
        "REGISTER rig01 buggy 60 60 60",
        "RUN rig01 gravel",
        "RUN rig01 mud",
        "RUN rig01 rock",
        "RUN rig01 sand",
        "RUN rig01 snow",
        "TUNE rig01 20 20",
        "RUN rig01 snow",
        "RUN rig01 snow",
        "STATE rig01",
        "BOARD snow 4",
        "REPORT",
    ])
    add("05_func_board_ties", "functional", "identical rigs force seq and vid tie-breaking", [
        "REGISTER rig01 buggy 50 50 50",
        "REGISTER rig02 buggy 50 50 50",
        "REGISTER rig03 buggy 50 50 50",
        "RUN rig02 gravel",
        "RUN rig01 gravel",
        "RUN rig03 gravel",
        "BOARD gravel 2",
        "BOARD gravel 5",
        "BOARD mud 3",
        "BOARD rock 1",
    ])
    add("06_func_filter_class", "functional", "class predicate with widening time windows", [
        "REGISTER rig01 buggy 70 30 80",
        "REGISTER rig02 truck 60 50 45",
        "REGISTER rig03 rally 40 80 60",
        "RUN rig01 gravel",
        "RUN rig01 rock",
        "RUN rig02 gravel",
        "RUN rig02 snow",
        "RUN rig03 sand",
        "RUN rig03 mud",
        "FILTER buggy 1000000",
        "FILTER truck 4000",
        "FILTER rally 3500",
        "FILTER all 3200",
        "FILTER all 0",
    ])
    add("07_func_rollback_chain", "functional", "chained rollbacks across register, run and tune", [
        "REGISTER rig01 buggy 40 50 60",
        "REGISTER rig02 truck 60 40 70",
        "RUN rig01 mud",
        "RUN rig02 rock",
        "TUNE rig01 10 10",
        "ROLLBACK 1",
        "STATE rig01",
        "ROLLBACK 2",
        "STATE rig02",
        "ROLLBACK 1",
        "REPORT",
        "REGISTER rig02 truck 60 40 70",
        "RUN rig02 gravel",
        "ROLLBACK 100",
        "REGISTER rig03 rally 50 50 50",
        "STATE rig03",
    ])
    add("08_func_state_report", "functional", "per-stage best lines and aggregate stats", [
        "REGISTER rig01 rally 62 58 66",
        "REGISTER rig02 truck 88 34 90",
        "REGISTER rig03 buggy 44 74 38",
        "RUN rig01 gravel",
        "RUN rig01 rock",
        "RUN rig02 sand",
        "RUN rig02 snow",
        "RUN rig03 mud",
        "RUN rig03 gravel",
        "STATE rig02",
        "STATE rig03",
        "REPORT",
        "TUNE rig03 0 20",
        "RUN rig03 gravel",
        "STATE rig03",
        "REPORT",
    ])
    add("09_func_cross_command", "functional", "long cross-command pipeline with mid-state rollback", [
        "REGISTER rig01 truck 52 44 58",
        "REGISTER rig02 buggy 66 52 62",
        "RUN rig01 gravel",
        "RUN rig02 gravel",
        "BOARD gravel 4",
        "TUNE rig01 18 6",
        "RUN rig01 gravel",
        "FILTER truck 1000000",
        "ROLLBACK 2",
        "STATE rig01",
        "FILTER all 1000000",
        "REPORT",
        "REGISTER rig03 rally 48 66 74",
        "RUN rig03 sand",
        "BOARD sand 2",
        "REPORT",
    ])
    add("10_func_class_matrix", "functional", "equal attributes across all three classes", [
        "REGISTER a_bug buggy 50 50 50",
        "REGISTER a_trk truck 50 50 50",
        "REGISTER a_rly rally 50 50 50",
    ] + [
        "RUN %s %s" % (vid, stage)
        for vid in ("a_bug", "a_trk", "a_rly")
        for stage in STAGES
    ] + [
        "BOARD mud 3",
        "FILTER all 3600",
        "REPORT",
    ])


def boundary_cases():
    """Threshold sweeps and degenerate inputs."""
    add("11_edge_empty", "boundary", "blank lines, empty tables and unknown verbs", [
        "",
        "   ",
        "# a comment line",
        "BOARD gravel 1",
        "FILTER all 1000000",
        "REPORT",
        "ROLLBACK 1",
        "STATE nobody",
        "NOPE 1 2",
        "REGISTER rig01 buggy 50 50 50",
        "REPORT",
        "ROLLBACK 1",
        "REPORT",
        "",
    ])
    add("12_edge_thresholds", "boundary", "durability 39/40/41 penalty edge, k and max_time bounds", [
        "REGISTER d39 buggy 60 60 39",
        "REGISTER d40 buggy 60 60 40",
        "REGISTER d41 buggy 60 60 41",
        "RUN d39 gravel",
        "RUN d40 gravel",
        "RUN d41 gravel",
        "BOARD gravel 20",
        "BOARD gravel 21",
        "BOARD gravel 0",
        "FILTER all 3380",
        "FILTER all 3330",
        "ROLLBACK 1",
        "STATE d41",
        "REGISTER p100 rally 100 100 100",
        "RUN p100 snow",
        "REPORT",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "zero attributes, negative deltas and bad ids", [
        "REGISTER z0 buggy 0 0 0",
        "REGISTER z1 truck 100 0 100",
        "REGISTER z2 rally 0 100 0",
        "TUNE z0 50 50",
        "TUNE z1 -50 -50",
        "TUNE z2 -50 50",
        "RUN z0 mud",
        "RUN z1 rock",
        "RUN z2 sand",
        "TUNE z0 -50 -50",
        "STATE z0",
        "REGISTER 1bad buggy 10 10 10",
        "REGISTER _bad buggy 10 10 10",
        "REGISTER toolongidentifier buggy 10 10 10",
        "REGISTER ok_1 buggy 10 10 10",
        "STATE ok_1",
    ])
    add("14_edge_single_and_ties", "boundary", "one rig, one result, k=1 and repeated equal runs", [
        "REGISTER solo rally 45 65 55",
        "RUN solo gravel",
        "RUN solo gravel",
        "RUN solo gravel",
        "BOARD gravel 1",
        "BOARD gravel 3",
        "FILTER rally 1000000",
        "STATE solo",
        "REPORT",
        "ROLLBACK 2",
        "STATE solo",
    ])


def control_flow_cases():
    """Early exit and interleaved guard/continue behaviour."""
    add("15_cf_early_exits", "control_flow", "EXIT truncates the stream, then a fresh QUIT session", [
        "REGISTER rig01 buggy 40 40 40",
        "RUN rig01 gravel",
        "EXIT",
        "RUN rig01 gravel",
        "BOARD gravel 2",
        "QUIT",
    ])
    add("16_cf_loop_continue_break", "control_flow", "invalid lines interleaved with valid ones", [
        "REGISTER rig01 rally 55 55 55",
        "TUNE rig01 5 5",
        "REGISTER rig01 rally 55 55 55",
        "REGISTER rig02 truck 70 30 60",
        "TUNE ghost 5 5",
        "RUN rig02 lava",
        "RUN rig01 rock",
        "BOARD lava 2",
        "BOARD rock 2",
        "FILTER sedan 100",
        "FILTER all 1000000",
        "RUN rig02 gravel",
        "STATE rig02",
        "ROLLBACK 1",
        "REPORT",
        "ROLLBACK 0",
        "STATE rig01",
    ])


def error_cases():
    """Syntax/argument failures followed by full recovery."""
    add("17_err_syntax_args", "error_handling", "arity, type, range and vocabulary errors", [
        "REGISTER rig01 buggy 60 60",
        "REGISTER rig02 buggy 60 60 60 60",
        "REGISTER rig03 hover 60 60 60",
        "REGISTER rig04 buggy 60.5 60 60",
        "REGISTER rig05 buggy -1 60 60",
        "REGISTER rig06 buggy 101 60 60",
        "TUNE rig01 51 0",
        "TUNE rig01 0 -51",
        "RUN rig01 space",
        "BOARD snow",
        "BOARD snow 21",
        "BOARD snow -2",
        "FILTER hover 1000",
        "FILTER all -1",
        "FILTER all 1000001",
        "ROLLBACK 0",
        "ROLLBACK 1001",
        "STATE",
        "REPORT extra",
        "FLY rig01",
    ])
    add("18_err_domain_recovery", "error_handling", "domain errors each followed by a valid command", [
        "STATE ghost",
        "REGISTER rig01 truck 50 50 50",
        "REGISTER rig01 truck 50 50 50",
        "REGISTER rig02 buggy 70 40 30",
        "RUN ghost mud",
        "RUN rig02 mud",
        "TUNE rig02 30 -10",
        "RUN rig02 mud",
        "ROLLBACK 9",
        "REGISTER rig03 rally 40 70 65",
        "RUN rig03 snow",
        "REPORT",
        "BOARD snow 1",
        "FILTER buggy 4000",
        "STATE rig02",
    ])


def stress_cases():
    """Large deterministic volumes and adversarial churn."""
    lines = []
    for i in range(1, 41):
        lines.append("REGISTER %s %s %d %d %d"
                     % (rig(i), CLASSES[i % 3], 30 + (i * 7) % 70,
                        25 + (i * 11) % 75, 35 + (i * 13) % 65))
    for step in range(320):
        index = 1 + (step * 17) % 40
        lines.append("RUN %s %s" % (rig(index), STAGES[step % 5]))
    for step in range(80):
        index = 1 + (step * 23) % 40
        dp = (step * 5) % 21 - 10
        dg = (step * 7) % 21 - 10
        lines.append("TUNE %s %d %d" % (rig(index), dp, dg))
    for step in range(50):
        lines.append("BOARD %s %d" % (STAGES[step % 5], 1 + step % 12))
    for step in range(40):
        lines.append("FILTER %s %d" % (["all", "buggy", "truck", "rally"][step % 4],
                                      2600 + (step * 137) % 5000))
    for step in range(40):
        lines.append("STATE %s" % rig(1 + (step * 3) % 40))
    for step in range(15):
        lines.append("REPORT")
    lines.append("ROLLBACK 25")
    lines.append("REPORT")
    lines.append("BOARD mud 6")
    lines.append("ROLLBACK 5")
    add("19_stress_scale", "stress", "600+ deterministic volume commands over 40 rigs", lines)

    churn = []
    for cycle in range(60):
        base = 1 + (cycle % 12)
        vid = rig(base)
        churn.append("REGISTER %s %s %d %d %d"
                     % (vid, CLASSES[(cycle + 1) % 3], 20 + (cycle * 9) % 80,
                        20 + (cycle * 6) % 80, 25 + (cycle * 15) % 75))
        churn.append("TUNE %s %d %d" % (vid, (cycle % 17) - 8, (cycle % 13) - 6))
        churn.append("RUN %s %s" % (vid, STAGES[cycle % 5]))
        churn.append("RUN %s %s" % (vid, STAGES[(cycle + 2) % 5]))
        churn.append("BOARD %s 4" % STAGES[(cycle + 1) % 5])
        churn.append("FILTER %s %d" % (["all", "buggy", "truck", "rally"][cycle % 4],
                                      3000 + (cycle * 211) % 4000))
        if cycle % 3 == 0:
            churn.append("ROLLBACK %d" % (1 + cycle % 4))
        if cycle % 5 == 0:
            churn.append("STATE %s" % vid)
        if cycle % 7 == 0:
            churn.append("REPORT")
        churn.append("REGISTER %s %s %d %d %d"
                     % (rig(13 + cycle % 6), CLASSES[cycle % 3], 40 + cycle % 50,
                        30 + cycle % 60, 40 + cycle % 40))
    churn.append("REPORT")
    add("20_stress_adversarial_churn", "stress", "interleaved create/update/remove/rollback cycles", churn)


def write_cases():
    """Materialise .in files and the manifest."""
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    entries = []
    for item in CASES:
        in_file = "cases/%s.in" % item["id"]
        with open(os.path.join(BASE, in_file), "w") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": in_file,
            "out_file": "cases/%s.out" % item["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p020_cross_country_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def main():
    """Generate every case in a fixed order."""
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    write_cases()
    print("cases=%d" % len(CASES))


if __name__ == "__main__":
    main()
