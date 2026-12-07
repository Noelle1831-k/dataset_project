"""Deterministic semantic-preservation case generator."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
TASK = "p404_medical_health_tracker"
CASES = []


def add(case_id, tag, lines, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_lines": lines,
    })


add("01_smoke_basic", "smoke", [
    "ADD 1 20260101 8000 480 2000 3",
    "LIST 20260101 20260101",
    "UPDATE 1 stress 4",
    "STATS 20260101 20260101",
    "QUIT",
], "Create one log, list it, update stress and aggregate it.")

add("02_smoke_workflow", "smoke", [
    "ADD 11 20260101 10000 480 2000 1",
    "ADD 12 20260102 4000 420 1800 5",
    "RANK 2 score",
    "DEL 12",
    "UNDO 1",
    "LIST 20260101 20260131",
], "End-to-end create, rank, delete and restore flow.")

add("03_func_crud", "functional", [
    "ADD 1 20260101 5000 450 1800 4",
    "ADD 2 20260103 9000 500 2200 2",
    "ADD 3 20260102 3000 600 2500 6",
    "LIST 20260101 20260131",
    "UPDATE 2 calories 1900",
    "UPDATE 3 sleep 540",
    "DEL 1",
    "LIST 20260101 20260131",
], "Full CRUD with multiple records and ordered listing.")

add("04_func_update_undo", "functional", [
    "ADD 21 20260201 6000 470 1950 3",
    "UPDATE 21 steps 12000",
    "UPDATE 21 sleep 600",
    "UPDATE 21 calories 2600",
    "UNDO 2",
    "LIST 20260201 20260201",
    "UNDO 2",
    "LIST 20260201 20260201",
], "Undo replays two update inverses in LIFO order.")

add("05_func_delete_restore", "functional", [
    "ADD 31 20260301 7777 444 1777 6",
    "ADD 32 20260302 8888 555 1888 2",
    "DEL 31",
    "LIST 20260301 20260302",
    "UNDO 1",
    "LIST 20260301 20260302",
    "UNDO 1",
    "LIST 20260301 20260302",
], "Deletion followed by inverse restoration and full rollback.")

add("06_func_list_filter", "functional", [
    "ADD 41 20251231 4000 400 1800 7",
    "ADD 42 20260101 5000 480 2000 5",
    "ADD 43 20260228 6000 520 2100 3",
    "ADD 44 20260301 7000 500 1900 4",
    "LIST 20260101 20260228",
    "LIST 20260228 20260228",
    "LIST 20260201 20260227",
], "Inclusive date-range filtering, exact range and empty range.")

add("07_func_rank_ties", "functional", [
    "ADD 51 20260401 5000 480 2000 5",
    "ADD 52 20260402 5000 480 2000 5",
    "ADD 53 20260403 9000 300 1200 9",
    "ADD 54 20260404 1000 700 3000 1",
    "RANK 4 score",
    "RANK 3 steps",
    "RANK 2 stress",
], "Multi-metric ranking with deterministic ascending-id ties.")

add("08_func_stats_aggregates", "functional", [
    "ADD 61 20260501 1000 240 1000 9",
    "ADD 62 20260502 3000 480 2000 5",
    "ADD 63 20260503 5000 720 3000 2",
    "ADD 64 20260504 9000 960 4000 1",
    "ADD 65 20260505 20000 1440 10000 10",
    "STATS 20260501 20260505",
    "STATS 20260501 20260502",
], "Totals, integer averages, even median, outliers and score extrema.")

add("09_func_score_formula", "functional", [
    "ADD 71 20260601 0 0 0 10",
    "ADD 72 20260602 10000 480 2000 1",
    "ADD 73 20260603 10001 481 2001 10",
    "ADD 74 20260604 9999 479 1999 10",
    "RANK 4 score",
    "STATS 20260601 20260604",
], "Wellness formula exercises step, sleep, calorie and stress caps.")

add("10_func_batch_undo", "functional", [
    "ADD 81 20260701 4500 450 1900 5",
    "ADD 82 20260702 6500 490 2100 4",
    "ADD 83 20260703 8500 530 2300 3",
    "UPDATE 81 steps 9000",
    "UPDATE 83 stress 2",
    "DEL 82",
    "UNDO 5",
    "LIST 20260701 20260731",
], "Five-step batch rollback restores every cross-command transition.")

add("11_edge_empty", "boundary", [
    "   ",
    "",
    "\t  \t",
    "QUIT",
], "Empty and whitespace-only input terminates cleanly.")

add("12_edge_thresholds", "boundary", [
    "ADD 91 20260801 9999 479 1999 1",
    "ADD 92 20260802 10000 480 2000 1",
    "ADD 93 20260803 10001 481 2001 10",
    "UPDATE 92 steps 100000",
    "UPDATE 92 sleep 1440",
    "UPDATE 92 calories 10000",
    "UPDATE 92 stress 10",
    "LIST 20260801 20260831",
    "STATS 20260801 20260831",
], "Exact inclusive caps, one-past caps and extreme updates.")

add("13_edge_zero_neg_extremes", "boundary", [
    "ADD 1 20260901 0 0 0 10",
    "ADD -1 20260902 100 100 100 5",
    "UPDATE 1 steps -1",
    "ADD 2 20260230 5000 480 2000 5",
    "ADD 2 20260902 5000 480 2000 5",
    "LIST 20260901 20260930",
    "RANK 5 score",
], "Zero metrics, negative id, negative update and impossible date.")

add("14_edge_single_and_ties", "boundary", [
    "ADD 7 20261001 5000 480 2000 5",
    "RANK 5 steps",
    "ADD 8 20261002 5000 480 2000 5",
    "ADD 9 20261003 5000 480 2000 5",
    "RANK 5 steps",
    "RANK 5 score",
    "STATS 20261001 20261001",
], "Single-record aggregates and triple equal-score tie breaking.")

add("15_cf_early_exits", "control_flow", [
    "LIST 20260101 20260131",
    "ADD 1 20260101 5000 480 2000 5",
    "STATS 20261231 20260101",
    "RANK 0 steps",
    "QUIT",
    "ADD 2 20260102 6000 480 2000 5",
    "LIST 20260101 20260131",
], "Guard exits precede state changes and QUIT stops the loop.")

add("16_cf_loop_continue_break", "control_flow", [
    "ADD 1 20260101 0 0 0 10",
    "ADD 2 20260102 12000 900 3500 2",
    "ADD 1 20260103 5000 480 2000 5",
    "UPDATE 9 steps 100",
    "ADD 3 20260104 7000 510 2200 4",
    "UNDO 1",
    "LIST 20260101 20260131",
    "RANK 2 score",
    "UNDO 9",
], "Recoverable failures interleave with valid loop iterations.")

add("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "ADD",
    "ADD a 20260101 100 100 100 5",
    "ADD 1 2026 100 100 100 5",
    "UPDATE x steps 4",
    "UPDATE 1 weight 5",
    "UNDO",
    "LIST 20260101",
    "RANK 0 steps",
    "STATS 20260101",
], "Every malformed syntax family returns an error and exits zero.")

add("18_err_domain_recovery", "error_handling", [
    "ADD 1 20260101 100 100 100 11",
    "UPDATE 1 steps 100001",
    "ADD 1 20260101 5000 480 2000 5",
    "UPDATE 1 sleep 1441",
    "UPDATE 1 calories -2",
    "UPDATE 1 sleep 1440",
    "UPDATE 1 calories 0",
    "STATS 20260101 20260101",
], "Domain rejection followed by successful recovery mutations.")

add("19_stress_scale", "stress", [], "Six hundred mixed commands over three hundred records.")

add("20_stress_adversarial_churn", "stress", [], "Interleaved add/update/delete/undo/rank/stat churn.")

add("21_err_unknown_recovery", "error_handling", [
    "NOPE",
    "add 1 20260101 1000 480 2000 5",
    "DEL 404",
    "ERROR",
    "ADD 404 20260101 1000 480 2000 5",
    "HISTORY",
    "RANK 1 score",
    "QUIT",
], "Unknown commands and missing ids never poison later state.")

add("22_edge_date_leaps", "boundary", [
    "ADD 1 20240229 5000 480 2000 5",
    "ADD 2 20230229 6000 480 2000 5",
    "ADD 3 20000229 7000 480 2000 5",
    "ADD 4 21000229 8000 480 2000 5",
    "ADD 5 20260230 9000 480 2000 5",
    "LIST 20000101 20241231",
], "Gregorian leap-year acceptance and impossible-day rejection.")


def build_stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(1, 221):
        day = i % 28 + 1
        date = 20260100 + day
        lines.append("ADD %d %d %d %d %d %d" % (
            i, date, rng.randrange(0, 30001), rng.randrange(0, 1201),
            rng.randrange(500, 4501), rng.randrange(1, 11)))
    for i in range(1, 111):
        if i % 2 == 0:
            lines.append("UPDATE %d steps %d" % (i, rng.randrange(0, 50001)))
        else:
            lines.append("UPDATE %d sleep %d" % (i, rng.randrange(0, 1441)))
    for i in range(111, 161):
        lines.append("DEL %d" % i)
    lines.append("UNDO 20")
    for i in range(301, 401):
        day = i % 28 + 1
        date = 20260200 + day
        lines.append("ADD %d %d %d %d %d %d" % (
            i, date, rng.randrange(0, 40001), rng.randrange(0, 1441),
            rng.randrange(0, 6001), rng.randrange(1, 11)))
    for i in range(100):
        kind = i % 5
        if kind == 0:
            lines.append("LIST 20260101 20260131")
        elif kind == 1:
            lines.append("RANK 5 score")
        elif kind == 2:
            lines.append("STATS 20260101 20260131")
        elif kind == 3:
            lines.append("RANK 3 steps")
        else:
            lines.append("UNDO 1")
    return lines


def build_churn():
    rng = random.Random(2026)
    lines = []
    for i in range(1, 101):
        ident = 1000 + i
        day = i % 28 + 1
        lines.append("ADD %d 202603%02d %d %d %d %d" % (
            ident, day, rng.randrange(0, 20001), rng.randrange(0, 1201),
            rng.randrange(500, 4001), rng.randrange(1, 11)))
        lines.append("UPDATE %d steps %d" % (
            ident, rng.randrange(0, 30001)))
        if i % 3 == 0 and i > 2:
            lines.append("DEL %d" % (ident - 2))
        if i % 4 == 0:
            lines.append("UNDO 1")
        if i % 6 == 0:
            lines.append("UNDO 1")
        lines.append("RANK 2 score")
        if i % 9 == 0:
            lines.append("STATS 20260301 20260328")
        if i % 10 == 0:
            lines.append("LIST 20260301 20260310")
    return lines


scale = build_stress_scale()
churn = build_churn()
for item in CASES:
    if item["id"] == "19_stress_scale":
        item["_lines"] = scale
        assert 500 <= len(scale) <= 800
    if item["id"] == "20_stress_adversarial_churn":
        item["_lines"] = churn


def main():
    os.makedirs(os.path.join(ROOT, "cases"), exist_ok=True)
    manifest_cases = []
    for item in CASES:
        lines = item.pop("_lines")
        text = "\n".join(lines)
        if text:
            text += "\n"
        with open(os.path.join(ROOT, item["in_file"]), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append(item)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases; scale=%d churn=%d" % (
        len(CASES), len(scale), len(churn)))


if __name__ == "__main__":
    main()
