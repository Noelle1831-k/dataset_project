#!/usr/bin/env python3
"""Deterministic generator for the video-analytics conformance suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 7777


def reg(cam, zone="lobby", fps=25, conf=6000):
    return "REGISTER cam=%s zone=%s fps=%d conf=%d" % (cam, zone, fps, conf)


def ing(cam, cls="person", conf=8000, count=3, dwell=20000, motion=5):
    return ("INGEST cam=%s cls=%s conf=%d count=%d dwell=%d motion=%d"
            % (cam, cls, conf, count, dwell, motion))


def upd(cam, key, value):
    return "UPDATE cam=%s key=%s value=%s" % (cam, key, value)


def rem(cam):
    return "REMOVE cam=%s" % cam


def rb(n):
    return "ROLLBACK n=%d" % n


def filt(zone=None, cls=None, min_dwell=None, max_conf=None):
    parts = ["FILTER"]
    if zone is not None:
        parts.append("zone=" + zone)
    if cls is not None:
        parts.append("cls=" + cls)
    if min_dwell is not None:
        parts.append("min_dwell=%d" % min_dwell)
    if max_conf is not None:
        parts.append("max_conf=%d" % max_conf)
    return " ".join(parts)


def lb(metric="count", k=3, zone=None, cls=None):
    parts = ["LEADERBOARD", "metric=" + metric, "k=%d" % k]
    if zone is not None:
        parts.append("zone=" + zone)
    if cls is not None:
        parts.append("cls=" + cls)
    return " ".join(parts)


def report(metric="dwell", cls=None):
    parts = ["REPORT", "metric=" + metric]
    if cls is not None:
        parts.append("cls=" + cls)
    return " ".join(parts)


def case_01():
    return [
        reg("cam_a", "lobby", 30, 6000),
        reg("cam_b", "lobby", 25, 7500),
        reg("cam_c", "street", 24, 5000),
        ing("cam_a", "person", 8000, 3, 45000, 12),
        ing("cam_b", "car", 9000, 2, 30000, 40),
        filt(zone="lobby"),
        lb("count", 3),
        report("dwell"),
        "EXIT",
    ]


def case_02():
    return [
        reg("lobby_1", "lobby", 30, 7000),
        ing("lobby_1", "person", 7100, 2, 20000, 5),
        ing("lobby_1", "person", 6900, 9, 130000, 8),
        upd("lobby_1", "conf", 5000),
        ing("lobby_1", "person", 5000, 9, 130000, 8),
        rem("lobby_1"),
        filt(),
        report("count"),
        "QUIT",
    ]


def case_03():
    return [
        reg("north_1", "north", 30, 6500),
        reg("north_2", "north", 30, 6500),
        reg("north_1", "north", 30, 6500),
        reg("south_1", "south", 15, 8000),
        filt(zone="north"),
        rem("north_2"),
        reg("north_2", "north", 20, 7200),
        reg("north_2", "north", 20, 7200),
        filt(),
        "EXIT",
    ]


def case_04():
    return [
        reg("gate_1", "gate", 30, 7000),
        ing("gate_1", "person", 6999, 4, 10000, 3),
        ing("gate_1", "person", 7000, 4, 10000, 3),
        ing("gate_1", "person", 7001, 5, 12000, 4),
        ing("gate_1", "person", 0, 6, 8000, 2),
        ing("gate_1", "bag", 9000, 1, 5000, 1),
        filt(zone="gate", cls="person"),
        report("count"),
        "EXIT",
    ]


def case_05():
    return [
        reg("alert_1", "hall", 25, 4000),
        ing("alert_1", "person", 5000, 7, 119999, 6),
        ing("alert_1", "person", 5000, 8, 120000, 7),
        ing("alert_1", "car", 9000, 1, 120000, 2),
        ing("alert_1", "person", 4000, 9, 60000, 3),
        filt(zone="hall"),
        lb("count", 2),
        "EXIT",
    ]


def case_06():
    return [
        reg("cfg_1", "old_zone", 20, 5000),
        upd("cfg_1", "zone", "new_zone"),
        upd("cfg_1", "fps", 60),
        upd("cfg_1", "conf", 9000),
        upd("cfg_1", "speed", 10),
        upd("cfg_1", "fps", 121),
        filt(zone="new_zone"),
        filt(zone="old_zone"),
        ing("cfg_1", "person", 8500, 2, 15000, 3),
        ing("cfg_1", "person", 9000, 2, 15000, 3),
        report("motion"),
        "EXIT",
    ]


def case_07():
    return [
        reg("keep_1", "keep", 30, 6000),
        reg("temp_1", "temp", 30, 6000),
        ing("temp_1", "person", 8000, 4, 22000, 6),
        rem("temp_1"),
        ing("temp_1", "person", 8000, 4, 22000, 6),
        rb(1),
        filt(),
        ing("temp_1", "person", 8000, 4, 22000, 6),
        rb(2),
        filt(),
        "EXIT",
    ]


def case_08():
    return [
        reg("z1_a", "zone_a", 30, 5000),
        reg("z1_b", "zone_a", 30, 9000),
        reg("z2_a", "zone_b", 25, 4000),
        reg("z2_b", "zone_b", 25, 8000),
        ing("z1_a", "person", 6000, 2, 90000, 5),
        ing("z1_b", "car", 9000, 1, 30000, 20),
        ing("z2_a", "person", 5000, 3, 50000, 7),
        ing("z2_b", "bag", 9000, 2, 10000, 1),
        filt(zone="zone_a", min_dwell=30000),
        filt(cls="person", min_dwell=60000),
        filt(max_conf=5000),
        filt(zone="zone_c"),
        "EXIT",
    ]


def case_09():
    return [
        reg("rank_c", "rank", 30, 6000),
        reg("rank_a", "rank", 30, 6000),
        reg("rank_b", "rank", 30, 6000),
        ing("rank_c", "person", 8000, 5, 10000, 4),
        ing("rank_a", "person", 8000, 5, 10000, 4),
        ing("rank_b", "person", 8000, 5, 10000, 4),
        ing("rank_a", "person", 8000, 2, 40000, 9),
        lb("count", 3),
        lb("dwell", 2),
        lb("motion", 1),
        lb("count", 5, cls="bag"),
        "EXIT",
    ]


def case_10():
    return [
        reg("r1", "roll", 30, 6000),
        reg("r2", "roll", 30, 6000),
        reg("r3", "roll", 30, 6000),
        reg("r4", "roll", 30, 6000),
        ing("r1", "person", 8000, 1, 10000, 1),
        ing("r2", "person", 8000, 1, 20000, 1),
        ing("r3", "person", 8000, 1, 30000, 1),
        ing("r4", "person", 8000, 1, 90000, 1),
        report("dwell"),
        report("count"),
        report("motion", cls="car"),
        "EXIT",
    ]


def case_11():
    return ["", "   ", filt(), lb("count", 3), report("dwell"), "", "EXIT", "QUIT"]


def case_12():
    return [
        reg("t_low", "edge", 1, 0),
        reg("t_high", "edge", 120, 10000),
        ing("t_low", "person", 0, 0, 0, 0),
        ing("t_low", "person", -1, 5, 5000, 5),
        ing("t_high", "person", 10000, 8, 120000, 10),
        ing("t_high", "person", 10001, 3, 10000, 3),
        ing("t_high", "person", 9000, 1001, 600001, 1001),
        ing("t_high", "person", 9000, 7, 119999, 3),
        lb("count", 1),
        lb("count", 10),
        lb("count", 11),
        rb(1),
        filt(zone="edge"),
        "EXIT",
    ]


def case_13():
    return [
        reg("neg_1", "neg", 25, 6000),
        reg("odd_1", "neg", 25, 6000),
        upd("neg_1", "fps", -1),
        upd("neg_1", "conf", -5),
        ing("neg_1", "person", -3, 4, 10000, 2),
        ing("neg_1", "person", 8000, -2, 10000, 2),
        ing("neg_1", "person", 8000, 4, -60000, 2),
        ing("neg_1", "person", 8000, 0, 0, 0),
        rb(0),
        rb(1),
        filt(zone="neg"),
        report("dwell"),
        "EXIT",
    ]


def case_14():
    return [
        reg("solo_1", "solo", 30, 6000),
        ing("solo_1", "person", 8000, 4, 24000, 6),
        lb("count", 3),
        lb("motion", 3),
        report("count"),
        reg("tie_a", "tie", 30, 5000),
        reg("tie_b", "tie", 30, 5000),
        reg("tie_c", "tie", 30, 5000),
        reg("tie_d", "tie", 30, 5000),
        ing("tie_a", "person", 6000, 3, 12000, 2),
        ing("tie_b", "person", 6000, 3, 12000, 2),
        ing("tie_c", "person", 6000, 3, 12000, 2),
        ing("tie_d", "person", 6000, 3, 12000, 2),
        lb("count", 4),
        report("count"),
        "EXIT",
    ]


def case_15():
    return [
        "",
        "BOGUS x=1",
        "REGISTER cam=late zone=late fps=30 conf=6000",
        "INGEST cam=late cls=person conf=6000 count=2 dwell=1000 motion=1",
        "   ",
        "EXIT",
        "REGISTER cam=never zone=never fps=30 conf=6000",
        "QUIT",
    ]


def case_16():
    lines = [reg("loop_1", "loop", 30, 6000)]
    for index in range(12):
        if index % 2 == 1:
            lines.append(ing("loop_1", "person", 6000, 1, 3000, 1))
            lines.append("")
        else:
            lines.append(ing("loop_1", "person", 5999, 9, 140000, 9))
        if index % 4 == 3:
            lines.append(filt(zone="loop"))
    lines.append("INGEST cam=loop_1 cls=car conf=6000")
    lines.append(lb("dwell", 2))
    lines.append("QUIT")
    lines.append("REPORT metric=count")
    return lines


def case_17():
    return [
        "REGISTER cam=bad1 zone=lobby fps=30",
        "REGISTER cam=bad2 zone=lobby fps=30 conf=6000 extra=1",
        "REGISTER cam=bad3 zone=lobby fps=30 conf=6000 cam=dup",
        "REGISTER cam=bad4 zone=lobby fps=thirty conf=6000",
        "REGISTER cam=bad5 zone=lobby fps=+30 conf=6000",
        "REGISTER CAM=bad6 zone=lobby fps=30 conf=6000",
        "UPDATE cam=ghost key=fps value=30",
        "FILTER zone",
        "REPORT metric=conf",
        "REGISTER cam=good1 zone=lobby fps=30 conf=6000",
        ing("good1", "person", 7000, 3, 15000, 4),
        filt(zone="lobby"),
        "EXIT",
    ]


def case_18():
    return [
        reg("dup_1", "dup", 25, 6000),
        reg("dup_1", "dup", 25, 6000),
        upd("ghost_1", "fps", 30),
        rem("ghost_1"),
        rb(1),
        rb(1000),
        lb("width", 3),
        lb("count", 0),
        report("speed"),
        ing("dup_1", "person", 6500, 2, 8000, 3),
        rb(2),
        filt(),
        reg("dup_1", "dup", 25, 6000),
        report("count"),
        "EXIT",
    ]


def case_19():
    rng = random.Random(SEED)
    zones = ["z_lobby", "z_street", "z_dock", "z_hall"]
    classes = ["person", "car", "bike", "truck", "bag"]
    lines = []
    cams = ["cam_%02d" % index for index in range(20)]
    for index, cam in enumerate(cams):
        lines.append(reg(cam, zones[index % len(zones)], 20 + index % 10, 4000 + (index % 5) * 1000))
    for step in range(500):
        cam = cams[rng.randrange(len(cams))]
        lines.append(ing(cam, classes[rng.randrange(len(classes))],
                         rng.randrange(0, 10001), rng.randrange(0, 13),
                         rng.randrange(0, 160001), rng.randrange(0, 80)))
        if step % 40 == 39:
            lines.append(filt(zone=zones[(step // 40) % len(zones)]))
            lines.append(lb(["count", "dwell", "motion"][step % 3], 5))
        if step % 80 == 79:
            lines.append(report(["dwell", "count"][(step // 80) % 2]))
        if step % 160 == 159:
            lines.append(upd(cam, "conf", 3000 + step % 4 * 1000))
            lines.append(rb(3))
    lines.append(report("dwell"))
    lines.append("EXIT")
    return lines


def case_20():
    rng = random.Random(SEED)
    zones = ["c_a", "c_b", "c_c"]
    classes = ["person", "car", "bag"]
    cams = ["churn_%02d" % index for index in range(8)]
    lines = [reg(cam, zones[index % 3], 25, 5000) for index, cam in enumerate(cams)]
    budget = len(cams)
    for cycle in range(64):
        cam = cams[cycle % len(cams)]
        action = cycle % 8
        if action == 0:
            lines.append(ing(cam, classes[cycle % 3], rng.randrange(0, 10001),
                             rng.randrange(0, 13), rng.randrange(0, 160001),
                             rng.randrange(0, 80)))
            budget += 1
        elif action == 1:
            lines.append(upd(cam, "fps", 20 + cycle % 8))
            budget += 1
        elif action == 2:
            lines.append(ing(cam, classes[(cycle + 1) % 3], 4000,
                             7 + cycle % 3, 100000 + cycle * 500, 6))
            budget += 1
        elif action == 3:
            lines.append(filt(zone=zones[cycle % 3]))
            lines.append(lb("dwell", 6, zone=zones[(cycle + 1) % 3]))
        elif action == 4 and budget >= 4:
            depth = 1 + cycle % 3
            lines.append(rb(depth))
            budget -= depth
        elif action == 5:
            lines.append(report("count", cls=classes[cycle % 3]))
        elif action == 6:
            lines.append(rem(cam))
            budget += 1
            lines.append(reg(cam, zones[(cycle + 2) % 3], 25, 6000))
            budget += 1
        else:
            lines.append(ing(cam, "car", 5000, 2, 25000, 3))
            budget += 1
    lines.append(filt())
    lines.append(rb(2))
    lines.append(report("motion"))
    lines.append("EXIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", case_01, "three feeds, filter, ranking and rollup"),
    ("02_smoke_workflow", "smoke", case_02, "register, ingest, update, remove workflow"),
    ("03_func_register_lifecycle", "functional", case_03, "duplicate ids and re-registration"),
    ("04_func_ingest_policy", "functional", case_04, "threshold acceptance and class aggregation"),
    ("05_func_ingest_alerts", "functional", case_05, "count-spike and dwell alert triggers"),
    ("06_func_update_config", "functional", case_06, "configuration updates and validation"),
    ("07_func_remove_cleanup", "functional", case_07, "removal, missing feed and rollback restore"),
    ("08_func_filter_scan", "functional", case_08, "combined predicate scans and empty results"),
    ("09_func_leaderboard_rank", "functional", case_09, "tie ordering, k truncation and metric scoping"),
    ("10_func_report_rollup", "functional", case_10, "mean, median, p90 and outlier detection"),
    ("11_edge_empty", "boundary", case_11, "empty registry and blank-line handling"),
    ("12_edge_thresholds", "boundary", case_12, "inclusive boundary sweeps for every bound"),
    ("13_edge_zero_neg_extremes", "boundary", case_13, "zero values, negatives and rollback zero"),
    ("14_edge_single_and_ties", "boundary", case_14, "single feed and multi-way id ties"),
    ("15_cf_early_exits", "control_flow", case_15, "unknown command then EXIT short-circuit"),
    ("16_cf_loop_continue_break", "control_flow", case_16, "alternating branches, blanks and globals"),
    ("17_err_syntax_args", "error_handling", case_17, "syntax and argument errors with recovery"),
    ("18_err_domain_recovery", "error_handling", case_18, "domain errors, ranges and recovery"),
    ("19_stress_scale", "stress", case_19, "seeded 500-ingest volume run"),
    ("20_stress_adversarial_churn", "stress", case_20, "interleaved create/update/remove/rollback churn"),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, builder, description in CASES:
        lines = builder()
        text = "\n".join(lines) + "\n"
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        with open(os.path.join(CASES_DIR, out_name), "w", encoding="utf-8") as handle:
            handle.write("")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 4000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p045_video_analytics",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases in %s" % (len(entries), CASES_DIR))


if __name__ == "__main__":
    main()
