"""Deterministic generator for the graphics-editor semantic test suite.

Writes tests/cases/*.in plus tests/manifest.json. Randomness is seeded with
2026 so regenerated inputs are byte-identical across machines.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CASES = []


def add(cid, tag, lines, description):
    """Register one case and flush its input file immediately."""
    path = os.path.join(CASES_DIR, cid + ".in")
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def tag_for(idx):
    """Rotate through a small palette so prefix/tag predicates get exercised."""
    palette = ["alpha", "beta", "gamma", "alpha", "delta", "beta"]
    return palette[idx % len(palette)]


def layer_line(ident, w, h):
    return "LAYER " + ident + " " + str(w) + " " + str(h)


def build_smoke():
    add("01_smoke_basic", "smoke", [
        "# minimal create/show/stats journey",
        layer_line("a1", 8, 6),
        "SHOW a1",
        "STATS",
        "QUERY - -",
        "QUIT",
    ], "Create one layer, inspect it, list all layers and stats, then quit.")

    add("02_smoke_workflow", "smoke", [
        "# full happy path across every command family",
        layer_line("base", 40, 30),
        "ADJUST base bright 20",
        "ADJUST base contrast -15",
        "ANNOTATE base hero 24 circle",
        "CROP base 5 5 20 10",
        "RESIZE base 30 15",
        "ROTATE base 90",
        "FILTER base sharpen",
        "FILTER base blur",
        "SHOW base",
        "QUERY hero b",
        "RANK 2",
        "STATS",
        "UNDO",
        "SHOW base",
        "EOF",
    ], "Exercise every command, then undo the last filter and re-inspect.")


def build_functional():
    add("03_func_layer_show", "functional", [
        layer_line("sky", 12, 9),
        layer_line("ink", 7, 7),
        layer_line("matte_2", 100, 50),
        "SHOW sky",
        "SHOW ink",
        "SHOW matte_2",
        "QUERY - -",
        "STATS",
    ], "Multiple layers with distinct aspect ratios and a SHOW for each.")

    add("04_func_crop_resize", "functional", [
        layer_line("c1", 30, 20),
        "CROP c1 0 0 10 5",
        "SHOW c1",
        "CROP c1 2 1 8 4",
        "SHOW c1",
        "RESIZE c1 16 8",
        "SHOW c1",
        "RESIZE c1 4 4",
        "SHOW c1",
        "QUERY - -",
    ], "Chained crops mutate parent/rev metadata; resize rescales exposure.")

    add("05_func_rotate", "functional", [
        layer_line("r1", 9, 4),
        "ROTATE r1 0",
        "SHOW r1",
        "ROTATE r1 90",
        "SHOW r1",
        "ROTATE r1 180",
        "SHOW r1",
        "ROTATE r1 270",
        "SHOW r1",
        "ROTATE r1 45",
        "ROTATE r1 abc",
        "STATS",
    ], "Quarter-turn sweeps plus two rejected rotation angles.")

    add("06_func_adjust_clamp", "functional", [
        layer_line("adj", 20, 10),
        "ADJUST adj bright 40",
        "SHOW adj",
        "ADJUST adj bright 90",
        "SHOW adj",
        "ADJUST adj bright -100",
        "SHOW adj",
        "ADJUST adj contrast 100",
        "SHOW adj",
        "ADJUST adj contrast -250",
        "ADJUST adj gamma 10",
        "SHOW adj",
    ], "Clamping at both brightness bounds and contrast saturation.")

    add("07_func_annotate_filter", "functional", [
        layer_line("f1", 24, 16),
        "ANNOTATE f1 leaf 18 star",
        "SHOW f1",
        "FILTER f1 sharpen",
        "FILTER f1 blur",
        "FILTER f1 sepia",
        "FILTER f1 invert",
        "FILTER f1 invert",
        "SHOW f1",
        "ANNOTATE f1 ok 0 dot",
        "ANNOTATE f1 ok 120 dot",
        "SHOW f1",
    ], "Metadata annotation plus all four integer filters applied twice.")

    add("08_func_undo", "functional", [
        layer_line("u1", 10, 10),
        "FILTER u1 sepia",
        "SHOW u1",
        "UNDO",
        "SHOW u1",
        "RESIZE u1 5 5",
        "ROTATE u1 90",
        "UNDO",
        "SHOW u1",
        "UNDO",
        "SHOW u1",
        "UNDO",
        "UNDO",
        "SHOW u1",
    ], "Nested undo calls replay snapshots back to the original layer state.")

    add("09_func_query_filters", "functional", [
        layer_line("p_alpha", 6, 4),
        layer_line("p_beta", 9, 2),
        layer_line("q_alpha", 3, 3),
        layer_line("q_beta", 8, 8),
        layer_line("z", 5, 5),
        "ANNOTATE p_alpha a1 11 square",
        "ANNOTATE p_beta b1 12 circle",
        "ANNOTATE q_alpha a1 13 diamond",
        "ANNOTATE q_beta b1 14 line",
        "QUERY - -",
        "QUERY a1 -",
        "QUERY - p_",
        "QUERY a1 p_",
        "QUERY b1 q_",
        "QUERY nope -",
        "QUERY - zz",
    ], "Wildcard, tag and prefix combinations over five layers.")

    add("10_func_rank_ties", "functional", [
        layer_line("t_a", 10, 10),
        layer_line("t_b", 10, 10),
        layer_line("t_c", 10, 10),
        layer_line("t_d", 20, 5),
        "ADJUST t_b contrast 5",
        "ADJUST t_c contrast -5",
        "ADJUST t_d bright -50",
        "RANK 4",
        "RANK 2",
        "RANK 10",
        "RANK -3",
        "STATS",
    ], "Identical scores force pixels/id tie-breaking; k edges included.")

    add("11_func_cross_state", "functional", [
        layer_line("x1", 16, 8),
        "FILTER x1 sharpen",
        "CROP x1 2 2 8 4",
        "CROP x1 1 1 6 2",
        "SHOW x1",
        "FILTER x1 invert",
        "FILTER x1 blur",
        "SHOW x1",
        "UNDO",
        "SHOW x1",
        "UNDO",
        "FILTER x1 sepia",
        "SHOW x1",
        "QUERY - x",
        "STATS",
    ], "Cross-command state: crops change area, filters change exposure, undo restores.")


def build_boundary():
    add("12_edge_empty", "boundary", [
        "",
        "   ",
        "# a comment-only line",
        "\t\t",
        "",
        "# trailing comment then a real command",
        layer_line("e1", 1, 1),
        "   ",
        "# another comment",
    ], "Empty and whitespace-only input with comments and one tiny layer.")

    add("13_edge_thresholds", "boundary", [
        layer_line("min", 1, 1),
        layer_line("max", 4096, 4096),
        "ADJUST min bright -100",
        "ADJUST min bright 100",
        "ADJUST min contrast 100",
        "ADJUST min contrast -100",
        "ANNOTATE min t 1 a",
        "ANNOTATE min t 99 a",
        "ROTATE min 270",
        "SHOW min",
        "SHOW max",
        "LAYER too_big 4097 2",
        "LAYER zero_dim 0 5",
        "LAYER neg_dim -4 5",
        "ANNOTATE min t 100 a",
        "SHOW min",
    ], "Exact inclusive bounds for dims, adjust delta, font size and rotation.")

    add("14_edge_zero_neg_extremes", "boundary", [
        layer_line("neg", 2, 2),
        "ADJUST neg bright -100",
        "SHOW neg",
        "FILTER neg invert",
        "SHOW neg",
        "ADJUST neg contrast -100",
        "FILTER neg sharp",
        "FILTER neg blur",
        "SHOW neg",
        "QUERY - n",
        "STATS",
        layer_line("neg2", 1, 1),
        "ADJUST neg2 bright -100",
        "STATS",
        "RANK 5",
        "SHOW neg2",
    ], "Zero and negative exposures stress signed STATS means and floors.")

    add("15_edge_single_and_ties", "boundary", [
        layer_line("solo", 3, 7),
        "SHOW solo",
        "RANK 1",
        "RANK 0",
        "RANK 100000",
        "QUERY - -",
        "STATS",
        "UNDO",
        "UNDO",
        "SHOW solo",
        "STATS",
        "FILTER solo invert",
        "SHOW solo",
        "STATS",
    ], "A one-layer store with k extremes and empty-history undo.")


def build_control():
    add("16_cf_early_exits", "control_flow", [
        layer_line("cf1", 5, 5),
        "BOGUS command here",
        "SHOW cf1",
        "QUIT",
        layer_line("never", 9, 9),
        "SHOW cf1",
    ], "Unknown verb is skipped with an error, then QUIT stops the stream early.")

    add("17_cf_loop_continue_break", "control_flow", [
        layer_line("l1", 4, 4),
        layer_line("l2", 4, 4),
        layer_line("l3", 4, 4),
        layer_line("l4", 4, 4),
        layer_line("l5", 4, 4),
        "ADJUST l1 bright 30",
        "ADJUST l2 bright -30",
        "FILTER l1 sharpen",
        "FILTER l2 blur",
        "FILTER l3 sepia",
        "FILTER l4 invert",
        "UNDO",
        "QUERY - l",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY - l",
        "RANK 5",
        "STATS",
        "EOF",
    ], "Repeated undo drains the stack, then queries and ranking rescan.")


def build_errors():
    add("18_err_syntax_args", "error_handling", [
        "LAYER",
        "LAYER onlyid",
        "LAYER a b c d",
        "LAYER bad! 5 5",
        "LAYER this_identifier_is_way_too_long 4 4",
        "CROP",
        "CROP x1 1 2",
        "RESIZE nope 5",
        "ROTATE",
        "ADJUST only",
        "ADJUST x bright",
        "ANNOTATE x a 12",
        "FILTER",
        "FILTER x",
        "SHOW",
        "SHOW one two",
        "QUERY onlyone",
        "RANK",
        "RANK abc",
        "UNDO extra",
        "STATS extra",
        "NOPE",
        "SHOW missing",
        "STATS",
    ], "Arity, identifier, integer and unknown-verb validation before any state.")

    add("19_err_domain_recovery", "error_handling", [
        layer_line("rec", 8, 8),
        "LAYER rec 8 8",
        "CROP rec 0 0 20 20",
        "CROP rec -1 0 5 5",
        "CROP rec 1 1 0 4",
        "CROP missing 0 0 3 3",
        "FILTER rec poster",
        "ANNOTATE rec - 12 dot",
        "ADJUST rec bright 500",
        "ROTATE rec 1",
        "SHOW rec",
        "CROP rec 1 1 6 6",
        "ADJUST rec bright 10",
        "FILTER rec blur",
        "ANNOTATE rec good 20 square",
        "SHOW rec",
        "STATS",
        "CROP rec 0 0 6 6",
        "UNDO",
        "SHOW rec",
        "QUERY good r",
        "STATS",
    ], "Every domain error is followed by a valid recovery command.")


def build_stress():
    lines = [layer_line("seed", 32, 32)]
    ids = []
    for i in range(100):
        ident = "s" + str(i // 10) + "_" + str(i % 10)
        lines.append(layer_line(ident, 4 + (i % 17), 3 + (i % 11)))
        ids.append(ident)
        if i % 3 == 0:
            lines.append("ADJUST " + ident + " bright " + str((i % 41) - 20))
        if i % 5 == 0:
            lines.append("FILTER " + ident + " " + ["sharpen", "blur", "sepia", "invert"][i % 4])
        if i % 7 == 0:
            lines.append("ANNOTATE " + ident + " " + tag_for(i) + " " + str(1 + (i % 99)) + " shape" + str(i % 5))
        if i % 11 == 0:
            w = 4 + (i % 17)
            lines.append("CROP " + ident + " 0 0 " + str(w) + " " + str(3 + (i % 11)))
        if i % 13 == 0:
            lines.append("ROTATE " + ident + " " + ["0", "90", "180", "270"][i % 4])
        if i % 9 == 0:
            lines.append("QUERY " + tag_for(i) + " -")
        if i % 19 == 0:
            lines.append("UNDO")
        if i % 23 == 0:
            lines.append("RANK 5")
    for step in range(380):
        ident = RNG.choice(ids)
        op = step % 6
        if op == 0:
            lines.append("ADJUST " + ident + " contrast " + str((step % 61) - 30))
        elif op == 1:
            lines.append("FILTER " + ident + " " + ["invert", "sepia", "blur", "sharpen"][step % 4])
        elif op == 2:
            lines.append("ANNOTATE " + ident + " " + tag_for(step) + " " + str(1 + (step % 99)) + " cell" + str(step % 7))
        elif op == 3:
            lines.append("UNDO")
        elif op == 4:
            lines.append("QUERY " + tag_for(step) + " s")
        else:
            lines.append("SHOW " + ident)
        if step % 10 == 0:
            lines.append("STATS")
    lines.append("QUERY - -")
    lines.append("RANK 20")
    lines.append("STATS")
    lines.append("EOF")
    add("20_stress_scale", "stress", lines,
        "Hundreds of layered transformations, queries and periodic undos.")

    churn = [layer_line("base", 64, 48), "ANNOTATE base core 30 square"]
    live = ["base"]
    for step in range(220):
        ident = live[RNG.randrange(len(live))]
        op = RNG.randrange(10)
        if op == 0 and len(live) < 40:
            fresh = "ch" + str(step)
            w = 2 + (step % 23)
            h = 2 + (step % 13)
            churn.append(layer_line(fresh, w, h))
            live.append(fresh)
        elif op == 1:
            churn.append("ADJUST " + ident + " bright " + str((step % 201) - 100))
        elif op == 2:
            churn.append("ADJUST " + ident + " contrast " + str((step % 121) - 60))
        elif op == 3:
            churn.append("FILTER " + ident + " " + ["sharpen", "blur", "sepia", "invert"][step % 4])
        elif op == 4:
            churn.append("RESIZE " + ident + " " + str(1 + (step % 31)) + " " + str(1 + (step % 19)))
        elif op == 5:
            churn.append("ROTATE " + ident + " " + ["0", "90", "180", "270"][step % 4])
        elif op == 6:
            churn.append("ANNOTATE " + ident + " " + tag_for(step) + " " + str(1 + (step % 99)) + " ch" + str(step % 9))
        elif op == 7:
            churn.append("UNDO")
        elif op == 8:
            churn.append("CROP " + ident + " 0 0 1 1")
        else:
            churn.append("QUERY " + tag_for(step) + " -")
        if step % 17 == 0:
            churn.append("RANK " + str(1 + (step % 9)))
        if step % 29 == 0:
            churn.append("STATS")
    churn.append("QUERY - -")
    churn.append("STATS")
    add("21_stress_adversarial_churn", "stress", churn,
        "Interleaved creation, transforms, annotation, undo and queries.")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p139_graphics_editor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES), "cases")


if __name__ == "__main__":
    main()
