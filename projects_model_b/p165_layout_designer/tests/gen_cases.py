#!/usr/bin/env python3
"""Generate deterministic layout CLI cases and the test manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)


def register(eid, kind, x, y, w, h, layer):
    return f"REGISTER id={eid} kind={kind} x={x} y={y} w={w} h={h} layer={layer}"


def aligned(eid, axis, mode, target="all"):
    return f"ALIGN target={target} axis={axis} mode={mode}"


def filter_line(kind="all", sort="id", top=None, **bounds):
    parts = [f"kind={kind}"]
    for key, value in bounds.items():
        parts.append(f"{key}={value}")
    parts.append(f"sort={sort}")
    if top is not None:
        parts.append(f"top={top}")
    return "FILTER " + " ".join(parts)


def build_cases():
    """Return [(id, tag, description, text)] in fixed order."""
    cases = []
    cases.append((
        "01_smoke_basic", "smoke", "Register, filter, inspect, and summarize a tiny layout.",
        "\n".join([
            register("title", "text", 20, 20, 400, 60, 5),
            register("hero", "image", 20, 100, 500, 300, 1),
            register("note", "box", 540, 100, 200, 150, 3),
            filter_line(kind="all", sort="layer"),
            "REPORT id=hero",
            "REPORT scope=all",
            "EXIT",
            "",
        ]),
    ))
    cases.append((
        "02_smoke_workflow", "smoke", "Mutate, align, remove, and roll back a layout.",
        "\n".join([
            register("a", "box", 10, 10, 100, 80, 2),
            register("b", "text", 200, 40, 120, 40, 4),
            "UPDATE id=a x=30 layer=7",
            "ALIGN target=all axis=left mode=min",
            "REMOVE id=b",
            "ROLLBACK steps=1",
            filter_line(kind="all"),
            "REPORT scope=all",
            "",
        ]),
    ))
    cases.append((
        "03_func_registry", "functional", "Exercise REGISTER, UPDATE, REMOVE, and lookup errors.",
        "\n".join([
            register("r1", "box", 0, 0, 10, 20, 0),
            register("r2", "text", 50, 50, 100, 30, 9),
            "UPDATE id=r2 kind=image x=60 y=70 w=200 h=90 layer=2",
            "REPORT id=r1",
            "REPORT id=r2",
            "REMOVE id=r1",
            "REPORT id=r1",
            "FILTER sort=area",
            "",
        ]),
    ))
    cases.append((
        "04_func_update_fields", "functional", "Sparse updates preserve untouched fields.",
        "\n".join([
            register("u", "box", 11, 22, 33, 44, 5),
            "UPDATE id=u x=1",
            "UPDATE id=u y=2",
            "UPDATE id=u w=4",
            "UPDATE id=u h=8",
            "UPDATE id=u kind=text",
            "UPDATE id=u layer=99",
            "REPORT id=u",
            "UPDATE id=u kind=image x=100 y=200 w=30 h=40 layer=0",
            "REPORT id=u",
            "",
        ]),
    ))
    cases.append((
        "05_func_remove", "functional", "Remove survivors and keep aggregate counters coherent.",
        "\n".join([
            register("x", "box", 1, 1, 10, 10, 1),
            register("y", "box", 20, 20, 10, 10, 2),
            register("z", "text", 40, 40, 10, 10, 3),
            "REMOVE id=y",
            "REMOVE id=x",
            "FILTER kind=all sort=id",
            "REPORT scope=all",
            "ROLLBACK steps=1",
            "FILTER kind=all sort=id",
            "",
        ]),
    ))
    cases.append((
        "06_func_align", "functional", "Align every axis and each reduction mode.",
        "\n".join([
            register("a", "box", 0, 5, 40, 20, 0),
            register("b", "box", 80, 50, 20, 30, 1),
            register("c", "text", 30, 90, 30, 10, 2),
            aligned("all", "left", "max"),
            aligned("all", "top", "min"),
            aligned("kind:box", "right", "max"),
            aligned("all", "bottom", "mean"),
            aligned("id:a", "left", "mean"),
            "FILTER sort=x",
            "REPORT scope=all",
            "",
        ]),
    ))
    cases.append((
        "07_func_filter", "functional", "Filter by kind, width, and area with inclusive bounds.",
        "\n".join([
            register("small", "text", 0, 0, 10, 10, 1),
            register("wide", "image", 0, 20, 300, 20, 2),
            register("tall", "box", 0, 60, 20, 300, 3),
            register("mid", "box", 0, 400, 100, 50, 4),
            filter_line(kind="box", minw=20, maxw=100, minarea=2000, maxarea=5000, sort="area"),
            filter_line(kind="image", minw=301, sort=id),
            filter_line(sort="id", top=2),
            "",
        ]),
    ))
    cases.append((
        "08_func_sort_topk", "functional", "Deterministic tie-breaking across all sort keys.",
        "\n".join([
            register("b", "box", 10, 10, 50, 20, 2),
            register("a", "text", 10, 10, 50, 20, 2),
            register("c", "box", 10, 10, 50, 20, 1),
            register("d", "image", 5, 5, 100, 10, 3),
            filter_line(sort="area"),
            filter_line(sort="layer", top=3),
            filter_line(sort="x", top=2),
            filter_line(sort="y"),
            "",
        ]),
    ))
    cases.append((
        "09_func_rollback", "functional", "Rollback chains restore exact historical states.",
        "\n".join([
            register("one", "box", 0, 0, 10, 10, 0),
            register("two", "text", 20, 0, 10, 10, 1),
            "UPDATE id=one w=20",
            "REMOVE id=two",
            "ROLLBACK steps=1",
            filter_line(kind="all"),
            "ROLLBACK steps=2",
            filter_line(kind="all"),
            "ROLLBACK steps=1",
            "REPORT id=one",
            "",
        ]),
    ))
    cases.append((
        "10_func_report", "functional", "Odd/even medians, percentile, bbox, overlaps, and occupancy.",
        "\n".join([
            register("o1", "box", 0, 0, 10, 10, 0),
            register("o2", "box", 5, 5, 20, 20, 0),
            register("o3", "text", 30, 10, 40, 10, 0),
            "REPORT scope=all",
            "REMOVE id=o3",
            "REPORT scope=all",
            "REPORT id=o2",
            "REPORT id=o3",
            "",
        ]),
    ))
    cases.append((
        "11_edge_empty", "boundary", "Empty registry queries, empty align, and impossible rollback.",
        "\n".join([
            "",
            filter_line(kind="all", top=0),
            "REPORT scope=all",
            "ALIGN target=all axis=left mode=mean",
            "ROLLBACK steps=1",
            "REPORT id=ghost",
            filter_line(sort="area"),
            "",
        ]),
    ))
    cases.append((
        "12_edge_thresholds", "boundary", "Exact layer, width, area, and depth boundaries.",
        "\n".join([
            register("lo", "box", 0, 0, 1, 1, 0),
            register("hi", "image", 9999, 9999, 9999, 9999, 99),
            filter_line(minw=1, maxw=1, sort="id"),
            filter_line(minw=9999, sort="id"),
            filter_line(minarea=1, maxarea=1, sort="id"),
            filter_line(maxarea=99980001, sort="id"),
            "ROLLBACK steps=1",
            "ROLLBACK steps=1",
            "ROLLBACK steps=1",
            "",
        ]),
    ))
    cases.append((
        "13_edge_zero_neg_extremes", "boundary", "Zero origin, tiny units, and invalid negative sizes.",
        "\n".join([
            register("zero", "box", 0, 0, 1, 1, 0),
            register("edge", "text", 9998, 9998, 1, 1, 99),
            register("neg", "box", -1, -1, 10, 10, 1),
            register("negw", "box", 1, 1, -10, 10, 1),
            "UPDATE id=zero layer=-1",
            "UPDATE id=edge w=0",
            "FILTER kind=all sort=x",
            "REPORT scope=all",
            "",
        ]),
    ))
    cases.append((
        "14_edge_single_ties", "boundary", "Single-element statistics and all-equal sort ties.",
        "\n".join([
            register("solo", "image", 4, 8, 16, 16, 5),
            "REPORT id=solo",
            "REPORT scope=all",
            aligned("id:solo", "right", "mean"),
            aligned("id:solo", "bottom", "max"),
            "REPORT id=solo",
            filter_line(sort="area", top=0),
            filter_line(sort="id", top=1),
            "",
        ]),
    ))
    cases.append((
        "15_cf_early_exits", "control_flow", "EXIT short-circuits the loop; trailing lines are ignored.",
        "\n".join([
            register("first", "box", 0, 0, 10, 10, 0),
            "FILTER sort=id",
            "EXIT",
            register("ignored", "text", 0, 0, 5, 5, 1),
            "THIS WILL NOT RUN",
            "",
        ]),
    ))
    cases.append((
        "16_cf_guard_recovery", "control_flow", "Guards, continue paths, and alternating outcomes.",
        "\n".join([
            register("g1", "box", 0, 0, 10, 10, 0),
            "",
            "UPDATE id=missing x=4",
            "UPDATE id=g1 x=4",
            "FILTER kind=image",
            "FILTER kind=box sort=x",
            "REGISTER id=g1 kind=text x=0 y=0 w=2 h=2 layer=1",
            "REGISTER id=g2 kind=text x=10 y=10 w=20 h=20 layer=2",
            "ROLLBACK steps=99",
            "ROLLBACK steps=1",
            "REPORT id=g2",
            "",
        ]),
    ))
    cases.append((
        "17_err_syntax_args", "error_handling", "Bad tokens, duplicate keys, types, and selectors recover.",
        "\n".join([
            "NOPE",
            "REGISTER id=a kind=box x=1 y=2 w=3 h=4",
            "REGISTER id=a kind=box x=1 y=2 w=3 h=4 layer=0 layer=1",
            "REGISTER id=a kind=box x=abc y=2 w=3 h=4 layer=0",
            "REGISTER id=a kind=box x=1 y=2 w=3 h=4 layer=0 extra=9",
            "ALIGN target=nope axis=left mode=min",
            "ALIGN target=all axis=diagonal mode=min",
            "FILTER minw=10 maxw=2",
            "FILTER sort=wat",
            "FILTER top=-1",
            register("ok", "image", 5, 5, 50, 40, 3),
            "REPORT id=ok",
            "",
        ]),
    ))
    cases.append((
        "18_err_domain_recovery", "error_handling", "Duplicate ids and missing entities followed by valid recovery.",
        "\n".join([
            register("dup", "box", 0, 0, 10, 10, 1),
            register("dup", "text", 1, 1, 5, 5, 2),
            "UPDATE id=ghost x=1",
            "REMOVE id=ghost",
            "REPORT id=ghost",
            "ROLLBACK steps=2",
            "ROLLBACK steps=1",
            "UPDATE id=dup w=40",
            "FILTER sort=id",
            register("dup2", "text", 20, 20, 10, 10, 2),
            "REPORT scope=all",
            "",
        ]),
    ))
    cases.append((
        "19_err_missing_scope", "error_handling", "Missing report scope and incomplete register recover cleanly.",
        "\n".join([
            "REPORT",
            "REPORT scope=items",
            "REPORT id=",
            "REGISTER id=m1",
            register("m2", "image", 1, 1, 2, 2, 1),
            "REPORT id=m2",
            "FILTER kind=text",
            "",
        ]),
    ))
    cases.append((
        "20_stress_scale", "stress", "Six hundred mixed commands over a shifting element population.",
        "",
    ))
    cases.append((
        "21_stress_churn", "stress", "Repeated create/update/remove/filter/report/rollback cycles.",
        "",
    ))
    return cases


def scale_case():
    """Build 600 deterministic commands with a live-id tracker."""
    lines = []
    alive = []
    for index in range(80):
        eid = f"s{index:03d}"
        kind = ("box", "text", "image")[index % 3]
        w = RNG.randint(5, 180)
        h = RNG.randint(5, 140)
        lines.append(register(eid, kind, RNG.randint(0, 900), RNG.randint(0, 900), w, h, index % 100))
        alive.append(eid)
    for _ in range(140):
        eid = RNG.choice(alive)
        field = RNG.choice(("x", "y", "w", "h", "layer", "kind"))
        value = RNG.choice(("box", "text", "image")) if field == "kind" else RNG.randint(0, 500)
        if field == "w":
            value = RNG.randint(1, 400)
        if field == "h":
            value = RNG.randint(1, 400)
        if field == "layer":
            value = value % 100
        lines.append(f"UPDATE id={eid} {field}={value}")
    for _ in range(100):
        lines.append(filter_line(
            kind=RNG.choice(("all", "box", "text", "image")),
            minw=RNG.randint(0, 100),
            maxw=RNG.randint(101, 500),
            sort=RNG.choice(("id", "x", "y", "area", "layer")),
            top=RNG.randint(0, 20),
        ))
    for _ in range(80):
        if RNG.randint(0, 1):
            lines.append(f"REPORT id={RNG.choice(alive)}")
        else:
            lines.append("REPORT scope=all")
    for _ in range(80):
        lines.append(aligned(
            RNG.choice(alive),
            RNG.choice(("left", "top", "right", "bottom")),
            RNG.choice(("min", "max", "mean")),
            RNG.choice(("all", "kind:box", "kind:text", "kind:image", f"id:{RNG.choice(alive)}")),
        ))
    for index in range(60):
        if len(alive) > 5:
            eid = alive.pop(RNG.randrange(len(alive)))
            lines.append(f"REMOVE id={eid}")
        else:
            lines.append(f"REPORT id={RNG.choice(alive)}")
    for _ in range(40):
        lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
    for index in range(20):
        eid = f"n{index:03d}"
        lines.append(register(eid, "box", RNG.randint(0, 800), RNG.randint(0, 800), 20, 20, 10))
        alive.append(eid)
    return "\n".join(lines) + "\n"


def churn_case():
    """Build 520 commands across 65 create/query/mutate/remove cycles."""
    lines = []
    alive = []
    for cycle in range(65):
        for offset in range(2):
            eid = f"c{cycle:03d}{offset}"
            lines.append(register(
                eid,
                ("box", "text", "image")[(cycle + offset) % 3],
                RNG.randint(0, 850),
                RNG.randint(0, 850),
                RNG.randint(10, 220),
                RNG.randint(10, 180),
                (cycle + offset) % 100,
            ))
            alive.append(eid)
        for offset in range(2):
            eid = alive[-1 - offset]
            lines.append(f"UPDATE id={eid} x={RNG.randint(0, 500)} w={RNG.randint(5, 250)}")
        lines.append(filter_line(kind=RNG.choice(("all", "box", "text", "image")), sort="area", top=4))
        lines.append("REPORT scope=all")
        lines.append(aligned("all", "left", RNG.choice(("min", "mean", "max"))))
        if len(alive) > 4:
            eid = alive.pop(RNG.randrange(len(alive)))
            lines.append(f"REMOVE id={eid}")
            lines.append("ROLLBACK steps=1")
            alive.append(eid)
        else:
            lines.append("REMOVE id=absent")
        lines.append(f"REPORT id={alive[-1]}")
        lines.append(f"FILTER kind=text sort=id top={cycle % 3}")
    return "\n".join(lines) + "\n"


def main():
    """Write case inputs and schema-v2 manifest atomically enough for local use."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    for case_id, _tag, _description, _text in cases:
        if case_id == "20_stress_scale":
            _text = scale_case()
        elif case_id == "21_stress_churn":
            _text = churn_case()
        (CASES / f"{case_id}.in").write_text(_text)
    manifest_cases = []
    for case_id, tag, description, text in cases:
        if case_id == "20_stress_scale":
            text = scale_case()
        elif case_id == "21_stress_churn":
            text = churn_case()
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
        assert text is not None
    manifest = {
        "schema_version": "2.0",
        "task_id": "p165_layout_designer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
