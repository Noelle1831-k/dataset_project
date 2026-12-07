#!/usr/bin/env python3
"""Deterministic DesignBoard case generator (seed 7777, 20 cases)."""

import json
import os
import random

SEED = 7777
BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
KINDS = ["rect", "ellipse", "text", "icon", "image"]
STYLES = ["solid", "outline", "dashed"]


def define(eid, kind, x, y, w, h, style=None, note=None):
    text = f"DEFINE id={eid} kind={kind} x={x} y={y} w={w} h={h}"
    if style:
        text += f" style={style}"
    if note:
        text += f" note={note}"
    return text


def update(eid, **fields):
    parts = ["UPDATE", f"id={eid}"]
    for key in ("dx", "dy", "scale", "style", "note"):
        if key in fields:
            parts.append(f"{key}={fields[key]}")
    return " ".join(parts)


def link(source, target, label=None):
    text = f"LINK from={source} to={target}"
    if label:
        text += f" label={label}"
    return text


def filt(**fields):
    parts = ["FILTER"]
    for key in ("kind", "style", "minw", "maxw", "zone", "sort", "order", "top"):
        if key in fields:
            parts.append(f"{key}={fields[key]}")
    return " ".join(parts)


def inspect(eid):
    return f"INSPECT id={eid}"


def define_board(prefix, count, rnd, with_notes=False):
    lines = []
    for index in range(count):
        eid = f"{prefix}{index:02d}"
        kind = KINDS[index % len(KINDS)]
        x = (index * 61 + 7) % 800
        y = (index * 43 + 11) % 800
        w = min(20 + (index * 13) % 160, 1000 - x)
        h = min(20 + (index * 17) % 120, 1000 - y)
        style = STYLES[index % len(STYLES)]
        note = f"n{index}" if with_notes and index % 2 == 0 else None
        lines.append(define(eid, kind, x, y, w, h, style, note))
        if rnd.random() < 0.2:
            lines.append(update(eid, dx=rnd.randint(-20, 20), dy=rnd.randint(-20, 20)))
    return lines


def case_smoke_basic():
    return [
        "",
        define("hero", "rect", 40, 60, 220, 140, "solid", "headline"),
        "",
        define("badge", "icon", 700, 80, 60, 60),
        inspect("hero"),
        "report",
        "EXIT",
    ]


def case_smoke_workflow():
    return [
        define("frame", "rect", 10, 10, 320, 200, "outline"),
        define("title", "text", 30, 30, 180, 40, "solid", "draft"),
        define("pic", "image", 420, 260, 240, 180, "dashed"),
        update("title", scale=15000, dy=8),
        link("frame", "title", "group"),
        link("frame", "pic", "ref"),
        filt(sort="area", order="desc"),
        "REPORT",
        update("pic", note="final"),
        "ROLLBACK n=1",
        inspect("pic"),
        "QUIT",
    ]


def case_define_update():
    lines = [
        define("k_rect", "rect", 0, 0, 100, 100),
        define("k_ell", "ellipse", 120, 40, 260, 180, "outline"),
        define("k_txt", "text", 400, 40, 160, 40, "dashed", "caption"),
        define("k_icon", "icon", 600, 40, 48, 48),
        define("k_img", "image", 700, 120, 300, 220, "solid", "photo1"),
        update("k_ell", dx=2000, dy=-2000, scale=100),
        update("k_rect", scale=40000),
        update("k_txt", style="solid", note="renamed"),
        update("k_img", dx=-120, dy=60),
        inspect("k_ell"),
        filt(sort="x", order="desc", top=2),
        "REPORT",
    ]
    return lines


def case_link_inspect():
    return [
        define("a1", "rect", 20, 20, 120, 80),
        define("b2", "ellipse", 200, 20, 120, 80),
        define("c3", "text", 380, 20, 120, 80),
        link("a1", "b2", "flow"),
        link("a1", "c3", "ref"),
        link("a1", "b2", "ref"),
        link("b2", "c3"),
        link("a1", "a1", "flow"),
        link("a1", "b2", "flow"),
        link("a1", "zz", "flow"),
        inspect("a1"),
        inspect("b2"),
        "REPORT",
    ]


def case_filter_sort():
    lines = define_board("f", 8, random.Random(SEED))
    lines += [
        filt(kind="rect"),
        filt(style="dashed", sort="w", order="desc"),
        filt(minw=60, maxw=140, sort="area"),
        filt(sort="id", order="desc"),
        filt(sort="y", order="asc", top=3),
        filt(sort="x", order="desc", top=2),
        filt(kind="text", style="solid"),
    ]
    return lines


def case_filter_topk():
    lines = define_board("t", 6, random.Random(SEED + 1))
    lines += [
        filt(sort="w", order="desc", top=1),
        filt(sort="w", order="desc", top=3),
        filt(top=0),
        filt(top=99),
        filt(minw=200),
        filt(top=2, kind="icon"),
        filt(order="desc", sort="area", top=4),
    ]
    return lines


def case_rollback_chain():
    return [
        define("r1", "rect", 10, 10, 100, 100),
        define("r2", "ellipse", 150, 10, 100, 100),
        define("r3", "text", 300, 10, 100, 100),
        link("r1", "r2", "flow"),
        update("r2", scale=20000),
        "REPORT",
        "ROLLBACK n=1",
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
        inspect("r1"),
        define("r4", "icon", 500, 10, 32, 32),
        update("r4", dy=40),
        "ROLLBACK n=5",
        "REPORT",
        "ROLLBACK n=1",
        "REPORT",
    ]


def case_cross_command():
    lines = define_board("x", 7, random.Random(SEED + 2), with_notes=True)
    extra = [
        update("x01", dx=40, scale=12500),
        link("x00", "x01", "flow"),
        link("x01", "x02", "group"),
        filt(zone="0,0,600,600", sort="area", order="desc"),
        inspect("x01"),
        "REPORT",
        "ROLLBACK n=3",
        inspect("x01"),
        filt(sort="id"),
        "REPORT",
    ]
    return lines[:9] + extra + lines[9:]


def case_metrics_histogram():
    widths = [10, 20, 30, 40, 50, 60, 70, 80, 900]
    lines = []
    for index, width in enumerate(widths):
        x = min(index * 100, 1000 - width)
        lines.append(define(f"m{index:02d}", KINDS[index % 5], x, 10 + index * 90,
                            width, 40, STYLES[index % 3]))
    lines += [
        "REPORT",
        update("m08", scale=100),
        "REPORT",
        filt(minw=40, maxw=80, sort="w"),
        "ROLLBACK n=2",
        "REPORT",
    ]
    return lines


def case_zone_scan():
    return [
        define("z_in", "rect", 100, 100, 200, 200),
        define("z_edge", "rect", 300, 300, 100, 100),
        define("z_out", "rect", 0, 0, 80, 80),
        define("z_big", "rect", 50, 50, 400, 400),
        filt(zone="100,100,400,400"),
        filt(zone="300,300,400,400"),
        filt(zone="0,0,1000,1000", sort="area", order="desc"),
        filt(zone="999,999,1000,1000"),
        filt(zone="0,0,0,0"),
        filt(zone="50,50,500,500", kind="rect", sort="x"),
    ]


def case_edge_empty():
    return [
        "",
        "REPORT",
        filt(),
        "ROLLBACK n=1",
        inspect("ghost"),
        "FILTER top=0",
        "REPORT",
        "",
    ]


def case_thresholds():
    return [
        define("t_min", "rect", 0, 0, 1, 1),
        define("t_max", "rect", 0, 0, 1000, 1000),
        define("t_sc", "rect", 100, 100, 100, 60),
        update("t_min", scale=100),
        update("t_sc", scale=40000),
        update("t_sc", scale=100),
        update("t_sc", scale=9999),
        update("t_sc", scale=10000),
        filt(minw=1, maxw=1),
        filt(minw=1000, maxw=1000),
        filt(minw=100, maxw=99),
        filt(top=1, sort="w", order="desc"),
        filt(top=2, sort="w", order="desc"),
        filt(zone="0,0,1,1"),
        "REPORT",
    ]


def case_extremes():
    return [
        define("e_origin", "rect", 0, 0, 1, 1),
        define("e_corner", "icon", 999, 999, 1, 1),
        define("e_full", "image", 0, 0, 1000, 1000),
        define("e_neg", "rect", 1, 1, 10, 10),
        update("e_neg", dx=-2000, dy=-2000),
        update("e_neg", scale=100),
        update("e_origin", dx=2000, dy=2000),
        define("e_flood", "rect", 2, 2, 999, 999),
        define("e_bad", "rect", 2, 2, 999, 999),
        filt(minw=0, maxw=1000, sort="area", order="desc", top=3),
        "REPORT",
        "ROLLBACK n=1",
        "REPORT",
    ]


def case_single_ties():
    lines = [define("tie_a", "rect", 10, 10, 80, 80)]
    lines += [define(f"tie_{chr(98 + index)}", "rect", 10 + index * 10, 10, 80, 80)
              for index in range(4)]
    lines += [
        filt(sort="w"),
        filt(sort="w", order="desc"),
        filt(sort="x"),
        filt(sort="x", order="desc"),
        filt(sort="area", order="desc", top=3),
        filt(sort="y", order="desc"),
        "REPORT",
    ]
    return lines


def case_early_exits():
    return [
        "",
        define("g1", "rect", 5, 5, 50, 50),
        define("g2", "rect", 100, 5, 50, 50),
        link("g1", "g2"),
        "EXIT",
        define("never", "rect", 1, 1, 1, 1),
        "REPORT",
    ]


def case_loop_guards():
    bad_ids = ["ok_1", "ok_2", "bad id", "*star*", "ok_3", ""]
    lines = []
    for token in bad_ids:
        if token:
            lines.append(f"DEFINE id={token} kind=rect w=10 h=10")
        else:
            lines.append("DEFINE id= kind=rect")
    lines += [
        update("ok_1", note="a" * 41),
        update("ok_1", note="short_note"),
        "   ",
        define("ok_4", "text", 20, 20, 90, 30, "outline", "x"),
        filt(sort="id", order="asc", top=2),
        "EXIT",
    ]
    return lines


def case_err_syntax():
    return [
        "DEFINE",
        "DEFINE id=",
        "DEFINE id=a kind",
        "DEFINE id=a kind=rect x=abc",
        "DEFINE id=a kind=blob",
        "DEFINE id=a id=b kind=rect",
        "UPDATE id=a",
        "UPDATE id=a dx=1.5",
        "LINK from=a",
        "LINK from=a to=b label=dag",
        "FILTER sort=bogus",
        "FILTER minw=10 maxw=3",
        "FILTER zone=1,2,3",
        "FILTER extra=1",
        "REPORT trailing=1",
        "INSPECT",
        "ROLLBACK n=0",
        "ROLLBACK n=abc",
        "123",
        "DEFINE id=a kind=rect w=2000",
        "DEFINE id=a kind=rect x=-1",
        "DEFINE id=a kind=rect x=950 w=100",
        "UPDATE id=a dx=99999",
        "DEFINE id=a kind=rect note=" + "z" * 41,
        define("good", "rect", 10, 10, 100, 100),
        "REPORT",
    ]


def case_err_domain_recovery():
    return [
        define("d1", "rect", 10, 10, 100, 100),
        define("d1", "ellipse", 10, 10, 100, 100),
        inspect("missing"),
        link("d1", "missing"),
        link("d1", "d1"),
        "ROLLBACK n=1",
        "ROLLBACK n=1",
        define("d2", "icon", 900, 900, 20, 20),
        update("d2", scale=40000),
        update("d2", dx=-2000, dy=-2000),
        link("d1", "d2", "flow"),
        link("d1", "d2", "flow"),
        "REPORT",
        inspect("d2"),
        "ROLLBACK n=2",
        "REPORT",
        define("d1", "rect", 5, 5, 10, 10),
        define("d3", "image", 0, 0, 1000, 1000),
        filt(sort="area", order="desc", top=1),
        "ROLLBACK n=1",
    ]


def case_stress_scale(rnd):
    lines = []
    for index in range(400):
        eid = f"s{index:03d}"
        kind = KINDS[index % 5]
        x = (index * 37) % 880
        y = (index * 53) % 880
        w = min(20 + (index * 7) % 95, 1000 - x)
        h = min(15 + (index * 11) % 75, 1000 - y)
        lines.append(define(eid, kind, x, y, w, h, STYLES[index % 3]))
        if index % 9 == 0:
            lines.append(update(eid, dx=5, dy=-3))
        if index % 15 == 0 and index > 0:
            lines.append(link(f"s{index - 1:03d}", eid, "flow"))
        if index % 12 == 0:
            lines.append(filt(kind=kind, sort="w", order="desc", top=3))
        if index % 25 == 0:
            lines.append("REPORT")
        if index % 40 == 0 and index > 0:
            lines.append("ROLLBACK n=2")
        if index % 31 == 0:
            lines.append(inspect(eid))
    lines.append(filt(sort="area", order="desc", top=6))
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_stress_churn(rnd):
    lines = []
    live = []
    for index in range(280):
        slot = index % 9
        if slot in (0, 1) or not live:
            eid = f"c{index:03d}"
            x = (index * 29) % 900
            y = (index * 47) % 900
            w = min(25 + index % 130, 1000 - x)
            h = min(25 + index % 95, 1000 - y)
            lines.append(define(eid, KINDS[index % 5], x, y, w, h, STYLES[index % 3]))
            live.append(eid)
        elif slot == 2:
            eid = live[index % len(live)]
            lines.append(update(eid, dx=rnd.randint(-40, 40),
                                scale=rnd.choice([8000, 10000, 12500, 15000])))
        elif slot == 3:
            a = live[index % len(live)]
            b = live[(index + 5) % len(live)]
            lines.append(link(a, b, "ref"))
        elif slot == 4:
            lines.append(filt(sort="area", order="desc", top=5))
        elif slot == 5:
            lines.append("REPORT")
        elif slot == 6:
            lines.append(inspect(live[index % len(live)]))
        elif slot == 7:
            lines.append(f"ROLLBACK n={1 + index % 2}")
        else:
            lines.append(filt(kind=KINDS[index % 5], sort="w", order="desc", top=2))
        if index % 29 == 0:
            eid = live[index % len(live)]
            lines.append(link(eid, eid, "flow"))
    lines.append("REPORT")
    return lines


def build_cases():
    rnd = random.Random(SEED)
    return [
        ("01_smoke_basic", "smoke", "Two elements, inspect and lowercase report.",
         case_smoke_basic()),
        ("02_smoke_workflow", "smoke", "Create, update, link, query, rollback, quit.",
         case_smoke_workflow()),
        ("03_func_define_update", "functional", "All kinds plus clamped move and resize.",
         case_define_update()),
        ("04_func_link_inspect", "functional", "Edge labels, duplicate and self link guards.",
         case_link_inspect()),
        ("05_func_filter_sort", "functional", "Predicate combinations and multi-key order.",
         case_filter_sort()),
        ("06_func_filter_topk", "functional", "Top-K boundaries and oversized requests.",
         case_filter_topk()),
        ("07_func_rollback_chain", "functional", "Chained rollback restoring canvas snapshots.",
         case_rollback_chain()),
        ("08_func_cross_command", "functional", "State shared across every command family.",
         case_cross_command()),
        ("09_func_metrics_histogram", "functional", "Mean, median, p90 and histogram rollup.",
         case_metrics_histogram()),
        ("10_func_zone_scan", "functional", "Zone containment inclusive on both borders.",
         case_zone_scan()),
        ("11_edge_empty", "boundary", "Empty canvas report, filter and rollback.",
         case_edge_empty()),
        ("12_edge_thresholds", "boundary", "Exact scale, width and top thresholds.",
         case_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", "Zero origin, neg deltas and max sizes.",
         case_extremes()),
        ("14_edge_single_and_ties", "boundary", "Equal keys resolved by ascending id.",
         case_single_ties()),
        ("15_cf_early_exits", "control_flow", "EXIT stops the loop before later commands.",
         case_early_exits()),
        ("16_cf_loop_continue_break", "control_flow", "Validator loops reject then continue.",
         case_loop_guards()),
        ("17_err_syntax_args", "error_handling", "Syntax, type and argument rejections.",
         case_err_syntax()),
        ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.",
         case_err_domain_recovery()),
        ("19_stress_scale", "stress", "520+ deterministic commands over 240 elements.",
         case_stress_scale(rnd)),
        ("20_stress_adversarial_churn", "stress", "Interleaved mutate/undo/query churn cycles.",
         case_stress_churn(rnd)),
    ]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    for name in os.listdir(CASES_DIR):
        if name.endswith(".in") or name.endswith(".out"):
            os.remove(os.path.join(CASES_DIR, name))
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p215_designboard",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, lines in cases:
        in_file = f"cases/{case_id}.in"
        out_file = f"cases/{case_id}.out"
        with open(os.path.join(BASE, in_file), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
