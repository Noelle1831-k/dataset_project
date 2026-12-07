#!/usr/bin/env python3
"""Deterministic generator for VideoHighlighter protocol cases (seed 7777)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
SEED = 7777
TIMEOUT = 2000


def build_scale_case():
    """Generate a 701-command register/add/update/remove/report/rank workload."""
    rng = random.Random(SEED)
    lines = []
    durations = {}
    pools = {}
    for index in range(20):
        video = "v{:02d}".format(index)
        duration = 120000 + index * 6000
        durations[video] = duration
        pools[video] = []
        lines.append("REGISTER {} {}".format(video, duration))
    serial = 0
    for step in range(680):
        video = "v{:02d}".format(step % 20)
        duration = durations[video]
        mode = step % 7
        if mode in (0, 1, 2) or not pools[video]:
            serial += 1
            sid = "s{:04d}".format(serial)
            start = rng.randrange(0, duration - 100)
            length = rng.randrange(100, 1501)
            if start + length > duration:
                length = duration - start
            score = rng.randrange(0, 10001)
            lines.append(
                "ADD {} {} {} {} {}".format(video, sid, start, start + length, score)
            )
            pools[video].append(sid)
        elif mode == 3:
            sid = rng.choice(pools[video])
            lines.append("UPDATE {} {} {}".format(video, sid, rng.randrange(0, 10001)))
        elif mode == 4:
            sid = rng.choice(pools[video])
            lines.append("REMOVE {} {}".format(video, sid))
            pools[video].remove(sid)
        elif mode == 5:
            lines.append("REPORT {} {}".format(video, rng.randrange(100, duration + 1)))
        else:
            lines.append(
                "LEADERBOARD {} {} {}".format(
                    rng.randrange(1, 6),
                    rng.randrange(0, 30000),
                    rng.randrange(0, 4),
                )
            )
    lines.append("EXIT")
    return lines


def build_churn_case():
    """Generate interleaved edits, undos, and queries over a compact registry."""
    rng = random.Random(SEED + 1)
    videos = ["a", "b", "c", "d", "e", "f"]
    durations = {}
    pools = {}
    lines = []
    for index, video in enumerate(videos):
        duration = 8000 + index * 700
        durations[video] = duration
        pools[video] = []
        lines.append("REGISTER {} {}".format(video, duration))
    serial = 0
    for cycle in range(16):
        for video in videos[:4]:
            duration = durations[video]
            serial += 1
            sid = "c{:03d}".format(serial)
            start = rng.randrange(0, duration - 600)
            lines.append(
                "ADD {} {} {} {} {}".format(
                    video, sid, start, start + 500, rng.randrange(0, 10001)
                )
            )
            pools[video].append(sid)
            if pools[video]:
                lines.append(
                    "UPDATE {} {} {}".format(
                        video, rng.choice(pools[video]), rng.randrange(0, 10001)
                    )
                )
                victim = rng.choice(pools[video])
                lines.append("REMOVE {} {}".format(video, victim))
                pools[video].remove(victim)
                lines.append("ROLLBACK 1")
                pools[video].append(victim)
            lines.append("REPORT {} {}".format(video, rng.randrange(100, duration + 1)))
            lines.append(
                "LEADERBOARD {} {} {}".format(
                    rng.randrange(1, 5), rng.randrange(0, 15000), rng.randrange(0, 3)
                )
            )
    lines.append("QUIT")
    return lines


def case_specs():
    """Return all case ids, tags, descriptions, and protocol input lines."""
    specs = []
    specs.append(
        (
            "01_smoke_basic",
            "smoke",
            "Register one video, add three candidates, build a reel, and rank.",
            [
                "REGISTER travel 20000",
                "ADD travel intro 0 2500 6000",
                "ADD travel peak 5000 8000 9500",
                "ADD travel calm 9000 11000 7200",
                "REPORT travel 4000",
                "LEADERBOARD 2",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "02_smoke_workflow",
            "smoke",
            "Two videos, update, remove, rollback, reel, and filtered leaderboard.",
            [
                "REGISTER a 15000",
                "REGISTER b 12000",
                "ADD a x 0 2000 5000",
                "ADD a y 3000 6000 9000",
                "ADD b p 1000 5000 8800",
                "UPDATE a x 10000",
                "REMOVE b p",
                "ROLLBACK 1",
                "REPORT a 5000",
                "LEADERBOARD 4 5000 1",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "03_func_register_curve",
            "functional",
            "Register small-to-large durations and rank zero-segment videos.",
            [
                "REGISTER alpha 3600000",
                "REGISTER beta 1000",
                "REGISTER gamma 500000",
                "LEADERBOARD 5",
                "ADD beta a 0 100 10000",
                "ADD gamma b 0 5000 4500",
                "ADD alpha c 0 100000 8000",
                "REPORT alpha 3600000",
                "LEADERBOARD 5 0 1",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "04_func_reel_sorting",
            "functional",
            "Equal scores exercise length-first ordering and overlap skipping.",
            [
                "REGISTER v 10000",
                "ADD v short 1000 1900 8000",
                "ADD v long 0 2000 8000",
                "ADD v mid 3000 4900 8000",
                "ADD v late 5000 5500 7000",
                "REPORT v 3000",
                "REPORT v 1000",
                "LEADERBOARD 1",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "05_func_update_effect",
            "functional",
            "Score updates reorder the greedy reel selection and tie-break by start.",
            [
                "REGISTER v 20000",
                "ADD v a 0 4000 3000",
                "ADD v b 5000 9000 3000",
                "REPORT v 9000",
                "UPDATE v a 10000",
                "REPORT v 9000",
                "UPDATE v b 10000",
                "REPORT v 9000",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "06_func_remove_readd",
            "functional",
            "Remove a segment, re-add it with a new interval, and roll back edits.",
            [
                "REGISTER v 10000",
                "ADD v a 0 3000 8000",
                "ADD v b 3000 6000 7000",
                "REMOVE v a",
                "REPORT v 8000",
                "ADD v a 100 3100 9000",
                "REPORT v 8000",
                "REMOVE v missing",
                "ROLLBACK 2",
                "REPORT v 8000",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "07_func_rollback_chain",
            "functional",
            "Nested one-step and two-step rollbacks expose snapshot truncation.",
            [
                "REGISTER v 5000",
                "ADD v s1 0 100 900",
                "ADD v s2 200 300 800",
                "ADD v s3 400 500 700",
                "ROLLBACK 1",
                "LEADERBOARD 3 0 0",
                "REPORT v 5000",
                "ROLLBACK 2",
                "LEADERBOARD 3 0 0",
                "ADD v s4 0 500 10000",
                "REPORT v 5000",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "08_func_leaderboard_filters",
            "functional",
            "Inclusive threshold filters and count-before-id multi-key ordering.",
            [
                "REGISTER bb 10000",
                "REGISTER aa 10000",
                "REGISTER cc 10000",
                "ADD bb p 0 2000 5000",
                "ADD bb q 3000 5000 5000",
                "ADD aa x 0 5000 10000",
                "ADD cc y 0 1000 3000",
                "ADD cc z 1000 2000 3000",
                "LEADERBOARD 10",
                "LEADERBOARD 10 10000 1",
                "LEADERBOARD 2 6000 2",
                "LEADERBOARD 3 0 0",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "09_func_overlap_greedy",
            "functional",
            "A high-score bridge conflict forces the greedy selector to skip a clip.",
            [
                "REGISTER v 20000",
                "ADD v a 0 6000 10000",
                "ADD v b 3000 7000 9500",
                "ADD v c 6000 9000 8000",
                "ADD v d 9000 9300 7000",
                "REPORT v 9000",
                "REPORT v 3000",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "10_func_cross_state",
            "functional",
            "Updates, rollback, duplicate register, and cross-command state persist.",
            [
                "REGISTER main 9000",
                "REGISTER alt 4000",
                "ADD main a 0 1000 2000",
                "ADD main b 1000 2000 3000",
                "ADD alt z 0 500 8000",
                "UPDATE main a 9500",
                "LEADERBOARD 2",
                "REMOVE main b",
                "ROLLBACK 1",
                "LEADERBOARD 2",
                "REGISTER main 5000",
                "ADD main c 7000 8000 4000",
                "REPORT main 3000",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "11_edge_empty",
            "boundary",
            "All query and missing-id paths against an empty registry.",
            [
                "LEADERBOARD 1",
                "LEADERBOARD 5 1 1",
                "REPORT ghost 100",
                "ROLLBACK 1",
                "REMOVE ghost x",
                "UPDATE ghost x 1",
                "LEADERBOARD 100 0 0",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "12_edge_thresholds",
            "boundary",
            "Exact minimum interval, zero/max score, exact budget, and inclusive filters.",
            [
                "REGISTER tiny 1000",
                "ADD tiny z 0 100 10000",
                "ADD tiny n 900 1000 0",
                "REPORT tiny 100",
                "REPORT tiny 1000",
                "LEADERBOARD 1 10000 2",
                "ADD tiny z 0 100 0",
                "REGISTER edge 1000",
                "ADD edge e 0 100 10001",
                "REPORT edge 99",
                "REPORT edge 1000",
                "LEADERBOARD 1 1 0",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "13_edge_zero_extremes",
            "boundary",
            "Zero, negative, oversized, and maximum-duration values stay deterministic.",
            [
                "REGISTER min 1000",
                "REGISTER max 3600000",
                "ADD min s 0 100 0",
                "ADD max x 0 3600000 10000",
                "UPDATE min s -1",
                "REPORT min -1",
                "ROLLBACK -1",
                "ADD max y 0 100 1000000001",
                "ADD max bad 0 100 999999999999999999999",
                "REPORT max 3600000",
                "LEADERBOARD 5 0 0",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "14_edge_ties",
            "boundary",
            "Segment id tie breaks a same-start same-length contest; counts break video ties.",
            [
                "REGISTER v2 8000",
                "REGISTER v1 8000",
                "ADD v1 a 0 2000 5000",
                "ADD v1 z 0 2000 5000",
                "ADD v1 q 2000 4000 5000",
                "ADD v2 k 0 2000 5000",
                "ADD v2 m 4000 6000 5000",
                "REPORT v1 2000",
                "REPORT v1 4000",
                "LEADERBOARD 2",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "15_cf_early_exits",
            "control_flow",
            "EXIT arity guard recovers, QUIT stops the stream, and trailing input is ignored.",
            [
                "REGISTER a 1000",
                "EXIT now",
                "LEADERBOARD 1",
                "QUIT trailing",
                "REGISTER b 1000",
                "EXIT",
                "REGISTER c 1000",
            ],
        )
    )
    specs.append(
        (
            "16_cf_blanks_recovery",
            "control_flow",
            "Blank and padded lines are skipped, while a bad verb falls through to recovery.",
            [
                "   ",
                "REGISTER   a   5000",
                "",
                "BOGUS 1",
                "ADD a s 0 500 777",
                "   ",
                "LEADERBOARD 1 0 1",
                "",
                "REPORT a 500",
                "   ",
            ],
        )
    )
    specs.append(
        (
            "17_err_syntax_args",
            "error_handling",
            "Syntax, identifier, type, and range failures precede valid recovery commands.",
            [
                "REGISTER",
                "REGISTER v 1000 extra",
                "ADD v",
                "DANCE 1",
                "REGISTER bad/id 1000",
                "REGISTER ok abc",
                "REGISTER ok 999",
                "ADD ok s 0 500 1.5",
                "REGISTER ok 6000",
                "ADD ok s 0 500 8888",
                "LEADERBOARD 1",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "18_err_domain_recovery",
            "error_handling",
            "Duplicate, missing, interval, score, budget, and empty undo errors recover.",
            [
                "REGISTER v 10000",
                "REGISTER v 10000",
                "ADD v s 0 5000 5000",
                "ADD v s 6000 7000 5000",
                "ADD v t 9000 10001 5000",
                "ADD v u 5000 5100 10001",
                "UPDATE v nope 5000",
                "UPDATE ghost x 5000",
                "REMOVE v nope",
                "ROLLBACK 5",
                "REPORT v 99",
                "REPORT v 5000",
                "LEADERBOARD 1 0 2",
                "REGISTER w 2500",
                "ADD w q 0 1000 4000",
                "ROLLBACK 2",
                "LEADERBOARD 2",
                "EXIT",
            ],
        )
    )
    specs.append(
        (
            "19_stress_scale",
            "stress",
            "Seeded mixed operations over twenty videos with 701 total commands.",
            build_scale_case(),
        )
    )
    specs.append(
        (
            "20_stress_adversarial_churn",
            "stress",
            "Interleaved add/update/remove/rollback/report cycles over six videos.",
            build_churn_case(),
        )
    )
    return specs


def main():
    """Write every input file and the strict v2.0 manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, lines in case_specs():
        input_path = CASES / "{}.in".format(case_id)
        input_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest_cases.append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": "cases/{}.in".format(case_id),
                "out_file": "cases/{}.out".format(case_id),
                "expected_exit_code": 0,
                "timeout_ms": TIMEOUT,
                "description": description,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p173_videohighlighter",
        "default_timeout_ms": TIMEOUT,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated {} cases".format(len(manifest_cases)))


if __name__ == "__main__":
    main()
