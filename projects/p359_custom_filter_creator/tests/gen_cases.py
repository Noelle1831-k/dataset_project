"""Deterministic generator for the 20-case semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p359_custom_filter_creator"


def build_scale(rng):
    lines = []
    for index in range(60):
        width = rng.randint(1, 16)
        height = rng.randint(1, 16)
        lines.append("IMAGE im%02d %d %d %d" % (
            index, width, height, rng.randint(0, 1000000)))
    for index in range(50):
        lines.append("FILTER fx%02d %d %d %d %d" % (
            index, rng.randint(-100, 100), rng.randint(-100, 100),
            rng.randint(0, 200), rng.randint(0, 5)))
    metrics = ["mean", "range", "checksum", "median"]
    for _ in range(600):
        op = rng.randrange(6)
        image_id = "im%02d" % rng.randrange(60)
        filter_id = "fx%02d" % rng.randrange(50)
        if op == 0:
            lines.append("APPLY %s %s" % (image_id, filter_id))
        elif op == 1:
            lines.append("PREVIEW %s %s" % (image_id, filter_id))
        elif op == 2:
            lines.append("QUERY %s" % image_id)
        elif op == 3:
            lines.append("HIST %s %d" % (image_id, rng.choice([1, 2, 4, 8, 16])))
        elif op == 4:
            lines.append("RANK %s %d" % (
                rng.choice(metrics), rng.randint(1, 60)))
        else:
            lines.append("STATS")
    return lines


def build_churn(rng):
    lines = []
    metrics = ["mean", "range", "checksum", "median"]
    for index in range(45):
        image_id = "ci%02d" % index
        filter_id = "cf%02d" % index
        lines.append("IMAGE %s %d %d %d" % (
            image_id, rng.randint(1, 32), rng.randint(1, 32),
            rng.randint(0, 1000000)))
        lines.append("FILTER %s %d %d %d %d" % (
            filter_id, rng.randint(-100, 100), rng.randint(-100, 100),
            rng.randint(0, 200), rng.randint(0, 5)))
        lines.append("APPLY %s %s" % (image_id, filter_id))
        lines.append("QUERY %s" % image_id)
        lines.append("HIST %s %d" % (image_id, rng.randint(1, 16)))
        lines.append("RANK %s 3" % rng.choice(metrics))
        lines.append("UNDO")
        lines.append("UNDO")
        lines.append("UNDO")
        lines.append("STATS")
    return lines


def chosen_cases():
    rng = random.Random(2026)
    cases = []
    cases.append(("01_smoke_basic", "smoke", "\n".join([
        "IMAGE sky 4 3 12345",
        "FILTER warm 20 10 120 1",
        "PREVIEW sky warm",
        "APPLY sky warm",
        "QUERY sky",
        "STATS",
    ]), "create image and filter, preview, apply and inspect state"))
    cases.append(("02_smoke_workflow", "smoke", "\n".join([
        "IMAGE alpha 3 4 7",
        "IMAGE beta 5 2 99",
        "FILTER soft -5 15 90 2",
        "APPLY alpha soft",
        "PREVIEW beta soft",
        "QUERY alpha",
        "QUERY beta",
        "RANK mean 2",
        "HIST alpha 4",
        "UNDO",
        "STATS",
    ]), "two images, filter, rank, histogram and undo"))
    cases.append(("03_func_create_inspect", "functional", "\n".join([
        "IMAGE small 2 2 0",
        "IMAGE wide 8 1 1000000",
        "IMAGE tall 1 9 42",
        "IMAGE square 5 5 777",
        "FILTER neutral 0 0 100 0",
        "FILTER cool -30 -20 70 1",
        "PREVIEW small neutral",
        "PREVIEW wide cool",
        "QUERY tall",
        "HIST square 8",
        "STATS",
    ]), "image and filter creation with neutral presets and inspection"))
    cases.append(("04_func_apply_query", "functional", "\n".join([
        "IMAGE photo 6 4 2024",
        "FILTER boost 35 25 150 1",
        "FILTER fade -40 -35 40 2",
        "APPLY photo boost",
        "QUERY photo",
        "APPLY photo fade",
        "QUERY photo",
        "PREVIEW photo boost",
        "STATS",
    ]), "sequential apply mutations with changed metrics"))
    cases.append(("05_func_preview_pure", "functional", "\n".join([
        "IMAGE base 7 3 31415",
        "FILTER sharp 0 40 200 0",
        "FILTER dreamy 10 -10 60 3",
        "QUERY base",
        "PREVIEW base sharp",
        "QUERY base",
        "PREVIEW base dreamy",
        "QUERY base",
        "STATS",
    ]), "preview must not mutate pixels or counters"))
    cases.append(("06_func_hist_bins", "functional", "\n".join([
        "IMAGE grain 16 16 90125",
        "FILTER probe 0 0 100 0",
        "APPLY grain probe",
        "HIST grain 1",
        "HIST grain 2",
        "HIST grain 4",
        "HIST grain 8",
        "HIST grain 16",
    ]), "histogram bucket aggregation across bin counts"))
    cases.append(("07_func_rank_order", "functional", "\n".join([
        "IMAGE r1 2 2 1",
        "IMAGE r2 3 3 2",
        "IMAGE r3 4 2 3",
        "IMAGE r4 1 1 4",
        "IMAGE r5 5 1 5",
        "FILTER heavy 60 50 0 5",
        "APPLY r2 heavy",
        "APPLY r4 heavy",
        "RANK mean 5",
        "RANK range 3",
        "RANK checksum 100",
        "RANK median 2",
        "RANK mean 8",
    ]), "ranking by four metrics with distinct values and clamping"))
    cases.append(("08_func_undo_stack", "functional", "\n".join([
        "IMAGE u1 2 3 11",
        "IMAGE u2 3 2 22",
        "FILTER uf1 10 20 110 1",
        "FILTER uf2 -10 -20 80 0",
        "APPLY u1 uf1",
        "APPLY u2 uf2",
        "QUERY u1",
        "UNDO",
        "QUERY u2",
        "UNDO",
        "QUERY u1",
        "UNDO",
        "UNDO",
        "STATS",
    ]), "LIFO undo across apply, filter and image creation"))
    cases.append(("09_func_undo_apply", "functional", "\n".join([
        "IMAGE edit 5 5 555",
        "FILTER tone 15 -5 130 1",
        "APPLY edit tone",
        "QUERY edit",
        "UNDO",
        "QUERY edit",
        "APPLY edit tone",
        "APPLY edit tone",
        "QUERY edit",
        "UNDO",
        "UNDO",
        "QUERY edit",
    ]), "repeated apply and rollback restores exact pixels"))
    cases.append(("10_func_cross_state", "functional", "\n".join([
        "IMAGE c1 4 4 101",
        "IMAGE c2 2 6 202",
        "FILTER f1 25 10 180 0",
        "FILTER f2 -15 30 75 2",
        "APPLY c1 f1",
        "APPLY c2 f2",
        "APPLY c1 f2",
        "HIST c1 3",
        "RANK checksum 2",
        "UNDO",
        "QUERY c1",
        "RANK mean 2",
        "STATS",
        "UNDO",
        "STATS",
    ]), "cross-command state shared by apply, rank, hist and undo"))
    cases.append(("11_edge_empty", "boundary", "\n   \n\t\n", "empty and whitespace-only input"))
    cases.append(("12_edge_thresholds", "boundary", "\n".join([
        "IMAGE t1 1 1 0",
        "IMAGE t2 16 16 1000000",
        "FILTER lo -100 -100 0 0",
        "FILTER hi 100 100 200 5",
        "APPLY t1 lo",
        "PREVIEW t2 hi",
        "HIST t1 1",
        "HIST t2 16",
        "RANK range 1",
        "RANK mean 99",
    ]), "inclusive parameter boundaries exactly at limits"))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "\n".join([
        "IMAGE one 1 1 0",
        "IMAGE neg 3 2 1000000",
        "FILTER flat -100 -100 0 5",
        "FILTER dark -100 0 200 0",
        "APPLY one flat",
        "QUERY one",
        "APPLY neg dark",
        "QUERY neg",
        "PREVIEW neg flat",
        "HIST neg 2",
        "STATS",
    ]), "negative brightness, contrast extremes and zero seed"))
    cases.append(("14_edge_single_and_ties", "boundary", "\n".join([
        "IMAGE a1 1 1 5",
        "IMAGE a2 1 1 5",
        "IMAGE b1 1 1 6",
        "RANK mean 1",
        "RANK mean 2",
        "RANK median 3",
        "RANK checksum 10",
        "UNDO",
        "RANK checksum 10",
        "HIST a1 4",
    ]), "identical single-pixel images force identifier tie-breaks"))
    cases.append(("15_cf_early_exits", "control_flow", "\n".join([
        "",
        "IMAGE keep 2 2 8",
        "BOGUS command",
        "QUERY missing",
        "FILTER bad 0 0 100 0",
        "QUERY keep",
        "UNDO",
        "STATS",
        "QUIT",
        "IMAGE after 2 2 9",
        "STATS",
    ]), "unknown command and QUIT early exit with trailing input"))
    cases.append(("16_cf_loop_continue_break", "control_flow", "\n".join([
        "IMAGE loop 3 3 123",
        "FILTER f 5 5 100 0",
        "",
        "APPLY loop f",
        "",
        "PREVIEW loop f",
        "QUERY loop",
        "UNDO",
        "QUERY loop",
        "APPLY loop f",
        "APPLY loop f",
        "HIST loop 4",
        "RANK mean 1",
        "UNDO",
        "UNDO",
        "STATS",
        "",
        "QUIT",
    ]), "blank-line scanning, repeated cycles and QUIT break"))
    cases.append(("17_err_syntax_args", "error_handling", "\n".join([
        "IMAGE",
        "IMAGE x 2",
        "IMAGE x y 2 5",
        "IMAGE bad! 2 2 1",
        "IMAGE ok 2 2 3",
        "FILTER",
        "FILTER f 1 2",
        "FILTER f 1 2 3 4",
        "FILTER f 1.5 2 100 0",
        "FILTER g 0 0 100 0",
        "APPLY ok",
        "APPLY ok g extra",
        "QUERY",
        "QUERY ok",
        "UNDO x",
        "STATS extra",
        "RANK blur 2",
        "RANK mean 0",
        "STATS",
    ]), "token-count, identifier and integer syntax errors with recovery"))
    cases.append(("18_err_domain_recovery", "error_handling", "\n".join([
        "UNDO",
        "IMAGE big 64 17 1",
        "IMAGE zero 0 2 1",
        "IMAGE tall 1 65 1",
        "IMAGE negseed 2 2 -1",
        "IMAGE bigseed 2 2 1000001",
        "FILTER f1 -101 0 100 0",
        "FILTER f2 0 101 100 0",
        "FILTER f3 0 0 201 0",
        "FILTER f4 0 0 100 6",
        "IMAGE good 4 2 17",
        "FILTER goodf 10 20 110 1",
        "APPLY good goodf",
        "HIST good 0",
        "HIST good 17",
        "IMAGE good 4 2 18",
        "FILTER goodf 0 0 100 0",
        "PREVIEW good missing",
        "RANK mean 1001",
        "RANK bogus 1",
        "QUERY good",
        "STATS",
    ]), "domain range violations, duplicates and missing ids with recovery"))
    cases.append(("19_stress_scale", "stress", "\n".join(build_scale(rng)),
                  "710 deterministic commands over 60 images and 50 filters"))
    cases.append(("20_stress_adversarial_churn", "stress", "\n".join(build_churn(rng)),
                  "450 interleaved create/apply/query/hist/rank/undo/stat cycles"))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, text, description in chosen_cases():
        in_name = "cases/%s.in" % case_id
        out_name = "cases/%s.out" % case_id
        path = os.path.join(HERE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
            if text and not text.endswith("\n"):
                handle.write("\n")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
