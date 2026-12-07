"""Deterministic test-case generator for the medieval kingdom CLI (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p028_medieval_kingdom_builder"
TYPES = ("castle", "farm", "market", "barracks", "wall")
ENTRIES = []


def add_case(cid, tag, lines, description):
    """Write one .in file and register its manifest entry."""
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    body = "\n".join(lines)
    if body and not body.endswith("\n"):
        body += "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    ENTRIES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def smoke_cases():
    add_case(
        "01_smoke_basic",
        "smoke",
        [
            "INIT gold=500 food=300 wood=300 stone=300 pop=10",
            "BUILD type=farm",
            "BUILD type=market",
            "TICK turns=2",
            "REPORT",
            "EXIT",
        ],
        "Initialize, build a farm and market, advance two turns and report.",
    )
    add_case(
        "02_smoke_workflow",
        "smoke",
        [
            "INIT gold=800 food=400 wood=400 stone=400 pop=20",
            "BUILD type=castle",
            "BUILD type=barracks",
            "TICK turns=5",
            "DIPLOMACY faction=north stance=ally",
            "UPGRADE id=1",
            "REPORT sort=level",
            "ROLLBACK steps=2",
            "REPORT",
            "QUIT",
        ],
        "Full workflow: build, tick, diplomacy, upgrade, report and rollback.",
    )


def functional_cases():
    add_case(
        "03_func_build_economy",
        "functional",
        [
            "INIT gold=2000 food=1000 wood=1000 stone=1000 pop=12",
            "BUILD type=castle",
            "BUILD type=farm",
            "BUILD type=market",
            "BUILD type=barracks",
            "BUILD type=wall",
            "REPORT sort=score",
            "TICK turns=2",
            "REPORT sort=id",
            "EXIT",
        ],
        "Build one of every structure type and inspect scores before/after tick.",
    )
    add_case(
        "04_func_upgrade_chain",
        "functional",
        [
            "INIT gold=900 food=200 wood=600 stone=400 pop=15",
            "BUILD type=farm",
            "UPGRADE id=1",
            "UPGRADE id=1",
            "UPGRADE id=1",
            "UPGRADE id=1",
            "UPGRADE id=1",
            "REPORT sort=level",
            "ROLLBACK steps=3",
            "UPGRADE id=1",
            "REPORT sort=level",
            "EXIT",
        ],
        "Upgrade to the level cap, observe MAX_LEVEL, then rollback three upgrades.",
    )
    add_case(
        "05_func_tick_production",
        "functional",
        [
            "INIT gold=300 food=120 wood=200 stone=100 pop=30 army=10",
            "BUILD type=farm",
            "BUILD type=farm",
            "BUILD type=market",
            "BUILD type=castle",
            "BUILD type=barracks",
            "TICK turns=10",
            "REPORT",
            "TICK turns=1",
            "REPORT",
            "EXIT",
        ],
        "Ten-turn production loop with food consumption and population growth.",
    )
    add_case(
        "06_func_diplomacy",
        "functional",
        [
            "INIT gold=200 food=100 wood=100 stone=100 pop=10",
            "DIPLOMACY faction=north stance=neutral",
            "DIPLOMACY faction=north stance=neutral",
            "DIPLOMACY faction=south stance=war",
            "DIPLOMACY faction=east stance=ally",
            "DIPLOMACY faction=west stance=ally",
            "TICK turns=3",
            "DIPLOMACY faction=north stance=ally",
            "TICK turns=2",
            "REPORT",
            "EXIT",
        ],
        "Stance transitions, duplicate rejection and allied income bonus.",
    )
    add_case(
        "07_func_march_win",
        "functional",
        [
            "INIT gold=400 food=200 wood=200 stone=200 pop=20 army=120",
            "BUILD type=barracks",
            "BUILD type=castle",
            "DIPLOMACY faction=north stance=war",
            "MARCH faction=north troops=40",
            "MARCH faction=east troops=30",
            "TICK turns=2",
            "REPORT",
            "MARCH faction=north troops=10",
            "REPORT",
            "EXIT",
        ],
        "Winning campaigns add loot and wins that feed the kingdom score.",
    )
    add_case(
        "08_func_march_loss",
        "functional",
        [
            "INIT gold=300 food=100 wood=100 stone=100 pop=10 army=9",
            "MARCH faction=south troops=9",
            "MARCH faction=south troops=4",
            "DIPLOMACY faction=north stance=neutral",
            "MARCH faction=north troops=2",
            "TICK turns=1",
            "REPORT",
            "EXIT",
        ],
        "Defeat drains gold and army while losses reduce the aggregate score.",
    )
    add_case(
        "09_func_rollback_chain",
        "functional",
        [
            "INIT gold=700 food=300 wood=300 stone=300 pop=12",
            "BUILD type=farm",
            "BUILD type=market",
            "TICK turns=2",
            "UPGRADE id=1",
            "ROLLBACK steps=2",
            "REPORT",
            "ROLLBACK steps=1",
            "REPORT sort=id",
            "ROLLBACK steps=1",
            "REPORT",
            "EXIT",
        ],
        "Chained rollbacks rewind tick and upgrade mutations in LIFO order.",
    )
    add_case(
        "10_func_report_filters",
        "functional",
        [
            "INIT gold=3000 food=900 wood=900 stone=900 pop=10",
            "BUILD type=farm",
            "BUILD type=farm",
            "BUILD type=castle",
            "BUILD type=market",
            "BUILD type=barracks",
            "BUILD type=wall",
            "BUILD type=farm",
            "UPGRADE id=1",
            "UPGRADE id=3",
            "UPGRADE id=3",
            "REPORT type=farm sort=score",
            "REPORT type=farm minlevel=2",
            "REPORT sort=id top=3",
            "REPORT sort=level minlevel=2",
            "REPORT type=castle top=1",
            "EXIT",
        ],
        "Type filters, minimum level, sort modes and top-K truncation.",
    )


def boundary_cases():
    add_case(
        "11_edge_empty",
        "boundary",
        [
            "",
            "   ",
            "INIT gold=0 food=0 wood=0 stone=0 pop=1",
            "BUILD type=farm",
            "REPORT",
            "TICK turns=1",
            "TICK turns=50",
            "REPORT",
            "EXIT",
        ],
        "Blank lines, all-zero treasury, empty leaderboard and a long tick run.",
    )
    add_case(
        "12_edge_thresholds",
        "boundary",
        [
            "INIT gold=95 food=17 wood=70 stone=10 pop=3",
            "BUILD type=farm",
            "UPGRADE id=1",
            "UPGRADE id=1",
            "TICK turns=1",
            "TICK turns=1",
            "TICK turns=1",
            "TICK turns=51",
            "TICK turns=0",
            "REPORT",
            "EXIT",
        ],
        "Exact affordability, upgrade-cost equality, food balance 19 versus 20.",
    )
    add_case(
        "13_edge_zero_neg_extremes",
        "boundary",
        [
            "INIT gold=-1 food=10 wood=10 stone=10 pop=10",
            "INIT gold=1000000 food=10 wood=10 stone=10 pop=10",
            "INIT gold=999900 food=999900 wood=999900 stone=999900 pop=100 army=0",
            "TICK turns=3",
            "BUILD type=market",
            "MARCH faction=north troops=9999",
            "TICK turns=2",
            "REPORT",
            "EXIT",
        ],
        "Negative and oversized init values, famine sweeps and resource capping.",
    )
    add_case(
        "14_edge_single_and_ties",
        "boundary",
        [
            "INIT gold=600 food=200 wood=600 stone=600 pop=8",
            "BUILD type=farm",
            "REPORT",
            "REPORT top=1",
            "BUILD type=farm",
            "BUILD type=farm",
            "BUILD type=farm",
            "REPORT sort=score",
            "REPORT sort=level",
            "REPORT sort=score top=2",
            "REPORT type=wall",
            "EXIT",
        ],
        "Single structure, four-way score ties, median of even count and top-2.",
    )


def control_cases():
    add_case(
        "15_cf_early_exits",
        "control_flow",
        [
            "INIT gold=100 food=100 wood=100 stone=100 pop=5",
            "BUILD type=farm",
            "REPORT",
            "EXIT",
            "BUILD type=castle",
            "REPORT",
            "EXIT",
        ],
        "EXIT terminates immediately, so trailing build and report never run.",
    )
    add_case(
        "16_cf_loop_continue_break",
        "control_flow",
        [
            "BUILD type=farm",
            "",
            "REPORT",
            "INIT gold=300 food=100 wood=300 stone=200 pop=6",
            "   ",
            "TICK turns=2",
            "EXIT extra=1",
            "BUILD type=wall",
            "REPORT type=castle",
            "REPORT minlevel=5",
            "EXIT",
        ],
        "Guard clauses and blank-line continue paths keep the loop alive after errors.",
    )


def error_cases():
    add_case(
        "17_err_syntax_args",
        "error_handling",
        [
            "BUILD type=farm",
            "init gold=100 food=100 wood=100 stone=100",
            "BUILD type=farm type=wall",
            "BUILD farm",
            "INIT gold=abc food=10 wood=10 stone=10",
            "INIT gold=100 food=100 wood=100 stone=100 pop=0",
            "INIT gold=100 food=100 wood=100 stone=100 pop=10",
            "INIT gold=100 food=100 wood=100 stone=100 pop=10",
            "UPGRADE id=two",
            "UPGRADE id=77",
            "REPORT sort=magic",
            "REPORT top=0",
            "BUILD type=chapel",
            "HELLO",
            "REPORT",
            "EXIT",
        ],
        "Syntax, duplicate-key, type, range and unknown-command errors with recovery.",
    )
    add_case(
        "18_err_domain_recovery",
        "error_handling",
        [
            "BUILD type=farm",
            "UPGRADE id=1",
            "TICK turns=1",
            "MARCH faction=north troops=5",
            "ROLLBACK steps=1",
            "INIT gold=400 food=200 wood=200 stone=200 pop=10 army=0",
            "UPGRADE id=9",
            "ROLLBACK steps=1",
            "DIPLOMACY faction=north stance=ally",
            "MARCH faction=north troops=3",
            "TICK turns=1",
            "ROLLBACK steps=3",
            "REPORT",
            "BUILD type=farm",
            "UPGRADE id=1",
            "EXIT",
        ],
        "Domain errors before INIT, missing ids, allied marches and empty history.",
    )


def stress_cases():
    rng = random.Random(7777)
    lines = ["INIT gold=900000 food=900000 wood=900000 stone=900000 pop=60 army=400"]
    for faction in ("north", "south", "east"):
        lines.append("DIPLOMACY faction=%s stance=%s" % (faction, rng.choice(("war", "neutral", "ally"))))
    for _ in range(40):
        lines.append("BUILD type=" + TYPES[rng.randrange(len(TYPES))])
    for _ in range(55):
        lines.append("UPGRADE id=%d" % rng.randint(1, 40))
    for _ in range(50):
        lines.append("TICK turns=%d" % rng.randint(1, 6))
    pattern = (
        "MARCH faction=north troops=%d",
        "REPORT sort=score top=%d",
        "TICK turns=%d",
        "ROLLBACK steps=%d",
        "UPGRADE id=%d",
        "BUILD type=%s",
        "REPORT type=farm",
        "DIPLOMACY faction=west stance=%s",
        "MARCH faction=%s troops=%d",
        "REPORT sort=id top=%d",
    )
    for step in range(300):
        kind = step % len(pattern)
        if kind == 0:
            lines.append(pattern[kind] % rng.randint(1, 60))
        elif kind == 1:
            lines.append(pattern[kind] % rng.randint(1, 10))
        elif kind == 2:
            lines.append(pattern[kind] % rng.randint(1, 4))
        elif kind == 3:
            lines.append(pattern[kind] % rng.randint(1, 4))
        elif kind == 4:
            lines.append(pattern[kind] % rng.randint(1, 40))
        elif kind == 5:
            lines.append(pattern[kind] % TYPES[rng.randrange(len(TYPES))])
        elif kind == 7:
            lines.append(pattern[kind] % rng.choice(("war", "neutral", "ally")))
        elif kind == 8:
            lines.append(pattern[kind] % (rng.choice(("north", "south", "east")), rng.randint(1, 30)))
        elif kind == 9:
            lines.append(pattern[kind] % rng.randint(1, 5))
        else:
            lines.append(pattern[kind])
    lines.append("REPORT")
    lines.append("EXIT")
    add_case(
        "19_stress_scale",
        "stress",
        lines,
        "Roughly five hundred deterministic commands over forty structures.",
    )

    lines = ["INIT gold=5000 food=900 wood=900 stone=900 pop=25 army=60"]
    for cycle in range(70):
        kind = TYPES[rng.randrange(len(TYPES))]
        lines.append("BUILD type=" + kind)
        lines.append("TICK turns=%d" % rng.randint(1, 3))
        lines.append("DIPLOMACY faction=f%d stance=%s" % (rng.randint(1, 9), rng.choice(("war", "neutral", "ally"))))
        lines.append("MARCH faction=f%d troops=%d" % (rng.randint(1, 9), rng.randint(1, 25)))
        if cycle % 5 == 0:
            lines.append("UPGRADE id=%d" % rng.randint(1, 12))
        if cycle % 7 == 0:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 2))
        if cycle % 4 == 0:
            lines.append("REPORT sort=score top=3")
        if cycle % 11 == 0:
            lines.append("REPORT type=farm minlevel=2")
    lines += ["REPORT sort=level", "REPORT", "EXIT"]
    add_case(
        "20_stress_adversarial_churn",
        "stress",
        lines,
        "Interleaved create, upgrade, tick, march, rollback and query churn.",
    )


def main():
    """Generate every case file and the manifest."""
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": sorted(ENTRIES, key=lambda item: item["id"]),
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
