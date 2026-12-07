"""Deterministic case corpus generator for the photo layout engine (seed 7777)."""

import json
import pathlib
import random

ROOT = pathlib.Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777
TIMEOUT_MS = 2000


def case_smoke_basic():
    return [
        "LAYOUT demo 800 600",
        "PLACE demo cover 0 0 800 600",
        "INSPECT demo cover",
        "FIT demo 2",
        "REPORT demo",
        "EXIT",
    ]


def case_smoke_workflow():
    return [
        "LAYOUT trip 1200 900",
        "PLACE trip sky 0 0 1200 300",
        "PLACE trip pier 100 350 500 400",
        "PLACE trip boat 700 400 300 200",
        "STYLE trip pier 5 1",
        "MOVE trip boat 800 500",
        "FIT trip 3",
        "REPORT trip",
        "REMOVE trip boat",
        "ROLLBACK trip",
        "QUIT",
    ]


def case_func_layout_place():
    return [
        "LAYOUT main 1600 1200",
        "PLACE main a 0 0 800 600",
        "PLACE main b 800 0 800 600",
        "PLACE main c 0 600 800 600",
        "PLACE main d 800 600 800 600",
        "FIT main 0",
        "REPORT main",
        "FIT main 2",
        "LAYOUT quad 400 400",
        "PLACE quad q 0 0 400 400",
        "REPORT quad",
        "EXIT",
    ]


def case_func_move_style():
    return [
        "LAYOUT album 1000 700",
        "PLACE album sky 0 0 500 350",
        "PLACE album sun 600 40 200 200",
        "MOVE album sun 700 60",
        "STYLE album sun 6 5",
        "INSPECT album sun",
        "MOVE album sky 0 300",
        "STYLE album sky 2 0",
        "FIT album 2",
        "REPORT album",
        "MOVE album sun 0 0",
        "INSPECT album sun",
        "EXIT",
    ]


def case_func_remove_rollback():
    return [
        "LAYOUT grid 600 600",
        "PLACE grid p1 0 0 200 200",
        "PLACE grid p2 200 0 200 200",
        "PLACE grid p3 400 0 200 200",
        "REMOVE grid p2",
        "FIT grid 3",
        "ROLLBACK grid",
        "INSPECT grid p2",
        "ROLLBACK grid",
        "REMOVE grid p1",
        "FIT grid 1",
        "EXIT",
    ]


def case_func_rollback_chain():
    return [
        "LAYOUT chain 900 900",
        "PLACE chain a 0 0 100 100",
        "PLACE chain b 200 0 100 100",
        "MOVE chain b 300 300",
        "STYLE chain a 10 9",
        "REMOVE chain a",
        "REPORT chain",
        "ROLLBACK chain",
        "REPORT chain",
        "ROLLBACK chain",
        "REPORT chain",
        "ROLLBACK chain",
        "REPORT chain",
        "ROLLBACK chain",
        "REPORT chain",
        "ROLLBACK chain",
        "EXIT",
    ]


def case_func_inspect_frames():
    return [
        "LAYOUT ins 800 600",
        "PLACE ins one 0 0 101 51",
        "INSPECT ins one",
        "PLACE ins two 100 100 1 1",
        "INSPECT ins two",
        "PLACE ins three 799 599 1 1",
        "INSPECT ins three",
        "STYLE ins three 64 99",
        "MOVE ins three 0 0",
        "INSPECT ins three",
        "LAYOUT copy 700 700",
        "PLACE copy one 0 0 101 51",
        "INSPECT copy one",
        "EXIT",
    ]


def case_func_fit_leaderboard():
    return [
        "LAYOUT board 1000 800",
        "PLACE board s 0 0 100 100",
        "PLACE board m 0 0 200 150",
        "PLACE board l 0 0 300 200",
        "PLACE board xl 0 0 400 300",
        "STYLE board s 12 0",
        "FIT board 0",
        "FIT board 1",
        "FIT board 3",
        "FIT board 50",
        "REPORT board",
        "EXIT",
    ]


def case_func_report_stats():
    return [
        "LAYOUT stats 600 500",
        "PLACE stats a 0 0 100 100",
        "PLACE stats b 100 0 200 50",
        "PLACE stats c 0 100 10 10",
        "PLACE stats d 200 100 200 150",
        "REPORT stats",
        "STYLE stats c 9 2",
        "REPORT stats",
        "REMOVE stats a",
        "REPORT stats",
        "REMOVE stats b",
        "REPORT stats",
        "FIT stats 3",
        "EXIT",
    ]


def case_func_multi_layout():
    return [
        "LAYOUT alpha 500 400",
        "LAYOUT beta 300 300",
        "LAYOUT gamma 900 600",
        "PLACE alpha shared 0 0 100 100",
        "PLACE beta shared 100 100 50 50",
        "PLACE gamma shared 0 0 900 600",
        "PLACE alpha only 100 100 200 200",
        "STYLE beta shared 3 1",
        "REMOVE alpha only",
        "ROLLBACK beta",
        "ROLLBACK alpha",
        "FIT alpha 2",
        "FIT beta 1",
        "FIT gamma 1",
        "REPORT alpha",
        "REPORT beta",
        "REPORT gamma",
        "EXIT",
    ]


def case_edge_empty():
    return [
        "",
        "   ",
        "LAYOUT empty 200 100",
        "FIT empty 0",
        "FIT empty 3",
        "REPORT empty",
        "INSPECT empty ghost",
        "ROLLBACK empty",
        "MOVE empty ghost 1 1",
        "STYLE empty ghost 1 1",
        "REMOVE empty ghost",
        "",
    ]


def case_edge_thresholds():
    return [
        "LAYOUT edge 8 8",
        "PLACE edge full 0 0 8 8",
        "FIT edge 1",
        "PLACE edge over 0 0 9 8",
        "PLACE edge tall 0 0 8 9",
        "MOVE edge full 1 0",
        "MOVE edge full 0 1",
        "PLACE edge px 7 7 1 1",
        "STYLE edge px 64 99",
        "INSPECT edge px",
        "STYLE edge px 65 99",
        "STYLE edge px 64 100",
        "FIT edge 0",
        "FIT edge 50",
        "LAYOUT dot 1 1",
        "PLACE dot one 0 0 1 1",
        "REPORT dot",
        "LAYOUT wide 8192 8192",
        "PLACE wide mega 0 0 8192 8192",
        "REPORT wide",
        "EXIT",
    ]


def case_edge_zero_neg_extremes():
    return [
        "LAYOUT z 1 1",
        "PLACE z p0 0 0 1 1",
        "PLACE z pneg -1 0 1 1",
        "PLACE z pzero 0 0 0 1",
        "PLACE z pzero2 0 0 1 0",
        "PLACE z pf -0 -0 1 1",
        "PLACE z pbig 0 0 8192 8192",
        "PLACE z padd +1 0 1 1",
        "PLACE z pfloat 0.5 0 1 1",
        "PLACE z phex 0 0x1 1 1",
        "PLACE z plong 1234567890 0 1 1",
        "PLACE z pminus 0 -1 1 1",
        "INSPECT z pf",
        "LAYOUT huge 8192 8192",
        "PLACE huge m 0 0 8192 8192",
        "INSPECT huge m",
        "REPORT huge",
        "EXIT",
    ]


def case_edge_single_and_ties():
    return [
        "LAYOUT tie 400 400",
        "PLACE tie alpha 0 0 10 10",
        "FIT tie 1",
        "REPORT tie",
        "PLACE tie bravo 100 0 10 10",
        "PLACE tie charlie 200 0 20 5",
        "PLACE tie delta 300 0 5 20",
        "STYLE tie delta 4 3",
        "FIT tie 4",
        "REPORT tie",
        "STYLE tie bravo 4 1",
        "FIT tie 2",
        "MOVE tie charlie 0 100",
        "FIT tie 4",
        "EXIT",
    ]


def case_cf_early_exits():
    return [
        "LAYOUT early 640 480",
        "PLACE early a 0 0 10 10",
        "EXIT",
        "PLACE early b 0 0 10 10",
        "REPORT early",
        "ROLLBACK early",
    ]


def case_cf_loop_continue_break():
    return [
        "LAYOUT loop 800 600",
        "PLACE loop f0 0 0 100 100",
        "PLACE loop f0 0 0 100 100",
        "PLACE loop f1 100 0 100 100",
        "MOVE loop nope 0 0",
        "MOVE loop f1 200 0",
        "STYLE loop f1 4 2",
        "STYLE loop f1 200 2",
        "REMOVE loop f0",
        "REMOVE loop f0",
        "ROLLBACK loop",
        "REPORT loop",
        "LaYoUt loop 100 200 300",
        "place loop f9 0 0 10 10",
        "	fIt loop 9	",
        "  ",
        "QUIT now",
        "REPORT loop",
    ]


def case_err_syntax_args():
    return [
        "BOGUS",
        "bogus a b",
        "LAYOUT",
        "LAYOUT x",
        "LAYOUT x 1 1 1",
        "LAYOUT bad-id 100 100",
        "LAYOUT toolongidentifier123 100 100",
        "PLACE",
        "PLACE l a 1 2 3",
        "PLACE l a 1 2 3 4 5",
        "MOVE l a 1",
        "STYLE l a 1",
        "REMOVE l",
        "ROLLBACK",
        "INSPECT l",
        "FIT l",
        "REPORT",
        "LAYOUT ok 100 100",
        "PLACE ok p 1 2 3 4",
        "EXIT",
    ]


def case_err_domain_recovery():
    return [
        "PLACE ghost a 0 0 10 10",
        "REPORT ghost",
        "LAYOUT rec 300 200",
        "PLACE rec p 0 0 300 200",
        "PLACE rec p 0 0 10 10",
        "PLACE rec q 299 199 10 10",
        "PLACE rec r 0 0 100 100",
        "STYLE rec r 1 0",
        "STYLE rec r 1 99",
        "INSPECT rec zz",
        "LAYOUT rec 400 400",
        "REMOVE rec p",
        "ROLLBACK rec",
        "REMOVE rec p",
        "REMOVE rec p",
        "REPORT rec",
        "LAYOUT fresh 8 8",
        "PLACE fresh s1 0 0 8 8",
        "ROLLBACK fresh",
        "ROLLBACK fresh",
        "FIT fresh 0",
        "REPORT fresh",
        "EXIT",
    ]


def case_stress_scale():
    rng = random.Random(SEED)
    lines = ["LAYOUT big 1600 1200", "LAYOUT alt 800 600"]
    for i in range(600):
        pick = rng.randrange(0, 100)
        photo = "p%02d" % rng.randrange(0, 40)
        x = rng.randrange(0, 1100)
        y = rng.randrange(0, 700)
        w = rng.randrange(1, 491)
        h = rng.randrange(1, 491)
        if pick < 38:
            lines.append("PLACE big %s %d %d %d %d" % (photo, x, y, w, h))
        elif pick < 58:
            lines.append("MOVE big %s %d %d" % (photo, x, y))
        elif pick < 72:
            lines.append("STYLE big %s %d %d" % (photo, rng.randrange(0, 20), rng.randrange(0, 100)))
        elif pick < 82:
            lines.append("REMOVE big %s" % photo)
        elif pick < 90:
            lines.append("ROLLBACK big")
        elif pick < 96:
            lines.append("FIT big %d" % rng.randrange(0, 6))
        else:
            lines.append("REPORT big")
    lines.append("FIT big 5")
    lines.append("REPORT big")
    lines.append("FIT alt 0")
    lines.append("REPORT alt")
    lines.append("EXIT")
    return lines


def case_stress_adversarial_churn():
    rng = random.Random(SEED + 41)
    lines = ["LAYOUT churn 1024 768"]
    for cycle in range(48):
        photo = "c%02d" % (cycle % 12)
        phase = cycle % 5
        if phase == 0:
            lines.append("PLACE churn %s %d %d %d %d" % (
                photo, rng.randrange(0, 600), rng.randrange(0, 500),
                rng.randrange(1, 300), rng.randrange(1, 250)))
        elif phase == 1:
            lines.append("MOVE churn %s %d %d" % (
                photo, rng.randrange(0, 700), rng.randrange(0, 600)))
        elif phase == 2:
            lines.append("STYLE churn %s %d %d" % (
                photo, rng.randrange(0, 12), rng.randrange(0, 12)))
        elif phase == 3:
            lines.append("REMOVE churn %s" % photo)
        else:
            lines.append("ROLLBACK churn")
            lines.append("ROLLBACK churn")
        if cycle % 3 == 0:
            lines.append("FIT churn 3")
        if cycle % 4 == 0:
            lines.append("REPORT churn")
    lines.append("ROLLBACK churn")
    lines.append("FIT churn 0")
    lines.append("REPORT churn")
    lines.append("EXIT")
    return lines


BUILDERS = [
    ("01_smoke_basic", "smoke", "Define a canvas, place a full-bleed cover and report it.", case_smoke_basic),
    ("02_smoke_workflow", "smoke", "Multi-frame workflow with styling, movement, removal and rollback.", case_smoke_workflow),
    ("03_func_layout_place", "functional", "Layout creation and four-quadrant placement coverage.", case_func_layout_place),
    ("04_func_move_style", "functional", "Repositioning and border restyling keep geometry consistent.", case_func_move_style),
    ("05_func_remove_rollback", "functional", "Removal followed by undo restores the deleted frame.", case_func_remove_rollback),
    ("06_func_rollback_chain", "functional", "Five-deep rollback chain across every mutation kind.", case_func_rollback_chain),
    ("07_func_inspect_frames", "functional", "Frame records, floored centres and single-pixel placements.", case_func_inspect_frames),
    ("08_func_fit_leaderboard", "functional", "Top-K leaderboard with k equal to zero, one, three and fifty.", case_func_fit_leaderboard),
    ("09_func_report_stats", "functional", "Mean, median and outlier rollups after style and removal edits.", case_func_report_stats),
    ("10_func_multi_layout", "functional", "Three layouts share photo ids while journals stay isolated.", case_func_multi_layout),
    ("11_edge_empty", "boundary", "Empty composition, blank lines and EOF termination.", case_edge_empty),
    ("12_edge_thresholds", "boundary", "Exact fits, one-pixel overshoots and range ceilings.", case_edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative, decorated and extreme numeric inputs.", case_edge_zero_neg_extremes),
    ("14_edge_single_and_ties", "boundary", "Equal-area tie breaking across border and depth keys.", case_edge_single_and_ties),
    ("15_cf_early_exits", "control_flow", "EXIT short-circuits the remaining input lines.", case_cf_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "Interleaved failures and successes keep the loop alive.", case_cf_loop_continue_break),
    ("17_err_syntax_args", "error_handling", "Every arity and token defect class, then a valid recovery.", case_err_syntax_args),
    ("18_err_domain_recovery", "error_handling", "Missing, duplicate, bounds and depth errors followed by recovery.", case_err_domain_recovery),
    ("19_stress_scale", "stress", "Six hundred deterministic placement and edit commands.", case_stress_scale),
    ("20_stress_adversarial_churn", "stress", "Interleaved churn cycles with double rollbacks and reports.", case_stress_adversarial_churn),
]


def main():
    """Write every input case and the manifest that indexes them."""
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for ident, tag, description, builder in BUILDERS:
        lines = builder()
        text = "\n".join(lines)
        if not text.endswith("\n"):
            text += "\n"
        (CASES / (ident + ".in")).write_text(text, encoding="utf-8")
        entries.append({
            "id": ident,
            "tag": tag,
            "in_file": "cases/" + ident + ".in",
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0,
            "timeout_ms": TIMEOUT_MS,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p341_photo_layout_designer",
        "default_timeout_ms": TIMEOUT_MS,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
