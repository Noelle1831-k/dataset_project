#!/usr/bin/env python3
"""Generate the deterministic Model-B doodle semantic test corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p240_doodle_designer"
RNG = random.Random(7777)


def block(*lines):
    return "\n".join(lines) + "\n"


def build_regular():
    return {
        "01_smoke_basic": (
            "smoke",
            block("CREATE id=alpha w=64 h=48", "STROKE id=alpha x=10 y=12 size=5 opacity=100",
                  "FILTER id=alpha", "REPORT", "EXIT"),
            "Create one layer, paint, inspect via filter and report."),
        "02_smoke_workflow": (
            "smoke",
            block("CREATE id=base w=100 h=80", "CREATE id=ink w=100 h=80",
                  "STROKE id=base x=40 y=40 size=9 opacity=80",
                  "STROKE id=ink x=10 y=10 size=3 opacity=50",
                  "ERASE id=base x=40 y=40 size=5", "REORDER id=ink z=4",
                  "REPORT top=5", "QUIT"),
            "Two-layer workflow with clipping, erase and depth ordering."),
        "03_func_every_command": (
            "functional",
            block("CREATE id=a w=24 h=24", "CREATE id=b w=24 h=24",
                  "STROKE id=a x=5 y=5 size=3 opacity=70",
                  "STROKE id=b x=20 y=20 size=7 opacity=40",
                  "ERASE id=a x=5 y=5 size=1", "REORDER id=b z=2",
                  "FILTER sort=coverage order=desc limit=2", "REPORT top=2",
                  "ROLLBACK steps=1", "FILTER sort=id", "EXIT"),
            "Each command appears at least once in a connected state sequence."),
        "04_func_brush_clipping": (
            "functional",
            block("CREATE id=edge w=16 h=12", "STROKE id=edge x=0 y=0 size=5 opacity=100",
                  "STROKE id=edge x=15 y=11 size=7 opacity=100",
                  "STROKE id=edge x=8 y=6 size=1 opacity=100",
                  "FILTER id=edge", "REPORT", "EXIT"),
            "Square brushes are clipped at all four canvas edges."),
        "05_func_erase_clamp": (
            "functional",
            block("CREATE id=paper w=32 h=32", "STROKE id=paper x=2 y=2 size=1 opacity=0",
                  "STROKE id=paper x=16 y=16 size=3 opacity=40",
                  "ERASE id=paper x=16 y=16 size=31", "ERASE id=paper x=0 y=0 size=31",
                  "FILTER id=paper", "REPORT", "EXIT"),
            "Zero-opacity and repeated erases clamp ink at zero."),
        "06_func_reorder_ties": (
            "functional",
            block("CREATE id=red w=20 h=20", "CREATE id=blue w=20 h=20",
                  "CREATE id=green w=20 h=20", "STROKE id=red x=10 y=10 size=3 opacity=100",
                  "STROKE id=blue x=10 y=10 size=3 opacity=100",
                  "STROKE id=green x=10 y=10 size=3 opacity=100",
                  "REORDER id=red z=7", "REORDER id=blue z=7", "REORDER id=green z=7",
                  "FILTER sort=z order=desc", "REPORT top=3", "EXIT"),
            "Equal coverage and equal z exercise z/id tie-breaking."),
        "07_func_filter_sorts": (
            "functional",
            block("CREATE id=a w=30 h=30", "CREATE id=b w=30 h=30",
                  "CREATE id=c w=30 h=30", "STROKE id=a x=4 y=4 size=3 opacity=90",
                  "STROKE id=b x=10 y=10 size=5 opacity=60",
                  "STROKE id=c x=15 y=15 size=7 opacity=30",
                  "FILTER sort=coverage order=asc", "FILTER sort=coverage order=desc",
                  "FILTER sort=id order=desc limit=2", "FILTER min=4 max=20 sort=z", "EXIT"),
            "Primary sort reversal while secondary ties remain ascending."),
        "08_func_rollback_chain": (
            "functional",
            block("CREATE id=x w=40 h=40", "STROKE id=x x=5 y=5 size=3 opacity=100",
                  "REORDER id=x z=9", "ERASE id=x x=5 y=5 size=3",
                  "CREATE id=y w=40 h=40", "ROLLBACK steps=2", "FILTER sort=id",
                  "ROLLBACK steps=3", "FILTER", "REPORT", "EXIT"),
            "Nested rollback chains replay create, reorder and erase inverses."),
        "09_func_report_median": (
            "functional",
            block("CREATE id=a w=16 h=16", "CREATE id=b w=16 h=16",
                  "CREATE id=c w=16 h=16", "CREATE id=d w=16 h=16",
                  "STROKE id=a x=8 y=8 size=1 opacity=100",
                  "STROKE id=b x=8 y=8 size=3 opacity=100",
                  "STROKE id=c x=8 y=8 size=5 opacity=100",
                  "STROKE id=d x=8 y=8 size=7 opacity=50",
                  "REPORT top=4", "ERASE id=c x=8 y=8 size=5",
                  "REPORT top=2", "EXIT"),
            "Even-count median uses floor and leaderboard ranks coverage."),
        "10_func_cross_state": (
            "functional",
            block("CREATE id=sky w=128 h=64", "CREATE id=tree w=64 h=128",
                  "STROKE id=sky x=1 y=63 size=5 opacity=25",
                  "STROKE id=tree x=63 y=0 size=9 opacity=75",
                  "ROLLBACK steps=1", "REORDER id=tree z=0", "REORDER id=sky z=1",
                  "FILTER min=0 max=999999999 sort=coverage order=desc",
                  "REPORT top=1", "EXIT"),
            "Cross-command dimensions, restore and depth changes survive."),
    }


def build_edges():
    return {
        "11_edge_empty": (
            "boundary",
            "\n   \n\t\nCREATE id=solo w=1 h=1\nSTROKE id=solo x=0 y=0 size=31 opacity=100\n"
            "FILTER id=solo\nREPORT\nEXIT\n",
            "Blank lines and a one-pixel canvas with an oversized clipped brush."),
        "12_edge_thresholds": (
            "boundary",
            block("CREATE id=t w=32 h=32", "STROKE id=t x=10 y=10 size=1 opacity=100",
                  "STROKE id=t x=12 y=10 size=3 opacity=100",
                  "FILTER min=1 max=1", "FILTER min=2 max=9", "FILTER min=10 max=10",
                  "FILTER max=9", "FILTER min=10", "FILTER z=0", "FILTER z=1", "EXIT"),
            "Inclusive min/max and exact z equality threshold sweeps."),
        "13_edge_zero_extremes": (
            "boundary",
            block("CREATE id=zero w=256 h=256", "STROKE id=zero x=0 y=0 size=31 opacity=0",
                  "FILTER id=zero", "STROKE id=zero x=255 y=255 size=31 opacity=1",
                  "REORDER id=zero z=9999", "FILTER z=9999 sort=coverage",
                  "ERASE id=zero x=255 y=255 size=31", "REPORT top=10", "EXIT"),
            "Zero opacity, maximum dimensions, z and clipped corner extremes."),
        "14_edge_single_and_ties": (
            "boundary",
            block("CREATE id=only w=8 h=8", "STROKE id=only x=4 y=4 size=3 opacity=100",
                  "FILTER sort=coverage order=desc limit=1",
                  "CREATE id=b w=8 h=8", "CREATE id=a w=8 h=8",
                  "STROKE id=b x=4 y=4 size=3 opacity=100",
                  "STROKE id=a x=4 y=4 size=3 opacity=100",
                  "REORDER id=a z=0", "REORDER id=b z=0",
                  "FILTER sort=z order=desc", "REPORT top=3", "EXIT"),
            "Single-layer limit and duplicate coverage/depth tie ordering."),
    }


def build_control():
    return {
        "15_cf_early_exits": (
            "control_flow",
            block("", "CREATE id=live w=20 h=20", "STROKE id=live x=3 y=3 size=5 opacity=100",
                  "EXIT", "CREATE id=dead w=20 h=20", "STROKE id=dead x=1 y=1 size=3 opacity=100",
                  "REPORT"),
            "EXIT short-circuits the loop so later commands never execute."),
        "16_cf_loop_continue_break": (
            "control_flow",
            block("", "CREATE id=a w=10 h=10", "   ",
                  "CREATE id=b w=10 h=10", "STROKE id=a x=1 y=1 size=1 opacity=100",
                  "\t", "FILTER sort=id order=desc", "REORDER id=b z=3",
                  "QUIT", "REPORT top=2"),
            "Blank-line continue paths alternate with mutation and query branches."),
    }


def build_errors():
    return {
        "17_err_syntax_args": (
            "error_handling",
            block("CREATE id=a w=10", "FOO bar=1", "CREATE id=a w=x h=10",
                  "CREATE id=a w=-1 h=10", "CREATE id=a w=10 h=10 id=b",
                  "STROKE id=a x=1 y=1 size=0 opacity=50",
                  "STROKE id=a x=1 y=1 size=3 opacity=101",
                  "FILTER sort=width", "CREATE id=a w=10 h=10",
                  "STROKE id=a x=0 y=0 size=3 opacity=50", "FILTER id=a", "EXIT"),
            "Malformed tokens, unknown keys, duplicate keys and typed bounds, then recovery."),
        "18_err_domain_recovery": (
            "error_handling",
            block("CREATE id=a w=10 h=10", "CREATE id=a w=10 h=10",
                  "STROKE id=missing x=0 y=0 size=1 opacity=100",
                  "REORDER id=missing z=1", "ERASE id=missing x=0 y=0 size=1",
                  "ROLLBACK steps=1", "FILTER id=a", "REPORT top=5",
                  "CREATE id=b w=1 h=1", "STROKE id=a x=9 y=9 size=3 opacity=100",
                  "ROLLBACK steps=5", "FILTER", "EXIT"),
            "Duplicate, not-found and empty rollback errors followed by valid recovery."),
    }


def build_stress():
    scale = ["CREATE id=layer00 w=128 h=128"]
    for index in range(1, 18):
        scale.append("CREATE id=layer%02d w=%d h=%d" % (
            index, RNG.randint(32, 128), RNG.randint(32, 128)))
    for step in range(575):
        layer = "layer%02d" % RNG.randrange(18)
        x = RNG.randrange(0, 128)
        y = RNG.randrange(0, 128)
        size = RNG.randint(1, 31)
        if step % 11 == 0:
            scale.append("REORDER id=%s z=%d" % (layer, RNG.randrange(0, 20)))
        elif step % 13 == 0:
            scale.append("FILTER min=%d sort=coverage order=desc limit=5" % RNG.randrange(0, 60))
        elif step % 17 == 0:
            scale.append("REPORT top=3")
        elif step % 19 == 0:
            scale.append("ERASE id=%s x=%d y=%d size=%d" % (layer, x, y, size))
        else:
            scale.append("STROKE id=%s x=%d y=%d size=%d opacity=%d" %
                         (layer, x, y, size, RNG.randrange(0, 101)))
    scale.append("ROLLBACK steps=8")
    scale.append("REPORT top=5")
    scale.append("EXIT")

    churn = []
    for cycle in range(48):
        ident = "c%02d" % cycle
        churn.append("CREATE id=%s w=64 h=64" % ident)
        churn.append("STROKE id=%s x=%d y=%d size=%d opacity=%d" %
                     (ident, RNG.randrange(64), RNG.randrange(64),
                      RNG.randint(1, 15), RNG.randrange(0, 101)))
        churn.append("ERASE id=%s x=%d y=%d size=%d" %
                     (ident, RNG.randrange(64), RNG.randrange(64), RNG.randint(1, 9)))
        churn.append("REORDER id=%s z=%d" % (ident, RNG.randrange(0, 64)))
        if cycle % 3 == 0:
            churn.append("ROLLBACK steps=2")
        if cycle % 4 == 0:
            churn.append("FILTER sort=coverage order=desc limit=3")
        if cycle % 5 == 0:
            churn.append("REPORT top=4")
        if cycle % 7 == 0:
            churn.append("FILTER id=%s" % ident)
    churn.append("ROLLBACK steps=64")
    churn.append("REPORT top=10")
    churn.append("EXIT")
    return {
        "19_stress_scale": ("stress", block(*scale),
                            "Six hundred mostly painting commands across eighteen layers."),
        "20_stress_adversarial_churn": ("stress", block(*churn),
                                         "Create/update/erase/reorder/rollback/query churn cycles."),
    }


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = {}
    cases.update(build_regular())
    cases.update(build_edges())
    cases.update(build_control())
    cases.update(build_errors())
    cases.update(build_stress())
    manifest_cases = []
    for case_id, (tag, contents, description) in cases.items():
        (CASES / (case_id + ".in")).write_text(contents, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {"schema_version": "2.0", "task_id": TASK_ID,
                "default_timeout_ms": 2000, "float_tol": None,
                "cases": manifest_cases}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
