"""Generate deterministic Model-B protocol cases and their manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def emit(case_id, tag, lines, description):
    """Write one input case and return its manifest record."""
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


cases = []

cases.append(emit("01_smoke_basic", "smoke", [
    "LOAD id=sky name=sunrise",
    "PIXEL id=sky hex=#FF8844 count=2",
    "PIXEL id=sky hex=3366CC count=1",
    "GENERATE id=sky top=2 mode=dominant",
    "INSPECT id=sky",
    "EXIT",
], "Load, sample, generate, and inspect a two-color photo."))

cases.append(emit("02_smoke_workflow", "smoke", [
    "LOAD id=alpha name=forest",
    "PIXEL id=alpha hex=225533 count=4",
    "PIXEL id=alpha hex=AACC88 count=1",
    "LOAD id=beta name=harbor",
    "PIXEL id=beta hex=123456 count=2",
    "PIXEL id=beta hex=EEAA00 count=5",
    "FILTER id=alpha min_lum=20 max_lum=250 sort=hex top=5",
    "ROLLBACK id=alpha steps=1",
    "LEADERBOARD top=4",
    "QUIT",
], "Two-photo workflow with filtering, rollback, and ranking."))

cases.append(emit("03_func_load_reset", "functional", [
    "LOAD id=p name=first",
    "PIXEL id=p hex=FF0000 count=6",
    "PIXEL id=p hex=00FF00 count=2",
    "LOAD id=p name=second",
    "INSPECT id=p",
    "PIXEL id=p hex=0000FF count=3",
    "ROLLBACK id=p steps=1",
    "PIXEL id=p hex=FFFFFF count=1",
    "ROLLBACK id=p steps=1",
    "INSPECT id=p",
], "LOAD reset semantics and recovery of the prior photo state."))

cases.append(emit("04_func_pixel_accumulate", "functional", [
    "LOAD id=acc name=samples",
    "PIXEL id=acc hex=#AABBCC count=3",
    "PIXEL id=acc hex=AABBCC",
    "PIXEL id=acc hex=#aabbcc count=7",
    "PIXEL id=acc hex=010203 count=9",
    "PIXEL id=acc hex=ABCDEF count=2",
    "INSPECT id=acc",
    "FILTER id=acc sort=count top=3",
    "GENERATE id=acc top=4 mode=complementary",
], "Case-insensitive hex accumulation and count ordering."))

cases.append(emit("05_func_generate_modes", "functional", [
    "LOAD id=g name=palette",
    "PIXEL id=g hex=FF0000 count=8",
    "PIXEL id=g hex=00FF00 count=8",
    "PIXEL id=g hex=0000FF count=2",
    "PIXEL id=g hex=FFFF00 count=2",
    "GENERATE id=g top=4 mode=dominant",
    "GENERATE id=g top=3 mode=complementary",
    "GENERATE id=g top=1 mode=complementary",
    "INSPECT id=g",
], "Dominant/complementary palettes and count/hex tie-breaking."))

cases.append(emit("06_func_filter_sort", "functional", [
    "LOAD id=f name=filters",
    "PIXEL id=f hex=000000 count=5",
    "PIXEL id=f hex=FFFFFF count=1",
    "PIXEL id=f hex=FF0000 count=3",
    "PIXEL id=f hex=00FF00 count=3",
    "PIXEL id=f hex=0000FF count=1",
    "PIXEL id=f hex=808080 count=2",
    "FILTER id=f min_lum=0 max_lum=255 sort=count top=4",
    "FILTER id=f min_lum=0 max_lum=255 sort=lum top=4",
    "FILTER id=f min_lum=0 max_lum=255 sort=hue top=4",
    "FILTER id=f min_lum=0 max_lum=255 sort=hex top=4",
    "FILTER id=f min_lum=77 max_lum=150 sort=hue top=3",
], "All four filter sort modes and a luminance range."))

cases.append(emit("07_func_inspect_stats", "functional", [
    "LOAD id=one name=single",
    "PIXEL id=one hex=336699 count=4",
    "INSPECT id=one",
    "LOAD id=two name=pair",
    "PIXEL id=two hex=000000 count=1",
    "PIXEL id=two hex=FFFFFF count=2",
    "INSPECT id=two",
    "LOAD id=three name=odd",
    "PIXEL id=three hex=102030 count=1",
    "PIXEL id=three hex=405060 count=2",
    "PIXEL id=three hex=8090A0 count=3",
    "INSPECT id=three",
    "LOAD id=four name=even",
    "PIXEL id=four hex=111111 count=1",
    "PIXEL id=four hex=444444 count=1",
    "PIXEL id=four hex=888888 count=1",
    "PIXEL id=four hex=CCCCCC count=1",
    "INSPECT id=four",
], "Odd/even median paths and one/two/three/four-color stats."))

cases.append(emit("08_func_rollback_chain", "functional", [
    "LOAD id=r name=chain",
    "PIXEL id=r hex=100000 count=1",
    "PIXEL id=r hex=200000 count=2",
    "PIXEL id=r hex=300000 count=3",
    "PIXEL id=r hex=400000 count=4",
    "ROLLBACK id=r steps=2",
    "INSPECT id=r",
    "ROLLBACK id=r steps=9",
    "INSPECT id=r",
    "ROLLBACK id=r steps=1",
    "INSPECT id=r",
    "LOAD id=r name=recovered",
    "PIXEL id=r hex=ABCDEF count=5",
    "INSPECT id=r",
], "Multi-step rollback, full unwind to absent, and reload."))

cases.append(emit("09_func_leaderboard_ties", "functional", [
    "LOAD id=aa name=alpha",
    "PIXEL id=aa hex=111111 count=4",
    "PIXEL id=aa hex=222222 count=4",
    "PIXEL id=aa hex=333333 count=4",
    "LOAD id=zz name=zeta",
    "PIXEL id=zz hex=444444 count=12",
    "PIXEL id=zz hex=555555 count=12",
    "PIXEL id=zz hex=666666 count=12",
    "LOAD id=mm name=middle",
    "PIXEL id=mm hex=777777 count=20",
    "PIXEL id=mm hex=888888 count=20",
    "PIXEL id=mm hex=999999 count=1",
    "LOAD id=bb name=small",
    "PIXEL id=bb hex=AAAAAA count=99",
    "LEADERBOARD top=10",
], "Equal breadth resolved by volume, then id, with a low breadth leader."))

cases.append(emit("10_func_cross_command", "functional", [
    "LOAD id=x name=cross",
    "PIXEL id=x hex=FF8800 count=7",
    "PIXEL id=x hex=0088FF count=5",
    "PIXEL id=x hex=8800FF count=3",
    "FILTER id=x min_lum=30 max_lum=180 sort=hue top=2",
    "GENERATE id=x top=3 mode=complementary",
    "ROLLBACK id=x steps=1",
    "FILTER id=x sort=count top=5",
    "INSPECT id=x",
    "LEADERBOARD top=1",
    "LOAD id=x name=replacement",
    "PIXEL id=x hex=000000 count=1",
    "INSPECT id=x",
], "Cross-command state sharing, rollback visibility, and reset."))

capacity_lines = ["LOAD id=cap name=capacity"]
for value in range(0, 127):
    capacity_lines.append("PIXEL id=cap hex=%06X count=1" % (value * 2))
capacity_lines.extend([
    "PIXEL id=cap hex=0000FE count=1",
    "PIXEL id=cap hex=0000FF count=1",
    "INSPECT id=cap",
])

cases.append(emit("11_edge_empty", "boundary", [
    "LOAD id=empty name=none",
    "INSPECT id=empty",
    "GENERATE id=empty",
    "FILTER id=empty",
    "ROLLBACK id=empty",
    "LEADERBOARD top=3",
    "LOAD id=other name=blank",
    "LEADERBOARD",
], "Empty-photo error paths followed by valid queries."))

cases.append(emit("12_edge_thresholds", "boundary", [
    "LOAD id=t name=thresholds",
    "PIXEL id=t hex=000000 count=1",
    "PIXEL id=t hex=FFFFFF count=1",
    "PIXEL id=t hex=808080 count=1",
    "FILTER id=t min_lum=0 max_lum=0 sort=lum top=1",
    "FILTER id=t min_lum=255 max_lum=255 sort=lum top=2",
    "FILTER id=t min_lum=76 max_lum=76 sort=hex",
    "FILTER id=t min_lum=10 max_lum=9",
    "GENERATE id=t top=1 mode=dominant",
    "FILTER id=t min_lum=0 max_lum=255 sort=lum top=64",
    "PIXEL id=t hex=010101 count=100000",
    "INSPECT id=t",
] + capacity_lines, "Exact luminance bounds, inverted range, and color capacity."))

cases.append(emit("13_edge_zero_neg_extremes", "boundary", [
    "LOAD id=z name=extremes",
    "PIXEL id=z hex=000000 count=100000",
    "PIXEL id=z hex=FFFFFF count=100000",
    "PIXEL id=z hex=010101 count=99999",
    "PIXEL id=z hex=FFFFFE count=1",
    "INSPECT id=z",
    "FILTER id=z min_lum=0 max_lum=0 sort=count top=5",
    "FILTER id=z min_lum=254 max_lum=255 sort=hex top=5",
    "GENERATE id=z top=2 mode=complementary",
    "ROLLBACK id=z steps=2",
    "INSPECT id=z",
], "Zero/peak luminance, maximum sample counts, and rollback extremes."))

cases.append(emit("14_edge_single_and_ties", "boundary", [
    "LOAD id=s name=single",
    "PIXEL id=s hex=ABCDEF count=42",
    "GENERATE id=s top=32",
    "FILTER id=s top=64",
    "INSPECT id=s",
    "LOAD id=tie name=ties",
    "PIXEL id=tie hex=FF0000 count=5",
    "PIXEL id=tie hex=00FF00 count=5",
    "PIXEL id=tie hex=0000FF count=5",
    "PIXEL id=tie hex=FFFFFF count=5",
    "PIXEL id=tie hex=000000 count=5",
    "GENERATE id=tie top=5 mode=dominant",
    "FILTER id=tie sort=count top=3",
], "Single-color top limits and count ties resolved by hex."))

cases.append(emit("15_cf_early_exits", "control_flow", [
    "LOAD id=e name=early",
    "PIXEL id=e hex=112233 count=2",
    "INSPECT id=e",
    "FOO bad=1",
    "EXIT",
    "PIXEL id=e hex=FFFFFF",
    "BROKEN",
], "EXIT short-circuits all following malformed input."))

cases.append(emit("16_cf_loop_continue_break", "control_flow", [
    "",
    "LOAD id=loop name=loop",
    "PIXEL id=loop hex=000000 count=1",
    "",
    "PIXEL id=loop hex=FFFFFF count=1",
    "   ",
    "PIXEL id=loop hex=FF0000 count=2",
    "FILTER id=loop min_lum=0 max_lum=255 sort=count top=1",
    "PIXEL id=loop hex=00FF00 count=2",
    "FILTER id=loop min_lum=0 max_lum=255 sort=count top=1",
    "INSPECT id=loop",
    "GENERATE id=loop top=2",
    "ROLLBACK id=loop steps=1",
    "INSPECT id=loop",
    "QUIT",
], "Blank-line continuation and repeated stateful filter passes."))

cases.append(emit("17_err_syntax_args", "error_handling", [
    "PIXEL",
    "LOAD id=only",
    "LOAD id=bad! name=x",
    "LOAD id=x name=bad name=name",
    "LOAD id=x name=good extra",
    "LOAD id=x name=valid",
    "PIXEL id=x hex=12345 count=2",
    "PIXEL id=x hex=GGGGGG count=2",
    "PIXEL id=x hex=ABCDEF count=0",
    "PIXEL id=x hex=ABCDEF count=-3",
    "PIXEL id=x hex=ABCDEF count=1x",
    "GENERATE id=x top=0",
    "GENERATE id=x top=33",
    "GENERATE id=x top=2 mode=rainbow",
    "FILTER id=x sort=bad",
    "FILTER id=x min_lum=300",
    "FILTER id=x min_lum=200 max_lum=100",
    "ROLLBACK id=x steps=0",
    "LEADERBOARD top=65",
    "LOAD id=x name=valid",
    "PIXEL id=x hex=ABCDEF count=2",
    "INSPECT id=x",
], "Every parser and range error followed by valid recovery."))

cases.append(emit("18_err_domain_recovery", "error_handling", [
    "PIXEL id=ghost hex=ABCDEF",
    "GENERATE id=ghost",
    "FILTER id=ghost",
    "INSPECT id=ghost",
    "ROLLBACK id=ghost",
    "LOAD id=live name=live",
    "GENERATE id=live",
    "FILTER id=live",
    "ROLLBACK id=live",
    "PIXEL id=live hex=ABCDEF count=3",
    "PIXEL id=live hex=123456 count=4",
    "ROLLBACK id=live steps=2",
    "GENERATE id=live",
    "INSPECT id=live",
    "LEADERBOARD",
], "Missing/empty entity errors interleaved with state recovery."))

scale = ["LOAD id=s%02d name=photo_%02d" % (i, i) for i in range(50)]
for i in range(50):
    for j in range(10):
        scale.append("PIXEL id=s%02d hex=%06X count=%d"
                     % (i, RNG.randrange(0, 1 << 24), RNG.randrange(1, 20)))
scale.append("FILTER id=s00 sort=count top=10")
scale.append("FILTER id=s17 sort=hue top=8")
scale.append("GENERATE id=s33 top=6 mode=complementary")
for i in range(10):
    scale.append("INSPECT id=s%02d" % (i * 4))
scale.append("LEADERBOARD top=15")
scale.append("ROLLBACK id=s07 steps=3")
scale.append("LEADERBOARD top=5")
scale.append("EXIT")
cases.append(emit("19_stress_scale", "stress", scale,
                 "Fifty photos and five hundred deterministic samples."))

churn = []
for cycle in range(8):
    for i in range(9):
        churn.append("LOAD id=k%02d name=churn_%02d" % (i, i))
        for j in range(3):
            code = ((cycle + 1) * 0x111111 + i * 0x010203 + j * 0x102030) & 0xFFFFFF
            churn.append("PIXEL id=k%02d hex=%06X count=%d"
                         % (i, code, RNG.randrange(1, 9)))
        churn.append("ROLLBACK id=k%02d steps=%d" % (i, 1 + (cycle % 3)))
        churn.append("FILTER id=k%02d sort=lum top=4" % i)
    churn.append("LEADERBOARD top=6")
churn.append("INSPECT id=k00")
churn.append("QUIT")
cases.append(emit("20_stress_adversarial_churn", "stress", churn,
                 "Interleaved reset/sample/rollback/query cycles."))

manifest = {
    "schema_version": "2.0",
    "task_id": "p340_photo_color_palette_generator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(cases), "cases")
