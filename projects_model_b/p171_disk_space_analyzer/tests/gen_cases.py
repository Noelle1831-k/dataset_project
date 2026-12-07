#!/usr/bin/env python3
"""Generate deterministic Model-B cases for p171 Disk Space Analyzer."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    })


add("01_smoke_basic", "smoke", "Add three entries and inspect rankings",
    ["ADD /docs/a.txt 1200 FILE", "ADD /docs/b.bin 7200000 FILE",
     "ADD /cache 50000000000 DIR", "TOP 2", "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "Update, remove, and report a live ledger",
    ["ADD /data/a 50 FILE", "UPDATE /data/a 900000",
     "ADD /data/b 125 DIR", "REMOVE /data/b", "TOP 5", "REPORT", "QUIT"])
add("03_func_mutations", "functional", "All three mutations in sequence",
    ["ADD /x 10 FILE", "UPDATE /x 20", "ADD /y 30 DIR",
     "REMOVE /x", "FILTER FILE 0", "FILTER DIR 0", "REPORT"])
add("04_func_rollback_chain", "functional", "Long rollback chain over mixed mutations",
    ["ADD /a 40 FILE", "UPDATE /a 90", "ADD /b 20 DIR",
     "REMOVE /a", "ROLLBACK 1", "ROLLBACK 2", "ROLLBACK 9", "REPORT"])
add("05_func_filter", "functional", "Kind and minimum-size predicate sweep",
    ["ADD /s 0 FILE", "ADD /t 500 DIR", "ADD /u 500 FILE",
     "ADD /v 1000000 DIR", "FILTER FILE 1", "FILTER DIR 500", "FILTER FILE 999999"])
add("06_func_ranking_ties", "functional", "Top-K ties resolved by ascending path",
    ["ADD /z 25 FILE", "ADD /a 25 FILE", "ADD /m 80 DIR",
     "ADD /b 80 FILE", "TOP 3", "TOP 9", "TOP 0"])
add("07_func_report_median", "functional", "Even-count integer median and largest",
    ["ADD /a 4 FILE", "ADD /b 1 FILE", "ADD /c 9 FILE",
     "ADD /d 2 FILE", "REPORT", "ADD /e 9 FILE", "REPORT"])
add("08_func_cross_state", "functional", "Cross-command state survives updates and rollback",
    ["ADD /one 7 FILE", "ADD /two 11 DIR", "UPDATE /one 7000000",
     "REMOVE /two", "ROLLBACK 1", "FILTER DIR 0", "TOP 1", "REPORT"])
add("09_func_undo_update", "functional", "Rollback restores previous size and kind",
    ["ADD /q 100 FILE", "UPDATE /q 42", "ADD /q 5 DIR",
     "ROLLBACK 0", "ROLLBACK 2", "REPORT", "FILTER FILE 0"])
add("10_func_alert_policy", "functional", "Large-entry alert is emitted after success",
    ["ADD /small 999999 FILE", "ADD /large 1000000 DIR",
     "UPDATE /small 1000001", "UPDATE /small 12", "REPORT"])
add("11_edge_empty", "boundary", "Empty queries and empty rollback",
    ["FILTER FILE 0", "TOP 3", "REPORT", "ROLLBACK 1", "REMOVE /none", "UPDATE /none 1"])
add("12_edge_thresholds", "boundary", "Exact threshold comparisons below/at/above",
    ["ADD /p 999999 FILE", "ADD /q 1000000 FILE", "ADD /r 1000001 FILE",
     "FILTER FILE 1000000", "UPDATE /p 1000000", "REPORT", "TOP 4"])
add("13_edge_zero_neg_extremes", "boundary", "Zero, maximum, and malformed sizes",
    ["ADD /zero 0 FILE", "ADD /max 1000000000000000 DIR",
     "ADD /bad -1 FILE", "UPDATE /zero -5", "ROLLBACK 1", "REPORT"])
add("14_edge_single_and_ties", "boundary", "One entry then equal-size path ties",
    ["ADD /only 77 FILE", "REPORT", "ADD /aa 77 DIR", "ADD /zz 77 DIR",
     "TOP 3", "FILTER DIR 77"])
add("15_cf_early_exits", "control_flow", "EXIT short-circuits later commands",
    ["ADD /live 5 FILE", "REPORT", "EXIT", "ADD /dead 8 FILE", "REPORT"])
add("16_cf_loop_continue_break", "control_flow", "Blank lines and alternating guards",
    ["", "   ", "ADD /loop 1 FILE", "BOGUS /loop", "REMOVE /loop",
     "ADD /loop 2 DIR", "ROLLBACK 1", "QUIT", "REPORT"])
add("17_err_syntax_args", "error_handling", "Bad arity, types, commands, and paths",
    ["ADD", "ADD /x nope FILE", "ADD /x 10 ROM", "UPDATE /x",
     "REMOVE /x extra", "ROLLBACK -1", "TOP x", "FILTER ROM 0", "WAT"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
    ["ADD /r 1 FILE", "ADD /r 2 FILE", "UPDATE /missing 5",
     "REMOVE /missing", "ROLLBACK 9", "ADD /good 3 DIR", "FILTER DIR 0", "REPORT"])


def stress_scale():
    lines = []
    for i in range(620):
        size = RNG.choice([0, 1, 999999, 1000000, 1000001, RNG.randint(0, 3000000)])
        kind = "FILE" if i % 3 else "DIR"
        lines.append("ADD /data/f%04d %d %s" % (i, size, kind))
        if i % 90 == 0:
            lines.append("TOP 2")
        if i % 150 == 0:
            lines.append("REPORT")
    lines.extend(["FILTER DIR 1000000", "TOP 6", "REPORT", "EXIT"])
    return lines


def stress_churn():
    lines = []
    for i in range(120):
        lines.append("ADD /churn/c%03d %d %s" % (i, RNG.randint(0, 2000000), "FILE" if i % 2 else "DIR"))
    for i in range(430):
        choice = RNG.randrange(6)
        target = "/churn/c%03d" % RNG.randrange(120)
        if choice == 0:
            lines.append("ADD %s %d DIR" % (target, RNG.randint(0, 4000000)))
        elif choice == 1:
            lines.append("UPDATE %s %d" % (target, RNG.randint(0, 4000000)))
        elif choice == 2:
            lines.append("REMOVE %s" % target)
        elif choice == 3:
            lines.append("ROLLBACK %d" % RNG.randint(0, 4))
        elif choice == 4:
            lines.append("TOP %d" % RNG.randint(0, 5))
        else:
            lines.append("FILTER %s %d" % (RNG.choice(["FILE", "DIR"]), RNG.randint(0, 2000000)))
        if i % 70 == 0:
            lines.append("REPORT")
    lines.extend(["REPORT", "EXIT"])
    return lines


add("19_stress_scale", "stress", "620 deterministic inserts with periodic reports", stress_scale())
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback queries", stress_churn())


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p171_disk_space_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_file = "cases/%s.in" % case["id"]
        with open(os.path.join(ROOT, in_file), "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_file,
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
