"""Deterministic case corpus for the team performance protocol (seeded 7777)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
SEED = random.Random(7777)


def required(*args):
    """Small assertion helper used while assembling stress traces."""
    for item in args:
        assert item is not None, "missing case fragment"


def build_cases():
    cases = []

    def add(cid, tag, description, lines):
        required(cid, tag, lines)
        cases.append((cid, tag, description, lines))

    add("01_smoke_basic", "smoke", "Register and report an untouched team.", [
        "REGISTER team=ALPHA league=PRO",
        "REPORT team=ALPHA",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Register, record, report and rank.", [
        "REGISTER team=ALPHA league=PRO",
        "REGISTER team=BETA league=PRO",
        "RECORD team=ALPHA goals=2 assists=1 shots=6 possession=58 result=W",
        "RECORD team=BETA goals=1 assists=2 shots=4 possession=51 result=L",
        "REPORT team=ALPHA",
        "LEADERBOARD metric=points top=4",
        "EXIT",
    ])

    add("03_func_register_amend", "functional", "Registration and league amendments.", [
        "REGISTER team=ALPHA league=PRO",
        "REGISTER team=BETA league=AM",
        "REGISTER team=GAMMA league=PRO",
        "AMEND team=BETA league=PRO",
        "FILTER metric=matches min=0 league=PRO",
        "REPORT team=BETA vs=ALPHA",
        "EXIT",
    ])
    add("04_func_record_stats", "functional", "All result branches and integer aggregates.", [
        "REGISTER team=ALPHA league=PRO",
        "RECORD team=ALPHA goals=3 assists=2 shots=7 possession=61 result=W",
        "RECORD team=ALPHA goals=1 assists=0 shots=3 possession=49 result=D",
        "RECORD team=ALPHA goals=0 assists=1 shots=2 possession=44 result=L",
        "REPORT team=ALPHA",
        "EXIT",
    ])
    add("05_func_report_compare", "functional", "Compare lines with four-level tie-breaks.", [
        "REGISTER team=ALPHA league=PRO",
        "REGISTER team=BETA league=PRO",
        "REGISTER team=GAMMA league=AM",
        "RECORD team=ALPHA goals=2 assists=1 shots=4 possession=55 result=W",
        "RECORD team=BETA goals=1 assists=1 shots=3 possession=50 result=D",
        "RECORD team=GAMMA goals=0 assists=2 shots=5 possession=62 result=L",
        "REPORT team=ALPHA vs=BETA",
        "REPORT team=GAMMA vs=ALPHA",
        "EXIT",
    ])
    add("06_func_filter_ranges", "functional", "Inclusive filter ranges and league predicates.", [
        "REGISTER team=A1 league=NORTH",
        "REGISTER team=B2 league=NORTH",
        "REGISTER team=C3 league=SOUTH",
        "RECORD team=A1 goals=2 assists=0 shots=5 possession=50 result=W",
        "RECORD team=B2 goals=1 assists=1 shots=4 possession=40 result=D",
        "RECORD team=C3 goals=0 assists=3 shots=2 possession=60 result=L",
        "FILTER metric=goals min=1 max=2",
        "FILTER metric=goals min=2 max=2 league=NORTH",
        "FILTER metric=assists min=2",
        "EXIT",
    ])
    add("07_func_leaderboard_ties", "functional", "Name ordering resolves equal metric values.", [
        "REGISTER team=ZULU league=PRO",
        "REGISTER team=ALPHA league=PRO",
        "REGISTER team=MIKE league=PRO",
        "RECORD team=ZULU goals=1 assists=1 shots=3 possession=50 result=D",
        "RECORD team=ALPHA goals=0 assists=0 shots=2 possession=44 result=L",
        "RECORD team=MIKE goals=2 assists=0 shots=4 possession=55 result=W",
        "LEADERBOARD metric=points top=3",
        "LEADERBOARD metric=shots top=2",
        "EXIT",
    ])
    add("08_func_rollback_single", "functional", "A single match rollback restores prior state.", [
        "REGISTER team=ALPHA league=PRO",
        "RECORD team=ALPHA goals=2 assists=1 shots=5 possession=60 result=W",
        "ROLLBACK steps=1",
        "REPORT team=ALPHA",
        "RECORD team=ALPHA goals=1 assists=0 shots=4 possession=52 result=D",
        "REPORT team=ALPHA",
        "EXIT",
    ])
    add("09_func_rollback_chain", "functional", "LIFO chain spans create, amend and match deltas.", [
        "REGISTER team=ALPHA league=PRO",
        "REGISTER team=BETA league=PRO",
        "AMEND team=BETA league=AM",
        "RECORD team=BETA goals=3 assists=2 shots=6 possession=58 result=W",
        "RECORD team=BETA goals=1 assists=1 shots=4 possession=47 result=L",
        "ROLLBACK steps=3",
        "REPORT team=BETA",
        "ROLLBACK steps=2",
        "FILTER metric=points min=0",
        "EXIT",
    ])
    add("10_func_cross_state", "functional", "Cross-command state remains consistent after churn.", [
        "REGISTER team=ALPHA league=PRO",
        "REGISTER team=BETA league=AM",
        "RECORD team=ALPHA goals=2 assists=1 shots=4 possession=53 result=W",
        "AMEND team=ALPHA league=AM",
        "RECORD team=BETA goals=1 assists=2 shots=5 possession=57 result=W",
        "ROLLBACK steps=1",
        "AMEND team=ALPHA league=PRO",
        "REPORT team=ALPHA vs=BETA",
        "LEADERBOARD metric=poss_avg top=2",
        "FILTER metric=matches min=1",
        "EXIT",
    ])

    add("11_edge_empty", "boundary", "No teams, blank lines and empty list results.", [
        "",
        "   ",
        "FILTER metric=goals min=0",
        "LEADERBOARD metric=points top=3",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact range endpoints and zero-denominator metrics.", [
        "REGISTER team=LOW league=PRO",
        "REGISTER team=HIGH league=PRO",
        "RECORD team=LOW goals=0 assists=0 shots=0 possession=0 result=L",
        "RECORD team=HIGH goals=99 assists=99 shots=99 possession=100 result=W",
        "FILTER metric=goals min=0 max=0",
        "FILTER metric=goals min=99 max=99",
        "FILTER metric=poss_avg min=100 max=100",
        "LEADERBOARD metric=acc_bp top=20",
        "EXIT",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Invalid signed/oversized values then recovery.", [
        "REGISTER team=ALPHA league=PRO",
        "RECORD team=ALPHA goals=-1 assists=0 shots=0 possession=0 result=W",
        "RECORD team=ALPHA goals=0 assists=0 shots=0 possession=101 result=D",
        "RECORD team=ALPHA goals=100 assists=0 shots=100 possession=50 result=W",
        "LEADERBOARD metric=goals top=0",
        "RECORD team=ALPHA goals=0 assists=0 shots=0 possession=0 result=L",
        "REPORT team=ALPHA",
        "EXIT",
    ])
    add("14_edge_single_and_ties", "boundary", "One team and complete comparison ties.", [
        "REGISTER team=ALPHA league=PRO",
        "REPORT team=ALPHA vs=ALPHA",
        "RECORD team=ALPHA goals=0 assists=0 shots=1 possession=50 result=D",
        "REPORT team=ALPHA vs=ALPHA",
        "LEADERBOARD metric=goals top=1",
        "EXIT",
    ])

    add("15_cf_early_exits", "control_flow", "EXIT stops the stream immediately.", [
        "REGISTER team=ALPHA league=PRO",
        "RECORD team=ALPHA goals=1 assists=0 shots=3 possession=55 result=W",
        "EXIT",
        "REPORT team=ALPHA",
        "LEADERBOARD metric=points top=1",
    ])
    add("16_cf_loop_continue", "control_flow", "Blank lines and empty rows do not stop the loop.", [
        "",
        "REGISTER team=ALPHA league=PRO",
        "",
        "FILTER metric=goals min=9",
        "RECORD team=ALPHA goals=2 assists=0 shots=5 possession=51 result=W",
        "",
        "FILTER metric=goals min=2",
        "LEADERBOARD metric=points top=1",
        "QUIT",
    ])

    add("17_err_syntax_args", "error_handling", "Malformed syntax and arguments stay recoverable.", [
        "register team=ALPHA league=PRO",
        "REGISTER team=ALPHA league",
        "REGISTER team=ALPHA team=BETA",
        "REGISTER team=ALPHA league=PRO extra=1",
        "MYSTERY team=ALPHA",
        "REGISTER team=ALPHA league=PRO",
        "EXIT",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.", [
        "REGISTER team=ALPHA league=PRO",
        "REGISTER team=ALPHA league=AM",
        "RECORD team=MISSING goals=1 assists=0 shots=2 possession=50 result=W",
        "RECORD team=ALPHA goals=2 assists=1 shots=2 possession=50 result=X",
        "RECORD team=ALPHA goals=3 assists=0 shots=2 possession=50 result=W",
        "REPORT team=MISSING",
        "ROLLBACK steps=1",
        "REGISTER team=ALPHA league=PRO",
        "RECORD team=ALPHA goals=1 assists=0 shots=2 possession=40 result=D",
        "REPORT team=ALPHA",
        "EXIT",
    ])

    add("19_stress_scale", "stress", "650 mixed commands over sixteen deterministic teams.", stress_scale())
    add("20_stress_adversarial_churn", "stress", "600 create/amend/record/rollback cycles with recovery.", stress_churn())
    return cases


def stress_scale():
    lines = []
    teams = ["T%02d" % i for i in range(1, 17)]
    for name in teams:
        lines.append("REGISTER team=%s league=%s" % (name, "NORTH" if len(lines) % 2 else "SOUTH"))
    while len(lines) < 630:
        roll = SEED.randint(0, 99)
        name = SEED.choice(teams)
        if roll < 66:
            goals = SEED.randint(0, 9)
            shots = goals + SEED.randint(0, 8)
            lines.append("RECORD team=%s goals=%d assists=%d shots=%d possession=%d result=%s" % (
                name, goals, SEED.randint(0, 6), shots, SEED.randint(0, 100),
                SEED.choice(["W", "D", "L"])))
        elif roll < 76:
            lines.append("REPORT team=%s" % name)
        elif roll < 86:
            lines.append("LEADERBOARD metric=%s top=%d" % (
                SEED.choice(["points", "goals", "assists", "shots", "poss_avg"]), SEED.randint(1, 5)))
        elif roll < 95:
            lines.append("FILTER metric=%s min=%d" % (
                SEED.choice(["points", "goals", "matches"]), SEED.randint(0, 8)))
        else:
            lines.append("AMEND team=%s league=%s" % (name, SEED.choice(["NORTH", "SOUTH", "CUP"])))
    for _ in range(10):
        lines.append("ROLLBACK steps=%d" % SEED.randint(1, 4))
    lines.append("EXIT")
    return lines


def stress_churn():
    lines = []
    names = ["C%02d" % i for i in range(1, 25)]
    active = []
    while len(lines) < 590:
        roll = SEED.randint(0, 99)
        if roll < 28:
            name = SEED.choice(names)
            lines.append("REGISTER team=%s league=%s" % (name, SEED.choice(["RED", "BLUE"])))
            if name not in active:
                active.append(name)
        elif roll < 68 and active:
            name = SEED.choice(active)
            goals = SEED.randint(0, 5)
            lines.append("RECORD team=%s goals=%d assists=%d shots=%d possession=%d result=%s" % (
                name, goals, SEED.randint(0, 4), goals + SEED.randint(0, 5),
                SEED.randint(0, 100), SEED.choice(["W", "D", "L"])))
        elif roll < 78 and active:
            lines.append("AMEND team=%s league=%s" % (SEED.choice(active), SEED.choice(["RED", "BLUE", "GOLD"])))
        elif roll < 88 and active:
            lines.append("REPORT team=%s" % SEED.choice(active))
        elif roll < 96:
            lines.append("ROLLBACK steps=%d" % SEED.randint(1, 3))
        else:
            lines.append("FILTER metric=points min=%d" % SEED.randint(0, 6))
    lines.append("LEADERBOARD metric=points top=10")
    lines.append("EXIT")
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p456_sports_team_performance_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, description, lines in cases:
        in_file = "cases/%s.in" % cid
        out_file = "cases/%s.out" % cid
        with open(os.path.join(ROOT, "tests", in_file), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        out_path = os.path.join(ROOT, "tests", out_file)
        if os.path.exists(out_path):
            os.remove(out_path)
        manifest["cases"].append({
            "id": cid, "tag": tag, "in_file": in_file, "out_file": out_file,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=True)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
