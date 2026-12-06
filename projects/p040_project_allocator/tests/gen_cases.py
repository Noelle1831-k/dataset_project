"""Deterministic generator for the Project Allocator semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")

TAGS = ["smoke", "functional", "boundary", "control_flow", "error_handling", "stress"]


def write_case(cases, cid, tag, desc, lines):
    text = "\n".join(lines)
    if len(text) > 0 and not text.endswith("\n"):
        text += "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def build_smoke(cases):
    write_case(cases, "01_smoke_basic", "smoke", "basic lifecycle", [
        "INIT 1000",
        "ADD_MEMBER alice backend 20",
        "ADD_TASK api backend 5 4 -",
        "ASSIGN api alice",
        "START api",
        "COMPLETE api",
        "QUERY TASK api",
        "QUERY BUDGET",
        "STATS",
    ])
    write_case(cases, "02_smoke_workflow", "smoke", "dependency workflow", [
        "INIT 2000",
        "ADD_MEMBER bob design 10",
        "ADD_MEMBER cara backend 30",
        "ADD_TASK ui design 3 5 -",
        "ADD_TASK svc backend 4 4 ui",
        "ASSIGN ui bob",
        "START ui",
        "COMPLETE ui",
        "ASSIGN svc cara",
        "START svc",
        "COMPLETE svc",
        "QUERY LIST",
        "RANK TASKS 5",
        "STATS",
    ])


def build_functional(cases):
    write_case(cases, "03_func_all_commands", "functional", "every command once", [
        "INIT 900",
        "ADD_MEMBER m1 code 15",
        "ADD_MEMBER m2 test 12",
        "ADD_TASK t1 code 6 5 -",
        "ADD_TASK t2 test 2 2 t1",
        "QUERY TASK t1",
        "QUERY MEMBER m1",
        "QUERY LIST",
        "QUERY READY",
        "ASSIGN t1 m1",
        "START t1",
        "RANK MEMBERS 2",
        "COMPLETE t1",
        "QUERY READY",
        "ASSIGN t2 m2",
        "START t2",
        "COMPLETE t2",
        "QUERY MEMBER m1",
        "QUERY BUDGET",
        "STATS",
    ])
    write_case(cases, "04_func_dependency", "functional", "blocked dependency then release", [
        "INIT 500",
        "ADD_MEMBER ann code 9",
        "ADD_TASK base code 2 3 -",
        "ADD_TASK mid code 3 4 base",
        "ADD_TASK top code 1 5 mid",
        "ASSIGN base ann",
        "START base",
        "ASSIGN mid ann",
        "START mid",
        "COMPLETE base",
        "START mid",
        "COMPLETE mid",
        "ASSIGN top ann",
        "START top",
        "COMPLETE top",
        "QUERY LIST",
        "STATS",
    ])
    write_case(cases, "05_func_budget", "functional", "budget accounting", [
        "INIT 300",
        "ADD_MEMBER dev code 25",
        "ADD_TASK one code 4 3 -",
        "ADD_TASK two code 4 3 -",
        "ASSIGN one dev",
        "START one",
        "ASSIGN two dev",
        "START two",
        "QUERY BUDGET",
        "COMPLETE one",
        "QUERY BUDGET",
        "STATS",
    ])
    write_case(cases, "06_func_ranking", "functional", "multi-key task ranking", [
        "INIT 5000",
        "ADD_MEMBER w code 10",
        "ADD_TASK a code 2 3 -",
        "ADD_TASK b code 4 5 -",
        "ADD_TASK c code 4 5 -",
        "ADD_TASK d code 1 5 -",
        "ADD_TASK e code 6 1 -",
        "ADD_TASK f code 2 3 -",
        "RANK TASKS 3",
        "RANK TASKS 10",
        "ASSIGN b w",
        "START b",
        "COMPLETE b",
        "RANK TASKS 10",
        "STATS",
    ])
    write_case(cases, "07_func_member_rank", "functional", "member ranking by completed work", [
        "INIT 3000",
        "ADD_MEMBER zed code 40",
        "ADD_MEMBER amy code 5",
        "ADD_MEMBER kim code 5",
        "ADD_TASK p1 code 1 1 -",
        "ADD_TASK p2 code 1 1 -",
        "ADD_TASK p3 code 1 1 -",
        "ASSIGN p1 zed",
        "START p1",
        "COMPLETE p1",
        "ASSIGN p2 amy",
        "START p2",
        "COMPLETE p2",
        "ASSIGN p3 kim",
        "START p3",
        "COMPLETE p3",
        "RANK MEMBERS 2",
        "RANK MEMBERS 0",
    ])
    write_case(cases, "08_func_undo_chain", "functional", "undo start and complete", [
        "INIT 800",
        "ADD_MEMBER f code 10",
        "ADD_TASK job code 3 4 -",
        "ASSIGN job f",
        "START job",
        "COMPLETE job",
        "UNDO",
        "QUERY TASK job",
        "UNDO",
        "QUERY TASK job",
        "QUERY BUDGET",
        "STATS",
        "START job",
        "COMPLETE job",
        "STATS",
    ])
    write_case(cases, "09_func_undo_adds", "functional", "undo add member and task", [
        "INIT 400",
        "ADD_MEMBER temp code 10",
        "ADD_TASK scratch code 2 2 -",
        "UNDO",
        "QUERY LIST",
        "UNDO",
        "QUERY MEMBER temp",
        "UNDO",
        "QUERY LIST",
        "ADD_MEMBER keep code 7",
        "ADD_TASK real code 2 2 -",
        "ASSIGN real keep",
        "START real",
        "COMPLETE real",
        "UNDO",
        "QUERY TASK real",
        "STATS",
    ])
    write_case(cases, "10_func_cross_state", "functional", "cross-command state interplay", [
        "INIT 1200",
        "ADD_MEMBER a code 8",
        "ADD_MEMBER b ops 8",
        "ADD_TASK q1 code 2 2 -",
        "ADD_TASK q2 ops 3 3 q1",
        "ASSIGN q1 a",
        "ASSIGN q2 b",
        "START q1",
        "START q2",
        "QUERY READY",
        "QUERY MEMBER a",
        "QUERY MEMBER b",
        "COMPLETE q1",
        "QUERY READY",
        "COMPLETE q2",
        "RANK MEMBERS 5",
        "QUERY BUDGET",
        "STATS",
        "UNDO",
        "UNDO",
        "QUERY LIST",
    ])


def build_boundary(cases):
    write_case(cases, "11_edge_empty", "boundary", "empty and whitespace input", [
        "",
        "   ",
        "\t",
        "QUIT",
    ])
    write_case(cases, "12_edge_thresholds", "boundary", "exact threshold sweeps", [
        "INIT 100",
        "ADD_MEMBER x code 10",
        "ADD_TASK exact code 10 1 -",
        "ASSIGN exact x",
        "START exact",
        "QUERY BUDGET",
        "ADD_TASK over code 1 1 -",
        "ASSIGN over x",
        "START over",
        "RANK TASKS 1",
        "RANK TASKS 0",
        "RANK TASKS 99",
        "ADD_TASK p1 code 1 1 -",
        "ADD_TASK p5 code 1 5 -",
        "RANK TASKS 2",
        "STATS",
    ])
    write_case(cases, "13_edge_zero_extremes", "boundary", "zero budgets and negatives", [
        "INIT 0",
        "INIT -10",
        "ADD_MEMBER free code 0",
        "ADD_MEMBER neg code -5",
        "ADD_TASK z code 0 1 -",
        "ADD_TASK good code 1 1 -",
        "ASSIGN good free",
        "START good",
        "QUERY BUDGET",
        "STATS",
        "ADD_TASK big code 2147483647 5 -",
        "ADD_TASK huge code 9999999999 5 -",
    ])
    write_case(cases, "14_edge_single_ties", "boundary", "single entity and ties", [
        "INIT 50",
        "ADD_MEMBER solo code 5",
        "ADD_TASK alpha code 1 2 -",
        "ADD_TASK beta code 1 2 -",
        "ADD_TASK gamma code 1 2 -",
        "RANK TASKS 3",
        "RANK MEMBERS 1",
        "ASSIGN beta solo",
        "START beta",
        "COMPLETE beta",
        "START alpha",
        "RANK TASKS 3",
        "STATS",
        "QUERY READY",
    ])


def build_control(cases):
    write_case(cases, "15_cf_early_exits", "control_flow", "guard clauses and early returns", [
        "INIT 200",
        "ADD_TASK ghost code 1 1 -",
        "ASSIGN ghost nobody",
        "START ghost",
        "ADD_MEMBER real code 4",
        "ADD_TASK valid code 2 2 -",
        "ASSIGN valid real",
        "START valid",
        "COMPLETE valid",
        "QUERY TASK ghost",
        "UNDO",
        "UNDO",
        "START valid",
        "QUIT",
    ])
    write_case(cases, "16_cf_loop_continue", "control_flow", "filtering loops with continue", [
        "INIT 2000",
        "ADD_MEMBER m1 code 6",
        "ADD_MEMBER m2 code 6",
        "ADD_TASK a code 1 5 -",
        "ADD_TASK b code 2 1 -",
        "ADD_TASK c code 2 4 a",
        "ADD_TASK d code 3 2 -",
        "ADD_TASK e code 1 5 b",
        "ASSIGN b m1",
        "START b",
        "COMPLETE b",
        "QUERY READY",
        "RANK TASKS 100",
        "ASSIGN a m2",
        "START a",
        "COMPLETE a",
        "QUERY READY",
        "RANK TASKS 2",
        "QUERY LIST",
        "STATS",
    ])
    write_case(cases, "17_cf_alternating", "control_flow", "alternating branches and undo", [
        "INIT 600",
        "ADD_MEMBER p code 7",
        "ADD_MEMBER q test 3",
        "ADD_TASK t1 code 2 3 -",
        "ADD_TASK t2 test 1 2 -",
        "ASSIGN t1 p",
        "ASSIGN t2 q",
        "START t1",
        "START t2",
        "UNDO",
        "START t2",
        "COMPLETE t2",
        "UNDO",
        "COMPLETE t1",
        "UNDO",
        "COMPLETE t1",
        "COMPLETE t2",
        "RANK MEMBERS 2",
        "STATS",
    ])


def build_errors(cases):
    write_case(cases, "18_err_syntax_args", "error_handling", "syntax and argument failures", [
        "INIT 100",
        "INIT",
        "INIT abc",
        "INIT 5 6",
        "ADD_MEMBER",
        "ADD_MEMBER Bad code 5",
        "ADD_MEMBER ok code five",
        "ADD_TASK only",
        "ADD_TASK x code 1 7 -",
        "ADD_TASK y code 1 0 -",
        "BOGUS 1 2",
        "QUERY NOPE",
        "STATS extra",
        "RANK",
        "QUERY",
        "UNDO",
        "INIT 0",
        "STATS",
    ])
    write_case(cases, "19_err_domain_recovery", "error_handling", "domain errors then recovery", [
        "INIT 10",
        "ADD_MEMBER dup code 5",
        "ADD_MEMBER dup code 5",
        "ADD_TASK k code 1 1 missing",
        "ADD_TASK k code 1 1 -",
        "ADD_TASK k code 1 1 -",
        "ASSIGN k ghost",
        "ASSIGN k dup",
        "START k",
        "ADD_TASK other code 1 1 -",
        "ASSIGN other dup",
        "START other",
        "ASSIGN dup none",
        "INIT 100",
        "ADD_MEMBER dup code 5",
        "ADD_TASK k code 20 5 -",
        "ASSIGN k dup",
        "START k",
        "COMPLETE k",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
    ])


def build_stress(cases):
    rng = random.Random(2026)
    lines = ["INIT 100000"]
    for i in range(12):
        lines.append("ADD_MEMBER mm{} code 11".format(i))
    lines.append("ADD_MEMBER bb test 7")
    for i in range(60):
        dep = "-"
        if i % 9 == 0 and i > 0:
            dep = "tt{}".format(i - 1)
        lines.append("ADD_TASK tt{} code {} {} {}".format(i, 1 + (i % 4), 1 + (i % 5), dep))
    for i in range(60):
        lines.append("ASSIGN tt{} mm{}".format(i, i % 12))
        lines.append("START tt{}".format(i))
        lines.append("COMPLETE tt{}".format(i))
        if i % 7 == 0:
            lines.append("QUERY BUDGET")
        if i % 5 == 0:
            lines.append("RANK TASKS 4")
    lines.append("QUERY LIST")
    lines.append("RANK MEMBERS 20")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("QUERY TASK tt59")
    lines.append("STATS")
    while len(lines) < 510:
        lines.append("STATS")
    write_case(cases, "20_stress_scale", "stress", "large deterministic workload", lines)

    lines = ["INIT 4000"]
    members = []
    tasks = []
    for i in range(16):
        ident = "m{}".format(i)
        lines.append("ADD_MEMBER {} code {}".format(ident, 2 + i % 7))
        members.append((ident, 2 + i % 7))
    for i in range(28):
        ident = "k{}".format(i)
        dep = "-"
        if i > 0 and i % 4 == 0:
            dep = "k{}".format(i - 1)
        lines.append("ADD_TASK {} code {} {} {}".format(ident, 1 + i % 3, 1 + i % 5, dep))
        tasks.append((ident, 1 + i % 3, 1 + i % 5))
    for step in range(160):
        pick = rng.randrange(0, 6)
        tid = "k{}".format(step % 28)
        mid = "m{}".format(step % 16)
        if pick == 0:
            lines.append("ASSIGN {} {}".format(tid, mid))
        elif pick == 1:
            lines.append("START {}".format(tid))
        elif pick == 2:
            lines.append("COMPLETE {}".format(tid))
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append("QUERY READY" if step % 2 == 0 else "QUERY LIST")
        else:
            lines.append("RANK TASKS {}".format(step % 9))
    lines.append("QUERY BUDGET")
    lines.append("STATS")
    write_case(cases, "21_stress_churn", "stress", "adversarial churn with undo", lines)


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = []
    build_smoke(cases)
    build_functional(cases)
    build_boundary(cases)
    build_control(cases)
    build_errors(cases)
    build_stress(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p040_project_allocator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
