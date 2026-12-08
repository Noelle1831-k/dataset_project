"""Generate the 20-case deterministic Model-B conformance corpus."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
RECORDS = []


def add(case_id, tag, lines, description):
    """Write one stdin corpus and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    body = "\n".join(lines)
    if body:
        body += "\n"
    path.write_text(body, encoding="utf-8")
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    """Basic creation and a short reversible enhancement workflow."""
    add("01_smoke_basic", "smoke", [
        "CREATE hero 4 3 7",
        "INSPECT hero",
        "EXIT",
    ], "Create one canvas and inspect its tonal summary.")
    add("02_smoke_workflow", "smoke", [
        "CREATE sky 5 4 12",
        "APPLY sky adjust 18 -25",
        "APPLY sky filter solarize",
        "INSPECT sky",
        "ROLLBACK sky 1",
        "INSPECT sky",
        "EXIT",
    ], "Enhance, filter, inspect and undo one edit.")


def functional_cases():
    """Cover each command, transform mode, sorting and undo chain."""
    add("03_func_create_inspect", "functional", [
        "CREATE a 2 2 0", "CREATE b 6 3 9", "INSPECT a",
        "INSPECT b", "RANK checksum desc 2", "EXIT",
    ], "Two deterministic canvases and a checksum ranking.")
    add("04_func_adjust", "functional", [
        "CREATE a 4 4 3", "APPLY a adjust 0 0", "INSPECT a",
        "APPLY a adjust 100 40", "INSPECT a",
        "APPLY a adjust -100 -35", "INSPECT a",
        "APPLY a adjust 12 -12", "INSPECT a", "EXIT",
    ], "Identity, positive, negative and mixed adjustments.")
    add("05_func_filter_modes", "functional", [
        "CREATE a 4 4 5", "APPLY a filter invert", "INSPECT a",
        "APPLY a filter solarize", "INSPECT a",
        "APPLY a filter posterize", "INSPECT a",
        "APPLY a filter threshold", "INSPECT a", "EXIT",
    ], "Exercise all four tonal filter branches.")
    add("06_func_crop_resize", "functional", [
        "CREATE a 5 4 10", "APPLY a crop 1 1 3 2", "INSPECT a",
        "APPLY a resize 7 5", "INSPECT a",
        "APPLY a resize 2 2", "INSPECT a", "EXIT",
    ], "Crop a rectangle, then upscale and downscale.")
    add("07_func_rollback_chain", "functional", [
        "CREATE a 3 3 4", "APPLY a adjust 20 10",
        "APPLY a filter invert", "APPLY a resize 5 5",
        "ROLLBACK a 1", "INSPECT a", "ROLLBACK a 2", "INSPECT a",
        "ROLLBACK a 1", "INSPECT a", "EXIT",
    ], "Multi-step snapshots, partial replay and exhausted history.")
    add("08_func_rank_sort", "functional", [
        "CREATE a 2 2 1", "CREATE b 4 4 2", "CREATE c 3 3 3",
        "APPLY b adjust 50 30", "RANK mean desc 3",
        "RANK checksum desc 3", "RANK min asc 3", "EXIT",
    ], "Metric ordering and id tie-break across three images.")
    add("09_func_rank_filters", "functional", [
        "CREATE tiny 1 1 0", "CREATE mid 4 2 5",
        "CREATE wide 8 3 2", "CREATE huge 16 4 9",
        "RANK mean desc 5 4 16", "RANK mean asc 4 4 16",
        "RANK max desc 3 0 3", "RANK mean desc 3 5 5", "EXIT",
    ], "Inclusive width predicates and an empty filtered rank.")
    add("10_func_multi_state", "functional", [
        "CREATE red 3 3 2", "CREATE green 4 2 8", "CREATE blue 2 4 5",
        "APPLY green adjust -30 25", "INSPECT red",
        "APPLY blue filter invert", "APPLY green filter posterize",
        "RANK max asc 3", "ROLLBACK green 1", "INSPECT green",
        "INSPECT blue", "EXIT",
    ], "Interleaved independent image state and selective rollback.")


def boundary_cases():
    """Empty state, inclusive thresholds, extremes and deterministic ties."""
    add("11_edge_empty", "boundary", [
        "INSPECT ghost", "RANK mean desc 3", "ROLLBACK ghost 1",
        "CREATE a 1 1 0", "RANK mean desc 3", "EXIT",
    ], "Queries before any image exists, followed by recovery.")
    add("12_edge_thresholds", "boundary", [
        "CREATE a 2 2 0", "CREATE b 3 3 1", "CREATE c 4 4 2",
        "RANK mean asc 1 2 4", "RANK mean desc 5 2 2",
        "RANK mean desc 3 0 0", "APPLY a adjust 0 100",
        "APPLY a adjust 1 -100", "INSPECT a", "ROLLBACK a 1",
        "RANK mean desc 0", "RANK mean desc 3 -1 2", "EXIT",
    ], "Exact width, contrast, range and top-K boundary values.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "CREATE z 1 1 0", "APPLY z adjust -100 100", "INSPECT z",
        "APPLY z adjust 100 -100", "INSPECT z",
        "APPLY z filter posterize", "APPLY z filter threshold",
        "INSPECT z", "CREATE n 2 1 64", "INSPECT n",
        "APPLY n resize 64 64", "INSPECT n", "EXIT",
    ], "Signed extremes, zero seed and maximum dimensions.")
    add("14_edge_single_and_ties", "boundary", [
        "CREATE t1 2 2 7", "CREATE t2 2 2 7", "CREATE t3 1 1 5",
        "RANK mean asc 3", "RANK checksum asc 2",
        "RANK mean desc 3", "INSPECT t3", "EXIT",
    ], "Identical metrics force ascending id tie-breaks.")


def control_cases():
    """Early exits, blank lines and continuing after rejected lines."""
    add("15_cf_early_exits", "control_flow", [
        "", "CREATE a 2 2 1", "APPLY a adjust 5 5", "",
        "INSPECT a", "EXIT", "CREATE ignored 1 1 0",
        "INSPECT ignored", "QUIT",
    ], "EXIT terminates immediately and trailing input is ignored.")
    add("16_cf_loop_continue_break", "control_flow", [
        "CREATE a 3 2 2", "", "BOGUS command", "INSPECT a",
        "CREATE a 3 2 2", "APPLY a filter solarize", "",
        "RANK mean desc 2", "APPLY missing resize 2 2",
        "INSPECT a", "QUIT", "INSPECT a",
    ], "Blank lines and errors do not stop the input loop.")


def error_cases():
    """Syntax rejection followed by valid state recovery."""
    add("17_err_syntax_args", "error_handling", [
        "create a 2 2 1", "CREATE", "CREATE a 3 2",
        "CREATE a 3 2 5 extra", "CREATE bad! 2 2 1",
        "INSPECT", "APPLY a adjust", "RANK mean desc",
        "ROLLBACK a", "CREATE ok 2 2 3", "INSPECT ok", "EXIT",
    ], "Malformed commands produce errors and later valid input runs.")
    add("18_err_domain_recovery", "error_handling", [
        "CREATE ok 3 3 1", "CREATE ok 3 3 1",
        "CREATE zero 0 2 1", "CREATE big 65 2 1",
        "APPLY ghost adjust 1 1", "APPLY ok boost 1 1",
        "APPLY ok filter blur", "APPLY ok crop 2 2 2 2",
        "APPLY ok resize 0 2", "ROLLBACK ok 1",
        "APPLY ok adjust 4 -6", "ROLLBACK ok 2",
        "RANK speed desc 2", "INSPECT ok", "EXIT",
    ], "Domain validation failures do not corrupt live state.")


def stress_cases():
    """Large deterministic workload plus adversarial create/undo churn."""
    ids = ["im" + str(i) for i in range(20)]
    lines = []
    for index, image_id in enumerate(ids):
        lines.append("CREATE {} {} {} {}".format(
            image_id, RNG.randint(2, 12), RNG.randint(2, 12), RNG.randint(0, 64)))
    filters = ["invert", "solarize", "posterize", "threshold"]
    for index in range(560):
        image_id = ids[RNG.randrange(len(ids))]
        kind = index % 7
        if kind in (0, 1):
            lines.append("APPLY {} adjust {} {}".format(
                image_id, RNG.randint(-40, 40), RNG.randint(-30, 30)))
        elif kind == 2:
            lines.append("APPLY {} filter {}".format(image_id, filters[RNG.randrange(4)]))
        elif kind == 3:
            lines.append("APPLY {} resize {} {}".format(
                image_id, RNG.randint(1, 16), RNG.randint(1, 16)))
        elif kind == 4:
            lines.append("INSPECT " + image_id)
        elif kind == 5:
            lines.append("RANK mean {} 3".format("desc" if index % 2 else "asc"))
        else:
            lines.append("ROLLBACK {} {}".format(image_id, RNG.randint(1, 3)))
    lines.append("EXIT")
    add("19_stress_scale", "stress", lines,
        "580 deterministic mixed operations across twenty canvases.")

    churn = []
    churn_ids = ["c" + str(i) for i in range(10)]
    for index, image_id in enumerate(churn_ids):
        churn.append("CREATE {} {} {} {}".format(
            image_id, 2 + index % 5, 2 + index % 3, index))
    for cycle in range(25):
        image_id = churn_ids[cycle % 10]
        churn.append("CREATE {} 2 2 1".format(image_id))
        churn.append("APPLY {} adjust {} {}".format(
            image_id, (cycle % 9) - 4, (cycle % 7) - 3))
        churn.append("INSPECT " + image_id)
        churn.append("APPLY {} filter {}".format(image_id, filters[cycle % 4]))
        churn.append("ROLLBACK {} 1".format(image_id))
        churn.append("APPLY {} resize {} {}".format(
            image_id, 2 + cycle % 5, 2 + cycle % 4))
        churn.append("RANK checksum desc 4")
        churn.append("ROLLBACK {} 2".format(image_id))
    churn.append("RANK min asc 5 2 6")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", churn,
        "Interleaved duplicate creates, edits, undo and queries.")


def main():
    """Build every corpus file and the manifest in one deterministic pass."""
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p419_image_enhancer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": RECORDS,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
