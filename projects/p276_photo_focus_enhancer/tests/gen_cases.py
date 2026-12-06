"""Generate deterministic semantic-preservation cases and their manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
ENTRIES = []


def add(case_id, tag, description, text, timeout=2000):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    if not text.endswith("\n"):
        text += "\n"
    path.write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def build_functional_cases():
    add("01_smoke_basic", "smoke", "Create an image, query stats, edit one pixel, and scan.",
        "LOAD alpha 4 3 7\nSTATS alpha\nSET alpha 1 1 200\nSCAN alpha 200 255\nSTATS alpha\nSET alpha 0 0 0\nSTATS alpha\n")
    add("02_smoke_workflow", "smoke", "Enhance, inspect, undo, rank, and scan one image.",
        "LOAD beta 5 4 123\nENHANCE beta 1 100\nSTATS beta\nUNDO beta\nSTATS beta\nRANK 5\nSCAN beta 18 20\n")
    add("03_func_lifecycle", "functional", "Full create-update-query lifecycle on a small grid.",
        "LOAD alpha 4 3 7\nSTATS alpha\nSET alpha 1 1 200\nSCAN alpha 200 255\nSTATS alpha\nSET alpha 0 0 0\nSTATS alpha\n")
    add("04_func_enhance_basic", "functional", "Unsharp mask at moderate and extreme strength, then undo.",
        "LOAD beta 5 4 123\nENHANCE beta 1 100\nSTATS beta\nENHANCE beta 1 400\nSTATS beta\nUNDO beta\nSTATS beta\n")
    add("05_func_enhance_radius", "functional", "Compare radius-one, radius-two and zero-strength passes.",
        "LOAD gamma 6 5 314\nENHANCE gamma 1 250\nSTATS gamma\nENHANCE gamma 2 75\nSTATS gamma\nENHANCE gamma 3 0\nSTATS gamma\nSCAN gamma 0 10\nSCAN gamma 245 255\n")
    add("06_func_undo_chain", "functional", "Pop a four-entry snapshot stack and then exhaust it.",
        "LOAD delta 3 3 45\nSET delta 0 0 250\nSET delta 1 1 3\nSET delta 2 2 128\nENHANCE delta 1 150\nUNDO delta\nUNDO delta\nUNDO delta\nUNDO delta\nUNDO delta\nSTATS delta\n")
    add("07_func_scan_filter", "functional", "Inclusive scans at low, middle, high and exact values.",
        "LOAD echo 8 2 2026\nSCAN echo 0 0\nSCAN echo 127 127\nSCAN echo 250 255\nSCAN echo 0 255\nSCAN echo 19 19\n")
    add("08_func_rank_order", "functional", "Top-K ranking after different enhancement strengths.",
        "LOAD zeta 5 5 1\nLOAD alpha 5 5 2\nLOAD mike 5 5 3\nENHANCE alpha 1 400\nENHANCE mike 1 100\nRANK 2\nRANK 10\nSTATS zeta\n")
    add("09_func_rank_ties", "functional", "Equal focus scores break ties by ascending image id.",
        "LOAD b 4 4 88\nLOAD a 4 4 88\nLOAD c 4 4 88\nRANK 3\nENHANCE c 2 400\nRANK 3\nUNDO c\nRANK 3\n")
    add("10_func_cross_command", "functional", "Cross-command state: edit, enhance, scan, undo, then rank.",
        "LOAD k 6 4 999\nSET k 2 2 255\nENHANCE k 1 200\nSCAN k 0 5\nSTATS k\nUNDO k\nSTATS k\nSET k 5 3 0\nRANK 3\n")


def build_boundary_cases():
    add("11_edge_empty", "boundary", "Empty, whitespace and comment-only input stops at QUIT.",
        "\n   \n\t\n# ignored comment\n\nQUIT\nLOAD ghost 2 2 1\n")
    add("12_edge_thresholds", "boundary", "Exact scan boundaries and zero/one strength thresholds.",
        "LOAD t 1 1 0\nSTATS t\nSCAN t 19 19\nSCAN t 18 18\nSCAN t 20 20\nENHANCE t 1 0\nSTATS t\nENHANCE t 1 1\nSTATS t\nSET t 0 0 0\nSTATS t\nUNDO t\nSTATS t\n")
    add("13_edge_zero_neg_extremes", "boundary", "Negative and extreme arguments followed by valid recovery.",
        "LOAD n 0 2 0\nLOAD n 2 1 -1\nLOAD n 2 2 1000000001\nLOAD n 1 1 0\nSET n 0 0 -1\nSET n 0 0 256\nSET n 1 0 5\nENHANCE n 0 100\nENHANCE n 1 401\nRANK 0\nRANK 1001\nSTATS n\nSET n 0 0 255\nSTATS n\nUNDO n\nSTATS n\nSCAN n 0 0\n")
    add("14_edge_single_and_ties", "boundary", "One-pixel images tie at focus zero and undo restores extremes.",
        "LOAD one 1 1 5\nLOAD two 1 1 5\nLOAD three 1 1 77\nSTATS one\nSTATS two\nRANK 10\nSET one 0 0 0\nSTATS one\nSET two 0 0 255\nSTATS two\nUNDO one\nSTATS one\nRANK 3\nSCAN one 19 19\n")


def build_control_cases():
    add("15_cf_early_exits", "control_flow", "Guard failures return early and QUIT ignores trailing input.",
        "NOPE\nLOAD early 3 2 5\nLOAD early 3 2 5 extra\nSET early 0 0 99\nQUIT\nLOAD ghost 99 99 1\nSTATS ghost\n")
    add("16_cf_loop_continue_break", "control_flow", "Scans with no matches, exact matches and invalid bounds.",
        "LOAD loop 7 1 12\nSCAN loop 0 0\nSCAN loop 255 255\nSCAN loop 100 100\nSCAN loop 10 20\nSCAN loop 20 10\nSCAN loop 0 255\n")


def build_error_cases():
    add("17_err_syntax_args", "error_handling", "Unknown commands, arity errors, bad ids and non-integers recover.",
        "NOPE\nLOAD\nLOAD bad! 2 2 1\nLOAD a 2 2 nope\nLOAD a 2 2\nLOAD a 2 2 1 4\nSET a 0 0 5\nUNDO a\nSCAN a 0 255\nSTATS a\nRANK 1\nLOAD good 2 2 3\nSTATS good\n")
    add("18_err_domain_recovery", "error_handling", "Duplicates, bad size, missing ids, undo exhaustion and range errors.",
        "LOAD dup 2 2 1\nLOAD dup 2 2 2\nLOAD huge 65 1 1\nLOAD zero 0 2 0\nLOAD seed 2 2 -1\nSET missing 0 0 1\nSET dup 2 0 1\nSET dup 0 0 300\nENHANCE dup 0 5\nENHANCE dup 4 5\nUNDO dup\nSCAN dup 200 100\nSTATS dup\nSET dup 0 0 7\nSTATS dup\nUNDO dup\nSTATS dup\n")


def build_stress_scale():
    lines = []
    ids = []
    for i in range(8):
        ident = "s%d" % i
        ids.append(ident)
        lines.append("LOAD %s 8 8 %d" % (ident, RNG.randint(0, 1000000000)))
    modes = ["set", "enhance", "scan", "stats", "undo", "rank", "load_bad"]
    while len(lines) < 650:
        mode = RNG.choice(modes)
        ident = RNG.choice(ids)
        if mode == "set":
            lines.append("SET %s %d %d %d" % (ident, RNG.randint(0, 7), RNG.randint(0, 7), RNG.randint(0, 255)))
        elif mode == "enhance":
            lines.append("ENHANCE %s %d %d" % (ident, RNG.randint(1, 3), RNG.randint(0, 400)))
        elif mode == "scan":
            low = RNG.randint(0, 240)
            high = min(255, low + RNG.randint(0, 15))
            lines.append("SCAN %s %d %d" % (ident, low, high))
        elif mode == "stats":
            lines.append("STATS %s" % ident)
        elif mode == "undo":
            lines.append("UNDO %s" % ident)
        elif mode == "rank":
            lines.append("RANK %d" % RNG.randint(1, 10))
        else:
            lines.append("LOAD %s 8 8 %d" % (ident, RNG.randint(0, 255)))
    add("19_stress_scale", "stress", "Six hundred fifty deterministic mixed operations on eight grids.",
        "\n".join(lines), timeout=4000)


def build_stress_churn():
    lines = []
    ids = []
    for i in range(3):
        ident = "c%d" % i
        ids.append(ident)
        lines.append("LOAD %s 6 6 %d" % (ident, RNG.randint(0, 1000000000)))
    next_id = 3
    modes = ["set", "enhance", "scan", "stats", "undo", "rank", "load", "load", "bad"]
    while len(lines) < 700:
        mode = RNG.choice(modes)
        ident = RNG.choice(ids)
        if mode == "set":
            lines.append("SET %s %d %d %d" % (ident, RNG.randint(0, 5), RNG.randint(0, 5), RNG.randint(0, 255)))
        elif mode == "enhance":
            lines.append("ENHANCE %s %d %d" % (ident, RNG.randint(1, 3), RNG.randint(0, 400)))
        elif mode == "scan":
            low = RNG.randint(0, 250)
            high = min(255, low + RNG.randint(0, 8))
            lines.append("SCAN %s %d %d" % (ident, low, high))
        elif mode == "stats":
            lines.append("STATS %s" % ident)
        elif mode == "undo":
            lines.append("UNDO %s" % ident)
        elif mode == "rank":
            lines.append("RANK %d" % RNG.randint(1, 12))
        elif mode == "load":
            if len(ids) < 12:
                ident = "c%d" % next_id
                next_id += 1
                ids.append(ident)
                lines.append("LOAD %s 6 6 %d" % (ident, RNG.randint(0, 1000000000)))
            else:
                lines.append("LOAD %s 6 6 %d" % (RNG.choice(ids), RNG.randint(0, 255)))
        else:
            lines.append("SCAN %s 200 100" % ident)
    add("20_stress_adversarial_churn", "stress", "Seven hundred interleaved adds, updates, undos, scans and bad bounds.",
        "\n".join(lines), timeout=4000)


def main():
    build_functional_cases()
    build_boundary_cases()
    build_control_cases()
    build_error_cases()
    build_stress_scale()
    build_stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p276_photo_focus_enhancer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
