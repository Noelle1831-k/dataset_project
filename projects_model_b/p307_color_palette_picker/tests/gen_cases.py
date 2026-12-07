#!/usr/bin/env python3
"""Deterministic case generator for the Color Palette Picker corpus."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASE_DIR = BASE / "cases"
RNG = random.Random(7777)
TASK_ID = "p307_color_palette_picker"
CASES = []


def emit(case_id, tag, body, description):
    """Write one stdin fixture and register it in the manifest."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    path = CASE_DIR / (case_id + ".in")
    path.write_text(body.strip("\n") + "\n", encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_scale():
    """Build a 760-command mixed workload over eight projects."""
    lines = []
    initial = {}
    index = 1
    for project in range(8):
        project_id = "P%d" % project
        lines.append("CREATE " + project_id)
        initial[project] = []
        for _ in range(24):
            color = "%06X" % index
            index += 1
            initial[project].append(color)
            lines.append("ADD %s %s %d" % (project_id, color, RNG.randint(1, 1000)))
    for _ in range(560):
        project = RNG.randrange(8)
        project_id = "P%d" % project
        mode = RNG.randrange(6)
        if mode == 0 or mode == 5:
            color = "%06X" % index
            index += 1
            lines.append("ADD %s %s %d" % (project_id, color, RNG.randint(1, 1000)))
        elif mode == 1:
            color = RNG.choice(initial[project])
            lines.append("UPDATE %s %s %d" % (project_id, color, RNG.randint(1, 1000)))
        elif mode == 2:
            minimum = RNG.choice([0, 25, 100, 500, 999, 1000])
            bucket = RNG.choice(["*", "0", "3", "7", "15"])
            lines.append("FILTER %s %d %s" % (project_id, minimum, bucket))
        elif mode == 3:
            lines.append("PALETTE %s %d" % (project_id, RNG.randint(1, 8)))
        else:
            lines.append("ROLLBACK %s %d" % (project_id, RNG.randint(0, 4)))
    lines.append("EXIT")
    return "\n".join(lines)


def stress_churn():
    """Interleave creates, updates, removals, rollbacks, and queries."""
    lines = []
    active = {}
    index = 1
    for project in range(5):
        project_id = "CH%d" % project
        lines.append("CREATE " + project_id)
        active[project] = []
        for _ in range(8):
            color = "%06X" % index
            index += 1
            active[project].append(color)
            lines.append("ADD %s %s %d" % (project_id, color, RNG.randint(1, 1000)))
    for step in range(380):
        project = RNG.randrange(5)
        project_id = "CH%d" % project
        mode = RNG.randrange(6)
        if mode == 0:
            if len(active[project]) < 48:
                color = "%06X" % index
                index += 1
                active[project].append(color)
                lines.append("ADD %s %s %d" % (project_id, color, RNG.randint(1, 1000)))
            else:
                lines.append("PALETTE %s %d" % (project_id, RNG.randint(1, 8)))
        elif mode == 1:
            if active[project]:
                color = RNG.choice(active[project])
                lines.append("UPDATE %s %s %d" % (project_id, color, RNG.randint(1, 1000)))
            else:
                lines.append("FILTER %s 0 *" % project_id)
        elif mode == 2:
            if len(active[project]) > 2:
                color = RNG.choice(active[project])
                active[project].remove(color)
                lines.append("REMOVE %s %s" % (project_id, color))
            else:
                lines.append("ROLLBACK %s %d" % (project_id, RNG.randint(0, 3)))
        elif mode == 3:
            lines.append("ROLLBACK %s %d" % (project_id, RNG.randint(0, 5)))
        elif mode == 4:
            lines.append("FILTER %s %d %s" % (
                project_id,
                RNG.choice([0, 10, 100, 500, 1000]),
                RNG.choice(["*", "1", "5", "9", "14"]),
            ))
        else:
            lines.append("PALETTE %s %d" % (project_id, RNG.randint(1, 8)))
    lines.append("EXIT")
    return "\n".join(lines)


emit("01_smoke_basic", "smoke", """
CREATE album
ADD album FF0000 120
ADD album 00FF00 80
PALETTE album 2
EXIT
""", "Create a project, add two colors, and render a palette.")

emit("02_smoke_workflow", "smoke", """
CREATE poster
ADD poster 112233 300
ADD poster 445566 200
UPDATE poster 112233 450
FILTER poster 0 *
ROLLBACK poster 1
FILTER poster 0 *
QUIT
""", "Update, filter, and one-step rollback in a posted workflow.")

emit("03_func_create_add", "functional", """
CREATE f1
CREATE f1
ADD f1 AABBCC 10
ADD f1 010203 20
ADD f1 AABBCC 30
FILTER f1 0 *
PALETTE f1 3
EXIT
""", "Create and add paths including duplicate project and swatch errors.")

emit("04_func_update_remove", "functional", """
CREATE f2
ADD f2 101010 10
ADD f2 202020 20
ADD f2 303030 30
UPDATE f2 202020 500
REMOVE f2 101010
FILTER f2 0 *
UPDATE f2 101010 70
REMOVE f2 101010
PALETTE f2 2
EXIT
""", "Update and remove existing colors plus missing-id recovery.")

emit("05_func_filter", "functional", """
CREATE f3
ADD f3 FF0000 100
ADD f3 FFA000 200
ADD f3 00FF00 300
ADD f3 0000FF 400
FILTER f3 0 13
FILTER f3 200 13
FILTER f3 0 *
FILTER f3 399 *
FILTER f3 400 9
EXIT
""", "Predicate scans across weight and hue-bucket boundaries.")

emit("06_func_palette_order", "functional", """
CREATE f4
ADD f4 FFFFFF 10
ADD f4 000000 10
ADD f4 FF0000 10
ADD f4 00FF00 20
PALETTE f4 4
PALETTE f4 2
FILTER f4 10 *
EXIT
""", "Multi-key palette ordering with weight, luminance, and hex ties.")

emit("07_func_rollback_chain", "functional", """
CREATE f5
ADD f5 010203 100
ADD f5 040506 200
UPDATE f5 010203 700
ROLLBACK f5 1
FILTER f5 0 *
ROLLBACK f5 2
FILTER f5 0 *
ROLLBACK f5 99
FILTER f5 0 *
EXIT
""", "Rollback chains, repeated rewinds, and exhausted history.")

emit("08_func_metrics", "functional", """
CREATE f6
ADD f6 000000 1
ADD f6 FFFFFF 999
ADD f6 808080 250
PALETTE f6 3
PALETTE f6 1
FILTER f6 250 *
EXIT
""", "Integer metrics rollup, dominant bucket, and luminance median.")

emit("09_func_cross_state", "functional", """
CREATE left
CREATE right
ADD left 111111 10
ADD right 222222 20
ADD left 333333 30
FILTER left 0 *
FILTER right 0 *
ROLLBACK left 1
FILTER left 0 *
FILTER right 0 *
PALETTE right 2
EXIT
""", "Independent project state survives mutations in a sibling project.")

emit("10_func_all_commands", "functional", """
CREATE studio
ADD studio AABBCC 320
ADD studio 001122 90
UPDATE studio AABBCC 410
FILTER studio 100 *
ADD studio FFEEDD 200
PALETTE studio 3
REMOVE studio 001122
FILTER studio 0 *
ROLLBACK studio 2
FILTER studio 0 *
PALETTE studio 2
EXIT
""", "End-to-end exercise of every command except the exit sentinel.")

emit("11_edge_empty", "boundary", """
CREATE empty
FILTER empty 0 *
PALETTE empty 3
ROLLBACK empty 1
FILTER empty 1000 15
PALETTE empty 8
EXIT
""", "Queries and rollback against an empty project.")

emit("12_edge_thresholds", "boundary", """
CREATE edge
ADD edge 100000 100
ADD edge 200000 200
ADD edge 300000 300
FILTER edge 100 *
FILTER edge 101 *
FILTER edge 300 *
FILTER edge 301 *
FILTER edge 0 0
FILTER edge 0 1
EXIT
""", "Exact weight-floor and bucket equality sweeps.")

emit("13_edge_zero_neg_extremes", "boundary", """
CREATE extreme
ADD extreme 000000 1
ADD extreme FFFFFF 1000
FILTER extreme 1 *
FILTER extreme 1000 *
PALETTE extreme 8
UPDATE extreme 000000 1000
FILTER extreme 1000 1
EXIT
""", "Minimum/maximum weights and black/white channel extremes.")

emit("14_edge_single_ties", "boundary", """
CREATE solo
ADD solo 7F3A11 500
PALETTE solo 8
CREATE ties
ADD ties 123456 50
ADD ties 654321 50
ADD ties ABCDEF 50
PALETTE ties 3
ROLLBACK ties 0
EXIT
""", "Single-swatch palette and a three-way stable tie.")

emit("15_cf_early_exits", "control_flow", """
CREATE gate
ADD gate 010101 25
EXIT
CREATE ghost
ADD ghost 020202 50
PALETTE ghost 1
""", "EXIT terminates the loop before trailing commands run.")

emit("16_cf_blank_continue", "control_flow", """

CREATE flow

ADD flow 101010 10
   
FILTER flow 0 *

PALETTE flow 2
QUIT
PALETTE flow 1
EXIT
""", "Blank-line continue guards and QUIT break behavior.")

emit("17_err_syntax_args", "error_handling", """
CREATE p
FROB p
CREATE
ADD p
ADD p ZZ0000 10
ADD p 112233 zero
ADD p 112233 1001
UPDATE p 112233 0
FILTER p 10 16
PALETTE p 9
ROLLBACK p -1
CREATE bad!
ADD p 112233 10
PALETTE p 1
EXIT
""", "Malformed commands and typed arguments followed by valid recovery.")

emit("18_err_domain_recovery", "error_handling", """
CREATE r
ADD r 111111 10
ADD r 111111 20
UPDATE r 222222 10
REMOVE r 222222
CREATE r
ROLLBACK r 1
ADD r 111111 30
UPDATE r 111111 40
REMOVE r 111111
ROLLBACK r 2
FILTER r 0 *
PALETTE r 3
EXIT
""", "Duplicate, missing-id, and empty-history errors with recovery.")

emit("19_stress_scale", "stress", stress_scale(),
     "760-command scalable workload across eight projects.")

emit("20_stress_adversarial_churn", "stress", stress_churn(),
     "Interleaved create/add/update/remove/rollback/query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(BASE / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated %d cases" % len(CASES))
