import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
CASES = []


def add_case(case_id, tag, body, description):
    if not body.endswith("\n"):
        body += "\n"
    path = CASE_DIR / (case_id + ".in")
    path.write_text(body, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def scale_case():
    rng = random.Random(2026)
    lines = []
    for index in range(3):
        lines.append("PAL p%d Palette%d" % (index, index))
    for index in range(3):
        for swatch in range(8):
            red = (index * 71 + swatch * 19) % 256
            green = (index * 33 + swatch * 37) % 256
            blue = (swatch * 53 + 11) % 256
            lines.append("ADD p%d #%02X%02X%02X" % (index, red, green, blue))
    for step in range(82):
        pid = "p%d" % (step % 3)
        left = rng.randrange(8)
        right = rng.randrange(8)
        pct = rng.randrange(101)
        red = (step * 29 + 7) % 256
        green = (step * 47 + 13) % 256
        blue = (step * 61 + 23) % 256
        lines.append("ADD %s #%02X%02X%02X" % (pid, red, green, blue))
        lines.append("ADJUST %s %d %d %d %d" % (pid, left, rng.randrange(-40, 41), rng.randrange(-35, 36), rng.randrange(-45, 46)))
        lines.append("MIX %s %d %d %d" % (pid, left, right, pct))
        lines.append("RANK %s 4 0 255" % pid)
        lines.append("STATS %s" % pid)
        lines.append("UNDO")
    lines.append("QUIT")
    return lines


def churn_case():
    rng = random.Random(2026)
    lines = ["PAL a Alpha", "PAL b Beta"]
    for index in range(6):
        lines.append("ADD a #%02X%02X%02X" % (20 + index * 25, 210 - index * 22, 60 + index * 18))
        lines.append("ADD b #%02X%02X%02X" % (240 - index * 27, 30 + index * 31, 120 + index * 9))
    for step in range(56):
        pid = "a" if step % 2 == 0 else "b"
        left = rng.randrange(6)
        right = rng.randrange(6)
        red = (step * 17 + 9) % 256
        green = (step * 43 + 5) % 256
        blue = (step * 73 + 15) % 256
        lines.append("ADD %s #%02X%02X%02X" % (pid, red, green, blue))
        lines.append("ADJUST %s %d %d %d %d" % (pid, left, rng.randrange(-60, 61), rng.randrange(-50, 51), rng.randrange(-70, 71)))
        lines.append("MIX %s %d %d %d" % (pid, left, right, rng.randrange(101)))
        if step % 7 == 0:
            lines.append("ADJUST %s 99 0 0 0" % pid)
        lines.append("RANK %s %d 0 255" % (pid, rng.randrange(0, 7)))
        lines.append("STATS %s" % pid)
        lines.append("UNDO")
    lines.append("QUIT")
    return lines


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    add_case("01_smoke_basic", "smoke", """PAL s1 Studio
ADD s1 #336699
ADD s1 #FFCC00
STATS s1
RANK s1 2
QUIT
""", "Create a palette, add two swatches, rank and report statistics.")
    add_case("02_smoke_workflow", "smoke", """PAL warm Warm
PAL cool Cool
ADD warm #FF5500
ADD warm #FFAA33
ADD cool #2255AA
ADJUST cool 0 18 -12 22
MIX warm 0 1 40
RANK warm 3
UNDO
STATS cool
QUIT
""", "Two-palette workflow exercising every state transition.")
    add_case("03_func_create_add", "functional", """PAL base Base
ADD base #112233
ADD base #445566
ADD base #778899
ADD base #AABBCC
RANK base 4
STATS base
QUIT
""", "Sequential swatch insertion and complete ordering.")
    add_case("04_func_adjust", "functional", """PAL tune Tune
ADD tune #123456
ADD tune #ABCDEF
ADD tune #7F7F7F
ADJUST tune 0 35 20 -25
ADJUST tune 1 -45 15 40
ADJUST tune 2 0 0 100
STATS tune
RANK tune 3
QUIT
""", "Saturation, brightness and contrast deltas in both directions.")
    add_case("05_func_mix_gradient", "functional", """PAL grad Gradient
ADD grad #000000
ADD grad #FFFFFF
ADD grad #FF0000
ADD grad #00FF00
MIX grad 0 1 25
MIX grad 0 1 50
MIX grad 0 1 75
MIX grad 2 3 10
RANK grad 8
STATS grad
QUIT
""", "Integer channel gradients across multiple percentages.")
    add_case("06_func_undo_replay", "functional", """PAL u Undo
ADD u #101010
ADD u #202020
ADD u #303030
UNDO
STATS u
ADD u #404040
MIX u 1 2 60
UNDO
UNDO
RANK u 5
STATS u
QUIT
""", "Nested history replay and new mutations after rollback.")
    add_case("07_func_rank_ties", "functional", """PAL ties Ties
ADD ties #7F7F7F
ADD ties #807F80
ADD ties #808080
ADD ties #000000
ADD ties #FFFFFF
RANK ties 5
RANK ties 2 100 200
RANK ties 8 0 127
STATS ties
QUIT
""", "Deterministic luminance ordering and index tie-breaks.")
    add_case("08_func_stats", "functional", """PAL stats Measures
ADD stats #102030
ADD stats #405060
ADD stats #708090
ADD stats #A0B0C0
ADD stats #D0E0F0
STATS stats
UNDO
STATS stats
UNDO
STATS stats
QUIT
""", "Aggregate channel, luminance and uniqueness statistics.")
    add_case("09_func_query_filter", "functional", """PAL q Filter
ADD q #000000
ADD q #202020
ADD q #404040
ADD q #606060
ADD q #808080
ADD q #A0A0A0
ADD q #C0C0C0
ADD q #FFFFFF
RANK q 6 32 192
RANK q 2 128 128
RANK q 4 200 255
STATS q
QUIT
""", "Luminance range scans at inclusive boundaries.")
    add_case("10_func_cross_state", "functional", """PAL one First
PAL two Second
ADD one #AA1122
ADD one #22BB44
ADD two #3355CC
ADJUST one 0 -30 25 12
MIX two 0 0 45
UNDO
STATS two
ADD two #CC9933
UNDO
RANK one 2
STATS one
QUIT
""", "Cross-palette state and history affecting independent palettes.")
    add_case("11_edge_empty", "boundary", "\n   \n\t\n", "Empty and whitespace-only input exits cleanly.")
    add_case("12_edge_thresholds", "boundary", """PAL t Bounds
ADD t #000000
ADD t #010101
ADD t #7F7F7F
ADD t #808080
ADD t #FEFEFE
ADD t #FFFFFF
RANK t 0
RANK t 64
RANK t 3 0 0
RANK t 3 255 255
RANK t 3 254 255
RANK t 3 255 254
STATS t
QUIT
""", "Exact k, luminance and reversed-boundary sweeps.")
    add_case("13_edge_zero_extremes", "boundary", """PAL x Extremes
ADD x #000000
ADD x #FFFFFF
ADD x #FF0000
ADD x #00FF00
ADD x #0000FF
ADD x #010101
ADJUST x 0 -100 -100 -100
ADJUST x 1 100 100 100
ADJUST x 2 -100 100 -100
ADJUST x 3 100 -100 100
STATS x
RANK x 6
QUIT
""", "Zero channels and maximal negative and positive adjustments.")
    add_case("14_edge_single_and_ties", "boundary", """PAL single One
ADD single #808080
ADD single #808080
ADD single #800000
ADD single #008000
STATS single
RANK single 1
RANK single 1 128 128
RANK single 5 129 129
QUIT
""", "Single-entry operations, duplicate rejection and equal-luminance ties.")
    add_case("15_cf_early_exits", "control_flow", """PAL cf Guard
ADD cf #123456
ADD cf
ADD unknown #ABCDEF
ADJUST cf 0 10
MIX cf 0
RANK cf
STATS cf extra
ADD cf #654321
ADJUST cf 0 -20 30 -40
STATS cf
QUIT
""", "Argument guards return early while later valid commands still run.")
    add_case("16_cf_loop_continue_break", "control_flow", """PAL loop Scan
ADD loop #010203
ADD loop #405060
ADD loop #8090A0
ADD loop #C0D0E0
RANK loop 1 0 40
RANK loop 7 41 130
RANK loop 3 131 255
MIX loop 0 3 5
UNDO
RANK loop 2
STATS loop
ADD loop #F0E0D0
RANK loop 2 150 255
QUIT
""", "Repeated range scans and state mutation across filtered loops.")
    add_case("17_cf_guard_shortcircuit", "control_flow", """PAL sc Short
ADD sc #112244
ADD sc #AABBCC
MIX sc 0 1 0
MIX sc 0 1 100
RANK sc 4 0 255
STATS sc
ADJUST sc 1 -100 -100 100
STATS sc
RANK sc 2 255 255
UNDO
UNDO
STATS sc
QUIT
""", "Short-circuit guards with boundary percentages and undo chains.")
    add_case("18_err_syntax_args", "error_handling", """PAL
PAL bad! Name
PAL bad Name!
PAL ok Good
ADD ok #12345
ADD ok #GGGGGG
ADD ok 123456
ADJUST ok x 0 0 0
ADJUST ok 0 ten 0 0
MIX ok 0 1 x
RANK ok nope
RANK ok 2 0 999
STATS ok extra
WIBBLE ok
PAL ok Again
ADD ok #112233
STATS ok
QUIT
""", "Malformed identifiers, colors, integers and command arity with recovery.")
    add_case("19_err_domain_recovery", "error_handling", """PAL room Big
ADD room #000000
ADD room #111111
ADJUST room -1 0 0 0
ADJUST room 9 0 0 0
ADJUST room 0 -101 0 0
ADJUST room 0 0 101 0
ADJUST room 0 0 0 -101
MIX room 0 7 50
MIX room 0 1 -1
MIX room 0 1 101
RANK room -1
RANK room 65
RANK room 2 200 100
UNDO
UNDO
UNDO
STATS room
ADD room #ABCDEF
ADJUST room 2 10 -5 20
QUIT
""", "Out-of-range indices, deltas, percentages, filters and empty undo recovery.")
    add_case("20_err_recovery_deep", "error_handling", """PAL deep Valid
ADD deep #202020
ADD deep #606060
ADJUST deep 0 100 -100 100
MIX deep 1 0 0
RANK deep 4
STATS deep
ADJUST deep 1 0 0 0
UNDO
UNDO
ADD deep #E0E0E0
RANK deep 3 0 255
RANK deep 3 77 77
MIX deep 2 0 33
ADD deep #E0E0E0
UNDO
STATS deep
QUIT
""", "Deep alternating failure and successful mutation recovery.")
    add_case("21_stress_scale", "stress", "\n".join(scale_case()) + "\n", "Eight-hundred deterministic mixed commands across three palettes.")
    add_case("22_stress_adversarial_churn", "stress", "\n".join(churn_case()) + "\n", "Interleaved add, adjust, mix, rank, stats, invalid probes and undo churn.")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p290_colorpalette_customizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(CASES), "cases")


if __name__ == "__main__":
    main()
