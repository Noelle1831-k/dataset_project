"""Deterministic semantic-preservation case generator for p386."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = []
STYLES = ["grid", "dots", "stripes", "checker", "weave"]
COLORS = ["#112233", "#AABBCC", "#FF8800", "teal", "ink", "#0F0F0F"]


def add(cid, tag, desc, text):
    CASES.append({"id": cid, "tag": tag, "description": desc, "text": text.rstrip("\n") + "\n"})


def smoke():
    add("01_smoke_basic", "smoke", "canvas, pattern layer, shape and summary",
        "INIT 640 480\nLAYER 1 dots #FF8800 8 7500 2\nELEM 5 1 120 80 160 120\nREPORT\nRANK 1\nQUIT")
    add("02_smoke_workflow", "smoke", "three layers with element edits and rollback",
        "\n".join([
            "INIT 1200 900",
            "LAYER 1 grid #112233 12 6000 3",
            "LAYER 2 stripes teal 20 8000 5",
            "LAYER 3 checker #AABBCC 6 10000 1",
            "ELEM 10 1 100 100 320 240",
            "ELEM 11 2 500 250 400 300",
            "MOVE 10 160 140",
            "REPORT",
            "DEL layer 2",
            "RANK 3",
            "UNDO",
            "REPORT",
            "QUIT",
        ]))


def functional():
    add("03_func_styles", "functional", "every motif style with distinct tiling parameters",
        "\n".join([
            "INIT 720 540",
            "LAYER 1 grid #112233 9 2500 2",
            "LAYER 2 dots #AABBCC 4 5000 1",
            "LAYER 3 stripes teal 16 7200 6",
            "LAYER 4 checker ink 11 10000 3",
            "LAYER 5 weave #0F0F0F 32 300 9",
            "REPORT",
            "RANK 5",
        ]))
    add("04_func_elem_geometry", "functional", "edge hugging and overlapping rectangles",
        "\n".join([
            "INIT 800 600",
            "LAYER 1 dots #FF8800 10 9000 4",
            "ELEM 20 1 0 0 800 600",
            "ELEM 21 1 0 0 400 300",
            "ELEM 22 1 400 300 400 300",
            "ELEM 23 1 100 100 250 250",
            "ELEM 24 1 700 500 100 100",
            "REPORT",
            "RANK 1",
            "MOVE 23 300 200",
            "REPORT",
        ]))
    add("05_func_move_undo", "functional", "move sequence replayed backwards by undo",
        "\n".join([
            "INIT 900 700",
            "LAYER 1 weave #112233 18 6500 2",
            "ELEM 30 1 50 60 200 150",
            "MOVE 30 150 160",
            "MOVE 30 250 260",
            "MOVE 30 350 360",
            "REPORT",
            "UNDO",
            "UNDO",
            "REPORT",
            "UNDO",
            "RANK 1",
            "REPORT",
        ]))
    add("06_func_del_cascade", "functional", "layer deletion cascades elements and undo restores",
        "\n".join([
            "INIT 1000 800",
            "LAYER 1 grid #112233 14 7000 3",
            "LAYER 2 stripes teal 22 4500 5",
            "ELEM 40 1 10 20 300 200",
            "ELEM 41 1 500 400 300 200",
            "ELEM 42 2 100 100 500 300",
            "DEL layer 1",
            "REPORT",
            "UNDO",
            "REPORT",
            "DEL elem 42",
            "REPORT",
            "UNDO",
            "REPORT",
        ]))
    add("07_func_rank_ties", "functional", "score, opacity and id tie breaking",
        "\n".join([
            "INIT 600 600",
            "LAYER 9 grid #112233 10 5000 2",
            "LAYER 4 dots #AABBCC 10 5000 2",
            "LAYER 7 stripes teal 10 5000 2",
            "LAYER 2 checker ink 10 9000 2",
            "RANK 4",
            "RANK 99",
            "ELEM 50 2 0 0 100 600",
            "RANK 2",
        ]))
    add("08_func_report_median", "functional", "odd and even layer counts change the median",
        "\n".join([
            "INIT 500 400",
            "LAYER 1 grid #112233 8 1000 2",
            "LAYER 2 dots #AABBCC 8 4000 2",
            "LAYER 3 stripes teal 8 8000 2",
            "REPORT",
            "LAYER 4 checker ink 8 10000 2",
            "REPORT",
            "ELEM 60 1 0 0 500 400",
            "REPORT",
            "DEL layer 3",
            "REPORT",
        ]))
    add("09_func_cross_command", "functional", "reinitialisation clears state and history",
        "\n".join([
            "INIT 300 200",
            "LAYER 1 grid #112233 7 5000 3",
            "ELEM 70 1 10 10 100 80",
            "REPORT",
            "INIT 300 200",
            "REPORT",
            "UNDO",
            "LAYER 1 dots #AABBCC 5 2500 1",
            "REPORT",
            "RANK 1",
            "INIT 800 600",
            "LAYER 2 weave teal 40 9999 11",
            "REPORT",
        ]))
    add("10_func_occlusion_union", "functional", "rectangle union subtracts from pattern area",
        "\n".join([
            "INIT 1024 768",
            "LAYER 1 checker #0F0F0F 24 10000 5",
            "ELEM 80 1 0 0 512 384",
            "ELEM 81 1 0 0 768 576",
            "ELEM 82 1 512 384 512 384",
            "ELEM 83 1 300 200 400 300",
            "ELEM 84 1 700 500 200 200",
            "REPORT",
            "DEL elem 81",
            "REPORT",
            "UNDO",
            "REPORT",
        ]))


def boundary():
    add("11_edge_empty", "boundary", "blank lines and whitespace produce no output",
        "\n   \n\t\n  \n")
    add("12_edge_thresholds", "boundary", "minimum and maximum accepted parameters",
        "\n".join([
            "INIT 1 1",
            "LAYER 1 grid #112233 1 0 1",
            "REPORT",
            "INIT 4096 4096",
            "LAYER 2 dots #AABBCC 64 10000 16",
            "REPORT",
            "LAYER 3 stripes teal 1 5000 1",
            "ELEM 90 2 4095 4095 1 1",
            "ELEM 91 2 0 0 4096 1",
            "MOVE 90 0 4095",
            "MOVE 90 4095 4095",
            "ELEM 92 3 0 0 4096 4096",
            "RANK 2",
        ]))
    add("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized integers",
        "\n".join([
            "INIT 0 10",
            "INIT -5 10",
            "INIT 10 0",
            "INIT 9999999999 10",
            "INIT 4096 4096",
            "LAYER -1 grid #112233 5 5000 1",
            "LAYER 1 grid #112233 0 5000 1",
            "LAYER 2 grid #112233 65 5000 1",
            "LAYER 3 grid #112233 5 -1 1",
            "LAYER 4 grid #112233 5 5000 0",
            "LAYER 5 grid #112233 5 5000 17",
            "LAYER +0006 grid #112233 2 0 1",
            "ELEM +0007 6 -0 -0 1 1",
            "REPORT",
            "RANK 6",
        ]))
    add("14_edge_single_and_ties", "boundary", "single layer, oversized k and equal scores",
        "\n".join([
            "INIT 400 300",
            "LAYER 8 stripes #112233 10 5000 2",
            "RANK 1",
            "RANK 900",
            "REPORT",
            "LAYER 3 checker teal 10 5000 2",
            "LAYER 5 grid ink 10 5000 2",
            "RANK 3",
            "RANK 1",
            "UNDO",
            "UNDO",
            "REPORT",
        ]))
    add("21_boundary_capacity", "boundary", "layer and element capacity limits",
        "\n".join(
            ["INIT 300 200"] +
            ["LAYER {} grid #112233 5 5000 2".format(i) for i in range(1, 34)] +
            ["REPORT"] +
            ["ELEM {} 1 {} {} 10 10".format(100 + i, i * 5, i * 5) for i in range(0, 129)] +
            ["REPORT", "DEL layer 1", "DEL layer 2", "REPORT", "UNDO", "UNDO", "REPORT"]))
    add("22_history_cap", "control_flow", "history keeps only the newest 64 actions",
        "\n".join(
            ["INIT 400 300"] +
            ["LAYER {} dots #AABBCC 6 5000 2".format(i) for i in range(1, 11)] +
            ["ELEM {} {} {} {} 20 20".format(200 + i, 1 + (i % 10), i * 3, i * 2) for i in range(0, 10)] +
            ["MOVE {} {} {}".format(200 + (i % 10), i * 4, i * 5) for i in range(0, 60)] +
            ["UNDO" for _ in range(70)] +
            ["REPORT", "RANK 2"]))


def control_flow():
    add("15_cf_early_exits", "control_flow", "state guards fire before any argument parsing",
        "\n".join([
            "LAYER 1 grid #112233 5 5000 1",
            "ELEM 1 1 0 0 10 10",
            "MOVE 1 5 5",
            "DEL elem 1",
            "RANK 2",
            "REPORT",
            "UNDO",
            "INIT 500 400",
            "LAYER 1 grid #112233 10 5000 1",
            "UNDO",
            "UNDO",
            "UNDO",
            "REPORT",
            "QUIT",
        ]))
    add("16_cf_loop_continue_break", "control_flow", "many overlapping rectangles drive union merging",
        "\n".join(
            ["INIT 900 700", "LAYER 1 dots #112233 15 8000 2",
             "LAYER 2 stripes teal 25 3000 6"] +
            ["ELEM {} {} {} {} 180 140".format(300 + i, 1 + (i % 2), (i * 37) % 700,
                                              (i * 53) % 560) for i in range(0, 24)] +
            ["REPORT", "RANK 2", "DEL layer 2", "REPORT", "UNDO", "REPORT"]))


def errors():
    add("17_err_syntax_args", "error_handling", "unknown commands, arity and token validation",
        "\n".join([
            "BOGUS",
            "INIT",
            "INIT 10",
            "INIT 10 20 30",
            "init 10 20",
            "layer 1 grid #112233 5 5000 1",
            "LAYER 1 square #112233 5 5000 1",
            "LAYER 1 grid $bad 5 5000 1",
            "LAYER 1 grid #112233 5 5000",
            "LAYER 1 grid #112233 5 5000 1 extra",
            "ELEM 1",
            "ELEM 1 1 0 0 10",
            "MOVE 1 2 3 4",
            "DEL shape 5",
            "REPORT extra",
            "RANK 1 2",
            "UNDO extra",
            "INIT 100 100",
            "LAYER 1 grid #112233 5 5000 1",
            "REPORT",
        ]))
    add("18_err_domain_recovery", "error_handling", "duplicates, missing ids and domain errors then recovery",
        "\n".join([
            "INIT 600 400",
            "LAYER 1 grid #112233 5 5000 1",
            "LAYER 1 dots #AABBCC 5 5000 1",
            "ELEM 10 99 0 0 10 10",
            "ELEM 10 1 0 0 10 10",
            "ELEM 10 1 20 20 10 10",
            "ELEM 11 1 599 399 2 2",
            "ELEM 12 1 -1 0 10 10",
            "ELEM 13 1 0 0 0 10",
            "MOVE 99 5 5",
            "DEL elem 99",
            "DEL layer 99",
            "RANK 0",
            "RANK -1",
            "RANK 2",
            "UNDO",
            "UNDO",
            "UNDO",
            "REPORT",
            "LAYER 2 dots #AABBCC 5 5000 1",
            "ELEM 20 2 5 5 30 30",
            "MOVE 10 50 60",
            "RANK 2",
        ]))


def stress():
    add("19_stress_scale", "stress", "seeded 700 command scale workload", scale_text())
    add("20_stress_adversarial_churn", "stress", "interleaved churn with undo and queries", churn_text())


def scale_text():
    rng = random.Random(2026)
    lines = ["INIT 1920 1080"]
    layers = []
    elems = {}
    next_lid = 1
    next_eid = 1
    for step in range(700):
        pick = rng.randint(1, 100)
        if pick <= 16 and len(layers) < 32 and next_lid <= 9999:
            size = rng.choice([2, 3, 5, 8, 12, 16, 24, 40, 64])
            lines.append("LAYER {} {} {} {} {} {}".format(
                next_lid, rng.choice(STYLES), rng.choice(COLORS), size,
                rng.choice([0, 1500, 4000, 5000, 7500, 9000, 10000]), rng.randint(1, 16)))
            layers.append(next_lid)
            next_lid += 1
        elif pick <= 38 and layers and len(elems) < 128 and next_eid <= 99999:
            w = rng.randint(1, 900)
            h = rng.randint(1, 500)
            x = rng.randint(0, 1920 - w)
            y = rng.randint(0, 1080 - h)
            lid = rng.choice(layers)
            lines.append("ELEM {} {} {} {} {} {}".format(next_eid, lid, x, y, w, h))
            elems[next_eid] = lid
            next_eid += 1
        elif pick <= 58 and elems:
            eid = rng.choice(list(elems.keys()))
            lines.append("MOVE {} {} {}".format(eid, rng.randint(0, 1800), rng.randint(0, 1000)))
        elif pick <= 70 and elems:
            eid = rng.choice(list(elems.keys()))
            lines.append("DEL elem {}".format(eid))
            del elems[eid]
        elif pick <= 78 and layers:
            lid = rng.choice(layers)
            lines.append("DEL layer {}".format(lid))
            layers.remove(lid)
            for key in [k for k in elems if elems[k] == lid]:
                del elems[key]
        elif pick <= 90:
            lines.append("RANK {}".format(rng.randint(1, 8)))
        else:
            lines.append("REPORT")
    lines.append("REPORT")
    lines.append("RANK 5")
    return "\n".join(lines)


def churn_text():
    rng = random.Random(2026)
    lines = ["INIT 800 600"]
    for i in range(1, 13):
        lines.append("LAYER {} {} {} {} {} {}".format(
            i, STYLES[i % 5], COLORS[i % 6], 4 + i, 1000 * (i % 10), 1 + (i % 9)))
    for i in range(1, 41):
        lines.append("ELEM {} {} {} {} 40 30".format(500 + i, 1 + (i % 12), (i * 19) % 760, (i * 23) % 570))
    for step in range(260):
        op = rng.randint(0, 9)
        if op <= 2:
            eid = 500 + rng.randint(1, 40)
            lines.append("MOVE {} {} {}".format(eid, rng.randint(0, 760), rng.randint(0, 570)))
        elif op == 3:
            lines.append("DEL elem {}".format(500 + rng.randint(1, 40)))
        elif op == 4:
            lines.append("DEL layer {}".format(rng.randint(1, 12)))
        elif op == 5:
            lines.append("UNDO")
        elif op == 6:
            lines.append("RANK {}".format(rng.randint(1, 6)))
        elif op == 7:
            lines.append("REPORT")
        elif op == 8:
            lines.append("ELEM {} {} {} {} 25 25".format(900 + step, rng.randint(1, 12),
                                                         rng.randint(0, 775), rng.randint(0, 575)))
        else:
            lines.append("MOVE {} {} {}".format(500 + rng.randint(1, 40), rng.randint(0, 760),
                                                rng.randint(0, 570)))
    lines.append("REPORT")
    lines.append("RANK 3")
    return "\n".join(lines)


def main():
    smoke()
    functional()
    boundary()
    control_flow()
    errors()
    stress()
    case_dir = os.path.join(HERE, "cases")
    os.makedirs(case_dir, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p386_photo_background_pattern_maker",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        name = case["id"] + ".in"
        with open(os.path.join(case_dir, name), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append({
            "id": case["id"], "tag": case["tag"],
            "in_file": "cases/" + name, "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": case["description"]})
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
