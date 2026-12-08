#!/usr/bin/env python3
"""Generate deterministic Dungeon Hero protocol cases and the manifest."""

import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
rng = random.Random(SEED)
RECORDS = []


def emit(case_id, tag, description, commands):
    """Write one .in file and accumulate its manifest entry."""
    text = "\n".join(commands) + "\n"
    (CASE_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(hero, cls, hp, atk, dfn, gold, floor):
    """Build a canonical REGISTER command line."""
    return ("REGISTER hero=%s class=%s hp=%d atk=%d def=%d gold=%d floor=%d"
            % (hero, cls, hp, atk, dfn, gold, floor))


def act(hero, action, power):
    """Build a canonical ACT command line."""
    return "ACT hero=%s action=%s power=%d" % (hero, action, power)


def build_basic():
    """Construct the smoke and functional case family."""
    emit("01_smoke_basic", "smoke", "Register a party, act once, report and rank.",
         [register("Aria", "knight", 120, 14, 9, 30, 2),
          register("Bolt", "rogue", 80, 18, 4, 55, 3),
          register("Cinder", "mage", 60, 22, 2, 90, 5),
          act("Aria", "guard", 7), act("Bolt", "search", 10),
          "REPORT hero=Cinder", "LEADERBOARD top=3 sort=score", "EXIT"])
    emit("02_smoke_workflow", "smoke", "Mixed actions with a single-step rollback.",
         [register("Rook", "knight", 90, 16, 12, 12, 2),
          register("Vex", "rogue", 55, 20, 3, 40, 4),
          act("Rook", "attack", 18), act("Vex", "rest", 9),
          act("Rook", "search", 12), "ROLLBACK hero=Rook steps=1",
          "FILTER status=active", "REPORT hero=Rook", "LEADERBOARD top=2 sort=gold", "QUIT"])
    emit("03_func_register_roster", "functional", "Every class and field extreme enters the registry.",
         [register("Iron", "knight", 9999, 999, 999, 9999, 99),
          register("Shade", "rogue", 1, 0, 0, 0, 1),
          register("Ember", "mage", 300, 40, 5, 100, 9),
          register("Moss", "knight", 75, 4, 200, 3, 2),
          "FILTER class=knight", "LEADERBOARD top=4 sort=hp", "REPORT hero=Shade", "EXIT"])
    emit("04_func_attack_branches", "functional", "Attack win, hurt, down and dead-guard paths.",
         [register("Tank", "knight", 100, 30, 10, 5, 2),
          register("Weak", "rogue", 10, 0, 0, 0, 5),
          register("Hurt", "mage", 100, 5, 2, 20, 3),
          act("Tank", "attack", 10), act("Weak", "attack", 0),
          act("Hurt", "attack", 3), act("Weak", "attack", 5),
          "REPORT hero=Hurt", "EXIT"])
    emit("05_func_guard_rest_search", "functional", "Healing caps, loot and lethal trap boundaries.",
         [register("Wall", "knight", 100, 1, 20, 0, 1),
          register("Scout", "rogue", 40, 2, 1, 0, 2),
          register("Fragile", "mage", 3, 0, 0, 0, 1),
          register("Sage", "mage", 60, 8, 4, 7, 3),
          act("Wall", "guard", 5), act("Scout", "search", 9),
          act("Fragile", "search", 15), act("Sage", "rest", 12),
          act("Sage", "guard", 0), "FILTER class=mage", "EXIT"])
    emit("06_func_rollback_chain", "functional", "Nested replay restores the exact earlier turn.",
         [register("Link", "knight", 120, 12, 10, 5, 1),
          act("Link", "search", 4), act("Link", "attack", 9),
          act("Link", "guard", 6), act("Link", "attack", 2),
          "ROLLBACK hero=Link steps=2", "REPORT hero=Link",
          act("Link", "rest", 3), "ROLLBACK hero=Link steps=1",
          "REPORT hero=Link", "EXIT"])
    emit("07_func_filter_predicates", "functional", "Independent predicates and wounded/fallen statuses.",
         [register("RogueOne", "rogue", 30, 0, 0, 0, 3),
          register("MageDown", "mage", 10, 0, 0, 0, 5),
          register("KnightOne", "knight", 80, 10, 10, 20, 2),
          act("RogueOne", "attack", 0), act("MageDown", "attack", 0),
          "FILTER class=rogue", "FILTER status=wounded", "FILTER status=fallen",
          "FILTER min_score=300", "FILTER max_hp=8", "LEADERBOARD top=3 sort=score", "EXIT"])
    emit("08_func_leaderboard_ties", "functional", "Descending primary keys with stable id tie-breaks.",
         [register("Alpha", "knight", 50, 10, 5, 50, 1),
          register("Beta", "rogue", 50, 10, 5, 50, 1),
          register("Gamma", "mage", 50, 10, 5, 50, 1),
          register("Delta", "rogue", 40, 10, 5, 200, 1),
          register("Epsilon", "knight", 70, 10, 5, 50, 1),
          "LEADERBOARD top=5 sort=gold", "LEADERBOARD top=5 sort=hp",
          "LEADERBOARD top=2 sort=score", "EXIT"])
    emit("09_func_report_metrics", "functional", "Even median, p90, MAD and one high outlier.",
         [register("H1", "knight", 10, 0, 0, 0, 1),
          register("H2", "knight", 20, 0, 0, 0, 1),
          register("H3", "rogue", 30, 0, 0, 0, 1),
          register("H4", "rogue", 40, 0, 0, 0, 1),
          register("H5", "mage", 50, 0, 0, 0, 1),
          register("H6", "mage", 9999, 0, 0, 0, 99),
          "REPORT hero=H3", "REPORT hero=H6", "EXIT"])
    emit("10_func_cross_state", "functional", "Registration after replay shares one live state.",
         [register("Nova", "mage", 70, 15, 6, 10, 2),
          register("Pike", "knight", 110, 10, 14, 20, 1),
          act("Nova", "attack", 8), act("Pike", "guard", 4),
          "ROLLBACK hero=Nova steps=1", register("Quill", "rogue", 45, 18, 2, 30, 4),
          act("Quill", "search", 8), "FILTER min_score=250",
          "LEADERBOARD top=3 sort=score", "REPORT hero=Nova", "EXIT"])


def build_edges():
    """Construct boundary and control-flow cases."""
    emit("11_edge_empty", "boundary", "Empty filters and rankings are valid, not errors.",
         ["", "FILTER status=active", "LEADERBOARD top=4",
          register("Only", "knight", 40, 6, 5, 2, 1),
          "FILTER class=mage", "FILTER status=fallen", "REPORT hero=Only", "EXIT", ""])
    emit("12_edge_thresholds", "boundary", "Exact equality for wounded, strike and trap limits.",
         [register("Exact", "knight", 100, 0, 0, 0, 14),
          register("Edge", "rogue", 100, 20, 0, 0, 2),
          register("Near", "rogue", 100, 20, 0, 0, 2),
          register("Trap7", "mage", 50, 0, 0, 0, 1),
          register("Trap8", "mage", 50, 0, 0, 0, 1),
          act("Exact", "attack", 0), act("Edge", "attack", 16),
          act("Near", "attack", 15), act("Trap7", "search", 7),
          act("Trap8", "search", 8), "FILTER max_hp=33",
          "ROLLBACK hero=Edge steps=64", "ROLLBACK hero=Edge steps=1", "EXIT"])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero fields, negative rejection and maximum power.",
         [register("Zero", "mage", 1, 0, 0, 0, 1),
          act("Zero", "guard", 0), act("Zero", "search", 7),
          act("Zero", "rest", 99), act("Zero", "attack", 0),
          "REGISTER hero=Bad class=mage hp=-3 atk=0 def=0 gold=0 floor=1",
          "REGISTER hero=Bad class=mage hp=1 atk=0 def=0 gold=0 floor=0",
          "FILTER max_hp=0", "LEADERBOARD top=100 sort=score",
          register("Min", "rogue", 1, 0, 0, 0, 1),
          "REPORT hero=Min", "EXIT"])
    emit("14_edge_single_and_ties", "boundary", "One-record top-K and exact-score tie ordering.",
         [register("Solo", "knight", 33, 3, 3, 0, 1),
          "REPORT hero=Solo", "FILTER min_score=126", "LEADERBOARD top=100 sort=hp",
          register("T1", "mage", 30, 2, 1, 0, 1),
          register("T2", "mage", 30, 2, 1, 0, 1),
          register("T3", "mage", 30, 2, 1, 0, 1),
          "LEADERBOARD top=1 sort=score", "LEADERBOARD top=3 sort=gold", "EXIT"])
    emit("15_cf_early_exits", "control_flow", "EXIT breaks the line loop and ignores trailing input.",
         ["", register("ExitHero", "rogue", 20, 4, 2, 1, 1),
          "REPORT hero=ExitHero", "EXIT", "STORM THE CASTLE", "ACT hero=ExitHero action=attack power=99"])
    emit("16_cf_loop_continue_break", "control_flow", "Errors continue, blanks continue, EXIT breaks.",
         ["", register("Loop", "knight", 60, 7, 7, 4, 1), "",
          "FILTER", "REPORT hero=Loop", "ACT hero=Loop action=attack power=101",
          "ACT hero=Loop action=guard power=2", "REGISTER hero=Loop class=mage hp=2 atk=0 def=0 gold=0 floor=1",
          "LEADERBOARD top=0", "FILTER class=mage", "EXIT", ""])
    emit("17_err_syntax_args", "error_handling", "Malformed pairs, ranges and missing keys recover.",
         ["REGISTER hero=A class=knight hp=oops atk=2 def=2 gold=2 floor=2",
          "REGISTER hero=A class=knight hp=10 atk=2 def=2 gold=2",
          "REGISTER hero=A class=knight hp=10 atk=2 def=2 gold=2 floor=2 extra=1",
          "ACT hero=A action=attack", "ACT hero=A action=attack power=-1",
          "FILTER", "LEADERBOARD top=abc", "ROLLBACK hero=A", "REPORT", "BOGUS",
          "REGISTER hero=bad$id class=mage hp=2 atk=0 def=0 gold=0 floor=1",
          register("Recover", "knight", 50, 6, 5, 2, 1),
          act("Recover", "attack", 8), "FILTER min_score=0", "REPORT hero=Recover", "EXIT"])
    emit("18_err_domain_recovery", "error_handling", "Domain rejections followed by successful recovery.",
         ["REGISTER hero=Dom class=paladin hp=10 atk=1 def=1 gold=0 floor=1",
          register("Dom", "knight", 50, 8, 8, 4, 1),
          "REGISTER hero=Dom class=knight hp=9 atk=0 def=0 gold=0 floor=1",
          "ACT hero=Ghost action=attack power=2", "ROLLBACK hero=Dom steps=1",
          "ACT hero=Dom action=attack power=3",
          register("Doomed", "mage", 1, 0, 0, 0, 99),
          act("Doomed", "attack", 0), act("Doomed", "guard", 1),
          "FILTER status=ghost", "LEADERBOARD top=2 sort=mana",
          "ROLLBACK hero=Dom steps=0", "ROLLBACK hero=Dom steps=65",
          "FILTER min_score=999999999999", act("Dom", "guard", 3),
          "REPORT hero=Dom", "LEADERBOARD top=2 sort=score", "EXIT"])


def build_stress():
    """Construct deterministic scale and churn workloads."""
    commands = []
    ids = ["H%02d" % index for index in range(36)]
    classes = ("knight", "rogue", "mage")
    for hero in ids:
        commands.append(register(hero, classes[rng.randrange(3)], rng.randint(10, 500),
                                 rng.randint(0, 60), rng.randint(0, 60),
                                 rng.randint(0, 300), rng.randint(1, 30)))
    while len(commands) < 670:
        mode = rng.randrange(10)
        hero = ids[rng.randrange(len(ids))]
        if mode < 6:
            commands.append(act(hero, ("attack", "guard", "search", "rest")[rng.randrange(4)],
                                rng.randint(0, 99)))
        elif mode < 8:
            commands.append("ROLLBACK hero=%s steps=%d" % (hero, rng.randint(1, 3)))
        elif mode == 8:
            commands.append("FILTER min_score=%d" % rng.randint(0, 4000))
        else:
            commands.append("LEADERBOARD top=%d sort=%s"
                            % (rng.randint(1, 20), ("score", "gold", "hp")[rng.randrange(3)]))
        if len(commands) % 47 == 0:
            commands.append("REPORT hero=" + hero)
    commands.append("EXIT")
    emit("19_stress_scale", "stress", "A 600-plus-turn deterministic campaign.",
         commands)

    churn = []
    heroes = ["C%02d" % index for index in range(40)]
    for hero in heroes[:24]:
        churn.append(register(hero, classes[rng.randrange(3)], rng.randint(1, 250),
                              rng.randint(0, 40), rng.randint(0, 40),
                              rng.randint(0, 200), rng.randint(1, 20)))
    while len(churn) < 720:
        mode = rng.randrange(12)
        hero = heroes[rng.randrange(len(heroes))]
        if mode < 4:
            churn.append(act(hero, ("attack", "guard", "search", "rest")[rng.randrange(4)],
                             rng.randint(0, 70)))
        elif mode < 6:
            churn.append("ROLLBACK hero=%s steps=%d" % (hero, rng.randint(1, 4)))
        elif mode == 6 and len([x for x in churn if x.startswith("REGISTER")]) < 36:
            found = [item for item in heroes if "hero=" + item not in " ".join(churn)]
            if found:
                churn.append(register(found[0], classes[rng.randrange(3)], rng.randint(1, 300),
                                      rng.randint(0, 50), rng.randint(0, 50),
                                      rng.randint(0, 400), rng.randint(1, 40)))
        elif mode == 7:
            churn.append("FILTER status=%s" % ("active", "wounded", "fallen")[rng.randrange(3)])
        elif mode == 8:
            churn.append("LEADERBOARD top=%d sort=%s"
                         % (rng.randint(1, 12), ("score", "gold", "hp")[rng.randrange(3)]))
        elif mode == 9:
            churn.append("REPORT hero=" + hero)
        elif mode == 10:
            churn.append("ROLLBACK hero=%s steps=99" % hero)
        else:
            churn.append("ACT hero=%s action=attack power=-1" % hero)
    churn.append("FILTER min_score=0")
    churn.append("EXIT")
    emit("20_stress_adversarial_churn", "stress",
         "Seven-hundred interleaved mutation, replay and query operations.", churn)


def main():
    """Create all inputs and then the 20-case manifest."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    build_basic()
    build_edges()
    build_stress()
    manifest = {"schema_version": "2.0", "task_id": "p333_dungeon_hero",
                "default_timeout_ms": 2000, "float_tol": None, "cases": RECORDS}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases with seed %d" % (len(RECORDS), SEED))


if __name__ == "__main__":
    main()
