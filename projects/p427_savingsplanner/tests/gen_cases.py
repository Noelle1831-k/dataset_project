"""Deterministic case generator for the SavingsPlanner test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)
IDS = ["acct%02d" % i for i in range(40)]
NAMES = ["Goal", "Fund", "Trip", "Car", "Home", "Rain", "Study", "Rent"]


def emit(case_id, tag, description, lines):
    """Write one .in file and return its manifest entry."""
    path = os.path.join(CASES, case_id + ".in")
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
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


def static_cases():
    """Hand-authored cases covering every command and branch."""
    cases = []
    cases.append(emit(
        "01_smoke_basic", "smoke", "Open, fund, and report a single goal.", [
            "OPEN m1 Main 200000",
            "DEPOSIT m1 50000",
            "REPORT",
            "STATS",
            "QUIT",
        ]))
    cases.append(emit(
        "02_smoke_workflow", "smoke", "Full lifecycle with ranking and undo.", [
            "OPEN a Main 100000",
            "DEPOSIT a 60000",
            "WITHDRAW a 15000",
            "TOP 3",
            "QUERY a",
            "UNDO",
            "REPORT",
            "STATS",
        ]))
    cases.append(emit(
        "03_func_open_query", "functional", "Multiple opens and prefix listing.", [
            "OPEN p1 Alpha 100000",
            "OPEN p2 Beta 250000",
            "OPEN p3 Gamma 0",
            "DEPOSIT p2 125000",
            "QUERY p",
            "QUERY p1",
            "QUERY zzz",
            "REPORT",
        ]))
    cases.append(emit(
        "04_func_deposit_withdraw", "functional", "Deposits and withdrawals down to zero.", [
            "OPEN w1 Wallet 300000",
            "DEPOSIT w1 80000",
            "WITHDRAW w1 20000",
            "WITHDRAW w1 60000",
            "REPORT",
            "STATS",
            "WITHDRAW w1 1",
            "DEPOSIT w1 7000",
            "TOP 2",
        ]))
    cases.append(emit(
        "05_func_setgoal_sweep", "functional", "Goal replacement changes progress bps.", [
            "OPEN g1 Saver 1000",
            "DEPOSIT g1 400",
            "SETGOAL g1 500",
            "REPORT",
            "SETGOAL g1 0",
            "REPORT",
            "SETGOAL g1 2000",
            "REPORT",
            "TOP 1",
        ]))
    cases.append(emit(
        "06_func_ranking_ties", "functional", "Bps equality resolved by balance then id.", [
            "OPEN tie_b Zebra 10000",
            "OPEN tie_a Alpha 10000",
            "OPEN tie_c Car 10000",
            "DEPOSIT tie_a 5000",
            "DEPOSIT tie_b 5000",
            "DEPOSIT tie_c 2500",
            "TOP 5",
            "SETGOAL tie_c 5000",
            "TOP 5",
        ]))
    cases.append(emit(
        "07_func_query_prefix", "functional", "Prefix families and wildcard scans.", [
            "OPEN acct-1 Rent 120000",
            "OPEN acct_2 Food 60000",
            "OPEN acct-10 Fun 30000",
            "OPEN other Misc 5000",
            "DEPOSIT acct-1 30000",
            "QUERY acct-",
            "QUERY acct_",
            "QUERY acct",
            "QUERY other",
            "QUERY -",
        ]))
    cases.append(emit(
        "08_func_report_aggregate", "functional", "Met counts with zero-target accounts.", [
            "OPEN r1 A 100000",
            "OPEN r2 B 50000",
            "OPEN r3 C 0",
            "OPEN r4 D 25000",
            "DEPOSIT r1 100000",
            "DEPOSIT r2 25000",
            "DEPOSIT r3 7000",
            "DEPOSIT r4 25000",
            "REPORT",
            "SETGOAL r4 0",
            "REPORT",
            "STATS",
        ]))
    cases.append(emit(
        "09_func_undo_chain", "functional", "LIFO undo across four mutation kinds.", [
            "OPEN u1 Cash 40000",
            "DEPOSIT u1 10000",
            "DEPOSIT u1 5000",
            "SETGOAL u1 20000",
            "WITHDRAW u1 3000",
            "UNDO",
            "UNDO",
            "REPORT",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "QUERY u",
        ]))
    cases.append(emit(
        "10_func_cross_state", "functional", "Interleaved commands share one state.", [
            "OPEN c1 One 30000",
            "OPEN c2 Two 60000",
            "DEPOSIT c1 15000",
            "TOP 2",
            "SETGOAL c1 45000",
            "DEPOSIT c2 60000",
            "REPORT",
            "UNDO",
            "TOP 3",
            "STATS",
            "QUERY c",
        ]))
    cases.append(emit(
        "11_edge_empty", "boundary", "Whitespace-only input yields no output.", [
            "",
            "   ",
            "\t",
            " ",
            "",
        ]))
    cases.append(emit(
        "12_edge_thresholds", "boundary", "Exact, one-below, and capped bps edges.", [
            "OPEN t1 Edge 1000",
            "DEPOSIT t1 999",
            "REPORT",
            "DEPOSIT t1 1",
            "REPORT",
            "DEPOSIT t1 500",
            "REPORT",
            "TOP 1",
            "TOP 99",
            "OPEN t2 Zero 0",
            "DEPOSIT t2 1",
            "TOP 3",
        ]))
    cases.append(emit(
        "13_edge_zero_neg_extremes", "boundary", "Zeros, negatives, and money caps.", [
            "OPEN z1 Zero 0",
            "DEPOSIT z1 0",
            "DEPOSIT z1 -5",
            "SETGOAL z1 -1",
            "DEPOSIT z1 100000000000",
            "WITHDRAW z1 100000000000",
            "SETGOAL z1 100000000000",
            "REPORT",
            "STATS",
            "OPEN z2 Cap 100000000001",
            "TOP 2",
        ]))
    cases.append(emit(
        "14_edge_single_and_ties", "boundary", "Single account then equal-balance median.", [
            "OPEN s1 Solo 5000",
            "DEPOSIT s1 2500",
            "STATS",
            "TOP 1",
            "OPEN s2 Pair 5000",
            "OPEN s3 Pair 5000",
            "DEPOSIT s2 500",
            "DEPOSIT s3 500",
            "STATS",
            "TOP 5",
        ]))
    cases.append(emit(
        "15_cf_early_exits", "control_flow", "Guard clauses and QUIT halts processing.", [
            "OPEN",
            "DEPOSIT ghost 100",
            "WITHDRAW",
            "OPEN e1 Early 100000",
            "DEPOSIT e1 20000",
            "TOP 0",
            "QUIT",
            "DEPOSIT e1 999999",
            "REPORT",
        ]))
    cases.append(emit(
        "16_cf_loop_continue_break", "control_flow", "Alternating sweeps with empty prefixes.", [
            "OPEN f1 Alpha 20000",
            "OPEN f2 Beta 40000",
            "OPEN f3 Gamma 80000",
            "DEPOSIT f2 10000",
            "QUERY zzz",
            "QUERY qqq",
            "TOP 2",
            "DEPOSIT f3 20000",
            "WITHDRAW f2 5000",
            "QUERY f",
            "TOP 1",
            "UNDO",
            "UNDO",
            "REPORT",
            "QUERY -",
            "STATS",
        ]))
    cases.append(emit(
        "17_err_syntax_args", "error_handling", "Arity, case, and token type failures.", [
            "OPEN a1 Name 1000",
            "DEPOSIT",
            "DEPOSIT a1",
            "DEPOSIT a1 10 20",
            "OPEN a2 Name abc",
            "OPEN a3 Name -5",
            "OPEN a4 Name 100000000001",
            "OPEN a5 Name 12x",
            "deposit a1 5",
            "TOP -1",
            "TOP abc",
            "QUERY",
            "REPORT extra",
            "STATS 1",
            "FROB a1",
            "REPORT",
        ]))
    cases.append(emit(
        "18_err_domain_recovery", "error_handling", "Domain errors followed by recovery.", [
            "OPEN d1 Fund 50000",
            "OPEN d1 Twice 100000",
            "DEPOSIT missing 100",
            "WITHDRAW d1 60000",
            "SETGOAL missing 5",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "DEPOSIT d1 25000",
            "WITHDRAW d1 25000",
            "OPEN d2 Fresh 10000",
            "DEPOSIT d2 4000",
            "REPORT",
            "QUERY d",
            "TOP 3",
        ]))
    return cases


def stress_scale():
    """Six hundred deterministic commands over a bounded account pool."""
    lines = []
    created = {}
    while len(lines) < 600:
        roll = RNG.random()
        token = IDS[RNG.randrange(len(IDS))]
        if roll < 0.24:
            target = RNG.randint(0, 500000)
            lines.append("OPEN " + token + " " + NAMES[RNG.randrange(len(NAMES))]
                         + " " + str(target))
            created[token] = target
            lines.append("DEPOSIT " + token + " " + str(RNG.randint(1, 90000)))
        elif roll < 0.48:
            lines.append("DEPOSIT " + token + " " + str(RNG.randint(1, 120000)))
        elif roll < 0.64:
            lines.append("WITHDRAW " + token + " " + str(RNG.randint(1, 60000)))
        elif roll < 0.74:
            lines.append("SETGOAL " + token + " " + str(RNG.randint(0, 400000)))
        elif roll < 0.81:
            lines.append("UNDO")
        elif roll < 0.90:
            lines.append("TOP " + str(RNG.randint(1, 6)))
        elif roll < 0.96:
            lines.append("QUERY " + RNG.choice(["acct", "acct0", "acct1", "-"]))
        else:
            lines.append(RNG.choice(["REPORT", "STATS"]))
    return lines[:600]


def stress_churn():
    """Five hundred adversarial add/update/delete/undo interleavings."""
    lines = []
    live = 0
    while len(lines) < 500:
        roll = RNG.random()
        token = IDS[RNG.randrange(len(IDS))]
        if roll < 0.30:
            lines.append("OPEN " + token + " " + NAMES[RNG.randrange(len(NAMES))]
                         + " " + str(RNG.randint(0, 300000)))
            live += 1
        elif roll < 0.42:
            lines.append("DEPOSIT " + token + " " + str(RNG.randint(500, 75000)))
        elif roll < 0.52:
            lines.append("WITHDRAW " + token + " " + str(RNG.randint(500, 40000)))
        elif roll < 0.62:
            lines.append("SETGOAL " + token + " " + str(RNG.randint(0, 250000)))
        elif roll < 0.78:
            lines.append("UNDO")
            if live > 0:
                live -= 1
        elif roll < 0.86:
            lines.append("TOP " + str(RNG.randint(1, 4)))
        elif roll < 0.92:
            lines.append("QUERY " + RNG.choice(["-", "acct0", "acct2"]))
        elif roll < 0.96:
            lines.append(RNG.choice(["REPORT", "STATS"]))
        else:
            lines.append("WITHDRAW " + token + " " + str(RNG.randint(1, 5) * 100000))
    return lines


def main():
    """Generate all case inputs plus the manifest."""
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    cases = static_cases()
    cases.append(emit(
        "19_stress_scale", "stress", "600 deterministic mixed commands.", stress_scale()))
    cases.append(emit(
        "20_stress_adversarial_churn", "stress", "500 churn commands with undo storms.",
        stress_churn()))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p427_savingsplanner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
