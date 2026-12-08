#!/usr/bin/env python3
"""Deterministic corpus generator for the code duplication finder."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
ALPHA = ["alpha", "beta", "gamma", "delta", "omega", "kappa", "sigma",
         "theta", "lambda", "zeta", "mu", "nu", "rho", "tau"]

CASES = []


def add(case_id, tag, lines, description):
    """Write one input file and register its manifest entry."""
    os.makedirs(CASE_DIR, exist_ok=True)
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def tokens(count, salt=0):
    return ",".join(ALPHA[(salt + i) % len(ALPHA)] for i in range(count))


def baseline_cases():
    add("01_smoke_basic", "smoke", [
        "REGISTER file=parser tokens=parse,expr,emit,node,expr",
        "REGISTER file=renderer tokens=parse,expr,emit,node,tail",
        "SCAN",
        "REPORT top=3",
        "METRICS",
    ], "two files expose one maximal shared run")

    add("02_smoke_workflow", "smoke", [
        "REGISTER file=alpha tokens=a,b,c,d,e,f",
        "REGISTER file=beta tokens=x,a,b,c,d,e,y",
        "REGISTER file=gamma tokens=a,b,c,d,e,f",
        "SCAN minlen=3",
        "FILTER file=alpha",
        "REPORT top=2",
        "UPDATE file=gamma tokens=z,a,b,c,d,e",
        "SCAN",
        "REPORT top=5",
        "METRICS",
        "ROLLBACK n=1",
        "SCAN",
        "METRICS",
    ], "register, scan, filter, update, rollback and rescan")

    add("03_func_register_remove", "functional", [
        "REGISTER file=one tokens=a,b,c,d",
        "REGISTER file=two tokens=a,b,c,d",
        "REMOVE file=two",
        "SCAN",
        "REPORT",
        "FILTER file=one",
        "METRICS",
        "REMOVE file=one",
        "SCAN",
        "METRICS",
    ], "removal shrinks the pair set and clears duplicates")

    add("04_func_update_rescan", "functional", [
        "REGISTER file=a tokens=x,a,b,c,d",
        "REGISTER file=b tokens=y,a,b,c,d,z",
        "SCAN minlen=4",
        "REPORT",
        "UPDATE file=b tokens=x,a,b,c,d",
        "SCAN minlen=4",
        "REPORT top=2",
        "METRICS",
    ], "update changes block geometry on the next scan")

    add("05_func_scan_minlen_sweep", "functional", [
        "REGISTER file=left tokens=aa,bb,cc,dd,ee,ff,gg",
        "REGISTER file=right tokens=zz,aa,bb,cc,dd,ee,ff",
        "SCAN minlen=2",
        "REPORT",
        "SCAN minlen=3",
        "REPORT",
        "SCAN minlen=5",
        "REPORT",
        "SCAN minlen=6",
        "REPORT top=1",
        "SCAN minlen=7",
        "REPORT",
    ], "minimum block size controls the maximal run cutoff")

    add("06_func_filter_scope", "functional", [
        "REGISTER file=f1 tokens=core,foo,bar,baz,tail",
        "REGISTER file=f2 tokens=pre,core,foo,bar,baz",
        "REGISTER file=f3 tokens=core,foo,bar,baz,tail,end",
        "SCAN",
        "FILTER file=f2 minlen=4",
        "FILTER file=f1 minlen=5",
        "FILTER file=f3",
    ], "filter selects only blocks touching the requested file")

    add("07_func_report_rank_ties", "functional", [
        "REGISTER file=f1 tokens=a,b,c,d",
        "REGISTER file=f2 tokens=z,a,b,c,d",
        "REGISTER file=f3 tokens=a,b,c,d,y",
        "SCAN",
        "REPORT top=2",
        "REPORT top=10",
        "METRICS",
    ], "equal length blocks fall back to name and line ordering")

    add("08_func_rollback_chain", "functional", [
        "REGISTER file=a tokens=a,b,c",
        "REGISTER file=b tokens=a,b,c",
        "SCAN",
        "REPORT",
        "UPDATE file=a tokens=x,y,z",
        "REGISTER file=c tokens=x,y,z",
        "REMOVE file=b",
        "SCAN",
        "ROLLBACK n=2",
        "SCAN",
        "METRICS",
        "ROLLBACK n=2",
        "SCAN",
        "ROLLBACK n=1",
        "SCAN",
    ], "rollback replays inverse operations for two mutations")

    add("09_func_update_loop", "functional", [
        "REGISTER file=loop tokens=a,b,c,d,e",
        "REGISTER file=match tokens=a,b,c,d,e",
        "SCAN",
        "UPDATE file=loop tokens=q,a,b,c,d,e",
        "UPDATE file=loop tokens=r,a,b,c,d,e",
        "UPDATE file=loop tokens=s,a,b,c,d,e",
        "SCAN minlen=5",
        "FILTER file=loop",
        "METRICS",
        "ROLLBACK n=1",
        "SCAN minlen=5",
        "REPORT top=1",
    ], "repeated updates then a single rollback")

    add("10_func_cross_state", "functional", [
        "REGISTER file=a tokens=p,q,r,s,t",
        "REGISTER file=b tokens=p,q,r,s,t,u",
        "REGISTER file=c tokens=v,p,q,r,s,t",
        "REGISTER file=d tokens=w,x,y,z",
        "SCAN minlen=4",
        "METRICS",
        "REMOVE file=d",
        "UPDATE file=a tokens=p,q,r,s,t,u",
        "SCAN minlen=5",
        "FILTER file=a",
        "REPORT top=3",
        "ROLLBACK n=2",
        "SCAN",
        "METRICS",
    ], "metrics track churn across remove, update and rollback")


def boundary_cases():
    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "SCAN",
        "REPORT top=1",
        "METRICS",
        "FILTER file=ghost",
        "EXIT",
    ], "empty registry still scans and reports zero metrics")

    add("12_edge_thresholds", "boundary", [
        "REGISTER file=t1 tokens=p,q,r,s,t",
        "REGISTER file=t2 tokens=p,q,r,s,t",
        "SCAN minlen=2",
        "FILTER file=t1 minlen=2",
        "SCAN minlen=5",
        "FILTER file=t1 minlen=5",
        "SCAN minlen=6",
        "REPORT top=1",
        "SCAN minlen=4",
        "FILTER file=t1 minlen=5",
        "REPORT top=50",
    ], "inclusive minimum and maximum boundaries")

    add("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER file=edge tokens=" + tokens(60),
        "SCAN minlen=2",
        "REPORT top=50",
        "REPORT top=0",
        "REPORT top=-7",
        "ROLLBACK n=-1",
        "ROLLBACK n=0",
        "SCAN minlen=33",
        "SCAN minlen=1",
        "FILTER file=edge minlen=99",
        "REGISTER file=UPPER tokens=a",
        "REGISTER file=huge tokens=" + tokens(65, 2),
        "SCAN minlen=2",
        "METRICS",
    ], "zero, negative and oversized numeric extremes")

    add("14_edge_single_and_ties", "boundary", [
        "REGISTER file=solo tokens=a,b,c,d,e",
        "SCAN",
        "REPORT",
        "METRICS",
        "REGISTER file=copy1 tokens=a,b,c,d,e",
        "REGISTER file=copy2 tokens=a,b,c,d,e",
        "SCAN",
        "REPORT top=4",
        "FILTER file=solo",
    ], "single file means zero pairs while identical copies tie")


def control_cases():
    add("15_cf_early_exits", "control_flow", [
        "REGISTER file=stop tokens=a,b,c",
        "SCAN",
        "EXIT",
        "REGISTER file=ignored tokens=a,b,c",
        "REPORT top=3",
    ], "EXIT stops the loop before trailing commands")

    add("16_cf_loop_continue_break", "control_flow", [
        "REPORT top=2",
        "",
        "REGISTER file=flow tokens=a,b,c,d",
        "  ",
        "NONSENSE arg=1",
        "FILTER file=flow",
        "REGISTER file=flow2 tokens=a,b,c,d",
        "SCAN",
        "FILTER file=flow minlen=4",
        "REPORT top=1",
        "QUIT",
        "METRICS",
    ], "guards and unknown verbs recover, then QUIT breaks the loop")


def error_cases():
    add("17_err_syntax_args", "error_handling", [
        "REGISTER file=x",
        "REGISTER file=y tokens=a,b,c",
        "REGISTER file=z tokens=A,B",
        "REGISTER file=-bad tokens=a,b",
        "REGISTER file=ok tokens=a,,b",
        "REGISTER file=ok extra=1 tokens=a,b",
        "REGISTER file=ok tokens=a,b",
        "UPDATE file=missing tokens=a",
        "REMOVE file=missing",
        "REGISTER File=ok tokens=a,b",
        "REGISTER file=ok tokens=a,b file=dup",
        "SCAN bogus=1",
        "FILTER file=ok minlen=abc",
        "REPORT top=xyz",
        "SCAN",
        "REPORT top=2",
        "METRICS",
    ], "bad arity, keys, token and file syntax followed by recovery")

    add("18_err_domain_recovery", "error_handling", [
        "REGISTER file=alpha tokens=a,b,c,d",
        "REGISTER file=alpha tokens=a,b,c,d",
        "SCAN",
        "UPDATE file=ghost tokens=a,b,c",
        "REMOVE file=ghost",
        "ROLLBACK n=1",
        "ROLLBACK n=0",
        "ROLLBACK n=999",
        "FILTER file=ghost",
        "FILTER file=alpha",
        "REGISTER file=beta tokens=a,b,c,d",
        "REMOVE file=beta",
        "ROLLBACK n=1",
        "SCAN",
        "REPORT top=9",
        "METRICS",
    ], "duplicate, missing, rollback range and empty history recovery")


def stress_cases():
    lines = []
    active = []
    depth = 0
    serial = 0
    for index in range(18):
        name = "mod{:02d}".format(index)
        lines.append("REGISTER file={} tokens={}".format(
            name, tokens(RNG.randint(10, 28), index)))
        active.append(name)
        depth = min(256, depth + 1)
    lines.append("SCAN minlen=3")
    while len(lines) < 680:
        roll = RNG.random()
        if roll < 0.30:
            lines.append("SCAN minlen={}".format(RNG.choice([2, 3, 4, 5])))
        elif roll < 0.44 and active:
            lines.append("REPORT top={}".format(RNG.randint(1, 8)))
        elif roll < 0.60 and active:
            lines.append("FILTER file={} minlen={}".format(
                RNG.choice(active), RNG.choice([2, 3, 4])))
        elif roll < 0.78 and active:
            name = RNG.choice(active)
            lines.append("UPDATE file={} tokens={}".format(
                name, tokens(RNG.randint(8, 24), RNG.randint(0, 13))))
            depth = min(256, depth + 1)
        elif roll < 0.86 and active:
            name = RNG.choice(active)
            lines.append("REMOVE file={}".format(name))
            active.remove(name)
            depth = min(256, depth + 1)
        elif roll < 0.93 and len(active) < 34:
            serial += 1
            name = "extra{:02d}".format(serial)
            lines.append("REGISTER file={} tokens={}".format(
                name, tokens(RNG.randint(8, 30), RNG.randint(0, 13))))
            active.append(name)
            depth = min(256, depth + 1)
        elif roll < 0.98 and depth > 0:
            count = RNG.randint(1, min(4, depth))
            lines.append("ROLLBACK n={}".format(count))
            depth -= count
        else:
            lines.append("METRICS")
    add("19_stress_scale", "stress", lines,
        "roughly 680 mixed commands over a rolling registry")

    churn = []
    active = []
    depth = 0
    serial = 0
    for cycle in range(96):
        serial += 1
        name = "churn{:03d}".format(serial)
        churn.append("REGISTER file={} tokens={}".format(
            name, tokens(12, cycle)))
        active.append(name)
        depth = min(256, depth + 1)
        churn.append("UPDATE file={} tokens={}".format(
            name, tokens(14, cycle + 3)))
        depth = min(256, depth + 1)
        if cycle % 3 == 0:
            victim = active.pop(cycle % len(active))
            churn.append("REMOVE file={}".format(victim))
            depth = min(256, depth + 1)
        churn.append("SCAN minlen={}".format(2 + cycle % 4))
        churn.append("REPORT top=3")
        if active:
            churn.append("FILTER file={}".format(active[len(active) // 2]))
        if depth > 0:
            count = 1 + cycle % 2
            churn.append("ROLLBACK n={}".format(count))
            depth -= count
        churn.append("METRICS")
    add("20_stress_adversarial_churn", "stress", churn,
        "interleaved create, update, remove, rollback and queries")


def main():
    baseline_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p245_code_duplication_finder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=1)
        handle.write("\n")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
