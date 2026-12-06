#!/usr/bin/env python3
"""Generate the deterministic 20-case ShapeTransformer semantic suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p095_shape_transformer"
RNG = random.Random(2026)


def joined(lines):
    """Return a newline-terminated case body."""
    return "\n".join(lines) + "\n"


def stress_scale():
    """Build a 650-command deterministic transformation workload."""
    lines = ["CANVAS 5000 5000"]
    for i in range(80):
        kind = ("rect", "circle", "tri")[i % 3]
        x = (i * 37) % 4500
        y = (i * 53) % 4500
        lines.append("DEF s%03d %s %d %d %d %d" % (i, kind, x, y, 20 + i % 50, 20 + i % 40))
    for cycle in range(7):
        for i in range(80):
            op = ("MOVE 0 0", "SCALE 100", "ROTATE 0", "SKEW 0")[cycle % 4]
            lines.append("APPLY s%03d %s" % (i, op))
            if i % 20 == 0:
                lines.append("QUERY LIST %s" % ("rect", "circle", "tri")[(i // 20) % 3])
    lines.extend(["REPORT RANK 15", "REPORT STATS", "QUERY FIND s007"])
    return joined(lines)


def adversarial():
    """Build interleaved create/update/delete/undo/query churn."""
    lines = ["CANVAS 2400 1800"]
    live = []
    for i in range(50):
        sid = "c%02d" % i
        kind = ("rect", "circle", "tri")[(i * 7) % 3]
        lines.append("DEF %s %s %d %d %d %d" % (sid, kind, i * 30, i * 20, 30 + i, 30 + i))
        live.append(sid)
    ops = ("MOVE", "SCALE", "ROTATE", "SKEW")
    for step in range(500):
        pick = RNG.randrange(6)
        if pick == 0 and len(live) < 300:
            sid = "n%03d" % step
            kind = ("rect", "circle", "tri")[step % 3]
            lines.append("DEF %s %s %d %d %d %d" % (sid, kind, step % 2000, step % 1500, 40, 40))
            live.append(sid)
        elif pick == 1 and live:
            sid = live[RNG.randrange(len(live))]
            op = ops[RNG.randrange(4)]
            if op == "MOVE":
                lines.append("APPLY %s MOVE %d %d" % (sid, RNG.randrange(-10, 11), RNG.randrange(-10, 11)))
            elif op == "SCALE":
                lines.append("APPLY %s SCALE %d" % (sid, RNG.randrange(50, 160)))
            elif op == "ROTATE":
                lines.append("APPLY %s ROTATE %d" % (sid, (90, 180, 270)[RNG.randrange(3)]))
            else:
                lines.append("APPLY %s SKEW %d" % (sid, RNG.randrange(-20, 21)))
        elif pick == 2 and live:
            idx = RNG.randrange(len(live))
            lines.append("DELETE " + live[idx])
            live.pop(idx)
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append("QUERY LIST %s" % ("rect", "circle", "tri")[step % 3])
        else:
            lines.append("REPORT STATS")
    lines.extend(["QUERY LIST", "REPORT RANK 10", "REPORT STATS"])
    return joined(lines)


CASES = [
    ("01_smoke_basic", "smoke", "Empty report and a minimal rectangle listing.",
     joined(["REPORT STATS", "DEF a rect 0 0 10 10", "QUERY LIST", "REPORT STATS"])),
    ("02_smoke_workflow", "smoke", "Three kinds, transform, rank, undo workflow.",
     joined(["CANVAS 800 600", "DEF a rect 20 30 100 50", "DEF b circle 200 100 40 40",
             "DEF c tri 70 80 60 90", "APPLY a MOVE 10 10", "APPLY b SCALE 150",
             "REPORT RANK 3", "REPORT STATS", "UNDO", "QUERY LIST"])),
    ("03_func_define_list", "functional", "Definition and kind-filtered listing.",
     joined(["CANVAS 900 700", "DEF a rect 1 2 3 4", "DEF b circle 50 60 20 20",
             "DEF c tri 100 100 30 30", "QUERY LIST", "QUERY LIST rect",
             "QUERY LIST circle", "QUERY FIND c"])),
    ("04_func_move_scale", "functional", "Move and floor-scaled dimensions.",
     joined(["DEF a rect 10 20 100 50", "APPLY a MOVE -5 15", "QUERY FIND a",
             "APPLY a SCALE 33", "QUERY FIND a", "APPLY a SCALE 250",
             "QUERY FIND a", "REPORT RANK 1"])),
    ("05_func_rotate_skew", "functional", "Quarter rotations and accumulated skew.",
     joined(["DEF p tri 100 100 80 40", "APPLY p ROTATE 90", "QUERY FIND p",
             "APPLY p ROTATE 180", "QUERY FIND p", "APPLY p SKEW 25",
             "QUERY FIND p", "APPLY p SKEW -10", "REPORT STATS"])),
    ("06_func_delete_undo", "functional", "Delete, undo restore, and undo definition.",
     joined(["DEF a rect 0 0 30 20", "DEF b circle 40 40 20 20", "DEF c tri 90 90 20 20",
             "DELETE b", "QUERY LIST", "UNDO", "QUERY LIST",
             "UNDO", "UNDO", "QUERY LIST", "REPORT STATS"])),
    ("07_func_intersect", "functional", "Inclusive rectangle intersection scans.",
     joined(["DEF a rect 0 0 20 20", "DEF b rect 50 50 20 20", "DEF c circle 20 0 20 20",
             "QUERY INTERSECT 20 20 40 40", "QUERY INTERSECT 45 45 70 70 rect",
             "QUERY INTERSECT 0 0 0 0", "QUERY INTERSECT 100 100 100 100"])),
    ("08_func_rank_ties", "functional", "Area ties broken by ascending id.",
     joined(["DEF z rect 0 0 10 20", "DEF a rect 0 0 20 10", "DEF m tri 0 0 20 20",
             "DEF b circle 0 0 20 20", "REPORT RANK 10", "REPORT RANK 2",
             "REPORT RANK 10 rect", "REPORT RANK 1 tri"])),
    ("09_func_stats", "functional", "Integer aggregate statistics after edits.",
     joined(["CANVAS 1000 1000", "DEF a rect 0 0 12 13", "DEF b tri 30 30 9 9",
             "DEF c circle 60 60 8 8", "APPLY a ROTATE 90", "APPLY c SKEW 5",
             "REPORT STATS", "DELETE b", "REPORT STATS", "UNDO", "REPORT STATS"])),
    ("10_func_cross_state", "functional", "Commands share state across resets and history.",
     joined(["DEF a rect 0 0 5 5", "APPLY a SCALE 200", "DEF b tri 10 10 8 8",
             "CANVAS 300 200", "REPORT STATS", "DEF x circle 1 1 30 30",
             "UNDO", "REPORT STATS", "DEF y rect 2 2 40 40", "DELETE x",
             "QUERY LIST", "REPORT RANK 2"])),
    ("11_edge_empty", "boundary", "Whitespace-only stdin emits no output.",
     joined(["", "   ", "\t", "  \t  "])),
    ("12_edge_thresholds", "boundary", "Exact canvas and intersection boundaries.",
     joined(["CANVAS 20 20", "DEF a rect 0 0 20 20", "DEF b rect 1 0 20 20",
             "DEF c rect 0 0 19 20", "APPLY a ROTATE 90", "APPLY a SCALE 50",
             "QUERY INTERSECT 10 10 10 10", "APPLY a MOVE -1 -1",
             "QUERY FIND a", "REPORT STATS"])),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and oversized arguments.",
     joined(["DEF zero rect 0 0 0 0", "DEF neg rect -1 0 10 10",
             "DEF huge rect 0 0 1000000 1", "DEF a tri 0 0 1 1",
             "APPLY a SCALE 0", "APPLY a MOVE -1 -1", "APPLY a SKEW -999",
             "CANVAS 0 100", "REPORT STATS"])),
    ("14_edge_single_and_ties", "boundary", "Single entity, empty filters, and many ties.",
     joined(["DEF only circle 10 10 21 21", "QUERY LIST", "QUERY LIST tri",
             "REPORT RANK 1000", "DEF z tri 0 0 10 10", "DEF y tri 0 0 10 10",
             "DEF x tri 0 0 10 10", "REPORT RANK 3 tri", "QUERY INTERSECT 99999 99999 99999 99999"])),
    ("15_cf_early_exits", "control_flow", "Guard clauses reject lines before recovery.",
     joined(["DEF", "DEF a badkind 0 0 10 10", "QUERY LIST nope",
             "APPLY", "APPLY a SPIN 90", "DEF b rect 0 0 10 10",
             "QUERY FIND b", "UNDO", "QUERY LIST", "REPORT STATS"])),
    ("16_cf_loop_continue_break", "control_flow", "Alternating filters, misses, and undos.",
     joined(["DEF a rect 0 0 10 10", "DEF b circle 20 20 10 10", "DEF c tri 40 40 10 10",
             "QUERY LIST rect", "DELETE b", "QUERY LIST circle", "UNDO",
             "QUERY LIST circle", "APPLY c MOVE 1 1", "QUERY LIST tri",
             "DELETE c", "UNDO", "DELETE a", "UNDO", "REPORT STATS", "REPORT RANK 3"])),
    ("17_err_syntax_args", "error_handling", "Syntax and argument failures stay at exit zero.",
     joined(["BOGUS", "REPORT", "REPORT UNKNOWN", "QUERY", "QUERY WAT",
             "DEF a rect 0 0 1", "APPLY a MOVE 1", "APPLY a ROTATE 45",
             "CANVAS x 100", "DEF a rect 1 2 3 4", "QUERY LIST"])),
    ("18_err_domain_recovery", "error_handling", "Duplicate, missing, bounds, and empty undo recovery.",
     joined(["UNDO", "DEF a rect 0 0 10 10", "DEF a circle 0 0 10 10",
             "APPLY ghost MOVE 1 1", "APPLY a MOVE 1000 0",
             "DELETE ghost", "DEF b rect 0 0 1000 1000",
             "QUERY FIND a", "DELETE a", "UNDO", "QUERY FIND a", "REPORT STATS"])),
    ("19_stress_scale", "stress", "650 deterministic commands over 80 shapes.",
     stress_scale()),
    ("20_stress_adversarial_churn", "stress", "550 interleaved mutations, undos, and reports.",
     adversarial()),
]


def main():
    """Write all .in files and the manifest consumed by the smoke runner."""
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for i in range(len(CASES)):
        cid, tag, desc, body = CASES[i]
        in_name = cid + ".in"
        out_name = cid + ".out"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(body)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
