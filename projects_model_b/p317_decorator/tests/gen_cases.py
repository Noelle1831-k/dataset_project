"""Deterministic case generator for the Decorator protocol (seed 7777)."""
import json
import os
import random

SEED = 7777
KINDS = ("PATTERN", "BORDER", "FRAME", "ORNAMENT")
HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
rng = random.Random(SEED)
MANIFEST = []


def define(ident, kind, width, height, ink):
    return f"DEFINE {ident} {kind} {width} {height} {ink}"


def frame(name, width, height):
    return f"FRAME {name} {width} {height}"


def apply_(name, motif, x, y, scale):
    return f"APPLY {name} {motif} {x} {y} {scale}"


def customize(name, slot, field, value):
    return f"CUSTOMIZE {name} {slot} {field} {value}"


def rollback(name, steps):
    return f"ROLLBACK {name} {steps}"


def filt(kind, low=None, high=None):
    parts = ["FILTER", kind]
    if low is not None:
        parts.append(str(low))
    if high is not None:
        parts.append(str(high))
    return " ".join(parts)


def report(name, top=None):
    return f"REPORT {name}" + ("" if top is None else f" {top}")


def emit(case_id, tag, description, lines):
    os.makedirs(CASE_DIR, exist_ok=True)
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def case_smoke():
    emit("01_smoke_basic", "smoke", "Define motifs, frame a card and read a report.",
         [define("rose", "ORNAMENT", 8, 8, 120),
          define("stripe", "PATTERN", 40, 4, 220),
          define("edge", "BORDER", 60, 2, 50),
          frame("card", 80, 60),
          apply_("card", "rose", 4, 4, 100),
          apply_("card", "stripe", 10, 20, 150),
          apply_("card", "edge", 0, 58, 100),
          report("card", 2),
          filt("BORDER", 0, 999),
          "EXIT"])
    emit("02_smoke_workflow", "smoke", "Full define/apply/customize/rollback/report lifecycle.",
         [define("trellis", "PATTERN", 20, 20, 400),
          define("rim", "FRAME", 30, 30, 700),
          frame("poster", 120, 90),
          apply_("poster", "rim", 10, 10, 200),
          apply_("poster", "trellis", 40, 30, 100),
          customize("poster", 1, "ink", 250),
          customize("poster", 2, "scale", 300),
          report("poster", 3),
          rollback("poster", 1),
          report("poster"),
          filt("ANY", 200, 800),
          "quit"])


def case_define_frame():
    emit("03_func_define_frame", "functional", "Motif kinds, ink limits, frames and duplicates.",
         [define("tile", "PATTERN", 8, 8, 0),
          define("rail", "BORDER", 60, 3, 999),
          define("window", "FRAME", 40, 40, 500),
          define("flourish", "ORNAMENT", 12, 18, 250),
          frame("tiny", 1, 1),
          frame("giant", 999, 999),
          define("tile", "PATTERN", 8, 8, 1),
          frame("tiny", 2, 2),
          define("bad", "GLYPH", 5, 5, 10),
          define("bad2", "PATTERN", 0, 5, 10),
          define("bad3", "PATTERN", 5, 1000, 10),
          define("rail", "BORDER", 6, 3, 7),
          define("fresh", "PATTERN", 999, 999, 999),
          frame("wide", 999, 1),
          report("giant", 2),
          filt("ANY", 0, 999),
          "EXIT"])


def case_apply_slots():
    emit("04_func_apply_slots", "functional", "Slot monotonicity, exact fit edges and removals.",
         [define("cell", "ORNAMENT", 10, 10, 100),
          frame("board", 50, 50),
          apply_("board", "cell", 0, 0, 100),
          apply_("board", "cell", 40, 40, 100),
          apply_("board", "cell", 20, 20, 100),
          customize("board", 2, "remove", "-"),
          apply_("board", "cell", 0, 40, 100),
          report("board", 4),
          rollback("board", 2),
          apply_("board", "cell", 20, 0, 150),
          apply_("board", "cell", 36, 36, 150),
          apply_("board", "cell", 35, 35, 150),
          report("board", 10),
          "EXIT"])


def case_customize():
    emit("05_func_customize", "functional", "Field updates with fit revalidation and guards.",
         [define("panel_motif", "BORDER", 10, 10, 600),
          frame("slate", 50, 50),
          apply_("slate", "panel_motif", 0, 0, 100),
          customize("slate", 1, "ink", 999),
          customize("slate", 1, "scale", 400),
          customize("slate", 1, "x", 10),
          customize("slate", 1, "y", 10),
          customize("slate", 1, "x", 11),
          customize("slate", 1, "scale", 401),
          customize("slate", 1, "ink", -1),
          customize("slate", 1, "field", 7),
          customize("slate", 1, "ink", 0),
          report("slate", 1),
          customize("slate", 1, "remove", "-"),
          report("slate"),
          "EXIT"])


def case_rollback():
    emit("06_func_rollback_chain", "functional", "Nested rollbacks, depth exhaustion and recovery.",
         [define("leaf", "ORNAMENT", 10, 10, 300),
          frame("chain", 40, 40),
          apply_("chain", "leaf", 0, 0, 100),
          apply_("chain", "leaf", 20, 0, 100),
          apply_("chain", "leaf", 0, 20, 100),
          customize("chain", 1, "ink", 111),
          customize("chain", 2, "scale", 200),
          rollback("chain", 2),
          report("chain", 3),
          rollback("chain", 1),
          rollback("chain", 5),
          rollback("chain", 25),
          customize("chain", 3, "x", 0),
          report("chain", 3),
          "EXIT"])


def case_remove_journal():
    emit("07_func_remove_journal", "functional", "Removal journal restores slots in reverse order.",
         [define("spoke", "PATTERN", 5, 5, 200),
          frame("wheel", 30, 30),
          apply_("wheel", "spoke", 0, 0, 100),
          apply_("wheel", "spoke", 5, 5, 100),
          apply_("wheel", "spoke", 10, 10, 100),
          customize("wheel", 2, "remove", "-"),
          customize("wheel", 3, "remove", "-"),
          report("wheel", 5),
          rollback("wheel", 1),
          report("wheel", 5),
          rollback("wheel", 1),
          customize("wheel", 1, "remove", "-"),
          rollback("wheel", 3),
          report("wheel", 5),
          "EXIT"])


def case_filter_sort():
    emit("08_func_filter_sort", "functional", "Multi-key filter ordering and ink windows.",
         [define("alpha", "PATTERN", 10, 10, 300),
          define("beta", "PATTERN", 20, 5, 500),
          define("gamma", "BORDER", 100, 1, 500),
          define("delta", "PATTERN", 5, 20, 300),
          define("epsilon", "FRAME", 2, 50, 900),
          define("zeta", "ORNAMENT", 50, 2, 100),
          define("eta", "BORDER", 7, 7, 500),
          define("theta", "ORNAMENT", 1, 1, 500),
          define("iota", "FRAME", 12, 12, 0),
          define("kappa", "PATTERN", 3, 3, 999),
          filt("ANY", 0, 999),
          filt("PATTERN", 300, 500),
          filt("ORNAMENT"),
          filt("BORDER", 0, 0),
          filt("ANY", 500, 500),
          filt("FRAME", 900, 999),
          "EXIT"])


def case_report_metrics():
    emit("09_func_report_metrics", "functional", "Median, outliers, shares and top-K clamping.",
         [define("tiny", "ORNAMENT", 2, 2, 100),
          define("small", "PATTERN", 3, 3, 200),
          define("mid", "BORDER", 10, 10, 300),
          define("huge", "FRAME", 40, 40, 400),
          frame("canvas", 100, 100),
          apply_("canvas", "tiny", 0, 0, 100),
          apply_("canvas", "tiny", 5, 5, 100),
          apply_("canvas", "tiny", 10, 10, 100),
          apply_("canvas", "mid", 20, 20, 100),
          apply_("canvas", "huge", 0, 0, 100),
          report("canvas", 3),
          apply_("canvas", "small", 80, 80, 100),
          customize("canvas", 5, "scale", 150),
          report("canvas", 2),
          frame("pair", 100, 100),
          apply_("pair", "tiny", 0, 0, 100),
          apply_("pair", "huge", 10, 10, 100),
          report("pair", 0),
          report("pair", 99),
          "EXIT"])


def case_cross_state():
    emit("10_func_cross_state", "functional", "Three independent panels and journals.",
         [define("dot", "ORNAMENT", 4, 4, 100),
          define("line", "BORDER", 30, 2, 250),
          define("mesh", "PATTERN", 12, 12, 450),
          frame("red", 60, 60),
          frame("blue", 60, 60),
          frame("green", 60, 60),
          apply_("red", "dot", 0, 0, 100),
          apply_("blue", "line", 0, 0, 200),
          apply_("green", "mesh", 10, 10, 100),
          apply_("red", "line", 10, 10, 100),
          customize("blue", 1, "scale", 300),
          customize("green", 1, "ink", 900),
          customize("red", 1, "remove", "-"),
          rollback("green", 1),
          rollback("red", 1),
          report("red", 2),
          report("blue", 2),
          report("green", 2),
          filt("ANY", 100, 500),
          "EXIT"])


def case_empty():
    emit("11_edge_empty", "boundary", "Blank lines, empty filters and unpopulated reports.",
         ["", "   ", "\t",
          filt("ANY", 0, 999),
          filt("BORDER"),
          frame("blank", 10, 10),
          report("blank"),
          report("blank", 9),
          frame("blank", 10, 10),
          "",
          "EXIT"])


def case_thresholds():
    lines = [define("m999", "PATTERN", 27, 37, 10),
             define("m1000", "PATTERN", 10, 100, 20),
             define("m4900", "BORDER", 70, 70, 30),
             define("m5000", "FRAME", 50, 100, 40),
             define("m9604", "ORNAMENT", 98, 98, 50),
             define("m9801", "PATTERN", 99, 99, 60),
             define("m9999", "BORDER", 99, 101, 70),
             define("m10000", "FRAME", 100, 100, 80),
             define("m100", "ORNAMENT", 10, 10, 90)]
    for index in range(1, 9):
        lines.append(frame("t" + str(index), 1, 1))
    names = ["m999", "m1000", "m4900", "m5000", "m9604", "m9801",
             "m9999", "m10000"]
    for index, name in enumerate(names, 1):
        lines.append(apply_("t" + str(index), name, 0, 0, 1))
        lines.append(report("t" + str(index), 1))
    lines.append(frame("t9", 1, 1))
    lines.append(apply_("t9", "m4900", 0, 0, 1))
    lines.append(apply_("t9", "m100", 0, 0, 1))
    lines.append(report("t9", 2))
    lines.append("EXIT")
    emit("12_edge_thresholds", "boundary", "Exact density band sweep around 1000/5000/10000 bps.", lines)


def case_extremes():
    emit("13_edge_zero_neg_extremes", "boundary", "Zero ink, unit scale and rejected extremes.",
         [frame("dot", 1, 1),
          define("pixel", "ORNAMENT", 1, 1, 0),
          apply_("dot", "pixel", 0, 0, 1),
          customize("dot", 1, "ink", 0),
          customize("dot", 1, "ink", "-1"),
          apply_("dot", "pixel", -1, 0, 1),
          apply_("dot", "pixel", 0, 0, 0),
          apply_("dot", "pixel", 0, 0, 401),
          apply_("dot", "pixel", 0, 0, "10000000000000000"),
          define("zero", "PATTERN", "0007", "0008", "0009"),
          define("plus", "PATTERN", "+7", 8, 9),
          define("float", "PATTERN", "7.0", 8, 9),
          define("wide", "BORDER", 999, 1, 999),
          frame("strip", 999, 1),
          apply_("strip", "wide", 0, 0, 100),
          report("strip", 1),
          customize("dot", 1, "scale", 400),
          "EXIT"])


def case_ties():
    emit("14_edge_single_and_ties", "boundary", "Single placement, identical areas and slot ties.",
         [frame("solo", 10, 10),
          define("one", "ORNAMENT", 5, 5, 100),
          apply_("solo", "one", 0, 0, 100),
          report("solo"),
          report("solo", 10),
          define("aa", "PATTERN", 10, 10, 200),
          define("bb", "BORDER", 20, 5, 200),
          define("cc", "FRAME", 50, 2, 200),
          frame("tie", 40, 40),
          apply_("tie", "aa", 0, 0, 100),
          apply_("tie", "bb", 0, 10, 100),
          apply_("tie", "cc", 0, 20, 100),
          report("tie", 3),
          filt("ANY", 200, 200),
          "EXIT"])


def case_early_exit():
    emit("15_cf_early_exits", "control_flow", "Stop words end the stream and trailing input is ignored.",
         [define("a", "PATTERN", 4, 4, 10),
          frame("f", 20, 20),
          apply_("f", "a", 0, 0, 100),
          report("f"),
          "EXIT trailing-argument",
          "APPLY f a 5 5 100",
          "REPORT f",
          "THIS_LINE_MUST_NOT_RUN"])


def case_loop_control():
    emit("16_cf_loop_continue_break", "control_flow", "Blank-line skipping, guard clauses and EOF stop.",
         ["", "   ",
          "DEFINE a PATTERN 4 4 10",
          "\t",
          "FRAME f 20 20",
          "NOPE",
          "APPLY f a 0 0 100",
          "   ",
          "CUSTOMIZE f 1 field 9",
          "CUSTOMIZE f 1 ink 321",
          "REPORT f 2",
          "",
          filt("ANY"),
          "quit",
          "REPORT f"])


def case_syntax():
    emit("17_err_syntax_args", "error_handling", "Malformed arity, tokens and mnemonics then recovery.",
         ["DEFINE a PATTERN 10 10",
          "DEFINE a PATTERN 10 10 5 extra",
          "APPLY p m 1 2",
          "FRAME",
          "ROLLBACK p",
          "CUSTOMIZE p 1 ink",
          "REPORT",
          "FILTER",
          filt("PATTERN", "abc"),
          "FILTER PATTERN 10 20 30",
          apply_("p", "m", 1, 2, "3.5"),
          "def x y",
          "123 BAD",
          "DEFINE a GLYPH 1 1 1",
          filt("GLYPH"),
          rollback("p", 0),
          "DEFINE a_very_long_identifier_name_here PATTERN 1 1 1",
          define("good", "PATTERN", 8, 8, 300),
          frame("ok", 30, 30),
          apply_("ok", "good", 2, 2, 100),
          report("ok", 1),
          filt("PATTERN", 0, 999),
          "EXIT"])


def case_domain_errors():
    emit("18_err_domain_recovery", "error_handling", "Missing ids, duplicate state and journal recovery.",
         [apply_("ghost", "nope", 0, 0, 100),
          define("dup", "PATTERN", 5, 5, 10),
          define("dup", "PATTERN", 6, 6, 20),
          frame("board", 40, 40),
          frame("board", 41, 41),
          apply_("board", "missing", 0, 0, 100),
          customize("board", 9, "ink", 10),
          rollback("board", 1),
          define("real", "ORNAMENT", 12, 12, 400),
          apply_("board", "real", 0, 0, 100),
          customize("board", 1, "scale", 400),
          customize("board", 1, "x", 5),
          report("board", 1),
          customize("board", 1, "ink", 50),
          rollback("board", 1),
          report("board", 1),
          customize("board", 1, "remove", "-"),
          customize("board", 1, "remove", "-"),
          "EXIT"])


def stress_scale():
    lines = []
    for index in range(120):
        lines.append(define(f"m{index}", KINDS[index % 4], 3 + index % 17,
                            2 + index % 13, (index * 37) % 1000))
    for panel in range(6):
        lines.append(frame(f"grid{panel}", 120 + panel, 120 + panel))
    for row in range(45):
        for panel in range(6):
            ident = f"m{(row * 6 + panel) % 120}"
            lines.append(apply_(f"grid{panel}", ident, (row % 5) * 3,
                                (row % 4) * 3, 100))
        if row % 9 == 0:
            lines.append(report("grid0", 3))
            lines.append(filt("ANY", (row * 10) % 900, 999))
    for index in range(60):
        lines.append(customize(f"grid{index % 6}", 1 + index % 40, "ink",
                               (index * 29) % 1000))
    for index in range(20):
        lines.append(rollback(f"grid{index % 6}", 1 + index % 3))
    for index in range(24):
        lines.append(filt(KINDS[index % 4], 0, 999))
    lines.append("EXIT")
    emit("19_stress_scale", "stress", "Five hundred plus deterministic scale commands.", lines)
    return len(lines)


def stress_churn():
    lines = []
    for index in range(60):
        lines.append(define(f"c{index}", KINDS[index % 4], 2 + index % 11,
                            2 + index % 7, (index * 41) % 1000))
    for panel in range(4):
        lines.append(frame(f"lab{panel}", 90, 90))
    for cycle in range(70):
        for panel in range(4):
            ident = f"c{(cycle * 4 + panel) % 60}"
            lines.append(apply_(f"lab{panel}", ident,
                                (cycle * 3 + panel) % 40,
                                (cycle * 5 + panel) % 40,
                                100 + (cycle % 3) * 50))
        lines.append(customize(f"lab{cycle % 4}", 1 + cycle % 20, "scale",
                               100 + (cycle % 2) * 100))
        if cycle % 2 == 0:
            lines.append(customize(f"lab{(cycle + 1) % 4}", 1 + cycle % 7,
                                   "remove", "-"))
        if cycle % 3 == 0:
            lines.append(rollback(f"lab{(cycle + 2) % 4}", 1 + cycle % 4))
        if cycle % 5 == 0:
            lines.append(report(f"lab{cycle % 4}", 5))
            lines.append(filt("ANY", (cycle * 7) % 900, 999))
    lines.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback churn.", lines)
    return len(lines)


case_smoke()
case_define_frame()
case_apply_slots()
case_customize()
case_rollback()
case_remove_journal()
case_filter_sort()
case_report_metrics()
case_cross_state()
case_empty()
case_thresholds()
case_extremes()
case_ties()
case_early_exit()
case_loop_control()
case_syntax()
case_domain_errors()
scale_count = stress_scale()
churn_count = stress_churn()

manifest = {
    "schema_version": "2.0",
    "task_id": "p317_decorator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")

print(f"cases={len(MANIFEST)} stress_scale={scale_count} churn={churn_count}")
if not (500 <= scale_count <= 800 and 500 <= churn_count <= 800):
    raise SystemExit("stress command counts outside 500..800")
