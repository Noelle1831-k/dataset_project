"""Deterministic case generator for Photo Filter Mixer."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def make_case(case_id, tag, lines, description):
    """Materialize one .in file and return its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_functional():
    """Hand-authored functional and boundary records."""
    cases = []
    cases.append(make_case("01_smoke_basic", "smoke", [
        "DEFINE ember WARM 5000 30 10 -5",
        "LOAD photo_a 640 480 100 120 80",
        "APPLY photo_a ember 5000",
        "INSPECT photo_a",
        "SEARCH ALL 0",
        "EXIT",
    ], "single preset, image, layer, inspect, and catalog search"))
    cases.append(make_case("02_smoke_workflow", "smoke", [
        "# compact end-to-end recipe",
        "DEFINE ice COOL 7000 -10 5 25",
        "DEFINE pop VIVID 4000 20 15 10",
        "LOAD hero 800 600 40 70 110",
        "APPLY hero ice 6000",
        "APPLY hero pop 3500",
        "INSPECT hero",
        "ADJUST hero 2 8000",
        "SEARCH COOL 0",
        "ROLLBACK 1",
        "INSPECT hero",
        "QUIT",
        "INSPECT hero",
    ], "apply two filters, tune, search, undo, and terminate"))
    cases.append(make_case("03_func_define_update", "functional", [
        "DEFINE warm_a WARM 8000 20 -10 5",
        "DEFINE cool_b COOL 8000 -5 0 15",
        "DEFINE warm_c WARM 3000 10 10 10",
        "DEFINE warm_a WARM 6000 25 -15 8",
        "SEARCH ALL 5000",
        "SEARCH WARM 0",
        "SEARCH VIVID 0",
    ], "preset replacement plus category and strength predicates"))
    cases.append(make_case("04_func_load_inspect", "functional", [
        "LOAD full 100 50 255 0 128",
        "LOAD black 1 1 0 0 0",
        "LOAD white 4096 4096 255 255 255",
        "INSPECT full",
        "INSPECT black",
        "INSPECT white",
        "SEARCH MONO 0",
    ], "base image variants and empty inspection metrics"))
    cases.append(make_case("05_func_apply_stack", "functional", [
        "DEFINE cool COOL 10000 -12 -4 20",
        "DEFINE mono MONO 5000 12 12 12",
        "DEFINE punch VIVID 7500 30 -15 -20",
        "LOAD scene 1920 1080 90 110 130",
        "APPLY scene cool 10000",
        "APPLY scene mono 4000",
        "APPLY scene punch 2500",
        "INSPECT scene",
        "SEARCH ALL 5000",
    ], "three-layer composition with mixed signed effects"))
    cases.append(make_case("06_func_adjust_remove", "functional", [
        "DEFINE a WARM 6000 20 0 -10",
        "DEFINE b COOL 6000 -10 10 20",
        "DEFINE c VIVID 3000 5 5 5",
        "LOAD edit 300 200 80 80 80",
        "APPLY edit a 5000",
        "APPLY edit b 5000",
        "APPLY edit c 5000",
        "ADJUST edit 2 9000",
        "INSPECT edit",
        "ADJUST edit 2 0",
        "APPLY edit a 1000",
        "INSPECT edit",
        "ADJUST edit 2 0",
        "ADJUST edit 2 0",
        "INSPECT edit",
    ], "in-place mix changes and slot removal with shifting indices"))
    cases.append(make_case("07_func_search", "functional", [
        "DEFINE d WARM 9000 1 2 3",
        "DEFINE b COOL 9000 -1 -2 -3",
        "DEFINE a MONO 9000 0 0 0",
        "DEFINE c VIVID 5500 4 4 4",
        "DEFINE e WARM 1000 0 0 0",
        "LOAD search_img 20 20 10 20 30",
        "APPLY search_img d 10000",
        "APPLY search_img a 5000",
        "SEARCH ALL 9000",
        "SEARCH ALL 5500",
        "SEARCH ALL 10000",
        "SEARCH WARM 1000",
        "SEARCH COOL 0",
    ], "multi-key sorting, ties, thresholds, and live usage counts"))
    cases.append(make_case("08_func_rollback_chain", "functional", [
        "DEFINE base WARM 5000 10 10 10",
        "LOAD shot 10 10 50 50 50",
        "APPLY shot base 10000",
        "ADJUST shot 1 2500",
        "DEFINE base COOL 9000 -10 -10 20",
        "INSPECT shot",
        "ROLLBACK 2",
        "INSPECT shot",
        "ROLLBACK 1",
        "SEARCH ALL 0",
        "INSPECT shot",
        "ROLLBACK 99",
        "SEARCH ALL 0",
    ], "LIFO snapshots across filter replacement, layer changes, and image creation"))
    cases.append(make_case("09_func_cross_state", "functional", [
        "DEFINE tint WARM 5000 10 5 -5",
        "LOAD one 5 5 100 100 100",
        "LOAD two 7 9 200 150 100",
        "APPLY one tint 5000",
        "APPLY one tint 5000",
        "APPLY two tint 10000",
        "SEARCH ALL 0",
        "DEFINE tint COOL 8000 -12 4 18",
        "SEARCH ALL 0",
        "ADJUST two 1 0",
        "SEARCH ALL 0",
        "INSPECT one",
        "INSPECT two",
    ], "catalog usage recomputed after preset edits and layer removal"))
    cases.append(make_case("10_func_layers_revision", "functional", [
        "DEFINE f1 VIVID 1000 1 1 1",
        "DEFINE f2 WARM 2000 2 2 2",
        "LOAD stack 4 4 10 20 30",
        "APPLY stack f1 1000",
        "APPLY stack f2 2000",
        "APPLY stack f1 3000",
        "APPLY stack f2 4000",
        "ADJUST stack 1 9000",
        "ADJUST stack 4 0",
        "INSPECT stack",
        "ROLLBACK 2",
        "INSPECT stack",
    ], "ordered layers, revisions, and replayed removal"))
    cases.append(make_case("11_edge_empty", "boundary", [
        "",
        "   ",
        "# comments and blank lines are ignored",
        "\t# tabbed comment",
        "EXIT",
        "SEARCH ALL 0",
        "DEFINE never WARM 1 0 0 0",
    ], "empty and comment-only stream terminated by EXIT"))
    cases.append(make_case("12_edge_thresholds", "boundary", [
        "DEFINE zero WARM 0 10 20 30",
        "DEFINE max COOL 10000 -30 -20 -10",
        "SEARCH ALL 0",
        "SEARCH ALL 9999",
        "SEARCH ALL 10000",
        "LOAD t 8 8 128 128 128",
        "APPLY t zero 10000",
        "APPLY t max 1",
        "INSPECT t",
        "ADJUST t 1 1",
        "ADJUST t 2 9999",
        "INSPECT t",
        "ADJUST t 1 0",
        "ADJUST t 1 10000",
        "INSPECT t",
        "ROLLBACK 1",
        "INSPECT t",
    ], "inclusive strength boundaries and mix 0/1/9999/10000 sweeps"))
    cases.append(make_case("13_edge_zero_neg_extremes", "boundary", [
        "DEFINE neg WARM 10000 -255 -1 -2",
        "DEFINE pos COOL 10000 255 1 2",
        "LOAD dark 1 1 0 0 0",
        "LOAD bright 1 1 255 255 255",
        "APPLY dark neg 3333",
        "APPLY bright pos 10000",
        "INSPECT dark",
        "INSPECT bright",
        "ADJUST dark 1 10000",
        "INSPECT dark",
        "SEARCH ALL 0",
    ], "signed floor behavior, channel clamping at 0 and 255, extreme shifts"))
    cases.append(make_case("14_edge_single_and_ties", "boundary", [
        "DEFINE zeta WARM 5000 1 2 3",
        "DEFINE alpha WARM 5000 -1 -2 -3",
        "DEFINE middle COOL 5000 0 0 0",
        "LOAD only 1 1 64 64 64",
        "APPLY only alpha 10000",
        "INSPECT only",
        "SEARCH ALL 5000",
        "ADJUST only 1 0",
        "INSPECT only",
        "ROLLBACK 1",
        "INSPECT only",
    ], "single-image metrics and deterministic identifier tie-breaking"))
    cases.append(make_case("15_cf_early_exits", "control_flow", [
        "DEFINE early WARM 1000 1 1 1",
        "LOAD stop 2 2 1 2 3",
        "APPLY stop early 5000",
        "INSPECT stop",
        "EXIT trailing tokens are ignored",
        "LOAD unreachable 1 1 0 0 0",
        "BROKEN",
        "ROLLBACK 9",
    ], "EXIT short-circuits the remaining stream"))
    cases.append(make_case("16_cf_loop_continue_break", "control_flow", [
        "",
        "   # skip this line",
        "DEFINE a WARM 1 1 1 1",
        "\t",
        "DEFINE b COOL 2 2 2 2",
        "LOAD loop 3 3 0 0 0",
        "APPLY loop a 2000",
        "ADJUST loop 1 7000",
        "INSPECT loop",
        "SEARCH ALL 0",
        "ROLLBACK 1",
        "ROLLBACK 1",
        "INSPECT loop",
        "QUIT",
        "DEFINE hidden MONO 9 9 9 9",
    ], "blank/comment skipping, alternating updates, EOF and QUIT"))
    cases.append(make_case("17_cf_guard_order", "control_flow", [
        "LOAD guarded 2 2 10 10 10",
        "APPLY ghost absent 0",
        "APPLY guarded absent 0",
        "APPLY guarded absent 5000",
        "ADJUST ghost 1 0",
        "ADJUST guarded 9 0",
        "ADJUST guarded 1 10001",
        "SEARCH WRONG 0",
        "SEARCH ALL 10001",
        "SEARCH ALL 0",
        "ADJUST guarded 1 0",
        "INSPECT guarded",
    ], "guard clauses resolve entity, slot, range, and category checks in order"))
    cases.append(make_case("18_err_syntax_args", "error_handling", [
        "NOPE",
        "DEFINE",
        "DEFINE f WARM 5000 1 2 3 extra",
        "DEFINE bad! WARM 5000 1 2 3",
        "DEFINE this_identifier_is_far_too_long WARM 1 0 0 0",
        "DEFINE d WARM 5000 5.0 2 3",
        "DEFINE d WARM --1 1 2 3",
        "DEFINE d WARM 10001 1 2 3",
        "LOAD",
        "LOAD x 0 10 0 0 0",
        "LOAD x 4097 1 0 0 0",
        "LOAD x 1 1 256 0 0",
        "LOAD x 1 1 1 2 3 4",
        "APPLY x f",
        "ADJUST x 1 5000 extra",
        "ROLLBACK",
        "ROLLBACK 0",
        "ROLLBACK 1000001",
        "DEFINE good WARM 1000 1 1 1",
        "LOAD good 2 2 0 0 0",
        "APPLY good good 1",
        "INSPECT good",
    ], "unknown commands, arity errors, malformed numbers, bounds, and recovery"))
    cases.append(make_case("19_err_domain_recovery", "error_handling", [
        "DEFINE fill WARM 1000 1 1 1",
        "LOAD dup 1 1 0 0 0",
        "LOAD dup 2 2 1 1 1",
        "APPLY missing fill 1",
        "APPLY dup missing 1",
        "ADJUST missing 1 1",
        "ADJUST dup 1 1",
        "ADJUST dup 0 1",
        "SEARCH BAD 0",
        "SEARCH ALL 0",
        "DEFINE fill COOL 2000 2 2 2",
        "LOAD dup 2 2 1 1 1",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "APPLY dup fill 5000",
        "ADJUST dup 99 1",
        "SEARCH ALL 0",
        "ROLLBACK 2",
        "INSPECT dup",
        "DEFINE recovery MONO 1000 0 0 0",
        "APPLY dup recovery 10000",
        "INSPECT dup",
    ], "missing IDs, duplicate load, 16-layer cap, rollback, and valid recovery"))
    return cases


def build_stress_scale():
    """Large catalog/image workload with hundreds of deterministic commands."""
    lines = []
    filters = []
    for i in range(30):
        fid = "sf" + str(i)
        cat = ["WARM", "COOL", "MONO", "VIVID"][i % 4]
        strength = RNG.randrange(0, 10001)
        dr = RNG.randrange(-255, 256)
        dg = RNG.randrange(-255, 256)
        db = RNG.randrange(-255, 256)
        lines.append("DEFINE %s %s %d %d %d %d" % (fid, cat, strength, dr, dg, db))
        filters.append(fid)
    images = []
    for i in range(18):
        iid = "si" + str(i)
        lines.append("LOAD %s %d %d %d %d %d" % (
            iid, RNG.randrange(1, 4097), RNG.randrange(1, 4097),
            RNG.randrange(0, 256), RNG.randrange(0, 256), RNG.randrange(0, 256)))
        images.append(iid)
    for iid in images:
        for _ in range(6):
            lines.append("APPLY %s %s %d" % (
                iid, filters[RNG.randrange(0, len(filters))], RNG.randrange(1, 10001)))
    for _ in range(430):
        kind = RNG.randrange(10)
        iid = images[RNG.randrange(0, len(images))]
        if kind < 3:
            lines.append("APPLY %s %s %d" % (
                iid, filters[RNG.randrange(0, len(filters))], RNG.randrange(1, 10001)))
        elif kind < 5:
            lines.append("ADJUST %s %d %d" % (
                iid, RNG.randrange(1, 17), RNG.randrange(0, 10001)))
        elif kind == 5:
            lines.append("INSPECT %s" % iid)
        elif kind == 6:
            lines.append("SEARCH %s %d" % (
                ["ALL", "WARM", "COOL", "MONO", "VIVID"][RNG.randrange(0, 5)],
                RNG.randrange(0, 10001)))
        elif kind == 7:
            lines.append("ROLLBACK %d" % RNG.randrange(1, 4))
        elif kind == 8:
            lines.append("DEFINE sf%d %s %d %d %d %d" % (
                RNG.randrange(0, 30),
                ["WARM", "COOL", "MONO", "VIVID"][RNG.randrange(0, 4)],
                RNG.randrange(0, 10001), RNG.randrange(-255, 256),
                RNG.randrange(-255, 256), RNG.randrange(-255, 256)))
        else:
            lines.append("INSPECT %s" % images[RNG.randrange(0, len(images))])
    lines.extend(["SEARCH ALL 0", "INSPECT si0", "ROLLBACK 5", "SEARCH MONO 0"])
    return make_case("20_stress_scale", "stress", lines,
                     "30 presets, 18 images, layered workload, aggregate searches, and undo")


def build_stress_churn():
    """Interleaved mutation/query churn with deliberate bad-command recovery."""
    lines = []
    filters = []
    images = []
    for i in range(12):
        fid = "cf" + str(i)
        lines.append("DEFINE %s %s %d %d %d %d" % (
            fid, ["WARM", "COOL", "MONO", "VIVID"][i % 4],
            RNG.randrange(0, 10001), RNG.randrange(-255, 256),
            RNG.randrange(-255, 256), RNG.randrange(-255, 256)))
        filters.append(fid)
    for i in range(8):
        iid = "ci" + str(i)
        lines.append("LOAD %s %d %d %d %d %d" % (
            iid, RNG.randrange(10, 300), RNG.randrange(10, 300),
            RNG.randrange(0, 256), RNG.randrange(0, 256), RNG.randrange(0, 256)))
        images.append(iid)
    for iid in images:
        for _ in range(5):
            lines.append("APPLY %s %s %d" % (
                iid, filters[RNG.randrange(0, len(filters))], RNG.randrange(1, 10001)))
    for step in range(520):
        iid = images[RNG.randrange(0, len(images))]
        pick = RNG.randrange(12)
        if pick < 3:
            lines.append("APPLY %s %s %d" % (
                iid, filters[RNG.randrange(0, len(filters))], RNG.randrange(1, 10001)))
        elif pick < 5:
            lines.append("ADJUST %s %d %d" % (iid, RNG.randrange(1, 7), RNG.randrange(0, 10001)))
        elif pick == 5:
            lines.append("INSPECT %s" % iid)
        elif pick == 6:
            lines.append("SEARCH %s %d" % (
                ["ALL", "WARM", "COOL", "MONO", "VIVID"][RNG.randrange(0, 5)],
                RNG.randrange(0, 10001)))
        elif pick == 7:
            lines.append("ROLLBACK %d" % RNG.randrange(1, 6))
        elif pick == 8:
            lines.append("DEFINE cf%d %s %d %d %d %d" % (
                RNG.randrange(0, 12), ["WARM", "COOL", "MONO", "VIVID"][RNG.randrange(0, 4)],
                RNG.randrange(0, 10001), RNG.randrange(-255, 256),
                RNG.randrange(-255, 256), RNG.randrange(-255, 256)))
        elif pick == 9:
            bad = RNG.randrange(4)
            if bad == 0:
                lines.append("APPLY nope %s 1" % filters[RNG.randrange(0, 12)])
            elif bad == 1:
                lines.append("ADJUST %s 99 1" % iid)
            elif bad == 2:
                lines.append("SEARCH ALL 10001")
            else:
                lines.append("ROLLBACK 0")
            lines.append("INSPECT %s" % iid)
        elif pick == 10:
            lines.append("ADJUST %s %d 0" % (iid, RNG.randrange(1, 6)))
        else:
            lines.append("SEARCH WARM 0")
    lines.extend(["INSPECT ci0", "SEARCH ALL 0", "ROLLBACK 1", "INSPECT ci0"])
    return make_case("21_stress_adversarial_churn", "stress", lines,
                     "interleaved define/load/apply/adjust/remove/search/rollback and recovery")


def main():
    """Write all case inputs and the versioned manifest."""
    cases = build_functional()
    cases.append(build_stress_scale())
    cases.append(build_stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p389_photo_filter_mixer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
