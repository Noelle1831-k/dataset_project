#!/usr/bin/env python3
"""Deterministic generator for the SecureCam semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 2026
KINDS = ["MOTION", "TAMPER", "BREACH", "AUTH", "OFFLINE"]
ZONES = ["lobby", "garage", "roof", "vault", "yard"]

ENTRIES = []


def add(case_id, tag, description, lines):
    body = []
    for line in lines:
        body.append(line)
    text = "\n".join(body)
    if text:
        text += "\n"
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    add("01_smoke_basic", "smoke", "Register two cameras and inspect one record.", [
        "CAM_ADD cam_a lobby 2 4096 30 1",
        "CAM_ADD cam_b garage 3 2048 14 0",
        "QUERY ID cam_a",
        "QUERY ZONE lobby",
        "STATS",
    ])
    add("02_smoke_workflow", "smoke", "Full lifecycle: add, alert, rank, undo, delete.", [
        "CAM_ADD cam_a lobby 1 4096 30 1",
        "EVENT cam_a TAMPER 9",
        "RANK 3",
        "UNDO 1",
        "QUERY ID cam_a",
        "STATS",
        "CAM_DEL cam_a",
        "QUERY STATE OK",
    ])


def functional_cases():
    add("03_func_crud", "functional", "Create, duplicate reject, update and delete.", [
        "CAM_ADD cam_a lobby 2 4096 30 1",
        "CAM_ADD cam_a lobby 2 4096 30 1",
        "CAM_ADD cam_b vault 1 8192 90 1",
        "CAM_UPDATE cam_a 4 1024 7 0",
        "QUERY ID cam_a",
        "CAM_DEL cam_b",
        "QUERY ID cam_b",
        "STATS",
    ])
    add("04_func_events_alerts", "functional", "Event kinds drive ALERT and WARN counters.", [
        "CAM_ADD cam_a lobby 2 4096 30 1",
        "CAM_ADD cam_b roof 3 2048 10 1",
        "EVENT cam_a TAMPER 7",
        "EVENT cam_a BREACH 10",
        "EVENT cam_b MOTION 3",
        "EVENT cam_b AUTH 6",
        "QUERY STATE ALERT",
        "QUERY STATE WARN",
        "QUERY ID cam_a",
        "QUERY ID cam_b",
    ])
    add("05_func_query_filters", "functional", "Zone, tier and state filters with NONE results.", [
        "CAM_ADD cam_a lobby 1 4096 30 1",
        "CAM_ADD cam_b lobby 3 2048 14 1",
        "CAM_ADD cam_c roof 2 1024 7 0",
        "CAM_ADD cam_d yard 5 512 3 1",
        "QUERY ZONE lobby",
        "QUERY TIER 2",
        "QUERY ZONE vault",
        "QUERY STATE OK",
        "EVENT cam_c OFFLINE 4",
        "QUERY STATE WARN",
    ])
    add("06_func_rank_tiebreak", "functional", "Equal composite scores fall back to severity sum.", [
        "CAM_ADD cam_a lobby 3 4096 30 1",
        "CAM_ADD cam_b garage 2 2048 14 0",
        "CAM_ADD cam_c roof 3 1024 7 1",
        "CAM_ADD cam_d vault 3 1024 7 1",
        "EVENT cam_a MOTION 1",
        "EVENT cam_a AUTH 1",
        "EVENT cam_b MOTION 1",
        "RANK 4",
        "RANK 2 garage",
    ])
    add("07_func_stats_report", "functional", "Footprint bytes, mean and median severity math.", [
        "CAM_ADD cam_a lobby 1 4096 30 1",
        "CAM_ADD cam_b garage 2 2048 14 0",
        "CAM_ADD cam_c roof 3 1000 10 1",
        "EVENT cam_a TAMPER 3",
        "EVENT cam_b BREACH 8",
        "EVENT cam_c MOTION 5",
        "STATS",
    ])
    add("08_func_undo_chain", "functional", "Repeated undo with partial and zero application.", [
        "CAM_ADD cam_a lobby 1 4096 30 1",
        "CAM_ADD cam_b garage 2 2048 14 1",
        "EVENT cam_a TAMPER 9",
        "CAM_UPDATE cam_b 4 512 3 0",
        "CAM_DEL cam_a",
        "RANK 3",
        "UNDO 3",
        "QUERY ID cam_a",
        "STATS",
        "UNDO 1",
        "UNDO 0",
        "UNDO 99",
        "STATS",
    ])
    lines = []
    for i in range(70):
        lines.append("CAM_ADD c%02d zone%d 2 1024 5 1" % (i, i % 4))
    lines.append("UNDO 64")
    lines.append("STATS")
    lines.append("QUERY ZONE zone0")
    add("09_func_history_eviction", "functional", "History ring keeps only the newest 64 restore points.", lines)
    add("10_func_cross_state", "functional", "Dependent commands across mutation and query paths.", [
        "CAM_ADD cam_a lobby 1 4096 30 1",
        "CAM_ADD cam_b yard 2 2048 14 1",
        "EVENT cam_a BREACH 8",
        "RANK 1",
        "CAM_UPDATE cam_b 5 64 1 0",
        "EVENT cam_b TAMPER 9",
        "RANK 2",
        "QUERY STATE ALERT",
        "UNDO 2",
        "RANK 2",
        "STATS",
    ])
    add("21_func_capacity_limit", "functional", "Camera capacity ceiling rejects the 129th record.", [
        "QUERY STATE OK",
    ] + ["CAM_ADD k%03d zone%d 2 512 3 1" % (i, i % 5) for i in range(129)] + [
        "STATS",
        "UNDO 64",
        "STATS",
    ])


def boundary_cases():
    add("11_edge_empty", "boundary", "Blank and whitespace-only input produces no output.", [
        "",
        "   ",
        "\t",
        "",
    ])
    add("12_edge_thresholds", "boundary", "Inclusive bounds and one-step violations.", [
        "CAM_ADD e0 lobby 1 0 0 1",
        "CAM_ADD e1 lobby 5 100000 365 0",
        "CAM_ADD e2 lobby 0 0 0 1",
        "CAM_ADD e3 lobby 6 0 0 1",
        "CAM_ADD e4 lobby 1 100001 0 1",
        "CAM_ADD e5 lobby 1 0 366 1",
        "CAM_ADD e6 lobby 1 0 0 2",
        "EVENT e0 MOTION 1",
        "EVENT e0 MOTION 10",
        "EVENT e0 MOTION 0",
        "EVENT e0 MOTION 11",
        "RANK 0",
        "RANK 1000",
        "RANK 1001",
        "UNDO 0",
        "QUERY TIER 1",
        "QUERY TIER 5",
        "STATS",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Signed, zero-padded and oversize integers.", [
        "CAM_ADD n0 lobby 2 1000 10 1",
        "CAM_UPDATE n0 2 -1 10 1",
        "CAM_UPDATE n0 +2 1000 10 1",
        "CAM_UPDATE n0 2 1000 -10 1",
        "CAM_UPDATE n0 02 1000 10 01",
        "CAM_UPDATE n0 2 1000 10 0",
        "CAM_UPDATE n0 2 1000 10 1",
        "CAM_ADD n1 lobby 2 1e3 10 1",
        "CAM_ADD n2 lobby 2 007 10 1",
        "CAM_ADD n3 lobby 2 999999999999 10 1",
        "CAM_ADD n4 lobby 2 --3 10 1",
        "QUERY ID n2",
        "UNDO 2",
        "CAM_ADD n5 vault 1 0 0 0",
        "STATS",
    ])
    add("14_edge_single_and_ties", "boundary", "One camera, clipped ranking and duplicate ids.", [
        "CAM_ADD only lobby 1 4096 30 1",
        "RANK 1",
        "RANK 5",
        "CAM_ADD only lobby 1 4096 30 1",
        "CAM_ADD twin garage 1 4096 30 1",
        "RANK 5",
        "QUERY STATE ALERT",
        "STATS",
    ])
    add("22_edge_median_even", "boundary", "Lower median and floored mean on an even severity log.", [
        "CAM_ADD med_a lobby 2 1000 10 1",
        "CAM_ADD med_b garage 2 1000 10 1",
        "EVENT med_a MOTION 2",
        "EVENT med_a MOTION 9",
        "EVENT med_b AUTH 4",
        "EVENT med_b AUTH 7",
        "STATS",
        "EVENT med_b TAMPER 1",
        "STATS",
    ])


def control_flow_cases():
    add("15_cf_early_exits", "control_flow", "QUIT ends input early; guards precede recovery.", [
        "CAM_ADD cf_a lobby 1 2048 5 1",
        "QUERY ID cf_a",
        "BOGUS_COMMAND",
        "QUERY TIER 9",
        "RANK 2",
        "QUIT",
        "CAM_ADD cf_z lobby 1 2048 5 1",
        "STATS",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Filter scans skip non-matching records.", [
        "CAM_ADD l0 lobby 1 1024 4 1",
        "CAM_ADD l1 garage 2 1024 4 1",
        "CAM_ADD l2 lobby 3 1024 4 0",
        "CAM_ADD l3 roof 1 1024 4 1",
        "CAM_ADD l4 lobby 5 1024 4 1",
        "EVENT l2 MOTION 8",
        "QUERY ZONE lobby",
        "QUERY TIER 1",
        "QUERY STATE WARN",
        "QUERY STATE ALERT",
        "RANK 3 lobby",
        "RANK 2 roof",
        "STATS",
    ])


def error_cases():
    add("17_err_syntax_args", "error_handling", "Arity and token type errors across every command.", [
        "CAM_ADD",
        "CAM_ADD a b 1 1 1",
        "CAM_ADD a b 1 1 1 1 1",
        "CAM_UPDATE",
        "CAM_UPDATE a",
        "CAM_DEL",
        "CAM_DEL a b",
        "EVENT",
        "EVENT a",
        "EVENT a MOTION",
        "QUERY",
        "QUERY ID",
        "QUERY ID a b",
        "RANK",
        "RANK 1 2 3",
        "STATS 1",
        "UNDO 1 2",
        "CAM_ADD good lobby 2 1000 10 1",
        "QUERY ID good",
        "STATS",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.", [
        "CAM_ADD bad!id lobby 1 1024 4 1",
        "CAM_ADD ok_a bad zone 1 1024 4 1",
        "CAM_ADD ok_a lobby 1 1024 4 1",
        "EVENT ok_a FIRE 9",
        "EVENT ok_a TAMPER 12",
        "EVENT ghost TAMPER 9",
        "QUERY ID ghost",
        "QUERY STATE NIGHT",
        "QUERY ZONE nowhere",
        "CAM_DEL ghost",
        "RANK 5 nowhere_zone",
        "EVENT ok_a TAMPER 9",
        "QUERY STATE ALERT",
        "STATS",
        "UNDO 2",
        "STATS",
    ])


def stress_cases():
    rnd = random.Random(SEED)
    lines = []
    cams = []
    tags = 0
    while len(cams) < 40:
        cid = "s%02d" % len(cams)
        zone = ZONES[rnd.randrange(len(ZONES))]
        lines.append("CAM_ADD %s %s %d %d %d %d" % (
            cid, zone, rnd.randrange(1, 6), rnd.randrange(0, 5000),
            rnd.randrange(0, 366), rnd.randrange(0, 2)))
        cams.append((cid, zone))
        tags += 1
    for step in range(300):
        choice = rnd.randrange(0, 7)
        if choice == 0 and cams:
            cid, _ = cams[rnd.randrange(len(cams))]
            lines.append("EVENT %s %s %d" % (cid, KINDS[rnd.randrange(len(KINDS))], rnd.randrange(1, 11)))
        elif choice == 1 and cams:
            cid, _ = cams[rnd.randrange(len(cams))]
            lines.append("QUERY ID %s" % cid)
        elif choice == 2:
            lines.append("QUERY ZONE %s" % ZONES[rnd.randrange(len(ZONES))])
        elif choice == 3:
            lines.append("RANK %d %s" % (rnd.randrange(0, 8), ZONES[rnd.randrange(len(ZONES))]))
        elif choice == 4:
            lines.append("UNDO %d" % rnd.randrange(0, 4))
        elif choice == 5 and cams:
            cid, zone = cams[rnd.randrange(len(cams))]
            lines.append("CAM_UPDATE %s %d %d %d %d" % (
                cid, rnd.randrange(1, 6), rnd.randrange(0, 100000),
                rnd.randrange(0, 366), rnd.randrange(0, 2)))
        elif len(cams) < 110:
            cid = "s%02d" % len(cams)
            zone = ZONES[rnd.randrange(len(ZONES))]
            lines.append("CAM_ADD %s %s %d %d %d %d" % (
                cid, zone, rnd.randrange(1, 6), rnd.randrange(0, 5000),
                rnd.randrange(0, 366), rnd.randrange(0, 2)))
            cams.append((cid, zone))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("RANK 10")
    lines.append("QUERY STATE ALERT")
    add("19_stress_scale", "stress", "Seven hundred deterministic mixed operations.", lines)

    rnd = random.Random(SEED + 7)
    churn = []
    live = []
    for i in range(50):
        cid = "h%02d" % i
        zone = ZONES[rnd.randrange(len(ZONES))]
        churn.append("CAM_ADD %s %s %d %d %d %d" % (
            cid, zone, rnd.randrange(1, 6), rnd.randrange(0, 8000),
            rnd.randrange(0, 366), rnd.randrange(0, 2)))
        live.append((cid, zone))
    for step in range(360):
        mode = rnd.randrange(0, 8)
        if mode == 0 and live:
            cid, _ = live[rnd.randrange(len(live))]
            churn.append("EVENT %s %s %d" % (cid, KINDS[rnd.randrange(len(KINDS))], rnd.randrange(1, 11)))
        elif mode == 1 and live:
            pos = rnd.randrange(len(live))
            cid, _ = live[pos]
            churn.append("CAM_DEL %s" % cid)
            del live[pos]
        elif mode == 2 and live:
            cid, _ = live[rnd.randrange(len(live))]
            churn.append("CAM_UPDATE %s %d %d %d %d" % (
                cid, rnd.randrange(1, 6), rnd.randrange(0, 100000),
                rnd.randrange(0, 366), rnd.randrange(0, 2)))
        elif mode == 3:
            churn.append("UNDO %d" % rnd.randrange(1, 4))
        elif mode == 4:
            churn.append("RANK %d" % rnd.randrange(1, 6))
        elif mode == 5:
            churn.append("QUERY STATE ALERT")
        elif mode == 6:
            churn.append("QUERY ZONE %s" % ZONES[rnd.randrange(len(ZONES))])
        else:
            churn.append("STATS")
    churn.append("STATS")
    churn.append("RANK 6")
    add("20_stress_adversarial_churn", "stress", "Interleaved add, delete, update, undo and queries.", churn)


def main():
    if not os.path.isdir(CASES_DIR):
        os.mkdir(CASES_DIR)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p126_securecam",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("wrote %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
