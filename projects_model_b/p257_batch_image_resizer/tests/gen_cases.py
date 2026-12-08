"""Deterministic corpus generator for the Batch Image Resizer model-B cohort."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
FORMATS = ["JPEG", "PNG", "GIF"]
MODES = ["FIT", "CROP", "STRETCH"]
records = []


def add(ident, tag, text, description):
    """Register one case, normalize its trailing newline, and return its path."""
    body = "\n".join(line for line in text.strip("\n").splitlines()) + "\n"
    path = CASES / (ident + ".in")
    path.write_text(body, encoding="utf-8")
    path.with_suffix(".out").write_text("", encoding="utf-8")
    records.append((ident, tag, path.name, description))


add("01_smoke_basic", "smoke", """
REGISTER hero 1920 1080 PNG FIT
RESIZE hero 800 600
REPORT
FILTER PNG 0 0
LEADERBOARD 3
EXIT
""", "Register, fit-resize, report, filter and rank.")

add("02_smoke_workflow", "smoke", """
REGISTER a 400 300 JPEG FIT
REGISTER b 1200 800 PNG CROP
REGISTER c 50 50 GIF STRETCH
RESIZE a 200 200
RESIZE b 640 480
RESIZE c 10 10
FILTER ANY 10 10
LEADERBOARD 2
REPORT
EXIT
""", "Three modes and cross-command state.")

add("03_func_filter_sort", "functional", """
REGISTER z 100 100 JPEG FIT
REGISTER y 200 50 PNG FIT
REGISTER x 50 200 GIF CROP
RESIZE z 40 40
RESIZE y 80 80
RESIZE x 20 80
FILTER ANY 0 0
FILTER PNG 1 1
LEADERBOARD 10
REPORT
EXIT
""", "Equal-area sorting with identifier tie-break.")

add("04_func_fit_modes", "functional", """
REGISTER wide 1600 900 JPEG FIT
REGISTER tall 900 1600 PNG FIT
REGISTER stretch 100 100 GIF STRETCH
REGISTER crop 100 100 JPEG CROP
RESIZE wide 800 800
RESIZE tall 800 800
RESIZE stretch 300 100
RESIZE crop 300 100
LEADERBOARD 4
REPORT
EXIT
""", "FIT aspect math, STRETCH and CROP paths.")

add("05_func_remove", "functional", """
REGISTER keep 10 10 PNG FIT
REGISTER gone 20 20 JPEG CROP
REGISTER back 30 30 GIF FIT
REMOVE gone
FILTER ANY 0 0
REMOVE gone
ROLLBACK 1
FILTER ANY 0 0
REPORT
EXIT
""", "Remove, missing removal and recovery by rollback.")

add("06_func_rollback_chain", "functional", """
REGISTER a 100 100 JPEG FIT
REGISTER b 200 100 PNG FIT
REGISTER c 300 100 GIF STRETCH
REGISTER d 400 100 JPEG CROP
RESIZE a 50 50
RESIZE b 100 100
REMOVE c
REPORT
ROLLBACK 2
FILTER ANY 0 0
ROLLBACK 1
ROLLBACK 9
REPORT
EXIT
""", "Chained rollback across resize and remove mutations.")

add("07_func_report_math", "functional", """
REGISTER a 100 100 JPEG FIT
REGISTER b 200 100 JPEG FIT
REGISTER c 300 100 JPEG FIT
REGISTER d 50 50 JPEG FIT
REGISTER e 400 100 JPEG FIT
REPORT
RESIZE d 300 300
REPORT
EXIT
""", "Mean, median, p90 and outlier transitions.")

add("08_func_leaderboard_ties", "functional", """
REGISTER a 10 20 JPEG FIT
REGISTER b 20 10 PNG FIT
REGISTER c 10 20 GIF FIT
REGISTER d 40 5 JPEG STRETCH
RESIZE d 10 40
LEADERBOARD 3
LEADERBOARD 100
FILTER ANY 10 10
REPORT
EXIT
""", "Top-k truncation and multi-key ties.")

add("09_func_cross_state", "functional", """
REGISTER first 640 480 JPEG FIT
REGISTER second 800 600 PNG FIT
RESIZE first 320 320
REMOVE second
FILTER ANY 0 0
ROLLBACK 1
RESIZE second 200 200
FILTER ANY 0 0
LEADERBOARD 2
REPORT
EXIT
""", "Resize/remove/rollback/resize state continuity.")

add("10_func_filter_bounds", "functional", """
REGISTER small 20 30 JPEG FIT
REGISTER large 200 100 PNG FIT
REGISTER mid 100 200 GIF FIT
RESIZE small 40 40
RESIZE large 400 400
RESIZE mid 200 200
FILTER JPEG 40 0
FILTER PNG 0 100
FILTER ANY 100 100
FILTER GIF 200 200
REPORT
EXIT
""", "Format and minimum-dimension filter branches.")

add("11_edge_empty", "boundary", """

REPORT
FILTER ANY 0 0
LEADERBOARD 1
ROLLBACK 0
EXIT
""", "Empty repository and blank-line skipping.")

add("12_edge_thresholds", "boundary", """
REGISTER exact 1 20000 PNG FIT
REGISTER max 20000 20000 JPEG FIT
FILTER PNG 1 20000
RESIZE exact 1 1
RESIZE max 20000 1
FILTER PNG 0 0
LEADERBOARD 100
REPORT
ROLLBACK 0
EXIT
""", "Exact dimension and command-range boundaries.")

add("13_edge_zero_neg_extremes", "boundary", """
REGISTER a 0 10 PNG FIT
REGISTER b 10 -1 PNG FIT
REGISTER c 10 20001 PNG FIT
REGISTER d +5 +7 GIF FIT
LEADERBOARD 0
LEADERBOARD 101
ROLLBACK 513
FILTER JPEG -1 0
REGISTER ok +20000 +1 PNG FIT
RESIZE ok +1 +20000
REPORT
EXIT
""", "Zero, negative, overflow and signed-token extremes.")

add("14_edge_single_and_ties", "boundary", """
REGISTER only 100 100 JPEG FIT
RESIZE only 100 100
LEADERBOARD 1
REGISTER twin 100 100 PNG FIT
RESIZE twin 100 100
FILTER ANY 100 100
LEADERBOARD 2
REPORT
ROLLBACK 1
REPORT
EXIT
""", "Single-record and equal-area tie behavior.")

add("15_cf_early_exits", "control_flow", """
REGISTER before 10 10 PNG FIT
RESIZE before 5 5
EXIT
REPORT
REGISTER after 20 20 JPEG FIT
""", "EXIT stops the loop and suppresses trailing input.")

add("16_cf_loop_continue_break", "control_flow", """
REGISTER a 100 100 PNG FIT

FILTER ANY 0 0
RESIZE missing 5 5
REPORT
ROLLBACK 0
FILTER PNG 0 0
QUIT
REPORT
""", "Blank-line continue, error continuation and QUIT break.")

add("17_err_syntax_args", "error_handling", """
REGISTER
REGISTER i 10 10 JPEG
REGISTER bad! 10 10 JPEG FIT
REGISTER x 10 10 BMP FIT
REGISTER y 10 10 JPEG ROTATE
GROW x
RESIZE ghost 1 1
FILTER JPEG 12
LEADERBOARD 1 2
REPORT now
REGISTER good 100 100 PNG FIT
REPORT
EXIT
""", "Malformed arity, identifiers, enums and unknown verbs.")

add("18_err_domain_recovery", "error_handling", """
REGISTER dup 10 10 PNG FIT
REGISTER dup 20 20 JPEG CROP
REMOVE ghost
RESIZE ghost 5 5
FILTER TIFF 0 0
ROLLBACK 999
REGISTER a 20 20 GIF FIT
REGISTER a 30 30 JPEG FIT
REMOVE a
ROLLBACK 1
FILTER ANY 0 0
ROLLBACK 999
REGISTER final 40 40 PNG FIT
REPORT
EXIT
""", "Domain errors followed by valid recovery commands.")

stress = []
for index in range(140):
    stress.append("REGISTER s%03d %d %d %s %s" % (
        index, RNG.randint(20, 2000), RNG.randint(20, 2000),
        RNG.choice(FORMATS), RNG.choice(MODES)))
for _ in range(120):
    stress.append("RESIZE s%03d %d %d" % (
        RNG.randrange(140), RNG.randint(1, 20000), RNG.randint(1, 20000)))
for _ in range(100):
    stress.append("FILTER %s %d %d" % (
        RNG.choice(FORMATS + ["ANY"]), RNG.randint(0, 500),
        RNG.randint(0, 500)))
for _ in range(60):
    stress.append("LEADERBOARD %d" % RNG.randint(1, 100))
for _ in range(60):
    stress.append("REMOVE s%03d" % RNG.randrange(140))
for _ in range(60):
    stress.append("ROLLBACK %d" % RNG.randint(0, 5))
for _ in range(60):
    stress.append("REPORT")
stress.append("EXIT")
add("19_stress_scale", "stress", "\n".join(stress),
    "600 deterministic mixed commands at scale.")

churn = []
for cycle in range(45):
    ident = "c%02d" % cycle
    churn.append("REGISTER %s %d %d %s %s" % (
        ident, RNG.randint(10, 1200), RNG.randint(10, 1200),
        RNG.choice(FORMATS), RNG.choice(MODES)))
    churn.append("RESIZE %s %d %d" % (
        ident, RNG.randint(1, 1500), RNG.randint(1, 1500)))
    if cycle % 3 == 0:
        churn.append("REMOVE %s" % ident)
    churn.append("ROLLBACK %d" % RNG.randint(0, 3))
    churn.append("FILTER %s 0 0" % RNG.choice(FORMATS + ["ANY"]))
    churn.append("LEADERBOARD %d" % RNG.randint(1, 8))
    if cycle % 5 == 0:
        churn.append("REPORT")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "\n".join(churn),
    "Interleaved create, resize, remove, rollback and query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p257_batch_image_resizer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [{
        "id": ident,
        "tag": tag,
        "in_file": "cases/" + filename,
        "out_file": "cases/" + filename.replace(".in", ".out"),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    } for ident, tag, filename, description in records],
}
CASES.mkdir(parents=True, exist_ok=True)
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(records))
