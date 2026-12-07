"""Deterministic case generator for the Build Time Estimator protocol."""
import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
FIELDS = ("modules", "loc", "complexity", "team")


def register(ident, modules, loc, complexity, team):
    return (
        f"REGISTER {ident} modules={modules} loc={loc} "
        f"complexity={complexity} team={team}"
    )


def update(ident, field, value):
    return f"UPDATE {ident} {field}={value}"


def build_state(starts):
    state = {}
    journal = []
    for ident, fields in starts:
        snapshot = dict(state)
        journal.append(snapshot)
        state[ident] = dict(fields)
    return state, journal


def random_fields(rng, scale=1):
    return {
        "modules": rng.randint(1, 60) * scale,
        "loc": rng.randint(0, 220000) * scale,
        "complexity": rng.randint(1, 20) * scale,
        "team": rng.randint(1, 18) * scale,
    }


def stress_scale():
    rng = random.Random(SEED)
    lines = []
    state = {}
    journal = []
    seq = 0

    def do_register():
        nonlocal seq
        seq += 1
        ident = f"S{seq:03d}"
        fields = random_fields(rng)
        journal.append(dict(state))
        state[ident] = dict(fields)
        lines.append(register(ident, **fields))

    for _ in range(24):
        do_register()
    while len(lines) < 649:
        pick = rng.random()
        keys = sorted(state)
        if pick < 0.22 and len(state) < 120:
            do_register()
        elif pick < 0.44 and keys:
            ident = rng.choice(keys)
            field = rng.choice(FIELDS)
            value = random_fields(rng)[field]
            journal.append(dict(state))
            state[ident][field] = value
            lines.append(update(ident, field, value))
        elif pick < 0.56 and keys:
            ident = rng.choice(keys)
            journal.append(dict(state))
            del state[ident]
            lines.append(f"REMOVE {ident}")
        elif pick < 0.64 and journal:
            steps = rng.randint(1, min(3, len(journal)))
            target = journal[-steps]
            del journal[-steps:]
            state = dict(target)
            lines.append(f"ROLLBACK {steps}")
        elif pick < 0.78:
            low = rng.randint(0, 300)
            high = low + rng.randint(0, 500)
            lines.append(f"FILTER min_total={low} max_total={high}")
        elif pick < 0.92:
            lines.append(f"LEADERBOARD {rng.randint(1, 20)}")
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    rng = random.Random(SEED + 19)
    lines = []
    state = {}
    journal = []
    seq = 0

    def do_register():
        nonlocal seq
        seq += 1
        ident = f"C{seq:03d}"
        fields = random_fields(rng, scale=2)
        journal.append(dict(state))
        state[ident] = dict(fields)
        lines.append(register(ident, **fields))

    for _ in range(60):
        for _ in range(3):
            do_register()
        for _ in range(2):
            ident = rng.choice(sorted(state))
            field = rng.choice(FIELDS)
            value = random_fields(rng, scale=2)[field]
            journal.append(dict(state))
            state[ident][field] = value
            lines.append(update(ident, field, value))
        lines.append(f"FILTER min_total={rng.randint(0, 800)} status=NORMAL")
        ident = rng.choice(sorted(state))
        journal.append(dict(state))
        del state[ident]
        lines.append(f"REMOVE {ident}")
        target = journal[-2]
        del journal[-2:]
        state = dict(target)
        lines.append("ROLLBACK 2")
        lines.append(f"LEADERBOARD {rng.randint(1, 8)}")
        lines.append("REPORT")
    lines.append("QUIT")
    return lines


def make_cases():
    cases = []

    def add(ident, tag, description, lines):
        cases.append({
            "id": ident, "tag": tag, "description": description,
            "lines": lines,
        })

    add("01_smoke_basic", "smoke", "Register, inspect, report, rank, exit.", [
        register("api", 12, 8000, 7, 4),
        register("worker", 5, 1200, 2, 3),
        "FILTER",
        "REPORT",
        "LEADERBOARD 2",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Update, remove, rollback, and report.", [
        register("core", 20, 45000, 9, 5),
        register("tools", 6, 9000, 3, 2),
        update("core", "loc", 60000),
        "REMOVE tools",
        "ROLLBACK 1",
        "REPORT",
        "EXIT",
    ])
    add("03_func_register_update", "functional", "Create and update all fields.", [
        register("alpha", 10, 5000, 5, 4),
        register("beta", 1, 51000, 1, 8),
        update("alpha", "modules", 40),
        update("alpha", "loc", 90000),
        update("beta", "team", 2),
        "FILTER",
        "REPORT",
        "EXIT",
    ])
    add("04_func_remove_rollback", "functional", "Removal followed by undo.", [
        register("gamma", 3, 3000, 2, 1),
        register("delta", 8, 17000, 4, 3),
        "REMOVE gamma",
        "FILTER",
        "ROLLBACK 1",
        "FILTER status=FAST",
        "LEADERBOARD 3",
        "EXIT",
    ])
    add("05_func_filter_ranges", "functional", "Range and status predicate combinations.", [
        register("f1", 1, 51000, 1, 8),
        register("f2", 1, 171000, 1, 8),
        register("f3", 1, 172000, 1, 8),
        register("f4", 30, 5000, 8, 2),
        "FILTER min_total=61 max_total=180",
        "FILTER status=NORMAL min_team=1",
        "FILTER min_team=4 max_team=10",
        "FILTER max_total=60",
        "EXIT",
    ])
    add("06_func_leaderboard_ties", "functional", "Tie order uses identifier ascending.", [
        register("zeta", 7, 12000, 3, 4),
        register("alpha", 7, 12000, 3, 4),
        register("mike", 7, 12000, 3, 4),
        register("heavy", 50, 200000, 20, 1),
        "LEADERBOARD 4",
        "EXIT",
    ])
    add("07_func_topk_sorting", "functional", "Default and explicit top-K windows.", [
        register("p1", 2, 1000, 1, 1),
        register("p2", 12, 33000, 6, 4),
        register("p3", 1, 171000, 1, 8),
        register("p4", 40, 70000, 9, 3),
        register("p5", 1, 51000, 1, 8),
        "LEADERBOARD",
        "LEADERBOARD 1",
        "LEADERBOARD 20",
        "EXIT",
    ])
    add("08_func_rollback_chain", "functional", "Nested multi-step rollback replay.", [
        register("r1", 2, 2000, 1, 2),
        register("r2", 4, 4000, 2, 2),
        update("r1", "modules", 25),
        "REMOVE r2",
        update("r1", "team", 1),
        "ROLLBACK 2",
        "FILTER",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ])
    add("09_func_aggregates", "functional", "Mean, lower median, p90, and slow count.", [
        register("a", 1, 51000, 1, 8),
        register("b", 30, 5000, 8, 2),
        register("c", 50, 200000, 20, 1),
        register("d", 1, 172000, 1, 8),
        register("e", 5, 1200, 2, 3),
        "REPORT",
        "FILTER status=SLOW",
        "EXIT",
    ])
    add("10_func_cross_command", "functional", "All stateful commands interleaved.", [
        register("cli", 3, 6000, 2, 2),
        register("svc", 11, 50000, 7, 5),
        update("cli", "complexity", 9),
        "FILTER min_total=70",
        "LEADERBOARD 2",
        "REMOVE svc",
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ])
    add("11_edge_empty", "boundary", "Empty-state queries without crashes.", [
        "FILTER",
        "LEADERBOARD",
        "REPORT",
        "ROLLBACK",
        "FILTER min_total=0",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact FAST/NORMAL boundary sweeps.", [
        register("t60", 1, 51000, 1, 8),
        register("t61", 1, 52000, 1, 8),
        register("t180", 1, 171000, 1, 8),
        register("t181", 1, 172000, 1, 8),
        "FILTER max_total=60",
        "FILTER min_total=61 max_total=61",
        "FILTER min_total=180 max_total=180",
        "FILTER min_total=181",
        "LEADERBOARD 4",
        "EXIT",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Bad extrema then valid zero-LOC and max fields.", [
        "REGISTER bad1 modules=0 loc=1 complexity=1 team=1",
        "REGISTER bad2 modules=1 loc=-1 complexity=1 team=1",
        "REGISTER bad3 modules=1 loc=1 complexity=1001 team=1",
        "REGISTER bad4 modules=1 loc=1 complexity=1 team=100001",
        register("zero", 1, 0, 1, 1),
        register("max", 100000, 10000000, 1000, 1),
        "UPDATE zero modules=100000 team=1",
        "REPORT",
        "LEADERBOARD 2",
        "EXIT",
    ])
    add("14_edge_single_and_ties", "boundary", "Single entity, equal totals, identifier tie-break.", [
        register("only", 2, 3000, 2, 2),
        "LEADERBOARD",
        "REPORT",
        register("b01", 7, 12000, 3, 4),
        register("a01", 7, 12000, 3, 4),
        "LEADERBOARD 3",
        "FILTER status=FAST",
        "EXIT",
    ])
    add("15_cf_early_exits", "control_flow", "EXIT stops the input loop immediately.", [
        register("stop", 2, 1000, 2, 2),
        "REPORT",
        "EXIT",
        "REGISTER ignored modules=1 loc=1 complexity=1 team=1",
        "REPORT",
    ])
    add("16_cf_blank_recovery", "control_flow", "Blank lines, guarded exit, then QUIT.", [
        "",
        "REGISTER q1 modules=1 loc=1000 complexity=1 team=1",
        "",
        "EXIT now",
        "UPDATE q1 loc=2000",
        "FILTER",
        "",
        "REPORT",
        "QUIT",
        "REPORT",
    ])
    add("17_err_syntax_args", "error_handling", "Malformed commands followed by valid recovery.", [
        "BOGUS",
        "REGISTER",
        "REGISTER !bad modules=1 loc=2 complexity=1 team=1",
        "REGISTER short modules=1 loc=2",
        "REGISTER malformed modules",
        "REGISTER dup modules=1 modules=2 loc=1 complexity=1 team=1",
        "UPDATE",
        "REMOVE",
        "FILTER status=TURBO",
        "LEADERBOARD x",
        "REPORT 1",
        register("recover", 2, 4000, 2, 2),
        "REPORT",
        "EXIT",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain errors leave state recoverable.", [
        register("good", 5, 8000, 3, 3),
        register("good", 1, 1, 1, 1),
        "UPDATE missing loc=10",
        "UPDATE good nope=4",
        "UPDATE good loc=99999999",
        "ROLLBACK 0",
        "REMOVE ghost",
        "FILTER min_total=99999999",
        "UPDATE good loc=20000",
        "REMOVE good",
        "ROLLBACK 1",
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ])
    add("19_stress_scale", "stress", "650 deterministic mixed commands at scale.", stress_scale())
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.", stress_churn())
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = make_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p079_build_time_estimator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        in_path = CASES / f"{case['id']}.in"
        in_path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": f"cases/{case['id']}.in",
            "out_file": f"cases/{case['id']}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
