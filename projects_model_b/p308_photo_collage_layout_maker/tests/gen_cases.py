"""Generate deterministic collage protocol cases and the test manifest."""

import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parents[1]
CASE_DIR = Path(__file__).resolve().parent / "cases"
MANIFEST = Path(__file__).resolve().parent / "manifest.json"
RNG = random.Random(SEED)
EFFECTS = ("none", "mono", "warm", "cool", "vignette")


def create_line(tid, name, width, height, capacity):
    return f"CREATE id={tid} name={name} canvas={width}x{height} capacity={capacity}"


def place_line(pid, tid, slot, x, y, width, height):
    return (f"PLACE id={pid} template={tid} slot={slot} "
            f"x={x} y={y} w={width} h={height}")


def make_case(cid, tag, lines, description):
    """Register one case while preserving deterministic input text."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    return {
        "id": cid,
        "tag": tag,
        "text": text,
        "description": description,
    }


def workflow_lines():
    return [
        create_line("t_flow", "Journal", 1200, 900, 6),
        place_line("p_cover", "t_flow", 1, 0, 0, 600, 450),
        place_line("p_note", "t_flow", 2, 600, 0, 300, 300),
        "STYLE id=p_cover border=6 effect=warm",
        "STYLE id=p_note border=2 effect=mono",
        "ADJUST id=p_note w=600 h=300",
        "FILTER template=t_flow sort=width limit=1",
        "REPORT template=t_flow",
        "ROLLBACK steps=1",
        "ADJUST id=p_note w=600 h=300",
        "REPORT template=t_flow",
        "EXIT",
    ]


def functional_cases():
    t3 = [
        create_line("gallery", "Gallery", 800, 600, 3),
        place_line("a", "gallery", 1, 0, 0, 400, 300),
        place_line("b", "gallery", 2, 400, 0, 400, 300),
        place_line("c", "gallery", 3, 0, 300, 800, 300),
        "FILTER template=gallery sort=slot",
        "REPORT template=gallery",
        "EXIT",
    ]
    t4 = [
        create_line("board", "Board", 1000, 700, 4),
        place_line("one", "board", 1, 10, 20, 200, 150),
        "ADJUST id=one x=0 y=0",
        "ADJUST id=one w=500",
        "ADJUST id=one h=350",
        "FILTER template=board",
        "ADJUST id=one x=700 y=400 w=300 h=300",
        "REPORT template=board",
        "EXIT",
    ]
    t5 = [
        create_line("styles", "Styles", 600, 600, 5),
    ]
    for index, effect in enumerate(EFFECTS, 1):
        t5.append(place_line(f"s{index}", "styles", index, (index - 1) * 120, 0, 100, 100))
        t5.append(f"STYLE id=s{index} border={index * 6} effect={effect}")
    t5 += ["FILTER template=styles effect=vignette", "REPORT template=styles", "EXIT"]

    t6 = [
        create_line("ranks", "Ranks", 1000, 800, 6),
        place_line("wide", "ranks", 1, 0, 0, 700, 100),
        place_line("tall", "ranks", 2, 0, 100, 100, 600),
        place_line("big", "ranks", 3, 100, 100, 400, 400),
        place_line("tiny", "ranks", 4, 900, 700, 100, 100),
        "STYLE id=wide border=1 effect=cool",
        "STYLE id=tall border=2 effect=cool",
        "STYLE id=big border=3 effect=mono",
        "FILTER sort=area limit=3",
        "FILTER sort=width limit=2",
        "FILTER sort=height min_area=40000 max_area=250000",
        "FILTER sort=id min_w=100 max_w=100",
        "FILTER sort=slot limit=1",
        "EXIT",
    ]
    t7 = [
        create_line("undo", "Undo", 900, 900, 3),
        place_line("u1", "undo", 1, 0, 0, 300, 300),
        "STYLE id=u1 border=4 effect=mono",
        "ROLLBACK",
        "FILTER id=zeros",
        "ROLLBACK steps=1",
        "REPORT template=undo",
        "EXIT",
    ]
    t8 = [
        create_line("chain", "Chain", 500, 500, 3),
        place_line("x1", "chain", 1, 0, 0, 250, 250),
        place_line("x2", "chain", 2, 250, 0, 250, 250),
        "STYLE id=x1 border=9 effect=warm",
        "ROLLBACK steps=2",
        "REPORT template=chain",
        "ROLLBACK steps=9",
        "REPORT template=chain",
        "FILTER",
        "EXIT",
    ]
    t9 = [
        create_line("stats", "Stats", 1000, 1000, 5),
        place_line("s1", "stats", 1, 0, 0, 100, 100),
        place_line("s2", "stats", 2, 100, 0, 200, 100),
        place_line("s3", "stats", 3, 0, 100, 300, 100),
        place_line("s4", "stats", 4, 0, 200, 400, 100),
        place_line("s5", "stats", 5, 0, 300, 500, 100),
        "STYLE id=s4 border=8 effect=cool",
        "REPORT template=stats",
        "ROLLBACK steps=1",
        "REPORT template=stats",
        "EXIT",
    ]
    t10 = [
        create_line("left", "Left", 400, 400, 2),
        create_line("right", "Right", 400, 400, 2),
        place_line("la", "left", 1, 0, 0, 200, 200),
        place_line("rb", "right", 1, 0, 0, 200, 200),
        "FILTER template=left",
        "FILTER template=right effect=none",
        "ADJUST id=la x=200 y=200",
        "STYLE id=rb border=31 effect=vignette",
        "FILTER min_w=200 max_w=200 sort=width",
        "REPORT template=right",
        "ROLLBACK steps=2",
        "REPORT template=right",
        "EXIT",
    ]
    return [
        make_case("03_func_create_place", "functional", t3, "Template creation and slot placement"),
        make_case("04_func_adjust_frames", "functional", t4, "Partial and cumulative frame adjustments"),
        make_case("05_func_style_effects", "functional", t5, "All symbolic effects and borders"),
        make_case("06_func_filter_sort", "functional", t6, "Every filter predicate and sort mode"),
        make_case("07_func_rollback_single", "functional", t7, "Single-step rollback and empty query"),
        make_case("08_func_rollback_chain", "functional", t8, "Multi-step and overshoot rollback"),
        make_case("09_func_report_metrics", "functional", t9, "Median, percentile, outlier rollups"),
        make_case("10_func_cross_state", "functional", t10, "Cross-template state and recovery"),
    ]


def boundary_cases():
    t11 = [
        "",
        "FILTER",
        "REPORT template=absent",
        create_line("empty", "Empty", 1, 1, 1),
        "REPORT template=empty",
        "ROLLBACK",
        "FILTER template=empty",
        "",
        "EXIT",
    ]
    t12 = [
        create_line("edge", "Edge", 100, 100, 3),
        place_line("e1", "edge", 1, 0, 0, 40, 40),
        place_line("e2", "edge", 2, 60, 60, 40, 40),
        "FILTER min_w=40 max_w=40",
        "FILTER min_area=1600 max_area=1600",
        "STYLE id=e1 border=0 effect=none",
        "STYLE id=e2 border=32 effect=mono",
        "ADJUST id=e2 w=41",
        "ROLLBACK",
        "FILTER sort=area limit=2",
        "REPORT template=edge",
        "EXIT",
    ]
    t13 = [
        create_line("unit", "Unit", 1, 1, 2),
        place_line("dot", "unit", 1, 0, 0, 1, 1),
        "FILTER min_area=1 max_area=1",
        "ADJUST id=dot x=-1",
        "ADJUST id=dot w=2",
        "CREATE id=bad name=Bad canvas=0x1",
        "CREATE id=huge name=Huge canvas=9999999999x2",
        "FILTER min_w=9999999999",
        "REPORT template=unit",
        "EXIT",
    ]
    t14 = [
        create_line("ties", "Ties", 900, 900, 4),
        place_line("b", "ties", 1, 0, 0, 100, 100),
        place_line("a", "ties", 2, 100, 0, 100, 100),
        place_line("d", "ties", 3, 0, 100, 50, 200),
        place_line("c", "ties", 4, 200, 0, 200, 50),
        "FILTER sort=area",
        "FILTER sort=area limit=1",
        "FILTER sort=id limit=2",
        "FILTER sort=slot limit=1",
        "REPORT template=ties",
        "EXIT",
    ]
    return [
        make_case("11_edge_empty", "boundary", t11, "Empty state and blank-line handling"),
        make_case("12_edge_thresholds", "boundary", t12, "Inclusive width, area, border, and slot bounds"),
        make_case("13_edge_zero_neg_extremes", "boundary", t13, "Zero, negative, unit, and overflow extremes"),
        make_case("14_edge_single_and_ties", "boundary", t14, "Single selection and total-order tie breaks"),
    ]


def control_cases():
    t15 = [
        create_line("early", "Early", 300, 300, 2),
        place_line("before", "early", 1, 0, 0, 150, 150),
        "FILTER",
        "FILTER bad_token",
        "EXIT",
        "FILTER template=early",
        "STYLE id=before border=9 effect=mono",
    ]
    t16 = [
        create_line("loop", "Loop", 500, 500, 4),
        "",
        "FILTER limit=0",
        "FILTER min_w=10 max_w=0",
        "FILTER sort=nope",
        "PLACE id=skip template=loop slot=1 x=0 y=0",
        place_line("k1", "loop", 1, 0, 0, 100, 100),
        "STYLE id=k1 border=1 effect=bad",
        "STYLE id=k1 border=1 effect=cool",
        "ADJUST id=k1 x=400",
        "FILTER template=loop",
        "QUIT",
        "REPORT template=loop",
    ]
    return [
        make_case("15_cf_early_exits", "control_flow", t15, "Early EXIT plus short-circuit invalid input"),
        make_case("16_cf_loop_continue_break", "control_flow", t16, "Guards, invalid loops, and QUIT break"),
    ]


def error_cases():
    t17 = [
        "NOPE",
        "CREATE",
        "CREATE id=a name=A canvas=10x10 extra=1",
        "CREATE id=a name=A canvas=10x10 capacity=1",
        "CREATE id=a name=A canvas=10x10",
        "CREATE id=sp name=Space Name canvas=10x10",
        "CREATE id=q name=Q canvas=10x10",
        "CREATE id=q name=Q canvas=10x10",
        "PLACE id=p template=q slot=1 x=0 y=0 w=5 h=five",
        "PLACE id=p template=q slot=1 x=0 y=0 w=5 h=5 junk=1",
        "ROLLBACK steps=0",
        "FILTER min_w=8 max_w=4",
        "FILTER template=q template=r",
        "EXIT extra=1",
        "EXIT",
        "REPORT template=q",
    ]
    t18 = [
        create_line("recover", "Recover", 400, 400, 2),
        "PLACE id=lost template=missing slot=1 x=0 y=0 w=100 h=100",
        "PLACE id=ra template=recover slot=1 x=0 y=0 w=100 h=100",
        "PLACE id=ra template=recover slot=2 x=0 y=0 w=100 h=100",
        "PLACE id=rb template=recover slot=1 x=0 y=0 w=10 h=10",
        "PLACE id=rb template=recover slot=3 x=0 y=0 w=10 h=10",
        "PLACE id=rc template=recover slot=2 x=390 y=0 w=20 h=20",
        "ADJUST id=ghost x=1",
        "STYLE id=ra border=33 effect=mono",
        "ROLLBACK steps=1",
        "PLACE id=rc template=recover slot=2 x=300 y=300 w=100 h=100",
        "STYLE id=rc border=7 effect=mono",
        "REPORT template=recover",
        "FILTER template=recover sort=area limit=1",
        "EXIT",
    ]
    return [
        make_case("17_err_syntax_args", "error_handling", t17, "Syntax, duplicate, type, and argument errors"),
        make_case("18_err_domain_recovery", "error_handling", t18, "Domain failures followed by valid recovery"),
    ]


def make_stress():
    lines = []
    for cycle in range(10):
        width = 800 + cycle * 50
        height = 600 + cycle * 40
        tid = f"t{cycle}"
        lines.append(create_line(tid, f"Grid{cycle}", width, height, 12))
        for slot in range(1, 13):
            w = 80 + RNG.randint(0, 140)
            h = 80 + RNG.randint(0, 120)
            x = (slot - 1) % 4 * 100
            y = (slot - 1) // 4 * 100
            pid = f"p{cycle}_{slot}"
            lines.append(place_line(pid, tid, slot, x, y, w, h))
            lines.append(f"STYLE id={pid} border={RNG.randint(0, 32)} "
                         f"effect={RNG.choice(EFFECTS)}")
        for step in range(3):
            pid = f"p{cycle}_{RNG.randint(1, 12)}"
            lines.append(f"ADJUST id={pid} x={RNG.randint(0, 30)} "
                         f"y={RNG.randint(0, 30)}")
        lines.append(f"FILTER template={tid} sort=area limit=5")
        lines.append(f"FILTER template={tid} effect=mono min_area=10000")
        lines.append(f"REPORT template={tid}")
        if cycle % 2:
            lines.append("ROLLBACK steps=2")
            lines.append(f"REPORT template={tid}")
    for index in range(100):
        mode = RNG.choice(("area", "width", "height", "slot", "id"))
        lines.append(f"FILTER sort={mode} min_area={index * 100} limit=8")
    for index in range(100):
        lines.append(f"REPORT template=t{index % 10}")
    lines.append("EXIT")
    return lines


def make_churn():
    lines = []
    for cycle in range(24):
        tid = f"c{cycle}"
        lines.append(create_line(tid, f"Churn{cycle}", 600, 600, 5))
        for slot in range(1, 6):
            lines.append(place_line(f"{tid}_{slot}", tid, slot,
                                    slot * 40, slot * 30, 120, 100))
        for slot in range(1, 4):
            lines.append(f"STYLE id={tid}_{slot} border={slot * 3} "
                         f"effect={RNG.choice(EFFECTS)}")
        lines.append(f"ADJUST id={tid}_1 x={RNG.randint(0, 200)} w=150 h=120")
        lines.append(f"FILTER template={tid} sort=width limit=2")
        lines.append(f"FILTER sort=area effect=mono limit=3")
        lines.append(f"REPORT template={tid}")
        lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
        lines.append(f"REPORT template={tid}")
        if cycle % 4 == 0:
            lines.append("ROLLBACK steps=100")
    lines.append("EXIT")
    return lines


def build_cases():
    cases = [
        make_case("01_smoke_basic", "smoke", [
            create_line("basic", "Basic", 600, 400, 2),
            place_line("hero", "basic", 1, 0, 0, 300, 300),
            "STYLE id=hero border=4 effect=mono",
            "FILTER template=basic",
            "REPORT template=basic",
            "EXIT",
        ], "Minimal create-place-style-query-report path"),
        make_case("02_smoke_workflow", "smoke", workflow_lines(),
                  "End-to-end layout workflow with undo and redo"),
    ]
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(make_case("19_stress_scale", "stress", make_stress(),
                           "Eight templates with hundreds of operations"))
    cases.append(make_case("20_stress_adversarial_churn", "stress", make_churn(),
                           "Interleaved create/style/filter/rollback churn"))
    return cases


def main():
    """Write all input fixtures and the schema-2.0 manifest."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case in cases:
        in_file = CASE_DIR / f"{case['id']}.in"
        out_file = CASE_DIR / f"{case['id']}.out"
        in_file.write_text(case["text"], encoding="utf-8")
        if out_file.exists():
            out_file.unlink()
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": f"cases/{case['id']}.in",
            "out_file": f"cases/{case['id']}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p308_photo_collage_layout_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases at {CASE_DIR}")


if __name__ == "__main__":
    main()
