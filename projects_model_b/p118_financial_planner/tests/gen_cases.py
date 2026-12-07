#!/usr/bin/env python3
"""Deterministic generator for the p118_financial_planner case suite."""

import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
CATEGORIES = ["food", "rent", "travel", "health", "utilities", "fun", "tuition", "gifts"]
STOP = ["EXIT"]


def emit(cases, case_id, tag, lines, description):
    """Write one .in file and append its manifest entry."""
    if isinstance(lines, list):
        text = "\n".join(lines) + "\n"
    else:
        text = lines
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def case_smoke_basic():
    return [
        "ACCOUNT id=main name=Main type=checking open=0",
        "ACCOUNT id=sav name=Savings type=savings open=5",
        "BUDGET cat=food limit=80000",
        "ENTRY id=pay1 acct=main kind=income cat=salary amt=420000 day=1",
        "ENTRY id=out1 acct=main kind=expense cat=food amt=12500 day=2",
        "ENTRY id=out2 acct=main kind=expense cat=rent amt=150000 day=3",
        "ENTRY id=tr1 acct=sav kind=income cat=transfer amt=50000 day=4",
        "REPORT period=all",
        "LEADERBOARD metric=spend",
        "EXIT",
    ]


def case_smoke_workflow():
    return [
        "ACCOUNT id=wallet name=Wallet type=checking",
        "BUDGET cat=food limit=20000",
        "ENTRY id=x1 acct=wallet kind=expense cat=food amt=25000 day=10",
        "GOAL id=gtrip name=Trip target=50000 by=120",
        "FUND goal=gtrip amt=20000",
        "FUND goal=gtrip amt=30000",
        "REPORT period=all",
        "ROLLBACK n=1",
        "REPORT period=all",
        "LEADERBOARD metric=funded k=2",
        "EXIT",
    ]


def case_func_accounts():
    return [
        "ACCOUNT id=chk name=Everyday type=checking open=0",
        "ACCOUNT id=sav name=Reserve type=savings open=15",
        "ACCOUNT id=crd name=Card type=credit open=31",
        "ACCOUNT id=inv name=Brokerage type=investment open=90",
        "ACCOUNT id=chk2 name=Joint type=checking open=90",
        "REPORT period=all",
        "LEADERBOARD metric=util",
        "LEADERBOARD metric=funded k=4",
        STOP[0],
    ]


def case_func_budget_upsert():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "BUDGET cat=food limit=10000",
        "BUDGET cat=rent limit=90000",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=9000 day=1",
        "ENTRY id=e2 acct=a1 kind=expense cat=food amt=1000 day=2",
        "ENTRY id=e3 acct=a1 kind=expense cat=food amt=1 day=3",
        "BUDGET cat=food limit=20000",
        "ENTRY id=e4 acct=a1 kind=expense cat=food amt=5000 day=4",
        "ENTRY id=e5 acct=a1 kind=expense cat=rent amt=95000 day=5",
        "REPORT period=all",
        "LEADERBOARD metric=util k=5",
        "EXIT",
    ]


def case_func_entries():
    lines = [
        "ACCOUNT id=chk name=Everyday type=checking",
        "ACCOUNT id=sav name=Reserve type=savings",
        "ENTRY id=i1 acct=chk kind=income cat=salary amt=300000 day=0",
        "ENTRY id=x1 acct=chk kind=expense cat=rent amt=120000 day=0",
        "ENTRY id=x2 acct=chk kind=expense cat=food amt=4500 day=6",
        "ENTRY id=i2 acct=sav kind=income cat=interest amt=1200 day=10",
        "ENTRY id=x3 acct=chk kind=expense cat=travel amt=30500 day=14",
        "ENTRY id=x4 acct=chk kind=expense cat=health amt=9900 day=21",
    ]
    lines.append("REPORT period=range:0:14")
    lines.append("REPORT period=all")
    lines.append("LEADERBOARD metric=spend k=2")
    lines.append("ROLLBACK n=3")
    lines.append("REPORT period=tail:4")
    lines.append("EXIT")
    return lines


def case_func_goals():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "GOAL id=g1 name=Emergency target=3000 by=90",
        "GOAL id=g2 name=Laptop target=500 by=30",
        "GOAL id=g3 name=Studio target=750000 by=900",
        "FUND goal=g1 amt=1000",
        "FUND goal=g1 amt=2000",
        "FUND goal=g2 amt=2000",
        "FUND goal=g3 amt=250000",
        "REPORT period=all",
        "LEADERBOARD metric=funded k=2",
        "ROLLBACK n=2",
        "LEADERBOARD metric=funded",
        "EXIT",
    ]


def case_func_report_range():
    return [
        "ACCOUNT id=chk name=Everyday type=checking",
        "ENTRY id=r0 acct=chk kind=expense cat=rent amt=100000 day=0",
        "ENTRY id=r5 acct=chk kind=expense cat=food amt=2500 day=5",
        "ENTRY id=r10 acct=chk kind=income cat=salary amt=300000 day=10",
        "ENTRY id=r15 acct=chk kind=expense cat=travel amt=45000 day=15",
        "ENTRY id=r20 acct=chk kind=expense cat=health amt=8000 day=20",
        "ENTRY id=r25 acct=chk kind=income cat=refund amt=1500 day=25",
        "REPORT period=range:5:15",
        "REPORT period=range:0:0",
        "REPORT period=range:15:15",
        "REPORT period=range:10:5",
        "REPORT period=range:5",
        "REPORT period=all",
        "LEADERBOARD metric=spend k=2",
        "EXIT",
    ]


def case_func_report_tail():
    return [
        "ACCOUNT id=chk name=Everyday type=checking",
        "ENTRY id=t0 acct=chk kind=expense cat=food amt=1000 day=0",
        "ENTRY id=t2 acct=chk kind=expense cat=food amt=3000 day=2",
        "ENTRY id=t4 acct=chk kind=income cat=salary amt=200000 day=4",
        "ENTRY id=t6 acct=chk kind=expense cat=rent amt=90000 day=6",
        "ENTRY id=t8 acct=chk kind=expense cat=fun amt=7500 day=8",
        "ENTRY id=t10 acct=chk kind=expense cat=health amt=2500 day=10",
        "REPORT period=tail:1",
        "REPORT period=tail:3",
        "REPORT period=tail:100",
        "ROLLBACK n=1",
        "REPORT period=tail:2",
        "REPORT period=range:2:8",
        "EXIT",
    ]


def case_func_leaderboard_rank():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "BUDGET cat=food limit=10000",
        "BUDGET cat=rent limit=40000",
        "BUDGET cat=fun limit=5000",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=6000 day=1",
        "ENTRY id=e2 acct=a1 kind=expense cat=rent amt=6000 day=1",
        "ENTRY id=e3 acct=a1 kind=expense cat=fun amt=6000 day=1",
        "ENTRY id=e4 acct=a1 kind=expense cat=travel amt=1 day=2",
        "GOAL id=g2 name=B target=1000 by=5",
        "GOAL id=g1 name=A target=1000 by=5",
        "GOAL id=g3 name=C target=1000 by=5",
        "FUND goal=g2 amt=500",
        "FUND goal=g1 amt=500",
        "FUND goal=g3 amt=500",
        "LEADERBOARD metric=spend k=2",
        "LEADERBOARD metric=spend k=10",
        "LEADERBOARD metric=util k=3",
        "LEADERBOARD metric=funded k=9",
        "EXIT",
    ]


def case_func_rollback_chain():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "ACCOUNT id=a2 name=Reserve type=savings",
        "GOAL id=g1 name=Trip target=5000 by=60",
        "BUDGET cat=food limit=1000",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=500 day=3",
        "FUND goal=g1 amt=200",
        "BUDGET cat=food limit=2000",
        "REMOVE id=e1 kind=entry",
        "ROLLBACK n=1",
        "REPORT period=all",
        "ROLLBACK n=2",
        "LEADERBOARD metric=funded",
        "ROLLBACK n=100",
        "REPORT period=all",
        "ROLLBACK n=1",
        "REMOVE id=a1 kind=account",
        "EXIT",
    ]


def case_edge_empty():
    return [
        "",
        "   ",
        "REPORT period=all",
        "REPORT period=tail:5",
        "LEADERBOARD metric=spend k=1",
        "LEADERBOARD metric=util",
        "LEADERBOARD metric=funded",
        "ROLLBACK n=1",
        "EXIT",
    ]


def case_edge_thresholds():
    lines = [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "BUDGET cat=food limit=100",
        "ENTRY id=s1 acct=a1 kind=expense cat=food amt=99 day=1",
        "ENTRY id=s2 acct=a1 kind=expense cat=food amt=1 day=2",
        "ENTRY id=s3 acct=a1 kind=expense cat=food amt=1 day=3",
        "GOAL id=g1 name=Exact target=1000 by=10",
        "FUND goal=g1 amt=999",
        "FUND goal=g1 amt=1",
        "FUND goal=g1 amt=1000",
    ]
    lines.append("REPORT period=all")
    lines.append("LEADERBOARD metric=util")
    lines.append("EXIT")
    return lines


def case_edge_extremes():
    return [
        "ACCOUNT id=a1 name=Edge type=checking open=0",
        "BUDGET cat=tiny limit=1",
        "ENTRY id=z1 acct=a1 kind=expense cat=tiny amt=1 day=0",
        "ENTRY id=z2 acct=a1 kind=expense cat=tiny amt=1 day=100000",
        "ENTRY id=z3 acct=a1 kind=expense cat=huge amt=100000000 day=100000",
        "ENTRY id=z4 acct=a1 kind=income cat=salary amt=1 day=100000",
        "REPORT period=all",
        "GOAL id=g1 name=Max target=1 by=0",
        "FUND goal=g1 amt=100000000",
        "REPORT period=range:100000:100000",
        "ROLLBACK n=1",
        "REPORT period=all",
        "EXIT",
    ]


def case_edge_single_ties():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "ENTRY id=q1 acct=a1 kind=expense cat=food amt=4000 day=1",
        "REPORT period=all",
        "ENTRY id=q2 acct=a1 kind=expense cat=food amt=2000 day=2",
        "REPORT period=all",
        "ENTRY id=q3 acct=a1 kind=income cat=salary amt=9000 day=3",
        "REPORT period=all",
        "BUDGET cat=food limit=6000",
        "ENTRY id=q4 acct=a1 kind=expense cat=rent amt=7 day=4",
        "ENTRY id=q5 acct=a1 kind=expense cat=fun amt=7 day=5",
        "LEADERBOARD metric=spend k=2",
        "LEADERBOARD metric=util",
        "EXIT",
    ]


def case_cf_early_exit():
    return [
        "",
        "account id=low1 name=Lower type=savings open=2",
        "BUDGET cat=food limit=900",
        "entry id=ce1 acct=low1 kind=expense cat=food amt=950 day=4",
        "report period=all",
        "EXIT",
        "ACCOUNT id=ghost name=Ghost type=checking",
        "REPORT period=all",
    ]


def case_cf_loop_control():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "ROLLBACK n=0",
        "BADCMD",
        "ENTRY id=e0 acct=a1 kind=expense cat=food amt=abc day=1",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=700 day=1",
        "LEADERBOARD metric=spend",
        "ROLLBACK n=1",
        "LEADERBOARD metric=funded",
        "ROLLBACK n=5",
        "REPORT period=all",
        "quit",
        "ACCOUNT id=never name=Never type=checking",
    ]


def case_err_syntax():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "NOPE id=x",
        "ACCOUNT id=a1 name=n",
        "ACCOUNT id=a1 name=n type=wallet",
        "ACCOUNT id=a1 name=n type=checking bogus=1",
        "ACCOUNT id=a1 id=a2 name=n type=checking",
        "ACCOUNT id=1bad name=n type=checking",
        "ACCOUNT id=a1 name=Bad Name type=checking",
        "BUDGET cat=food limit=0",
        "BUDGET cat=food limit=abc",
        "BUDGET cat=food limit=+5",
        "BUDGET cat=food limit",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=1.5 day=1",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=-5 day=1",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=1 day=100001",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=1 day=1 extra=2",
        "ENTRY id=e1 acct=a1 kind=bonus cat=food amt=1 day=1",
        "REPORT period=all extra=1",
        "REPORT period=range:5",
        "REPORT period=range:9:4",
        "REPORT period=month:1",
        "LEADERBOARD metric=bogus",
        "LEADERBOARD k=0",
        "ROLLBACK n=-1",
        "REMOVE id=a1",
        "REMOVE id=a1 kind=wallet",
        "ACCOUNT id=a1 name=Way type=checking open=1 k1=1 k2=2 k3=3 k4=4 k5=5 k6=6 k7=7 k8=8 k9=9 k10=10 k11=11",
        "REPORT period=all",
        "EXIT",
    ]


def case_err_recovery():
    return [
        "ACCOUNT id=a1 name=Wallet type=checking",
        "ACCOUNT id=a1 name=Again type=savings",
        "GOAL id=g1 name=Trip target=5000 by=60",
        "GOAL id=g1 name=Trip2 target=9000 by=70",
        "ENTRY id=e1 acct=missing kind=expense cat=food amt=100 day=1",
        "ENTRY id=e1 acct=a1 kind=expense cat=food amt=100 day=1",
        "ENTRY id=e1 acct=a1 kind=income cat=salary amt=900 day=2",
        "FUND goal=nope amt=50",
        "FUND goal=g1 amt=50",
        "REMOVE id=nope kind=entry",
        "BUDGET cat=food limit=5000",
        "REPORT period=all",
        "ROLLBACK n=999",
        "REPORT period=all",
        "REMOVE id=a1 kind=account",
        "ACCOUNT id=a1 name=Rebuilt type=savings",
        "ENTRY id=z1 acct=a1 kind=expense cat=food amt=4000 day=9",
        "REPORT period=all",
        "EXIT",
    ]


def case_stress_scale():
    rng = random.Random(SEED)
    lines = []
    for idx in range(1, 7):
        lines.append(f"ACCOUNT id=a{idx} name=Acct{idx} type=checking open={idx * 3}")
    for _round in range(3):
        for cat in CATEGORIES:
            lines.append(f"BUDGET cat={cat} limit={rng.choice([50000, 120000, 250000, 900000])}")
    for idx in range(1, 521):
        if idx % 9 == 0:
            amount = rng.choice([100000, 500000, 2500000])
            lines.append(
                f"ENTRY id=e{idx} acct=a{(idx % 6) + 1} kind=income "
                f"cat=salary amt={amount} day={idx % 60}"
            )
        else:
            amount = rng.choice([1, 99, 250, 1999, 45000, 999999, 12500000])
            lines.append(
                f"ENTRY id=e{idx} acct=a{(idx % 6) + 1} kind=expense "
                f"cat={CATEGORIES[idx % len(CATEGORIES)]} amt={amount} day={idx % 60}"
            )
    for idx in range(1, 41):
        target = rng.choice([10000, 90000, 400000])
        lines.append(f"GOAL id=g{idx} name=Goal{idx} target={target} by={idx * 7}")
        if idx % 2 == 0:
            lines.append(f"FUND goal=g{idx} amt={rng.choice([500, 3000, 60000])}")
    queries = [
        "REPORT period=all",
        "REPORT period=tail:12",
        "LEADERBOARD metric=spend k=6",
        "LEADERBOARD metric=util k=4",
        "LEADERBOARD metric=funded k=5",
        "ROLLBACK n=1",
    ]
    for idx in range(20):
        lines.append(queries[idx % len(queries)])
    lines.append("EXIT")
    return lines


def case_stress_churn():
    rng = random.Random(SEED + 1)
    lines = []
    for cycle in range(1, 121):
        lines.append(
            f"ACCOUNT id=c{cycle} name=Churn{cycle} type=checking open={cycle % 40}"
        )
        lines.append(
            f"ENTRY id=t{cycle} acct=c{cycle} kind=expense "
            f"cat={CATEGORIES[cycle % len(CATEGORIES)]} "
            f"amt={rng.choice([100, 2500, 40000, 50000])} day={cycle % 30}"
        )
        lines.append(f"GOAL id=h{cycle} name=Target{cycle} target=50000 by={cycle}")
        lines.append(f"FUND goal=h{cycle} amt={rng.choice([100, 2500, 40000, 50000])}")
        if cycle % 3 == 0:
            lines.append(f"REMOVE id=h{cycle} kind=goal")
        if cycle % 4 == 0:
            lines.append(f"ROLLBACK n={rng.choice([1, 2, 3])}")
        if cycle % 5 == 0:
            lines.append("REPORT period=all")
        if cycle % 7 == 0:
            lines.append("LEADERBOARD metric=funded k=3")
        if cycle % 9 == 0:
            lines.append(f"BUDGET cat=food limit={rng.choice([10000, 60000])}")
        if cycle % 11 == 0:
            lines.append("LEADERBOARD metric=util")
        if cycle % 13 == 0:
            lines.append("ROLLBACK n=999")
    lines.append("REPORT period=all")
    lines.append("EXIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", case_smoke_basic, "accounts, budget, entries and one report"),
    ("02_smoke_workflow", "smoke", case_smoke_workflow, "budget alert, goal funding and rollback"),
    ("03_func_account_setup", "functional", case_func_accounts, "all four account types and empty boards"),
    ("04_func_budget_upsert", "functional", case_func_budget_upsert, "budget replacement changes alert policy"),
    ("05_func_entries", "functional", case_func_entries, "mixed income/expense ledger with rollback"),
    ("06_func_goals", "functional", case_func_goals, "goal status transitions and funding board"),
    ("07_func_report_range", "functional", case_func_report_range, "range reporting and invalid windows"),
    ("08_func_report_tail", "functional", case_func_report_tail, "tail windows and median recomputation"),
    ("09_func_leaderboard", "functional", case_func_leaderboard_rank, "spend/util/funded ranking with ties"),
    ("10_func_rollback_chain", "functional", case_func_rollback_chain, "chained rollback restores snapshots"),
    ("11_edge_empty", "boundary", case_edge_empty, "empty ledger, empty journal and blank lines"),
    ("12_edge_thresholds", "boundary", case_edge_thresholds, "strict > vs >= budget and goal thresholds"),
    ("13_edge_extremes", "boundary", case_edge_extremes, "minimum and maximum cents/day values"),
    ("14_edge_ties", "boundary", case_edge_single_ties, "single entry median and rank tie-breaks"),
    ("15_cf_early_exits", "control_flow", case_cf_early_exit, "EXIT stops the loop, lowercase commands"),
    ("16_cf_loop_control", "control_flow", case_cf_loop_control, "errors continue, QUIT exits, rollback clamps"),
    ("17_err_syntax_args", "error_handling", case_err_syntax, "syntax and argument validation failures"),
    ("18_err_domain_recovery", "error_handling", case_err_recovery, "duplicate/not-found errors then recovery"),
    ("19_stress_scale", "stress", case_stress_scale, "730 deterministic commands across the ledger"),
    ("20_stress_churn", "stress", case_stress_churn, "create/update/remove/rollback churn cycles"),
]


def main():
    """Generate every .in file and the manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    for case_id, tag, builder, description in CASES:
        emit(cases, case_id, tag, builder(), description)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p118_financial_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
