import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
RNG = random.Random(2026)
CASES = []


def add_case(case_id, tag, text, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "text": "\n".join(text).rstrip() + "\n",
        "description": description,
    })


def build_basic():
    add_case("01_smoke_basic", "smoke", [
        "ADD 1 JPEG 800 600 400 400",
        "ADD 2 PNG 300 500 200 200",
        "LIST",
        "RESIZE 1",
        "STATS",
        "QUIT",
    ], "Add two images, list planned sizes, commit one, and summarize.")


def build_workflow():
    add_case("02_smoke_workflow", "smoke", [
        "ADD 10 GIF 640 480 320 240",
        "SET 10 FILL LANCZOS",
        "RESIZE 10",
        "ADD 11 JPEG 1920 1080 1000 1000",
        "SET 11 STRETCH NEAREST",
        "RESIZE 11",
        "RANK 5",
        "UNDO",
        "LIST DONE",
        "STATS",
    ], "Full add-configure-resize-rank-undo workflow.")


def build_functional():
    add_case("03_func_add_list", "functional", [
        "ADD 5 PNG 1000 500 300 300",
        "ADD 2 GIF 50 50 100 100",
        "ADD 9 JPEG 100 80 10 10",
        "LIST",
        "LIST PENDING",
        "DEL 2",
        "LIST",
    ], "Ascending id listing and pending filter across formats.")
    add_case("04_func_set_dimensions", "functional", [
        "ADD 1 JPEG 400 200 200 200",
        "SET 1 FIT NEAREST",
        "SET 1 FILL BILINEAR",
        "SET 1 STRETCH LANCZOS",
        "SET 1 FIT BILINEAR",
        "LIST",
    ], "Mode changes replan dimensions and return to pending.")
    add_case("05_func_resize_estimates", "functional", [
        "ADD 1 JPEG 1000 1000 500 500",
        "RESIZE 1",
        "ADD 2 PNG 1000 1000 500 500",
        "RESIZE 2",
        "ADD 3 GIF 1000 1000 500 500",
        "SET 3 FIT NEAREST",
        "RESIZE 3",
        "ADD 4 PNG 640 480 320 240",
        "SET 4 FILL LANCZOS",
        "RESIZE 4",
        "LIST DONE",
    ], "Integer byte estimates vary by format, algorithm and mode.")
    add_case("06_func_undo_replay", "functional", [
        "ADD 1 JPEG 100 100 50 50",
        "RESIZE 1",
        "SET 1 FILL LANCZOS",
        "ADD 2 GIF 80 40 20 20",
        "DEL 1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
    ], "Four snapshots replay deletion, add, set and resize in order.")
    add_case("07_func_query_filters", "functional", [
        "ADD 8 PNG 500 500 250 250",
        "ADD 3 JPEG 320 240 160 160",
        "ADD 6 GIF 90 60 30 30",
        "RESIZE 3",
        "RESIZE 6",
        "LIST PENDING",
        "LIST DONE",
        "LIST",
    ], "Status filters keep ascending id ordering.")
    add_case("08_func_rank_ties", "functional", [
        "ADD 9 JPEG 800 600 400 300",
        "ADD 4 JPEG 800 600 400 300",
        "ADD 7 JPEG 800 600 400 300",
        "ADD 2 PNG 900 900 300 300",
        "RESIZE 9",
        "RESIZE 4",
        "RESIZE 7",
        "RESIZE 2",
        "RANK 10",
    ], "Equal savings use ascending id as deterministic tie-break.")
    add_case("09_func_stats_aggregates", "functional", [
        "ADD 1 JPEG 1000 1000 500 500",
        "ADD 2 PNG 300 200 100 100",
        "ADD 3 GIF 60 60 30 30",
        "RESIZE 1",
        "RESIZE 2",
        "STATS",
        "RESIZE 3",
        "STATS",
    ], "Aggregates update as pending images are committed.")
    add_case("10_func_delete_cross_state", "functional", [
        "ADD 1 JPEG 600 400 300 200",
        "ADD 2 PNG 400 400 200 200",
        "RESIZE 1",
        "DEL 1",
        "LIST",
        "STATS",
        "UNDO",
        "STATS",
        "RANK 1",
    ], "Deletion removes committed state and undo restores it.")


def build_boundary():
    add_case("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "QUIT",
    ], "Blank and whitespace-only input yields no protocol output.")
    add_case("12_edge_thresholds", "boundary", [
        "ADD 1 PNG 1 1 1 1",
        "ADD 2 JPEG 10000 1 1 10000",
        "ADD 3 GIF 10000 10000 10000 10000",
        "ADD 4 JPEG 2 2 1 1",
        "LIST",
        "RESIZE 1",
        "RESIZE 2",
        "RESIZE 3",
        "STATS",
    ], "Exact minimum and maximum dimensions plus one-pixel rounding.")
    add_case("13_edge_zero_neg_extremes", "boundary", [
        "ADD 0 JPEG 10 10 5 5",
        "ADD -1 JPEG 10 10 5 5",
        "ADD 1000000 PNG 10 10 5 5",
        "ADD 2 JPEG 0 10 5 5",
        "ADD 3 JPEG 10 -5 5 5",
        "ADD 4 JPEG 10 10 10001 5",
        "ADD 5 PNG 1 1 1 1",
        "LIST",
    ], "Zero, negative and upper-bound violations leave state clean.")
    add_case("14_edge_single_and_ties", "boundary", [
        "ADD 12 GIF 100 100 40 40",
        "RESIZE 12",
        "RANK 1",
        "ADD 11 GIF 100 100 40 40",
        "RESIZE 11",
        "RANK 3",
        "RANK 99",
        "STATS",
    ], "Single-image rank and exact-savings tie path.")


def build_control():
    add_case("15_cf_early_exits", "control_flow", [
        "NOPE 1 2",
        "QUIT now",
        "ADD 1 JPEG 100 100 50 50",
        "RESIZE 1",
        "RESIZE 1",
        "LIST",
        "RANK 0",
        "STATS",
        "QUIT",
        "ADD 9 PNG 1 1 1 1",
    ], "Guard exits on errors do not terminate the command loop.")
    add_case("16_cf_loop_continue_break", "control_flow", [
        "ADD 1 PNG 640 480 320 240",
        "RESIZE 1",
        "BOGUS",
        "SET 1 FIT NEAREST",
        "RESIZE 1",
        "LIST PENDING",
        "ADD 2 JPEG 800 600 400 300",
        "SET 2 FILL BILINEAR",
        "RESIZE 2",
        "LIST DONE",
        "RANK 1",
        "STATS",
        "QUIT",
    ], "Alternating valid and invalid operations exercise scanner and loop guards.")


def build_errors():
    add_case("17_err_syntax_args", "error_handling", [
        "ADD 1 JPEG 100 100 50",
        "ADD 1 JPEG 100 100 50 50 9",
        "ADD one JPEG 100 100 50 50",
        "ADD 2 BMP 100 100 50 50",
        "SET 1 PANEL NEAREST",
        "SET 1 FIT BLUR",
        "RESIZE x",
        "RANK",
        "LIST MAYBE",
        "ADD 3 PNG 100 100 50 50",
        "LIST",
    ], "Arity, numeric, enum and filter errors followed by recovery.")
    add_case("18_err_domain_recovery", "error_handling", [
        "DEL 77",
        "RESIZE 77",
        "UNDO",
        "ADD 1 JPEG 100 100 50 50",
        "ADD 1 PNG 20 20 10 10",
        "RESIZE 1",
        "RESIZE 1",
        "SET 2 FIT NEAREST",
        "RANK 2",
        "LIST DONE",
        "UNDO",
        "LIST PENDING",
    ], "Missing, duplicate, done and empty-history errors recover cleanly.")


def build_stress():
    lines = []
    active = set()
    for image_id in range(1, 161):
        width = RNG.randint(100, 4000)
        height = RNG.randint(100, 4000)
        box_w = RNG.randint(50, 2000)
        box_h = RNG.randint(50, 2000)
        fmt = ["JPEG", "PNG", "GIF"][image_id % 3]
        lines.append("ADD {} {} {} {} {} {}".format(
            image_id, fmt, width, height, box_w, box_h))
        active.add(image_id)
    for image_id in range(1, 161):
        mode = ["FIT", "FILL", "STRETCH"][image_id % 3]
        algo = ["NEAREST", "BILINEAR", "LANCZOS"][image_id % 3]
        if image_id % 7 == 0:
            lines.append("SET {} {} {}".format(image_id, mode, algo))
        lines.append("RESIZE {}".format(image_id))
        if image_id % 11 == 0:
            lines.append("LIST")
        if image_id % 17 == 0:
            lines.append("RANK {}".format(RNG.randint(1, 30)))
        if image_id % 23 == 0:
            lines.append("STATS")
    for image_id in range(1, 161, 5):
        lines.append("DEL {}".format(image_id))
        active.discard(image_id)
        if image_id % 10 == 0:
            lines.append("UNDO")
            active.add(image_id)
    lines.append("STATS")
    lines.append("LIST")
    lines.append("QUIT")
    add_case("19_stress_scale", "stress", lines,
             "Six hundred deterministic scale commands across formats and modes.")


def build_churn():
    lines = []
    next_id = 100
    live = []
    for step in range(520):
        action = step % 10
        if action in (0, 1, 2):
            image_id = next_id
            next_id += 1
            width = RNG.randint(20, 2000)
            height = RNG.randint(20, 2000)
            box_w = RNG.randint(10, 1000)
            box_h = RNG.randint(10, 1000)
            fmt = ["JPEG", "PNG", "GIF"][step % 3]
            lines.append("ADD {} {} {} {} {} {}".format(
                image_id, fmt, width, height, box_w, box_h))
            live.append(image_id)
        elif action == 3 and live:
            target = live[RNG.randrange(len(live))]
            mode = ["FIT", "FILL", "STRETCH"][step % 3]
            algo = ["NEAREST", "BILINEAR", "LANCZOS"][(step // 2) % 3]
            lines.append("SET {} {} {}".format(target, mode, algo))
        elif action == 4 and live:
            target = live[RNG.randrange(len(live))]
            lines.append("RESIZE {}".format(target))
        elif action == 5 and live:
            index = RNG.randrange(len(live))
            target = live.pop(index)
            lines.append("DEL {}".format(target))
        elif action == 6:
            lines.append("UNDO")
        elif action == 7:
            lines.append("LIST {}".format(["PENDING", "DONE"][step % 2]))
        elif action == 8:
            lines.append("RANK {}".format((step % 9) + 1))
        else:
            lines.append("STATS")
        if step % 37 == 0:
            lines.append("BADCOMMAND {}".format(step))
    lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    add_case("20_stress_adversarial_churn", "stress", lines,
             "Interleaved mutations, undo, filters and ranking with periodic bad commands.")


def write_cases():
    build_basic()
    build_workflow()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    build_churn()
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p257_batch_image_resizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        (CASES_DIR / in_name).write_text(case["text"], encoding="utf-8")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    text = json.dumps(manifest, indent=2) + "\n"
    (BASE / "manifest.json").write_text(text, encoding="utf-8")


if __name__ == "__main__":
    write_cases()
    print("generated {} cases".format(len(CASES)))
