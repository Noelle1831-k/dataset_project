"""Deterministic generator for the SecurityWatcher semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TASK_ID = "p194_securitywatcher"

CASES = []


def emit(case_id, tag, description, lines):
    text = "\n".join(lines) + "\n" if lines else "\n"
    with open(os.path.join(CASE_DIR, case_id + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_commands(rng, count, adversarial):
    pool_ids = ["p%02d" % i for i in range(1, 13)]
    pool_ids += ["f%02d" % i for i in range(1, 9)]
    pool_ids += ["l%02d" % i for i in range(1, 7)]
    kinds = ["process", "file", "log"]
    names = ["alpha", "beta", "gamma", "delta", "omega", "sigma", "zeta", "kappa"]
    statuses = ["ALL", "open", "quarantined", "removed"]
    lines = []
    while len(lines) < count:
        roll = rng.randrange(100)
        item_id = rng.choice(pool_ids)
        kind = rng.choice(kinds)
        if roll < 30:
            lines.append("ADD %s %s %d %s" % (
                item_id, kind, rng.randrange(0, 101), rng.choice(names)))
        elif roll < 50:
            lines.append("OBSERVE %s %d" % (item_id, rng.randrange(-50, 51)))
        elif roll < 58:
            lines.append("QUARANTINE " + item_id)
        elif roll < 66:
            lines.append("PURGE %d" % rng.randrange(0, 101))
        elif roll < 76:
            lines.append("UNDO")
        elif roll < 86:
            if rng.randrange(2) == 0:
                lines.append("LIST " + rng.choice(statuses))
            else:
                lines.append("LIST %s %s" % (rng.choice(statuses), kind))
        elif roll < 94:
            if rng.randrange(2) == 0:
                lines.append("TOP %d" % rng.randrange(1, 21))
            else:
                lines.append("TOP %d %s" % (rng.randrange(1, 21), kind))
        elif roll < 98:
            lines.append("HEALTH")
        elif adversarial:
            bad = rng.randrange(6)
            if bad == 0:
                lines.append("ADD %s" % item_id)
            elif bad == 1:
                lines.append("OBSERVE ghost 7")
            elif bad == 2:
                lines.append("TOP 0")
            elif bad == 3:
                lines.append("PURGE 101")
            elif bad == 4:
                lines.append("LIST bogus")
            else:
                lines.append("FROBNICATE now")
        else:
            lines.append("HEALTH")
    return lines


def main():
    rng = random.Random(2026)
    os.makedirs(CASE_DIR, exist_ok=True)

    emit("01_smoke_basic", "smoke", "Add two findings, list and health", [
        "ADD host_proc process 55 auditd",
        "ADD cfg_file file 12 passwd.bak",
        "",
        "LIST ALL",
        "HEALTH",
    ])
    emit("02_smoke_workflow", "smoke", "Full add/observe/quarantine/purge/undo cycle", [
        "ADD p1 process 60 scanner",
        "ADD f1 file 85 dropper.bin",
        "ADD l1 log 20 auth.log",
        "OBSERVE p1 25",
        "OBSERVE f1 10",
        "QUARANTINE l1",
        "TOP 3",
        "PURGE 85",
        "UNDO",
        "LIST ALL",
        "HEALTH",
    ])

    emit("03_func_add_list", "functional", "Creation across kinds plus duplicate guard", [
        "ADD alpha process 10 worker",
        "ADD beta file 40 config",
        "ADD gamma log 90 syslog",
        "ADD beta file 40 config",
        "ADD delta process 40 helper",
        "LIST ALL",
        "LIST ALL file",
        "LIST open",
        "HEALTH",
    ])
    emit("04_func_observe_clamp", "functional", "Observation clamping and auto quarantine invariant", [
        "ADD low process 0 probe",
        "OBSERVE low -50",
        "OBSERVE low -50",
        "OBSERVE low 45",
        "ADD high file 70 loader",
        "OBSERVE high 19",
        "OBSERVE high 1",
        "OBSERVE high 50",
        "OBSERVE high 0",
        "ADD mid log 100 sealed",
        "OBSERVE mid -50",
        "LIST ALL",
        "TOP 5",
        "HEALTH",
    ])
    emit("05_func_quarantine_states", "functional", "State machine transitions and undo of quarantine", [
        "ADD q1 process 30 sandbox",
        "QUARANTINE q1",
        "QUARANTINE q1",
        "OBSERVE q1 5",
        "UNDO",
        "LIST quarantined",
        "OBSERVE q1 5",
        "QUARANTINE missing",
        "ADD q2 file 95 payload",
        "PURGE 0",
        "QUARANTINE q2",
        "UNDO",
        "LIST ALL",
        "HEALTH",
    ])

    emit("06_func_purge_batch", "functional", "Atomic batch purge with threshold sweep and undo", [
        "ADD b1 file 100 x1",
        "ADD b2 file 90 x2",
        "ADD b3 file 80 x3",
        "ADD b4 log 50 x4",
        "QUARANTINE b4",
        "PURGE 90",
        "LIST removed",
        "HEALTH",
        "UNDO",
        "LIST quarantined",
        "PURGE 0",
        "LIST ALL",
        "HEALTH",
        "UNDO",
        "HEALTH",
    ])
    emit("07_func_undo_chain", "functional", "Layered undo replay across four mutation kinds", [
        "ADD u1 process 20 one",
        "OBSERVE u1 30",
        "QUARANTINE u1",
        "ADD u2 file 60 two",
        "PURGE 50",
        "HEALTH",
        "UNDO",
        "HEALTH",
        "UNDO",
        "HEALTH",
        "UNDO",
        "HEALTH",
        "UNDO",
        "HEALTH",
        "LIST ALL",
    ])
    emit("08_func_list_filters", "functional", "Status and kind filter combinations", [
        "ADD a1 process 10 pa",
        "ADD a2 process 30 pb",
        "ADD b1 file 80 fb",
        "ADD c1 log 50 lc",
        "QUARANTINE a2",
        "PURGE 80",
        "LIST open process",
        "LIST open file",
        "LIST quarantined",
        "LIST removed log",
        "LIST ALL log",
        "LIST bogus",
        "LIST ALL nope",
        "HEALTH",
    ])
    emit("09_func_top_ties", "functional", "Ranking ties resolved by obs then id", [
        "ADD t1 process 70 same",
        "ADD t2 file 70 same",
        "ADD t3 log 70 same",
        "OBSERVE t3 0",
        "OBSERVE t3 0",
        "OBSERVE t2 0",
        "ADD t4 file 90 high",
        "ADD t5 process 90 high",
        "TOP 10",
        "TOP 3",
        "TOP 1 file",
        "TOP 100",
        "PURGE 90",
        "TOP 10",
        "HEALTH",
    ])
    emit("10_func_health_math", "functional", "Integer mean, maxima and quarantine penalty", [
        "ADD h1 process 10 a",
        "ADD h2 process 20 b",
        "ADD h3 file 33 c",
        "ADD h4 log 66 d",
        "OBSERVE h1 5",
        "OBSERVE h2 5",
        "QUARANTINE h4",
        "HEALTH",
        "PURGE 60",
        "HEALTH",
        "UNDO",
        "HEALTH",
        "ADD h5 file 100 e",
        "OBSERVE h5 1",
        "HEALTH",
    ])

    emit("11_edge_empty", "boundary", "Whitespace-only input produces no output", [
        "   ",
        "\t\t",
        "",
        "   \t ",
    ])
    emit("12_edge_thresholds", "boundary", "Exact 89/90/100 boundaries and inclusive purge", [
        "ADD t89 log 89 e89",
        "ADD t90 file 90 e90",
        "OBSERVE t89 1",
        "OBSERVE t89 0",
        "OBSERVE t90 0",
        "ADD t100 process 100 e100",
        "OBSERVE t100 -50",
        "OBSERVE t100 -50",
        "OBSERVE t100 -6",
        "PURGE 90",
        "PURGE 100",
        "UNDO",
        "TOP 100",
        "LIST ALL",
        "HEALTH",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero risk, signed zero and clamp extremes", [
        "ADD z0 file 0 zero",
        "OBSERVE z0 -0",
        "OBSERVE z0 -50",
        "OBSERVE z0 50",
        "ADD z1 process 1 one",
        "OBSERVE z1 -50",
        "OBSERVE z1 -50",
        "ADD z100 log 100 maxed",
        "OBSERVE z100 50",
        "ADD neg1 file -1 badrisk",
        "ADD neg2 file -0 zeroRisk",
        "LIST ALL",
        "TOP 3",
        "HEALTH",
        "UNDO",
        "HEALTH",
    ])
    emit("14_edge_single_and_ties", "boundary", "Single entity lifecycle and tie ordering", [
        "ADD s1 file 50 only",
        "LIST ALL",
        "TOP 1",
        "HEALTH",
        "OBSERVE s1 -50",
        "TOP 1",
        "QUARANTINE s1",
        "TOP 5",
        "HEALTH",
        "PURGE 0",
        "HEALTH",
        "UNDO",
        "LIST quarantined",
        "QUIT",
        "ADD later file 99 ignored",
    ])

    emit("15_cf_early_exits", "control_flow", "Recovery after errors, empty history, early QUIT", [
        "ADD a1 process 30 one",
        "OBSERVE ghost 5",
        "TOP 0",
        "LIST open badkind",
        "ADD a1 process 30 dup",
        "PURGE 200",
        "UNDO",
        "UNDO",
        "UNDO",
        "HEALTH",
        "QUIT",
        "ADD a2 file 80 never",
    ])
    loop_lines = []
    for i in range(1, 9):
        loop_lines.append("ADD m%d %s %d n%d" % (
            i, ["process", "file", "log"][i % 3], (i * 11) % 101, i))
    for i in range(1, 9):
        loop_lines.append("OBSERVE m%d %d" % (i, -20 if i % 2 == 0 else 14))
        if i == 3:
            loop_lines.append("OBSERVE m3 50")
            loop_lines.append("OBSERVE m3 50")
        if i == 5:
            loop_lines.append("PURGE 70")
        if i == 6:
            loop_lines.append("QUARANTINE m1")
    loop_lines.append("LIST ALL")
    loop_lines.append("HEALTH")
    for _ in range(30):
        loop_lines.append("UNDO")
    loop_lines.append("HEALTH")
    loop_lines.append("LIST ALL")
    emit("16_cf_loop_continue_break", "control_flow",
         "Repeated observe/purge cycles then full undo drain", loop_lines)

    emit("17_err_syntax_args", "error_handling", "Malformed arity, ids, kinds and numbers", [
        "ADD",
        "ADD a1",
        "ADD a1 file",
        "ADD a1 file 5",
        "ADD a1 file 5 n extra",
        "ADD bad!id file 5 n",
        "ADD a1 nope 5 n",
        "ADD a1 file 101 n",
        "ADD a1 file -1 n",
        "ADD a1 file 5 abcdefghijabcdefghijabcdefghijabcd",
        "OBSERVE",
        "OBSERVE a1",
        "OBSERVE bad!id 5",
        "OBSERVE a1 51",
        "OBSERVE a1 -51",
        "OBSERVE a1 x5",
        "QUARANTINE",
        "QUARANTINE a1 extra",
        "PURGE",
        "PURGE -1",
        "PURGE 100 5",
        "TOP",
        "TOP 0",
        "TOP 101",
        "TOP 5 extra extra",
        "LIST",
        "LIST ALL file extra",
        "HEALTH 1",
        "UNDO now",
        "",
    ])
    emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "QUARANTINE missing",
        "OBSERVE missing 5",
        "ADD dup file 10 d",
        "ADD dup file 20 d",
        "QUARANTINE dup",
        "OBSERVE dup 5",
        "PURGE 50",
        "QUARANTINE dup",
        "UNDO",
        "LIST ALL",
        "TOP 3",
        "HEALTH",
        "ADD ok file 20 recov",
        "OBSERVE ok 15",
        "TOP 2",
        "UNDO",
        "UNDO",
        "HEALTH",
    ])

    emit("19_stress_scale", "stress", "600 mixed deterministic commands",
         stress_commands(rng, 600, False))
    emit("20_stress_adversarial_churn", "stress", "520 interleaved churn with invalid probes",
         stress_commands(rng, 520, True))

    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
