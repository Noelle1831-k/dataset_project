"""Deterministic test case generator for the ThreatBlocker CLI project."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p167_threatblocker"

CASES = []


def add(cid, tag, lines, description):
    CASES.append({
        "id": cid,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


def add_rule(rid, name, sev, cat, hits):
    return "ADDRULE %d %s %d %d %d" % (rid, name, sev, cat, hits)


def build_smoke():
    add("01_smoke_basic", "smoke", [
        "ADDRULE 1 brute 70 2 40",
        "ADDRULE 2 exfil 55 3 5",
        "LIST",
        "STATS",
        "TOP 2",
        "SCAN 2:50,3:5",
        "QUIT",
        "LIST",
    ], "basic add/list/stats/top/scan with QUIT short circuit")

    add("02_smoke_workflow", "smoke", [
        "",
        "ADDRULE 1 recon 20 1 0",
        "ADDRULE 2 flood 90 4 120",
        "TOG 1 0",
        "SCAN 1:10,4:130",
        "TOP 2",
        "UPD 2 95 4 200",
        "STATS",
        "UNDO",
        "LIST",
        "UNDO",
        "UNDO",
        "LIST",
    ], "full lifecycle workflow including toggle and repeated undo")


def build_functional():
    add("03_func_add_list", "functional", [
        "ADDRULE 1 alpha 10 1 0",
        "ADDRULE 2 beta 25 2 3",
        "ADDRULE 3 gamma 40 3 7",
        "ADDRULE 4 delta 55 4 11",
        "ADDRULE 5 epsilon 70 5 15",
        "LIST",
        "TOP 5",
    ], "distinct insertions and ordered listing")

    add("04_func_update_delete", "functional", [
        "ADDRULE 7 keeper 30 2 4",
        "ADDRULE 8 goner 60 3 9",
        "UPD 7 80 5 99",
        "LIST",
        "DEL 8",
        "LIST",
        "DEL 7",
        "LIST",
        "STATS",
    ], "update then delete transitions shrink the store")

    add("05_func_scan_match", "functional", [
        "ADDRULE 1 low 10 1 0",
        "ADDRULE 2 mid 50 2 20",
        "ADDRULE 3 high 90 3 60",
        "SCAN 1:0",
        "SCAN 2:19",
        "SCAN 2:20",
        "SCAN 3:60",
        "SCAN 3:59",
        "SCAN 1:999",
    ], "exact hits threshold comparison across categories")

    add("06_func_scan_multi", "functional", [
        add_rule(1, "seg1", 100, 1, 0),
        add_rule(2, "seg2", 100, 2, 0),
        add_rule(3, "seg3", 100, 3, 0),
        add_rule(4, "seg4", 100, 4, 0),
        add_rule(5, "seg5", 100, 5, 0),
        add_rule(6, "seg6", 100, 5, 0),
        "SCAN 1:1,2:2,3:3,4:4,5:5,5:9",
        "SCAN 1:0,1:0,1:0",
        "SCAN 5:0,5:100,1:100000",
    ], "multi segment payload with dedupe and 10000 score clamp")

    add("07_func_top_ties", "functional", [
        "ADDRULE 3 sameA 40 1 5",
        "ADDRULE 1 sameB 40 1 5",
        "ADDRULE 2 sameC 40 1 5",
        "ADDRULE 4 bigger 77 2 10",
        "TOP 2",
        "TOP 1",
        "TOP 6",
        "LIST",
    ], "risk ties broken by ascending id and top-k overflow")

    add("08_func_stats_mixed", "functional", [
        "ADDRULE 1 s1 10 1 3",
        "ADDRULE 2 s2 20 2 5",
        "ADDRULE 3 s3 30 3 8",
        "ADDRULE 4 s4 40 4 1",
        "ADDRULE 5 s5 50 5 9",
        "STATS",
        "TOG 2 0",
        "TOG 4 0",
        "STATS",
    ], "odd count median and enabled rate basis points")

    add("09_func_undo_chain", "functional", [
        "ADDRULE 1 a 10 1 1",
        "ADDRULE 2 b 20 2 2",
        "ADDRULE 3 c 30 3 3",
        "UNDO",
        "LIST",
        "UNDO",
        "LIST",
        "ADDRULE 4 d 40 4 4",
        "UNDO",
        "LIST",
        "UNDO",
        "UNDO",
        "UNDO",
    ], "undo restores successive snapshots including after re-add")

    add("10_func_cross_state", "functional", [
        "ADDRULE 1 watch 60 2 30",
        "SCAN 2:40",
        "UPD 1 100 5 80",
        "SCAN 2:40",
        "SCAN 5:80",
        "DEL 1",
        "SCAN 2:40",
        "ADDRULE 1 watch 5 2 1",
        "SCAN 2:40",
        "STATS",
    ], "mutations change later scan results deterministically")

    add("11_func_toggle_matrix", "functional", [
        "ADDRULE 1 t1 80 1 10",
        "ADDRULE 2 t2 80 1 10",
        "SCAN 1:10",
        "TOG 1 0",
        "SCAN 1:10",
        "TOG 1 1",
        "SCAN 1:10",
        "TOG 2 0",
        "LIST",
        "STATS",
        "TOP 2",
    ], "enable flag participates in scan, list, stats and risk")


def build_boundary():
    add("12_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "LIST",
        "STATS",
        "TOP 3",
        "UNDO",
        "SCAN 1:0",
    ], "whitespace only lines are ignored before empty-store queries")

    add("13_edge_thresholds", "boundary", [
        "ADDRULE 1 min 1 1 0",
        "ADDRULE 2 max 100 5 0",
        "SCAN 1:0,5:0",
        "UPD 1 100 5 0",
        "UPD 2 1 1 0",
        "SCAN 1:0,5:0",
        "TOG 1 1",
        "TOG 2 0",
        "STATS",
        "ADDRULE 3 exact 50 3 25",
        "SCAN 3:24",
        "SCAN 3:25",
        "SCAN 3:26",
    ], "severity 1/100 and category 1/5 range edges plus exact hit equality")

    add("14_edge_zero_neg_extremes", "boundary", [
        "ADDRULE -1 neg 10 1 0",
        "ADDRULE 0 zero 10 1 0",
        "ADDRULE 5 five 0 1 0",
        "ADDRULE 5 five 10 0 0",
        "ADDRULE 5 five 10 6 0",
        "ADDRULE 5 five 10 1 -2",
        "ADDRULE +5 plus 10 1 0",
        "ADDRULE 6 six 100 5 0",
        "UPDATE 6 1 1 1",
        "SCAN 1:0",
        "TOP 0",
        "TOP -3",
        "UNDO",
    ], "zeros, negatives, plus-signed id and TOP zero handling")

    add("15_edge_single_and_ties", "boundary", [
        "ADDRULE 42 solo 33 3 3",
        "LIST",
        "STATS",
        "TOP 1",
        "SCAN 3:3",
        "ADDRULE 43 twin 33 3 3",
        "TOP 2",
        "UPD 43 33 3 3",
        "STATS",
        "UNDO",
        "LIST",
    ], "single rule store then exact risk tie pair")


def build_control_flow():
    add("16_cf_early_exits", "control_flow", [
        "",
        "BOGUS one two",
        "list",
        "ADDRULE 1 gate 44 2 8",
        "SCAN 2:9",
        "quit",
        "ADDRULE 2 never 99 1 1",
        "LIST",
        "STATS",
    ], "unknown command, lowercase verbs and quit early exit")

    add("17_cf_loop_continue_break", "control_flow", [
        "ADDRULE 1 c1 10 1 5",
        "ADDRULE 2 c2 20 2 5",
        "ADDRULE 3 c3 30 3 5",
        "ADDRULE 4 c4 40 4 5",
        "ADDRULE 5 c5 50 5 5",
        "SCAN 1:4,2:5,3:6,4:0,5:5",
        "SCAN 2:5,2:5,2:5,3:5",
        "TOG 3 0",
        "SCAN 3:9,5:9",
        "LIST",
        "STATS",
    ], "scan loop skips non-matching segments and disabled rules")

    add("18_cf_alternating", "control_flow", [
        "ADDRULE 1 alt 12 1 2",
        "DEL 99",
        "SCAN 1:2",
        "UPD 1 90 2 40",
        "DEL 1",
        "STATS",
        "UNDO",
        "SCAN 2:40",
        "TOG 1 0",
        "SCAN 2:40",
        "TOP 1",
    ], "alternating success and failure paths keep state coherent")


def build_errors():
    add("19_err_syntax_args", "error_handling", [
        "ADDRULE",
        "ADDRULE 1 onlyname",
        "ADDRULE 1 nm 10 1",
        "ADDRULE 1 nm 10 1 0 extra",
        "UPD",
        "UPD 1 10",
        "DEL",
        "DEL 1 2",
        "TOG 1",
        "TOP",
        "LIST extra",
        "STATS extra",
        "UNDO extra",
        "SCAN",
        "SCAN :",
        "SCAN 1:",
        "SCAN 1:2:3",
        "SCAN 0:1",
        "SCAN 6:1",
        "LIST",
    ], "malformed command arities and payload shapes")

    add("20_err_domain_recovery", "error_handling", [
        "ADDRULE 1 bad sev 101 1 0",
        "ADDRULE 1 bad sev 10 0 0",
        "ADDRULE 1 bad sev 10 6 0",
        "ADDRULE 1 bad sev 10 1 x9",
        "ADDRULE 1 bad#name 10 1 0",
        "ADDRULE 1 ok 10 1 0",
        "ADDRULE 1 dup 20 2 3",
        "UPD 2 50 2 3",
        "ADDRULE 2 ok2 50 2 3",
        "UPD 2 0 2 3",
        "UPD 2 50 2 3",
        "SCAN 2:4",
        "LIST",
        "STATS",
    ], "domain validation errors followed by valid recovery commands")

    names = []
    lines = []
    for i in range(1, 66):
        lines.append("ADDRULE %d n%d 10 1 0" % (i, i))
    lines.append("LIST")
    lines.append("DEL 5")
    lines.append("ADDRULE 65 n65b 12 2 1")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("ADD" + "RULE 66 n66 12 2 1")
    add("21_err_capacity_full", "error_handling", lines,
        "capacity of 64 rules enforced then freed by delete")


def stress_scale():
    rng = random.Random(2026)
    lines = []
    ids = set()
    next_id = 1
    for _ in range(600):
        op = rng.randrange(6)
        if op == 0 or not ids:
            if len(ids) >= 64:
                victim = min(ids)
                ids.discard(victim)
                lines.append("DEL %d" % victim)
                continue
            rid = next_id
            next_id += 1
            lines.append("ADDRULE %d r%d %d %d %d" % (
                rid, rid, rng.randint(1, 100), rng.randint(1, 5), rng.randint(0, 200)))
            ids.add(rid)
        elif op == 1:
            rid = rng.choice(sorted(ids))
            lines.append("UPD %d %d %d %d" % (
                rid, rng.randint(1, 100), rng.randint(1, 5), rng.randint(0, 200)))
        elif op == 2:
            rid = rng.choice(sorted(ids))
            ids.discard(rid)
            lines.append("DEL %d" % rid)
        elif op == 3:
            segs = []
            for _ in range(rng.randint(1, 5)):
                segs.append("%d:%d" % (rng.randint(1, 5), rng.randint(0, 220)))
            lines.append("SCAN " + ",".join(segs))
        elif op == 4:
            lines.append("TOP %d" % rng.randint(1, 12))
        else:
            choice = rng.randrange(4)
            if choice == 0:
                lines.append("LIST")
            elif choice == 1:
                lines.append("STATS")
            elif choice == 2:
                lines.append("UNDO")
            else:
                lines.append("TOG %d %d" % (rng.choice(sorted(ids)), rng.randint(0, 1)))
    add("22_stress_scale", "stress", lines,
        "600 deterministic mixed operations with capacity churn")


def stress_churn():
    rng = random.Random(2026)
    lines = []
    ids = set()
    next_id = 1
    for step in range(260):
        op = rng.randrange(7)
        if op == 0 or not ids:
            rid = next_id
            next_id += 1
            lines.append("ADDRULE %d ch%d %d %d %d" % (
                rid, rid, rng.randint(1, 60), rng.randint(1, 5), rng.randint(0, 50)))
            ids.add(rid)
        elif op == 1:
            rid = rng.choice(sorted(ids))
            lines.append("UPD %d %d %d %d" % (
                rid, rng.randint(1, 60), rng.randint(1, 5), rng.randint(0, 50)))
        elif op == 2:
            rid = rng.choice(sorted(ids))
            ids.discard(rid)
            lines.append("DEL %d" % rid)
        elif op == 3:
            lines.append("UNDO")
        elif op == 4:
            lines.append("SCAN %d:%d,%d:%d" % (
                rng.randint(1, 5), rng.randint(0, 60),
                rng.randint(1, 5), rng.randint(0, 60)))
        elif op == 5:
            lines.append("TOP %d" % rng.randint(1, 8))
        else:
            lines.append("STATS")
    lines.append("LIST")
    lines.append("UNDO")
    lines.append("LIST")
    add("23_stress_adversarial_churn", "stress", lines,
        "260 interleaved add/update/delete/undo/query operations")


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    stress_scale()
    stress_churn()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        body = "\n".join(case["lines"])
        if body:
            body = body + "\n"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
