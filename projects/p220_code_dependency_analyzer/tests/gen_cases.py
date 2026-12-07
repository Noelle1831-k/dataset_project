"""Deterministic semantic-preservation case generator for the analyzer."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)
CASES = []


def add_case(cid, tag, lines, description):
    text = ""
    for line in lines:
        text += line + "\n"
    CASES.append({
        "id": cid,
        "tag": tag,
        "text": text,
        "description": description,
    })


def func_cases():
    add_case("01_smoke_basic", "smoke", [
        "ADD 1 auth module 120",
        "ADD 2 db class 300",
        "DEP 1 2",
        "STATS",
        "IMPACT 2",
        "QUIT",
    ], "two nodes, one edge, stats and direct impact")
    add_case("02_smoke_workflow", "smoke", [
        "ADD 10 api module 400",
        "ADD 11 service class 250",
        "ADD 12 repo function 90",
        "DEP 10 11",
        "DEP 11 12",
        "IMPACT 12",
        "RANK 3",
        "STATS",
        "UNDO 1",
        "IMPACT 12",
        "QUIT",
    ], "three-node chain with rank and rollback")
    add_case("03_func_linear_chain", "functional", [
        "ADD 1 m1 module 10",
        "ADD 2 m2 module 20",
        "ADD 3 m3 class 30",
        "ADD 4 m4 class 40",
        "ADD 5 m5 function 50",
        "ADD 6 m6 function 60",
        "DEP 1 2",
        "DEP 2 3",
        "DEP 3 4",
        "DEP 4 5",
        "DEP 5 6",
        "IMPACT 6",
        "IMPACT 1",
        "STATS",
        "CYCLE",
    ], "six-node linear dependency chain")
    add_case("04_func_cycle_detection", "functional", [
        "ADD 1 a module 1",
        "ADD 2 b module 2",
        "ADD 3 c module 3",
        "ADD 4 d class 4",
        "ADD 5 e class 5",
        "ADD 6 f function 6",
        "ADD 7 g function 7",
        "DEP 1 2",
        "DEP 2 3",
        "DEP 3 1",
        "DEP 4 5",
        "DEP 5 4",
        "DEP 2 4",
        "CYCLE",
        "DEP 6 7",
        "DEP 7 6",
        "CYCLE",
        "DEL 4",
        "CYCLE",
    ], "nested cycles with canonical shortest-cycle reporting")
    add_case("05_func_rank_ties", "functional", [
        "ADD 1 hub module 100",
        "ADD 2 leaf1 class 20",
        "ADD 3 leaf2 class 30",
        "ADD 4 leaf3 function 40",
        "ADD 5 leaf4 function 50",
        "ADD 6 lone module 60",
        "DEP 2 1",
        "DEP 3 1",
        "DEP 4 1",
        "RANK 4",
        "RANK 2",
        "IMPACT 1",
        "IMPACT 5",
    ], "top-K ranking with equal-score id tie-breaks")
    add_case("06_func_undo_redo", "functional", [
        "ADD 1 alpha module 10",
        "ADD 2 beta class 20",
        "ADD 3 gamma function 30",
        "DEP 1 2",
        "DEP 2 3",
        "DEP 1 3",
        "UNDO 2",
        "STATS",
        "IMPACT 3",
        "UNDO 1",
        "ADD 1 alpha module 10",
        "DEP 1 3",
        "STATS",
        "CYCLE",
    ], "multi-step rollback followed by re-application")
    add_case("07_func_delete_cascade", "functional", [
        "ADD 1 core module 500",
        "ADD 2 left class 100",
        "ADD 3 right class 200",
        "ADD 4 top function 70",
        "DEP 4 1",
        "DEP 1 2",
        "DEP 1 3",
        "DEP 2 3",
        "IMPACT 1",
        "DEL 1",
        "IMPACT 4",
        "STATS",
        "UNDO 1",
        "IMPACT 1",
        "STATS",
    ], "node deletion drops incident edges and undo restores them")
    add_case("08_func_kind_filter_rank", "functional", [
        "ADD 1 core module 400",
        "ADD 2 util module 120",
        "ADD 3 svc class 210",
        "ADD 4 model class 90",
        "ADD 5 helper function 30",
        "ADD 6 entry function 10",
        "DEP 3 1",
        "DEP 4 1",
        "DEP 5 2",
        "DEP 6 3",
        "RANK 5 class",
        "RANK 2 module",
        "RANK 100 function",
        "RANK 3",
    ], "kind-filtered ranking and unfiltered fallback")
    add_case("09_func_dep_undep_churn", "functional", [
        "ADD 1 a module 10",
        "ADD 2 b module 20",
        "ADD 3 c class 30",
        "DEP 1 2",
        "DEP 2 3",
        "DEP 1 2",
        "UNDEP 1 2",
        "UNDEP 1 2",
        "DEP 3 1",
        "CYCLE",
        "UNDO 3",
        "CYCLE",
        "STATS",
    ], "duplicate/link-unlink churn resolved by rollback")
    add_case("10_func_stats_aggregate", "functional", [
        "ADD 1 a module 10",
        "ADD 2 b class 20",
        "ADD 3 c function 30",
        "ADD 4 d module 40",
        "ADD 5 e function 50",
        "DEP 1 2",
        "DEP 2 3",
        "DEP 3 1",
        "DEP 4 2",
        "DEP 1 5",
        "STATS",
        "IMPACT 2",
        "RANK 5",
        "UNDO 1",
        "STATS",
    ], "aggregate metrics over a cyclic plus tail graph")


def boundary_cases():
    add_case("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
    ], "empty and whitespace-only stdin terminates cleanly")
    add_case("12_edge_thresholds", "boundary", [
        "ADD 1000000000 maxid module 10000000",
        "ADD 1 minid function 0",
        "DEP 1 1000000000",
        "RANK 1000000000",
        "IMPACT 1000000000",
        "UNDO 20000",
        "STATS",
        "CYCLE",
        "QUIT",
    ], "exact id/loc/rank/undo limit values")
    add_case("13_edge_zero_neg_extremes", "boundary", [
        "ADD 0 zero module 5",
        "ADD -5 neg class 5",
        "ADD 3 bad module -1",
        "ADD 2 ok module 0",
        "ADD 1000000001 over module 1",
        "ADD 4 name$bad module 1",
        "ADD 5 too_long_name_abcdefghijklmnopqrstuvwxyz module 1",
        "RANK 0",
        "UNDO 0",
        "DEP 0 2",
        "STATS",
    ], "zero, negative, overlong and out-of-range arguments")
    add_case("14_edge_single_and_ties", "boundary", [
        "ADD 7 solo module 0",
        "STATS",
        "IMPACT 7",
        "CYCLE",
        "RANK 1000000000",
        "ADD 8 peer module 0",
        "RANK 1000000000",
        "DEL 7",
        "STATS",
    ], "single-node graph then equal-impact ranking")


def control_cases():
    add_case("15_cf_early_exits", "control_flow", [
        "NOPE 1 2",
        "ADD 1",
        "QUIT now",
        "ADD 1 a module 1",
        "ADD 2 b class 2",
        "DEP 1 2",
        "UNDEP 1 1",
        "DEL 9",
        "STATS",
        "ADD 3 c function 3",
        "DEP 3 1",
        "CYCLE",
        "QUIT",
    ], "guard-clause early exits mixed with valid recovery")
    add_case("16_cf_loop_continue_break", "control_flow", [
        "",
        "ADD 1 a module 1",
        "",
        "ADD 2 b class 2",
        "    ",
        "DEP 1 2",
        "DEP 2 1",
        "UNDO 999",
        "STATS",
        "CYCLE",
        "DEP 2 2",
        "UNDO 1",
        "CYCLE",
        "QUIT",
        "ADD 9 unreachable module 9",
    ], "blank-line continues, bounded undo, quit break")


def error_cases():
    add_case("17_err_syntax_args", "error_handling", [
        "ADD",
        "ADD x y z w",
        "ADD 1 a module",
        "ADD 1 a nope 10",
        "DEP 1",
        "DEP a b",
        "IMPACT",
        "RANK",
        "RANK 2 nope",
        "STATS extra",
        "UNDO",
        "BOGUS payload",
        "ADD 1 a module 10",
        "ADD 2 b class 20",
        "DEP 1 2",
        "IMPACT 2",
    ], "syntax/type errors each followed by valid recovery")
    add_case("18_err_domain_recovery", "error_handling", [
        "IMPACT 5",
        "DEP 5 6",
        "DEL 5",
        "ADD 1 a module 1",
        "ADD 1 dup module 2",
        "DEP 1 1",
        "DEP 1 2",
        "DEP 1 2",
        "UNDEP 1 2",
        "UNDEP 1 2",
        "UNDO 1",
        "IMPACT 1",
        "ADD 2 b class 20",
        "DEP 2 1",
        "CYCLE",
    ], "domain errors for missing ids, self loops and absent edges")


def stress_cases():
    lines = []
    for nid in range(1, 81):
        kind = ("module", "class", "function")[nid % 3]
        lines.append("ADD %d n%d %s %d" % (nid, nid, kind, nid * 10))
    for nid in range(1, 80):
        lines.append("DEP %d %d" % (nid, nid + 1))
    for _ in range(30):
        src = RNG.randint(1, 80)
        dst = RNG.randint(1, 80)
        if src == dst:
            dst = dst % 80 + 1
        lines.append("DEP %d %d" % (src, dst))
    added = 80
    for step in range(320):
        pick = step % 10
        if step % 30 == 3:
            lines.append("STATS")
        elif step % 45 == 8:
            lines.append("CYCLE")
        elif pick == 5 or pick == 9:
            lines.append("RANK %d" % (RNG.randint(1, 10),))
        elif pick == 2 and step % 40 == 2:
            added += 1
            lines.append("ADD %d s%d module %d" % (added, added, added))
            lines.append("DEP %d %d" % (added, RNG.randint(1, 80)))
        else:
            lines.append("IMPACT %d" % (RNG.randint(1, 80),))
    add_case("19_stress_scale", "stress", lines, "80-node graph with 500+ mixed operations")

    churn = []
    for nid in range(1, 121):
        kind = ("module", "class", "function")[nid % 3]
        churn.append("ADD %d c%d %s %d" % (nid, nid, kind, nid))
    for nid in range(1, 120):
        churn.append("DEP %d %d" % (nid, nid + 1))
    counter = 0
    for step in range(420):
        mode = step % 7
        counter += 1
        if mode == 0:
            churn.append("IMPACT %d" % (RNG.randint(1, 120),))
        elif mode == 1:
            churn.append("UNDO %d" % (RNG.randint(1, 4),))
        elif mode == 2:
            churn.append("DEL %d" % (RNG.randint(1, 120),))
        elif mode == 3:
            churn.append("ADD %d r%d function %d" % (counter + 200, counter, counter))
        elif mode == 4:
            churn.append("DEP %d %d" % (RNG.randint(1, 120), RNG.randint(1, 120)))
        elif mode == 5:
            churn.append("RANK %d" % (RNG.randint(1, 8),))
        else:
            churn.append("STATS")
    add_case("20_stress_adversarial_churn", "stress", churn,
             "interleaved add/del/undo/query churn at scale")

    add_case("21_func_multi_cycle_min", "functional", [
        "ADD 1 one module 1",
        "ADD 2 two module 2",
        "ADD 3 three module 3",
        "ADD 4 four class 4",
        "ADD 5 five class 5",
        "ADD 6 six function 6",
        "ADD 7 seven function 7",
        "DEP 2 3",
        "DEP 3 4",
        "DEP 4 2",
        "DEP 5 6",
        "DEP 6 7",
        "DEP 7 5",
        "DEP 1 2",
        "CYCLE",
        "UNDO 1",
        "DEP 1 5",
        "CYCLE",
        "DEL 2",
        "CYCLE",
    ], "equal-length cycles resolved by smallest id sequence")


def main():
    func_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p220_code_dependency_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = "cases/%s.in" % case["id"]
        out_name = "cases/%s.out" % case["id"]
        with open(os.path.join(BASE, in_name), "w") as handle:
            handle.write(case["text"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
