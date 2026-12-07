"""Deterministic case generator for the code coverage heatmap engine."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
TASK_ID = "p177_code_coverage_heatmap"
MODULES = ["core", "cli", "util", "io", "net"]


def write_case(case_id, tag, lines, description):
    os.makedirs(CASES, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def basic_lines():
    return [
        "ADD src/parser.py core 420 310",
        "ADD src/store.py core 260 190",
        "ADD src/main.py cli 180 40",
        "STATS",
        "HEAT",
        "LIST * 4000 8000",
        "QUIT",
    ]


def workflow_lines():
    return [
        "ADD alpha.py core 300 150",
        "ADD beta.py cli 120 30",
        "ADD gamma.py util 90 90",
        "UPD alpha.py 240",
        "RANK 3",
        "STATS core",
        "DEL beta.py",
        "UNDO 1",
        "HEAT *",
    ]


def func_add_update():
    return [
        "ADD f1 core 10 5",
        "ADD f2 cli 200 50",
        "UPD f1 8",
        "UPD f2 199",
        "LIST * 0 10000",
        "ADD f1 core 10 3",
        "UPD missing 7",
        "STATS",
    ]


def func_list_ranges():
    return [
        "ADD a core 100 0",
        "ADD b core 100 24",
        "ADD c core 100 25",
        "ADD d io 100 60",
        "ADD e io 100 99",
        "LIST * 2500 6000",
        "LIST core 0 2499",
        "LIST io 9950 10000",
        "LIST nope 0 10000",
    ]


def func_rank_ties():
    ids = ["z9", "a1", "m5", "b2", "k7"]
    lines = []
    for idx in range(len(ids)):
        lines.append("ADD " + ids[idx] + " core 100 30")
    lines += ["RANK 5", "RANK 2", "RANK 9", "RANK 1 core", "RANK 3 cli"]
    return lines


def func_undo_add():
    return [
        "ADD t1 core 50 10",
        "ADD t2 core 50 20",
        "ADD t3 core 50 30",
        "UNDO 1",
        "STATS",
        "UNDO 3",
        "STATS",
        "UNDO 1",
        "LIST * 0 10000",
    ]


def func_undo_update_delete():
    return [
        "ADD u1 core 200 80",
        "ADD u2 core 200 120",
        "ADD u3 core 200 160",
        "UPD u1 190",
        "DEL u2",
        "UPD u3 20",
        "STATS",
        "UNDO 3",
        "STATS",
        "HEAT core",
    ]


def func_stats_shape():
    return [
        "ADD s1 core 100 10",
        "ADD s2 core 100 45",
        "ADD s3 core 100 70",
        "ADD s4 core 100 95",
        "STATS core",
        "ADD s5 cli 7 3",
        "STATS cli",
        "STATS util",
        "STATS *",
    ]


def func_heat_bands():
    return [
        "ADD h0 core 100 0",
        "ADD h1 core 100 10",
        "ADD h2 core 100 50",
        "ADD h3 core 100 60",
        "ADD h4 core 100 80",
        "ADD h5 core 100 100",
        "HEAT core",
        "DEL h2",
        "HEAT *",
    ]


def func_filter_chain():
    return [
        "ADD c1 core 80 20",
        "ADD c2 core 80 44",
        "ADD c3 util 80 44",
        "ADD c4 util 80 72",
        "LIST * 2500 5500",
        "RANK 2 *",
        "STATS *",
        "UPD c2 80",
        "LIST * 9999 10000",
        "HEAT util",
    ]


def edge_empty():
    return ["", "   ", "\t\t", "QUIT", "", "ADD late core 10 1"]


def edge_thresholds():
    return [
        "ADD e0 core 100 0",
        "ADD e25 core 100 25",
        "ADD e50 core 100 50",
        "ADD e75 core 100 75",
        "ADD e100 core 100 100",
        "HEAT core",
        "LIST core 2500 7500",
        "LIST core 2499 2499",
        "LIST core 7501 9999",
        "STATS core",
    ]


def edge_extremes():
    return [
        "ADD z0 core 1000000000 0",
        "ADD z1 core 1 0",
        "ADD z2 core 1000000 999999",
        "ADD z3 core 1 1",
        "STATS core",
        "RANK 4",
        "ADD neg core 5 -1",
        "UPD z0 -5",
        "ADD zero core 0 0",
        "UNDO 0",
    ]


def edge_single_ties():
    return [
        "ADD aaa core 3 1",
        "ADD bbb core 6 2",
        "ADD ccc core 9 3",
        "ADD ddd core 12 4",
        "STATS core",
        "RANK 4",
        "DEL ddd",
        "STATS core",
        "RANK 10",
        "HEAT core",
    ]


def cf_early_exits():
    return [
        "BOGUS",
        "ADD",
        "ADD ok core 100 50",
        "ADD ok core 100 60",
        "UPD ok 500",
        "LIST * 9000 100",
        "STATS core",
        "UNDO 1",
        "LIST *",
        "HEAT core extra",
    ]


def cf_loop_continue():
    lines = []
    for i in range(12):
        if i % 3 == 0:
            lines.append("ADD q" + str(i) + " core " + str(100 + i) + " " + str(i * 5))
        elif i % 3 == 1:
            lines.append("UPD q" + str(i - 1) + " " + str(100 + i - 1))
        else:
            lines.append("RANK 2")
    lines += ["UNDO 4", "STATS", "HEAT *", "DEL q9", "DEL q9", "UNDO 1"]
    return lines


def err_syntax_args():
    return [
        "NOPE a b",
        "ADD onlytwo core",
        "ADD x core 100",
        "ADD x core 100 20 extra",
        "UPD",
        "UPD x 20 extra",
        "DEL",
        "DEL x extra",
        "LIST",
        "LIST * abc 5000",
        "LIST * 5000 10000",
        "HEAT core extra",
    ]


def err_domain_recovery():
    return [
        "ADD d1 core 100 40",
        "ADD d1 core 100 40",
        "ADD d2 core 100 120",
        "UPD ghost 10",
        "DEL ghost",
        "LIST * 8000 3000",
        "ADD d3 io 200 60",
        "UPD d1 100",
        "LIST * 0 10000",
        "DEL d1",
        "UNDO 2",
        "STATS",
    ]


def func_batch_undo_replay():
    lines = []
    for i in range(8):
        lines.append("ADD b" + str(i) + " core 50 " + str(i * 6))
    for i in range(4):
        lines.append("UPD b" + str(i) + " " + str(25 + i))
    for i in range(2, 6):
        lines.append("DEL b" + str(i))
    lines += ["STATS", "UNDO 4", "STATS", "UNDO 8", "LIST * 0 10000", "HEAT"]
    return lines


def edge_star_alias():
    return [
        "ADD m1 core 100 10",
        "ADD m2 util 100 50",
        "ADD m3 io 100 90",
        "LIST * 0 10000",
        "LIST core 0 10000",
        "LIST * 0 4999",
        "RANK 3 *",
        "RANK 1 core",
        "HEAT *",
        "HEAT core",
    ]


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(90):
        module = MODULES[rng.randrange(len(MODULES))]
        total = rng.randrange(1, 500)
        covered = rng.randrange(0, total + 1)
        lines.append("ADD f%03d %s %d %d" % (i, module, total, covered))
    for _ in range(360):
        pick = rng.randrange(100)
        if pick < 45:
            idx = rng.randrange(90)
            total = rng.randrange(1, 400)
            covered = rng.randrange(0, total + 1)
            lines.append("UPD f%03d %d" % (idx, covered))
        elif pick < 60:
            idx = rng.randrange(90)
            lines.append("LIST %s %d %d" % (MODULES[rng.randrange(5)], rng.randrange(0, 10001), rng.randrange(0, 10001)))
        elif pick < 72:
            lines.append("RANK %d" % rng.randrange(1, 20))
        elif pick < 84:
            lines.append("STATS " + MODULES[rng.randrange(5)])
        elif pick < 94:
            lines.append("HEAT " + MODULES[rng.randrange(5)])
        else:
            lines.append("UNDO %d" % rng.randrange(1, 6))
    lines += ["STATS *", "RANK 10", "HEAT *"]
    return lines


def stress_churn():
    rng = random.Random(2026)
    pool = ["k%02d" % i for i in range(24)]
    present = []
    lines = []
    for step in range(480):
        pick = rng.randrange(100)
        if pick < 34:
            file_id = pool[rng.randrange(24)]
            if file_id in present:
                lines.append("UPD %s %d" % (file_id, rng.randrange(0, 201)))
            else:
                present.append(file_id)
                lines.append("ADD %s %s 200 %d" % (file_id, MODULES[rng.randrange(5)], rng.randrange(0, 201)))
        elif pick < 52:
            file_id = pool[rng.randrange(24)]
            lines.append("DEL " + file_id)
            if file_id in present:
                present.remove(file_id)
        elif pick < 70:
            lines.append("UNDO %d" % rng.randrange(1, 4))
        elif pick < 84:
            lines.append("RANK %d" % rng.randrange(1, 9))
        elif pick < 94:
            lines.append("LIST * 0 %d" % rng.randrange(0, 10001))
        else:
            lines.append("STATS")
    lines += ["STATS *", "LIST * 0 10000", "HEAT"]

    return lines


def main():
    specs = [
        ("01_smoke_basic", "smoke", basic_lines()),
        ("02_smoke_workflow", "smoke", workflow_lines()),
        ("03_func_add_update", "functional", func_add_update()),
        ("04_func_list_ranges", "functional", func_list_ranges()),
        ("05_func_rank_ties", "functional", func_rank_ties()),
        ("06_func_undo_add", "functional", func_undo_add()),
        ("07_func_undo_update_delete", "functional", func_undo_update_delete()),
        ("08_func_stats_shape", "functional", func_stats_shape()),
        ("09_func_heat_bands", "functional", func_heat_bands()),
        ("10_func_filter_chain", "functional", func_filter_chain()),
        ("11_edge_empty", "boundary", edge_empty()),
        ("12_edge_thresholds", "boundary", edge_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", edge_extremes()),
        ("14_edge_single_and_ties", "boundary", edge_single_ties()),
        ("15_cf_early_exits", "control_flow", cf_early_exits()),
        ("16_cf_loop_continue_break", "control_flow", cf_loop_continue()),
        ("17_err_syntax_args", "error_handling", err_syntax_args()),
        ("18_err_domain_recovery", "error_handling", err_domain_recovery()),
        ("19_stress_scale", "stress", stress_scale()),
        ("20_stress_adversarial_churn", "stress", stress_churn()),
        ("21_func_batch_undo_replay", "functional", func_batch_undo_replay()),
        ("22_edge_star_alias", "boundary", edge_star_alias()),
    ]
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, lines in specs:
        manifest["cases"].append(write_case(case_id, tag, lines, tag + " case " + case_id))
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
