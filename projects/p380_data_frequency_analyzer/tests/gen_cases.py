import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"


def build():
    entries = []

    def add(cid, tag, lines, desc):
        text = "\n".join(lines)
        if text:
            text = text + "\n"
        (CASES / (cid + ".in")).write_text(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })

    add("01_smoke_basic", "smoke", [
        "NEW s 10",
        "ADD s 1",
        "ADD s 2",
        "ADD s 1",
        "FREQ s",
        "TOP s 2",
        "STATS s",
        "QUIT",
    ], "Create one dataset, add values, read frequency, ranking and stats.")

    add("02_smoke_workflow", "smoke", [
        "NEW a 5",
        "NEW b 4",
        "ADD a 4",
        "ADD a 1",
        "ADD a 4",
        "UNDO",
        "FREQ a",
        "ADD b -3",
        "ADD b 0",
        "SET b 0 8",
        "DEL a 1",
        "STATS b",
        "UNDO 2",
        "FREQ b",
    ], "Two datasets with mutation, undo and cross-command state.")

    add("03_func_create_dup", "functional", [
        "NEW alpha 3",
        "NEW alpha 4",
        "NEW beta 1",
        "ADD beta 7",
        "ADD beta 7",
        "TOP beta 4",
        "STATS beta",
        "UNDO 2",
        "STATS beta",
    ], "Duplicate names rejected and undo restores removed dataset state.")

    add("04_func_add_capacity", "functional", [
        "NEW c 2",
        "ADD c 3",
        "ADD c 3",
        "ADD c 4",
        "UNDO",
        "ADD c 5",
        "FREQ c",
        "UNDO 3",
        "ADD c 6",
        "STATS c",
    ], "Capacity boundary, rejected append and undo replay.")

    add("05_func_del_set", "functional", [
        "NEW d 8",
        "ADD d 4",
        "ADD d 7",
        "ADD d 4",
        "ADD d 4",
        "DEL d 4",
        "FREQ d",
        "SET d 1 -9",
        "FREQ d",
        "DEL d 7",
        "SET d 0 100",
        "STATS d",
    ], "First-occurrence delete and index replacement.")

    add("06_func_freq_ranges", "functional", [
        "NEW f 12",
        "ADD f -5",
        "ADD f -2",
        "ADD f 0",
        "ADD f 0",
        "ADD f 3",
        "ADD f 9",
        "ADD f 9",
        "ADD f 9",
        "FREQ f",
        "FREQ f -2 3",
        "FREQ f 5 8",
        "FREQ f 0 0",
        "FREQ f 9 1000000",
    ], "Inclusive range scans including empty and extreme windows.")

    add("07_func_top_ties", "functional", [
        "NEW t 10",
        "ADD t 2",
        "ADD t 2",
        "ADD t 5",
        "ADD t 5",
        "ADD t 7",
        "ADD t 1",
        "ADD t 1",
        "ADD t 1",
        "TOP t 2",
        "TOP t 10",
        "TOP t 1",
        "TOP t 5000",
    ], "Ranking by count then value, k truncation and total ties.")

    add("08_func_stats_values", "functional", [
        "NEW g 10",
        "ADD g -4",
        "ADD g -4",
        "ADD g -1",
        "ADD g 8",
        "STATS g",
        "ADD g 0",
        "STATS g",
        "FREQ g -4 0",
        "TOP g 3",
        "UNDO",
        "STATS g",
    ], "Negative sums, two-decimal mean and median, deterministic mode.")

    add("09_func_undo_chain", "functional", [
        "NEW u 10",
        "ADD u 1",
        "ADD u 2",
        "ADD u 2",
        "SET u 0 6",
        "DEL u 2",
        "FREQ u",
        "UNDO 3",
        "FREQ u",
        "UNDO 2",
        "STATS u",
        "UNDO 9",
        "ADD u 3",
    ], "LIFO undo across add, set and delete transitions.")

    add("10_func_undo_new", "functional", [
        "NEW x 4",
        "ADD x 5",
        "UNDO 1",
        "UNDO 1",
        "ADD x 5",
        "NEW x 4",
        "ADD x 5",
        "ADD x 5",
        "UNDO 2",
        "FREQ x",
    ], "Undo of dataset creation then legitimate recreation.")

    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
    ], "Whitespace-only input exits cleanly with no output.")

    add("12_edge_thresholds", "boundary", [
        "NEW t 1",
        "ADD t 1000000",
        "ADD t 0",
        "ADD t -1000000",
        "FREQ t -1000000 1000000",
        "FREQ t 1000000 1000000",
        "TOP t 5000",
        "STATS t",
        "SET t 0 -1000000",
        "STATS t",
    ], "Exact capacity 1 and extreme accepted values.")

    add("13_edge_zero_neg", "boundary", [
        "NEW z 6",
        "ADD z 0",
        "ADD z -1000000",
        "ADD z 1000000",
        "ADD z -1",
        "ADD z 0",
        "STATS z",
        "FREQ z -1000000 -1",
        "TOP z 2",
        "SET z 4 -1000000",
        "STATS z",
        "UNDO",
    ], "Zero, signed extremes and negative aggregate truncation.")

    add("14_edge_single_ties", "boundary", [
        "NEW one 1",
        "ADD one -7",
        "STATS one",
        "TOP one 3",
        "FREQ one",
        "ADD one 5",
        "NEW ties 6",
        "ADD ties 2",
        "ADD ties 2",
        "ADD ties 2",
        "ADD ties 3",
        "ADD ties 3",
        "ADD ties 3",
        "TOP ties 3",
        "STATS ties",
        "UNDO 2",
    ], "Single-element dataset and identical top counts.")

    add("15_cf_early_exits", "control_flow", [
        "NOPE",
        "NEW ok 4",
        "NEW ok 4",
        "ADD ok 1",
        "ADD missing 1",
        "ADD ok x",
        "FREQ ok 5 1",
        "TOP ok 0",
        "STATS ok",
        "QUIT now",
        "ADD ok 2",
        "STATS ok",
    ], "Guard clauses and early command rejection paths.")

    add("16_cf_loop_branches", "control_flow", [
        "NEW f 20",
        "ADD f -10",
        "ADD f -5",
        "ADD f -5",
        "ADD f 0",
        "ADD f 1",
        "ADD f 2",
        "ADD f 2",
        "ADD f 2",
        "ADD f 7",
        "ADD f 9",
        "FREQ f -5 2",
        "FREQ f -100 -50",
        "FREQ f 100 200",
        "TOP f 3",
        "STATS f",
        "DEL f 2",
        "DEL f 2",
        "FREQ f",
    ], "Binary-search windows and continue/break style filters.")

    add("17_err_syntax_args", "error_handling", [
        "NEW",
        "NEW a",
        "NEW a 1 2",
        "ADD a",
        "ADD a 1 2",
        "DEL",
        "SET",
        "SET a 1",
        "FREQ",
        "FREQ a 1 2 3",
        "TOP",
        "TOP a",
        "STATS",
        "UNDO 1 2",
        "NEW a 2",
        "ADD a 1",
        "STATS a",
    ], "Wrong arity for every command followed by recovery.")

    add("18_err_domain_recovery", "error_handling", [
        "NEW e 3",
        "NEW e 3",
        "ADD e 9999999",
        "ADD e 1",
        "SET e 9 1",
        "SET e -1 1",
        "DEL e 2",
        "UNDO 99",
        "FREQ nope",
        "STATS nope",
        "TOP nope 2",
        "NEW 9bad 2",
        "NEW bad-name 2",
        "ADD e -1",
        "FREQ e",
        "STATS e",
        "UNDO 1",
        "FREQ e",
    ], "Invalid values, indices, names and undo followed by valid work.")

    rng = random.Random(2026)

    lines = ["NEW alpha 500", "NEW gamma 200"]
    gamma_count = 0
    for i in range(720):
        pick = rng.randrange(10)
        if pick < 6:
            lines.append("ADD alpha " + str(rng.randint(-50, 50)))
        elif pick == 6:
            lines.append("ADD gamma " + str(rng.randint(0, 100)))
            gamma_count += 1
        elif pick == 7:
            low = rng.randint(-50, 0)
            high = low + rng.randint(0, 10)
            lines.append("FREQ alpha " + str(low) + " " + str(high))
        elif pick == 8:
            lines.append("TOP alpha " + str(rng.randint(1, 12)))
        else:
            lines.append("STATS alpha")
    lines.append("UNDO 5")
    lines.append("QUIT")
    add("19_stress_scale", "stress", lines, "720 deterministic mixed commands over two datasets.")

    lines = ["NEW beta 400"]
    count = 0
    for cycle in range(60):
        for step in range(2):
            lines.append("ADD beta " + str(rng.randint(-70, 70)))
            count += 1
        low = rng.randint(-70, 0)
        lines.append("FREQ beta " + str(low) + " " + str(low + 6))
        lines.append("TOP beta " + str(rng.randint(1, 7)))
        lines.append("STATS beta")
        lines.append("SET beta " + str(rng.randrange(count)) + " " + str(rng.randint(-70, 70)))
        last = rng.randint(-70, 70)
        lines.append("ADD beta " + str(last))
        count += 1
        lines.append("DEL beta " + str(last))
        count -= 1
        lines.append("FREQ beta " + str(last) + " " + str(last))
        lines.append("UNDO 2")
    lines.append("FREQ beta")
    lines.append("QUIT")
    add("20_stress_churn", "stress", lines, "720 interleaved add/set/del/undo queries.")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p380_data_frequency_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")


if __name__ == "__main__":
    CASES.mkdir(parents=True, exist_ok=True)
    build()
    print("generated", len(json.loads((HERE / "manifest.json").read_text())["cases"]))
