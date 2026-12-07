#!/usr/bin/env python3
"""Deterministic case generator for the SafeScan protocol (seed 7777)."""

import json
import os
import random

SEED = 7777
BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")


def emit(case_id, tag, lines, description):
    body = "\n".join(lines) + "\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def smoke_basic():
    return [
        "REGISTER F001 /home/u/a.log 120 900",
        "REGISTER F002 /home/u/b.exe 64 8400",
        "REGISTER F003 /home/u/c.dll 32 5200",
        "INSPECT F002",
        "REPORT",
        "EXIT",
    ]


def smoke_workflow():
    return [
        "REGISTER N1 /srv/alpha.bin 2048 4100",
        "UPDATE N1 risk 9600",
        "UPDATE N1 quarantine 1",
        "FILTER status QUARANTINED",
        "LEADERBOARD 2",
        "ROLLBACK 1",
        "REPORT",
        "QUIT",
    ]


def func_register_rules():
    return [
        "REGISTER K1 /opt/one 1 0",
        "REGISTER K2 /opt/two 2 3000",
        "REGISTER K3 /opt/three 3 3001",
        "REGISTER K4 /opt/four 4 7000",
        "REGISTER K5 /opt/five 5 7001",
        "REGISTER K6 /opt/six 6 10000",
        "REGISTER K1 /opt/dup 9 9",
        "INSPECT K1",
        "INSPECT K4",
        "INSPECT K5",
        "REPORT",
        "EXIT",
    ]


def func_update_fields():
    lines = [
        "REGISTER U1 /var/a.dat 100 1200",
        "UPDATE U1 size 4096",
        "UPDATE U1 risk 8200",
        "UPDATE U1 quarantine 1",
        "INSPECT U1",
        "UPDATE U1 path /var/moved.dat",
        "INSPECT U1",
        "UPDATE U1 size 4096",
        "UPDATE U1 risk 3000",
        "INSPECT U1",
        "UPDATE U1 quarantine 0",
        "FILTER status CLEAN",
        "EXIT",
    ]
    return lines


def func_remove_inspect():
    return [
        "REGISTER R1 /a/x 10 5000",
        "REGISTER R2 /a/y 20 8000",
        "REGISTER R3 /a/z 30 2000",
        "INSPECT R2",
        "REMOVE R2",
        "INSPECT R2",
        "FILTER status INFECTED",
        "REMOVE R1",
        "REPORT",
        "REMOVE R2",
        "LEADERBOARD 5",
        "EXIT",
    ]


def func_filter_modes():
    return [
        "REGISTER G1 /etc/hosts 8 100",
        "REGISTER G2 /etc/shadow 12 6400",
        "REGISTER G3 /tmp/x/run.sh 40 9800",
        "REGISTER G4 /tmp/y/payload.bin 900 9900",
        "REGISTER G5 /usr/bin/safe 300 2500",
        "FILTER status CLEAN",
        "FILTER status SUSPECT",
        "FILTER status INFECTED",
        "FILTER minrisk 6400",
        "FILTER maxrisk 2500",
        "FILTER minsize 300",
        "FILTER path /tmp/",
        "FILTER path payload",
        "FILTER path nomatch",
        "EXIT",
    ]


def func_leaderboard_order():
    return [
        "REGISTER T1 /t/a 10 5000",
        "REGISTER T2 /t/b 90 5000",
        "REGISTER T3 /t/c 90 5000",
        "REGISTER T4 /t/d 400 9900",
        "REGISTER T5 /t/e 400 9900",
        "REGISTER T6 /t/f 5 0",
        "LEADERBOARD 3",
        "LEADERBOARD 6",
        "LEADERBOARD 1",
        "EXIT",
    ]


def func_rollback_chain():
    return [
        "REGISTER C1 /chain/a 11 1100",
        "REGISTER C2 /chain/b 22 2200",
        "UPDATE C1 risk 7700",
        "REMOVE C2",
        "UPDATE C1 quarantine 1",
        "FILTER status QUARANTINED",
        "ROLLBACK 1",
        "INSPECT C1",
        "ROLLBACK 2",
        "REPORT",
        "ROLLBACK 1",
        "FILTER status CLEAN",
        "ROLLBACK 9",
        "EXIT",
    ]


def func_report_stats():
    return [
        "REGISTER P1 /r/1 10 0",
        "REGISTER P2 /r/2 20 9000",
        "REGISTER P3 /r/3 30 9001",
        "REGISTER P4 /r/4 40 4500",
        "REGISTER P5 /r/5 50 9999",
        "REGISTER P6 /r/6 60 2500",
        "REGISTER P7 /r/7 70 7000",
        "REGISTER P8 /r/8 80 7001",
        "UPDATE P6 path /r/6b",
        "REPORT",
        "EXIT",
    ]


def func_cross_state():
    return [
        "REGISTER X1 /x/a 100 1200",
        "REGISTER X2 /x/b 200 6600",
        "UPDATE X2 risk 8800",
        "FILTER minsize 150",
        "REMOVE X1",
        "REGISTER X3 /x/c 50 3300",
        "LEADERBOARD 4",
        "UPDATE X2 size 300",
        "INSPECT X2",
        "ROLLBACK 2",
        "REPORT",
        "FILTER status CLEAN",
        "EXIT",
    ]


def edge_empty():
    return [
        "",
        "REPORT",
        "FILTER status CLEAN",
        "FILTER minrisk 0",
        "LEADERBOARD 4",
        "INSPECT NOPE",
        "ROLLBACK 1",
        "   ",
        "EXIT",
    ]


def edge_thresholds():
    lines = []
    values = [0, 1, 2999, 3000, 3001, 6999, 7000, 7001, 9999, 10000]
    for index, risk in enumerate(values):
        lines.append("REGISTER H%02d /th/%d 10 %d" % (index + 1, index, risk))
    lines.append("REPORT")
    lines.append("UPDATE H01 risk 3001")
    lines.append("UPDATE H04 risk 7001")
    lines.append("UPDATE H07 risk 10000")
    lines.append("UPDATE H10 risk 0")
    lines.append("UPDATE H04 quarantine 1")
    lines.append("FILTER status QUARANTINED")
    lines.append("UPDATE H08 quarantine 1")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def edge_zero_neg_extremes():
    return [
        "REGISTER Z1 /z/min 1 0",
        "REGISTER Z2 /z/max 1048576 10000",
        "REGISTER Z3 /z/mid 524288 5000",
        "REGISTER Z4 /z/neg 5 -1",
        "REGISTER Z5 /z/big 1048577 5",
        "REGISTER Z6 /z/risk 5 10001",
        "REGISTER Z7 /z/zero 0 5",
        "UPDATE Z1 size 0",
        "UPDATE Z1 size -3",
        "UPDATE Z2 risk 10001",
        "UPDATE Z1 quarantine 2",
        "INSPECT Z2",
        "FILTER minsize 1048576",
        "LEADERBOARD 64",
        "EXIT",
    ]


def edge_single_and_ties():
    return [
        "REGISTER ONE /only/one 7 5000",
        "INSPECT ONE",
        "LEADERBOARD 64",
        "FILTER status CLEAN",
        "FILTER status SUSPECT",
        "REGISTER TWO /t/2 7 5000",
        "REGISTER THREE /t/3 7 5000",
        "LEADERBOARD 2",
        "REPORT",
        "EXIT",
    ]


def cf_early_exits():
    return [
        "REGISTER E1 /e/a 1 100",
        "EXIT",
        "REGISTER E2 /e/b 2 200",
        "REPORT",
        "",
        "QUIT",
        "REMOVE E1",
    ]


def cf_loop_continue_break():
    return [
        "REGISTER L1 /loop/a 15 1000",
        "UPDATE L1 risk 3000",
        "UPDATE L1 risk 3000",
        "REGISTER L2 /loop/b 25 5000",
        "FILTER path nomatch",
        "FILTER minsize 20",
        "UPDATE L2 quarantine 1",
        "UPDATE L1 risk 9000",
        "UPDATE L1 quarantine 1",
        "REMOVE L1",
        "REMOVE L1",
        "FILTER status INFECTED",
        "REPORT",
        "ROLLBACK 2",
        "FILTER status CLEAN",
        "EXIT",
    ]


def err_syntax_args():
    return [
        "REGISTER",
        "REGISTER A /only-two 5",
        "REGISTER A /p 5 5 extra",
        "UPDATE A risk",
        "UPDATE A risk 5 extra",
        "FILTER status",
        "FILTER bogus 1",
        "LEADERBOARD",
        "LEADERBOARD 0",
        "INSPECT",
        "REPORT extra",
        "REMOVE",
        "ROLLBACK",
        "FLY a b",
        "REGISTER !bad /p 1 1",
        "EXIT now",
    ]


def err_domain_recovery():
    return [
        "REGISTER A1 /ok/a 10 100",
        "REGISTER A1 /ok/dup 10 100",
        "UPDATE A9 risk 5",
        "REGISTER A2 /ok/b 20 9000",
        "UPDATE A2 quarantine 1",
        "UPDATE A1 quarantine 1",
        "REMOVE A9",
        "UPDATE A2 risk 10001",
        "UPDATE A2 risk 7000",
        "INSPECT A2",
        "ROLLBACK 5",
        "ROLLBACK 0",
        "FILTER status CLEAN",
        "REPORT",
        "EXIT",
    ]


def stress_scale(rng):
    lines = []
    live = []
    for index in range(60):
        rid = "S%02d" % index
        size_kb = 10 + index * 17 + rng.randint(0, 5)
        risk = rng.randint(0, 10000)
        lines.append("REGISTER %s /data/f%02d.bin %d %d" % (rid, index, size_kb, risk))
        live.append(rid)
    fields = ("risk", "size", "path")
    for _step in range(540):
        pick = rng.random()
        target = rng.choice(live) if live else "S00"
        if pick < 0.34:
            field = fields[rng.randrange(3)]
            if field == "risk":
                value = str(rng.randint(0, 10000))
            elif field == "size":
                value = str(rng.randint(1, 1048576))
            else:
                value = "/data/m%02d" % rng.randint(0, 40)
            lines.append("UPDATE %s %s %s" % (target, field, value))
        elif pick < 0.48:
            mode = ("status", "minrisk", "maxrisk", "minsize", "path")[rng.randrange(5)]
            if mode == "status":
                value = ("CLEAN", "SUSPECT", "INFECTED", "QUARANTINED")[rng.randrange(4)]
            elif mode == "path":
                value = "/data/"
            elif mode == "minsize":
                value = str(rng.randint(1, 500))
            else:
                value = str(rng.randint(0, 10000))
            lines.append("FILTER %s %s" % (mode, value))
        elif pick < 0.60:
            lines.append("LEADERBOARD %d" % rng.randint(1, 20))
        elif pick < 0.70:
            lines.append("INSPECT %s" % target)
        elif pick < 0.80:
            lines.append("REPORT")
        elif pick < 0.89:
            lines.append("ROLLBACK %d" % rng.randint(1, 3))
        elif pick < 0.95 and len(live) > 45:
            lines.append("REMOVE %s" % live.pop(rng.randrange(len(live))))
        elif len(live) < 64:
            rid = "S%02d" % (len(live) + 60)
            lines.append("REGISTER %s /data/n%02d 64 %d" % (rid, len(live), rng.randint(0, 10000)))
            live.append(rid)
        else:
            lines.append("LEADERBOARD 8")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    lines = []
    for cycle in range(60):
        base = cycle * 3
        a = "C%03dA" % cycle
        b = "C%03dB" % cycle
        lines.append("REGISTER %s /churn/a%03d %d %d" % (a, base, 100 + cycle, rng.randint(0, 10000)))
        lines.append("REGISTER %s /churn/b%03d %d %d" % (b, base, 200 + cycle, rng.randint(0, 10000)))
        lines.append("UPDATE %s risk %d" % (a, rng.randint(0, 10000)))
        if cycle % 3 == 0:
            lines.append("UPDATE %s quarantine 1" % b)
        lines.append("FILTER %s %s" % (
            ("minrisk", "maxrisk", "status")[cycle % 3],
            ("7000", "3000", "INFECTED")[cycle % 3]))
        lines.append("LEADERBOARD %d" % (1 + cycle % 7))
        lines.append("ROLLBACK %d" % (1 + cycle % 3))
        lines.append("INSPECT %s" % a)
        lines.append("REPORT")
        if cycle % 2 == 0:
            lines.append("REMOVE %s" % a)
        else:
            lines.append("UPDATE %s size %d" % (b, 500 + cycle))
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    rng = random.Random(SEED)
    cases = []
    cases.append(emit("01_smoke_basic", "smoke", smoke_basic(), "three registers, inspect and report"))
    cases.append(emit("02_smoke_workflow", "smoke", smoke_workflow(), "quarantine, leaderboard, rollback, report"))
    cases.append(emit("03_func_register_rules", "functional", func_register_rules(), "status band boundaries and duplicate ids"))
    cases.append(emit("04_func_update_fields", "functional", func_update_fields(), "size, risk, quarantine and path updates with drift"))
    cases.append(emit("05_func_remove_inspect", "functional", func_remove_inspect(), "removal, inspect and post-removal lookups"))
    cases.append(emit("06_func_filter_modes", "functional", func_filter_modes(), "all five filter modes including path substring"))
    cases.append(emit("07_func_leaderboard_order", "functional", func_leaderboard_order(), "risk/size/id tie-break ordering"))
    cases.append(emit("08_func_rollback_chain", "functional", func_rollback_chain(), "chained rollbacks across mixed mutations"))
    cases.append(emit("09_func_report_stats", "functional", func_report_stats(), "mean, median, p90 and outlier statistics"))
    cases.append(emit("10_func_cross_state", "functional", func_cross_state(), "cross-command state after remove and rollback"))
    cases.append(emit("11_edge_empty", "boundary", edge_empty(), "empty registry queries and blank lines"))
    cases.append(emit("12_edge_thresholds", "boundary", edge_thresholds(), "exact 3000/3001/7000/7001 risk sweeps"))
    cases.append(emit("13_edge_zero_neg_extremes", "boundary", edge_zero_neg_extremes(), "zero, negative and maximum numeric extremes"))
    cases.append(emit("14_edge_single_and_ties", "boundary", edge_single_and_ties(), "single record and full tie leaderboard"))
    cases.append(emit("15_cf_early_exits", "control_flow", cf_early_exits(), "early EXIT/QUIT stops the remaining stream"))
    cases.append(emit("16_cf_loop_continue_break", "control_flow", cf_loop_continue_break(), "guard clauses and no-match filter continuation"))
    cases.append(emit("17_err_syntax_args", "error_handling", err_syntax_args(), "syntax and argument errors before recovery"))
    cases.append(emit("18_err_domain_recovery", "error_handling", err_domain_recovery(), "domain errors followed by valid recovery commands"))
    cases.append(emit("19_stress_scale", "stress", stress_scale(rng), "600 mixed commands over a saturated registry"))
    cases.append(emit("20_stress_adversarial_churn", "stress", stress_churn(rng), "600 interleaved churn and rollback cycles"))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p075_safescan",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
