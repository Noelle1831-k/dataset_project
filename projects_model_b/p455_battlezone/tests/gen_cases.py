"""Generate deterministic BattleZone conformance cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, text, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    (CASES_DIR / ("%s.in" % case_id)).write_text(text.strip() + "\n", encoding="utf-8")


def fixed_cases():
    add("01_smoke_basic", "smoke", """
INIT size=8
REGISTER id=alpha kind=light x=1 y=1
REGISTER id=bravo kind=heavy x=7 y=7
FILTER alive=true
REPORT mode=summary
EXIT
""", "Basic arena setup, spawn, filter and summary.")
    add("02_smoke_workflow", "smoke", """
INIT size=10
REGISTER id=a1 kind=light x=1 y=1
REGISTER id=b1 kind=medium x=4 y=1
MOVE id=a1 dx=2 dy=1
FIRE id=a1 target=b1
FILTER kind=light
REPORT mode=ranking top=2
UNDO steps=1
REPORT mode=summary
QUIT
""", "Representative multi-command match workflow.")
    add("03_func_registration", "functional", """
INIT size=12
REGISTER id=r1 kind=light x=0 y=0
REGISTER id=r2 kind=medium x=11 y=11
REGISTER id=r3 kind=heavy x=6 y=6
REGISTER id=r1 kind=light x=1 y=1
FILTER kind=heavy
REPORT mode=summary
""", "All profiles register and duplicate ids are rejected.")
    add("04_func_movement", "functional", """
INIT size=6
REGISTER id=m1 kind=light x=2 y=2
MOVE id=m1 dx=2 dy=1
MOVE id=m1 dx=-1 dy=-1
MOVE id=m1 dx=-9 dy=0
MOVE id=m1 dx=0 dy=1
REPORT mode=summary
""", "Manhattan speed, border clamping and zero-move rejection.")
    add("05_func_combat", "functional", """
INIT size=9
REGISTER id=f1 kind=heavy x=1 y=1
REGISTER id=f2 kind=light x=3 y=2
FIRE id=f1 target=f2
FIRE id=f1 target=f2
FIRE id=f1 target=f2
REPORT mode=ranking top=2
UNDO steps=2
REPORT mode=ranking top=2
""", "Repeated fire resolves damage, destruction and score.")
    add("06_func_filtering", "functional", """
INIT size=14
REGISTER id=l1 kind=light x=0 y=0
REGISTER id=m2 kind=medium x=3 y=3
REGISTER id=h3 kind=heavy x=7 y=7
REGISTER id=l4 kind=light x=9 y=2
FILTER kind=light
FILTER alive=true
FILTER alive=false
FILTER kind=medium
""", "Kind predicates and alive/dead scans.")
    add("07_func_reports", "functional", """
INIT size=12
REGISTER id=s2 kind=light x=2 y=2
REGISTER id=s1 kind=medium x=4 y=4
REGISTER id=s3 kind=heavy x=6 y=6
MOVE id=s2 dx=1 dy=1
FIRE id=s2 target=s1
FIRE id=s3 target=s1
REPORT mode=summary
REPORT mode=ranking top=3
REPORT mode=ranking
""", "Summary statistics, default ranking and bounded top-K.")
    add("08_func_undo", "functional", """
INIT size=10
REGISTER id=u1 kind=medium x=1 y=1
REGISTER id=u2 kind=light x=2 y=1
MOVE id=u1 dx=1 dy=0
FIRE id=u1 target=u2
UNDO steps=1
REPORT mode=summary
UNDO steps=2
REPORT mode=summary
""", "Chained snapshot rollback restores consecutive frames.")
    add("09_func_cross_state", "functional", """
INIT size=7
REGISTER id=x1 kind=heavy x=0 y=0
MOVE id=x1 dx=1 dy=0
FIRE id=x1 target=x1
INIT size=5
FILTER alive=true
REGISTER id=y1 kind=light x=1 y=1
INIT size=4
REPORT mode=summary
""", "INIT resets entities and journal between scenarios.")
    add("10_func_sorting", "functional", """
INIT size=9
REGISTER id=t3 kind=heavy x=0 y=0
REGISTER id=t1 kind=light x=3 y=0
REGISTER id=t2 kind=medium x=6 y=0
FIRE id=t1 target=t3
FIRE id=t2 target=t3
FIRE id=t2 target=t3
REPORT mode=ranking top=10
FILTER alive=true
""", "Leaderboard tie-breaks by kills, score, hp then id.")

    add("11_edge_empty", "boundary", """
INIT size=2
REPORT mode=summary
FILTER alive=true
REPORT mode=ranking top=1
UNDO steps=1
EXIT
""", "Minimum arena with no tanks or journal frames.")
    add("12_edge_thresholds", "boundary", """
INIT size=20
REGISTER id=low kind=light x=0 y=0
REGISTER id=far kind=heavy x=6 y=0
REGISTER id=over kind=light x=7 y=0
FIRE id=low target=far
FIRE id=low target=over
MOVE id=low dx=3 dy=0
MOVE id=low dx=4 dy=0
REPORT mode=ranking top=1
REPORT mode=ranking top=10
""", "Exact range 6/7, speed bounds and top-K limits.")
    add("13_edge_zero_neg_extremes", "boundary", """
INIT size=5
REGISTER id=n1 kind=heavy x=0 y=0
MOVE id=n1 dx=0 dy=0
MOVE id=n1 dx=-9 dy=0
FIRE id=n1 target=n1
REGISTER id=n2 kind=heavy x=4 y=4
MOVE id=n1 dx=1 dy=-1
""", "Zero moves, negative deltas and self-target rejection.")
    add("14_edge_single_and_ties", "boundary", """
INIT size=8
REGISTER id=tie1 kind=light x=0 y=0
REGISTER id=tie2 kind=light x=1 y=0
REGISTER id=tie3 kind=light x=2 y=0
FILTER kind=light
REPORT mode=ranking top=3
UNDO steps=1
UNDO steps=1
UNDO steps=1
""", "Equal-stat tanks sort by id and undo exact history depth.")

    add("15_cf_early_exits", "control_flow", """
INIT size=6
EXIT
REGISTER id=never kind=light x=0 y=0
REPORT mode=summary
""", "EXIT short-circuits the loop and trailing commands.")
    add("16_cf_loop_continue_break", "control_flow", """
   
INIT size=6

REGISTER id=c1 kind=light x=1 y=1
REGISTER id=c2 kind=medium x=4 y=4
IGNORE this line
FILTER kind=light
MOVE id=c1 dx=2 dy=0
REPORT mode=summary
QUIT
""", "Blank lines, unknown-command continue and clean quit.")

    add("17_err_syntax_args", "error_handling", """
INIT size=9
REGISTER id=e1 kind=light x=1 y=1 extra=7
REGISTER e2 kind=light x=2 y=2
MOVE id=e1 dx=1
MOVE id=e1 dx=nope dy=0
FILTER kind=laser
REPORT mode=unknown
UNDO steps=zero
""", "Unknown keys, missing values, bad types and bad selectors.")
    add("18_err_domain_recovery", "error_handling", """
INIT size=9
REGISTER id=d1 kind=heavy x=1 y=1
REGISTER id=d2 kind=light x=1 y=1
REGISTER id=d1 kind=heavy x=2 y=2
FIRE id=d1 target=d1
FIRE id=d1 target=outside
REGISTER id=d3 kind=medium x=3 y=3
FIRE id=d1 target=d2
UNDO steps=99
REPORT mode=summary
FILTER alive=true
""", "Domain errors are followed by valid recovery commands.")

    lines = ["INIT size=30"]
    for index in range(12):
        lines.append("REGISTER id=p%d kind=%s x=%d y=%d" %
                     (index, ("light", "medium", "heavy")[index % 3],
                      index, (index * 3) % 30))
    active = ["p%d" % index for index in range(12)]
    for _ in range(520):
        roll = RNG.random()
        if roll < 0.55 and active:
            ident = RNG.choice(active)
            dx = RNG.choice((-1, 0, 1))
            dy = RNG.choice((-1, 0, 1))
            lines.append("MOVE id=%s dx=%d dy=%d" % (ident, dx, dy))
        elif roll < 0.86 and len(active) > 1:
            attacker = RNG.choice(active)
            target = RNG.choice([item for item in active if item != attacker])
            lines.append("FIRE id=%s target=%s" % (attacker, target))
        elif roll < 0.94:
            lines.append("FILTER kind=%s" % ("light", "medium", "heavy")[RNG.randrange(3)])
        else:
            lines.append("REPORT mode=summary")
    lines.append("EXIT")
    add("19_stress_scale", "stress", "\n".join(lines),
        "533-command deterministic scale run.")

    churn = ["INIT size=24"]
    for index in range(8):
        churn.append("REGISTER id=base%d kind=%s x=%d y=%d" %
                     (index, ("light", "medium", "heavy")[index % 3], index, 8 + index))
    for cycle in range(40):
        ident = "c%d" % cycle
        churn.append("REGISTER id=%s kind=%s x=%d y=%d" %
                     (ident, ("light", "medium", "heavy")[cycle % 3],
                      cycle % 20, (cycle * 5) % 20))
        churn.append("MOVE id=%s dx=%d dy=%d" %
                     (ident, RNG.choice((-1, 0, 1)), RNG.choice((-1, 0, 1))))
        attacker = RNG.choice(["base%d" % RNG.randrange(8), ident])
        target = RNG.choice(["base%d" % RNG.randrange(8), ident])
        churn.append("FIRE id=%s target=%s" % (attacker, target))
        churn.append("UNDO steps=%d" % RNG.choice((1, 1, 2)))
        churn.append("FILTER alive=true")
        churn.append("REPORT mode=ranking top=3")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "\n".join(churn),
        "Interleaved spawn/move/fire/rollback/query churn.")


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    fixed_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p455_battlezone",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
