#!/usr/bin/env python3
"""Generate deterministic Ninja Duel conformance cases plus manifest."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)
ENTRIES = []


def reg(ident, hp, atk, dfn, spd, style):
    return "REGISTER id=%s hp=%d atk=%d def=%d spd=%d style=%s" % (ident, hp, atk, dfn, spd, style)


def emit(case_id, tag, description, lines):
    os.makedirs(CASES, exist_ok=True)
    with open(os.path.join(CASES, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", "Register two ninjas, duel and trade one strike each", [
    reg("a", 120, 60, 20, 30, "blade"),
    reg("b", 110, 55, 15, 40, "chain"),
    "DUEL a=a b=b",
    "ACT id=a move=strike",
    "ACT id=b move=strike",
    "REPORT",
    "EXIT",
])

emit("02_smoke_workflow", "smoke", "Duel to knockout then roll back and report", [
    reg("kai", 100, 40, 10, 25, "blade"),
    reg("rin", 100, 45, 12, 20, "chain"),
    "DUEL a=kai b=rin",
    "ACT id=kai move=strike",
    "ACT id=rin move=strike",
    "ACT id=kai move=strike",
    "ACT id=rin move=strike",
    "ACT id=kai move=strike",
    "FILTER sort=hp order=desc",
    "ROLLBACK n=2",
    "REPORT",
    "LEADERBOARD metric=score top=2",
    "EXIT",
])

emit("03_func_styles", "functional", "Every style registered and queried by style ring", [
    reg("f1", 90, 30, 10, 20, "blade"),
    reg("f2", 90, 32, 12, 24, "shuriken"),
    reg("f3", 90, 34, 14, 18, "chain"),
    reg("f4", 80, 28, 8, 30, "blade"),
    reg("f5", 80, 36, 16, 22, "shuriken"),
    "FILTER style=shuriken sort=atk order=desc",
    "REPORT style=blade",
    "LEADERBOARD metric=hp top=4",
    "EXIT",
])

emit("04_func_guard_policy", "functional", "Guard mitigation persists until the guarder acts", [
    reg("ga", 140, 70, 20, 25, "blade"),
    reg("gb", 140, 70, 20, 25, "chain"),
    "DUEL a=ga b=gb",
    "ACT id=gb move=guard",
    "ACT id=ga move=strike",
    "ACT id=ga move=strike",
    "ACT id=gb move=strike",
    "ACT id=ga move=strike",
    "EXIT",
])

emit("05_func_feint", "functional", "Feint removes guard and lands reduced damage", [
    reg("fa", 160, 80, 10, 40, "blade"),
    reg("fb", 160, 80, 10, 30, "chain"),
    "DUEL a=fa b=fb",
    "ACT id=fb move=guard",
    "ACT id=fa move=feint",
    "ACT id=fa move=strike",
    "ACT id=fb move=guard",
    "ACT id=fa move=feint",
    "EXIT",
])

emit("06_func_shuriken", "functional", "Shuriken move requires shuriken style and halves defense", [
    reg("sa", 150, 90, 15, 50, "shuriken"),
    reg("sb", 150, 80, 40, 20, "blade"),
    "DUEL a=sa b=sb",
    "ACT id=sa move=shuriken",
    "ACT id=sb move=shuriken",
    "ACT id=sb move=strike",
    "ACT id=sa move=strike",
    "FILTER sort=score order=desc top=2",
    "EXIT",
])

emit("07_func_fatigue", "functional", "Twelve ticks trigger the fatigue damage bonus", [
    reg("ta", 400, 60, 20, 30, "blade"),
    reg("tb", 400, 60, 20, 30, "chain"),
    "DUEL a=ta b=tb",
    "ACT id=ta move=guard",
    "ACT id=tb move=guard",
    "ACT id=ta move=guard",
    "ACT id=tb move=guard",
    "ACT id=ta move=guard",
    "ACT id=tb move=guard",
    "ACT id=ta move=guard",
    "ACT id=tb move=guard",
    "ACT id=ta move=guard",
    "ACT id=tb move=guard",
    "ACT id=ta move=guard",
    "ACT id=tb move=guard",
    "ACT id=ta move=strike",
    "ACT id=tb move=strike",
    "FILTER sort=hp order=desc",
    "EXIT",
])

emit("08_func_rollback_chain", "functional", "Chained rollbacks replay registry snapshots", [
    reg("r1", 100, 30, 5, 10, "blade"),
    reg("r2", 100, 30, 5, 10, "chain"),
    reg("r3", 100, 30, 5, 10, "shuriken"),
    "DUEL a=r1 b=r2",
    "ACT id=r1 move=strike",
    "ACT id=r2 move=strike",
    "ACT id=r1 move=strike",
    "ROLLBACK n=2",
    "REPORT",
    "ROLLBACK n=1",
    "FILTER status=dueling",
    "ROLLBACK n=99",
    "EXIT",
])

emit("09_func_filter_sort", "functional", "Multi-key filter sorting, ties and top-K cuts", [
    reg("q1", 100, 20, 10, 10, "blade"),
    reg("q2", 100, 20, 10, 10, "chain"),
    reg("q3", 50, 40, 5, 20, "shuriken"),
    reg("q4", 60, 40, 5, 20, "shuriken"),
    reg("q5", 70, 15, 30, 5, "blade"),
    reg("q6", 80, 15, 30, 5, "chain"),
    "FILTER sort=score order=desc top=4",
    "FILTER sort=atk order=asc",
    "FILTER sort=id order=desc top=3",
    "FILTER min_hp=60 max_hp=100 min_atk=15 sort=spd",
    "EXIT",
])

emit("10_func_board_report", "functional", "Knockouts feed wins, leaderboards and reports", [
    reg("champ", 200, 300, 10, 40, "blade"),
    reg("v1", 1, 10, 0, 5, "chain"),
    reg("v2", 1, 10, 0, 5, "shuriken"),
    reg("v3", 1, 10, 0, 5, "blade"),
    "DUEL a=champ b=v1",
    "ACT id=champ move=strike",
    "DUEL a=champ b=v2",
    "ACT id=champ move=strike",
    "DUEL a=champ b=v3",
    "ACT id=champ move=strike",
    "LEADERBOARD metric=wins top=5",
    "LEADERBOARD metric=score top=3",
    "LEADERBOARD metric=hp top=2",
    "REPORT",
    "REPORT style=chain",
    "EXIT",
])

emit("11_edge_empty", "boundary", "Empty and blank input plus empty aggregate queries", [
    "",
    "   ",
    "\t",
    "REPORT",
    "FILTER",
    "FILTER top=0 sort=score order=desc",
    "LEADERBOARD top=5",
    "ROLLBACK n=1",
    "EXIT",
])

emit("12_edge_thresholds", "boundary", "Exact 20/21 percent HP and 149/150 heavy-hit edges", [
    reg("p1", 100, 80, 0, 10, "blade"),
    reg("p2", 100, 80, 0, 10, "blade"),
    "DUEL a=p1 b=p2",
    "ACT id=p1 move=strike",
    reg("p3", 100, 79, 0, 10, "blade"),
    reg("p4", 100, 79, 0, 10, "blade"),
    "DUEL a=p3 b=p4",
    "ACT id=p3 move=strike",
    reg("h1", 300, 150, 0, 10, "blade"),
    reg("h2", 300, 150, 0, 10, "blade"),
    "DUEL a=h1 b=h2",
    "ACT id=h1 move=strike",
    reg("h3", 300, 149, 0, 10, "blade"),
    reg("h4", 300, 149, 0, 10, "blade"),
    "DUEL a=h3 b=h4",
    "ACT id=h3 move=strike",
    "FILTER sort=hp order=asc",
    "EXIT",
])

emit("13_edge_zero_neg_extremes", "boundary", "Maximum defense, minimum attack and rejected extremes", [
    reg("z1", 1, 1, 999, 0, "blade"),
    reg("z2", 9999, 999, 0, 999, "shuriken"),
    "DUEL a=z1 b=z2",
    "ACT id=z1 move=strike",
    "ACT id=z2 move=shuriken",
    "FILTER top=64 sort=hp order=desc",
    "ROLLBACK n=2",
    "REPORT",
    "EXIT",
])

emit("14_edge_single_ties", "boundary", "Single entity aggregates and exact score ties", [
    reg("solo", 77, 11, 3, 9, "chain"),
    "REPORT",
    "LEADERBOARD top=5",
    reg("t1", 100, 30, 10, 10, "blade"),
    reg("t2", 100, 30, 10, 10, "chain"),
    reg("t3", 100, 30, 10, 10, "shuriken"),
    "FILTER sort=score order=desc",
    "LEADERBOARD metric=score top=4",
    "ROLLBACK n=2",
    "REPORT",
    "EXIT",
])

emit("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining streaming input", [
    reg("e1", 50, 20, 5, 5, "blade"),
    "FILTER",
    "EXIT",
    "REGISTER id=ghost hp=10 atk=1 def=0 spd=0 style=blade",
    "ACT id=ghost move=strike",
    "REPORT",
])

emit("16_cf_loop_continue_break", "control_flow", "Blank-line continue, error recovery and QUIT break", [
    "",
    reg("c1", 60, 15, 4, 7, "chain"),
    "",
    "REGISTER id=c1 hp=60 atk=15 def=4 spd=7 style=blade",
    "ACT id=none move=strike",
    "DUEL a=c1 b=c1",
    "FILTER sort=id",
    "",
    "REPORT",
    "QUIT",
    "REPORT",
])

emit("17_err_syntax_args", "error_handling", "Syntax, type, range and unknown-key failures then recovery", [
    "REGISTER",
    "REGISTER id",
    "REGISTER id=x=1 hp=10 atk=1 def=0 spd=0 style=blade",
    "REGISTER id=bad! hp=10 atk=1 def=0 spd=0 style=blade",
    "REGISTER id=x1 hp=10 atk=1 def=0 spd=0 style=Blade",
    "REGISTER id=x2 hp=10 atk=1 def=0 spd=0 style=blade extra=9",
    "REGISTER id=x3 hp=ten atk=1 def=0 spd=0 style=blade",
    "ROLLBACK n=0",
    "ROLLBACK n=abc",
    "FILTER top=-1",
    "FILTER min_hp=90 max_hp=10",
    "REPORT bogus=1",
    "NOPE id=x",
    reg("ok1", 42, 12, 2, 3, "chain"),
    "FILTER",
    "EXIT",
])

emit("18_err_domain_recovery", "error_handling", "Duplicate, missing-id, wrong-state and move-policy errors", [
    reg("d1", 80, 25, 6, 12, "blade"),
    reg("d1", 80, 25, 6, 12, "shuriken"),
    "DUEL a=d1 b=missing",
    "ACT id=d1 move=strike",
    "DUEL a=d1 b=d1",
    reg("d2", 80, 25, 6, 12, "shuriken"),
    "DUEL a=d1 b=d2",
    "ACT id=d1 move=shuriken",
    "ACT id=d2 move=strike",
    "DUEL a=d1 b=d2",
    "ROLLBACK n=50",
    "ACT id=d1 move=guard",
    "FILTER status=dueling",
    "REPORT",
    "EXIT",
])


def stress_scale():
    lines = []
    names = ["n%02d" % i for i in range(28)]
    for idx, name in enumerate(names):
        lines.append(reg(name, RNG.randint(40, 600), RNG.randint(10, 220),
                         RNG.randint(0, 80), RNG.randint(0, 90),
                         RNG.choice(["blade", "shuriken", "chain"])))
    extra = 0
    for step in range(520):
        roll = RNG.random()
        if roll < 0.34:
            lines.append("ACT id=%s move=%s" % (RNG.choice(names), RNG.choice(
                ["strike", "strike", "guard", "feint", "shuriken"])))
        elif roll < 0.48:
            lines.append("DUEL a=%s b=%s" % (RNG.choice(names), RNG.choice(names)))
        elif roll < 0.58 and extra < 30:
            extra += 1
            lines.append(reg("x%02d" % extra, RNG.randint(50, 400), RNG.randint(10, 200),
                             RNG.randint(0, 60), RNG.randint(0, 60),
                             RNG.choice(["blade", "shuriken", "chain"])))
            names.append("x%02d" % extra)
        elif roll < 0.70:
            lines.append("ROLLBACK n=%d" % RNG.randint(1, 4))
        elif roll < 0.82:
            lines.append("FILTER style=%s sort=%s order=%s top=%d" % (
                RNG.choice(["blade", "shuriken", "chain"]),
                RNG.choice(["hp", "atk", "def", "spd", "wins", "score"]),
                RNG.choice(["asc", "desc"]), RNG.randint(1, 6)))
        elif roll < 0.92:
            lines.append("LEADERBOARD metric=%s top=%d" % (
                RNG.choice(["score", "wins", "hp"]), RNG.randint(1, 5)))
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    emit("19_stress_scale", "stress", "Deterministic 550-command mixed workload", lines)


def stress_churn():
    lines = []
    names = ["c%02d" % i for i in range(12)]
    for name in names:
        lines.append(reg(name, 120, 40, 8, 20, RNG.choice(["blade", "shuriken", "chain"])))
    for cycle in range(26):
        left = names[cycle % len(names)]
        right = names[(cycle * 5 + 3) % len(names)]
        lines.append("DUEL a=%s b=%s" % (left, right))
        for turn in range(7):
            actor = left if turn % 2 == 0 else right
            lines.append("ACT id=%s move=%s" % (actor, RNG.choice(
                ["strike", "guard", "feint", "strike"])))
        lines.append("ROLLBACK n=%d" % RNG.randint(1, 5))
        lines.append("FILTER sort=score order=desc top=3")
        lines.append("LEADERBOARD metric=wins top=3")
        lines.append("REPORT")
    lines.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", "26 create/duel/rollback/query churn cycles", lines)


stress_scale()
stress_churn()

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p238_ninja_duel",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(MANIFEST, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(ENTRIES))
