"""Deterministic generator for the Model-B town simulation corpus."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
TYPES = ["shop", "tavern", "tower", "park", "shrine"]
rng = random.Random(7777)
manifest = []


def add_case(name, tag, description, lines):
    """Write one input file and register its manifest entry."""
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    manifest.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def building_ids(count, prefix="b"):
    return [prefix + str(index).zfill(3) for index in range(count)]


def seed_town(gold=1200, mana=900, wood=800, pop=20, happy=5000):
    return ["INIT gold=%d mana=%d wood=%d pop=%d happy=%d" % (gold, mana, wood, pop, happy)]


def main():
    os.makedirs(CASES, exist_ok=True)
    add_case("01_smoke_basic", "smoke", "Initialize and inspect an empty town.", [
        "INIT", "REPORT mode=summary", "REPORT mode=stats", "EXIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Build, step, report, and undo one action.", [
        "INIT gold=1500 mana=1000 wood=900",
        "BUILD id=market type=shop x=2 y=3",
        "UPGRADE id=market",
        "STEP n=3",
        "REPORT mode=summary",
        "UNDO n=1",
        "REPORT mode=list sort=id order=asc",
        "EXIT",
    ])
    add_case("03_func_build_types", "functional", "Construct all five archetypes.", [
        "INIT gold=5000 mana=5000 wood=5000",
        "BUILD id=shop1 type=shop x=1 y=1 tier=2",
        "BUILD id=tavern1 type=tavern x=2 y=2 tier=1",
        "BUILD id=tower1 type=tower x=3 y=3 tier=3",
        "BUILD id=park1 type=park x=4 y=4 tier=1",
        "BUILD id=shrine1 type=shrine x=5 y=5 tier=2",
        "REPORT mode=list sort=id order=asc limit=20",
        "EXIT",
    ])
    add_case("04_func_upgrade_limits", "functional", "Upgrade twice and reject a fourth tier.", [
        "INIT gold=4000 mana=3000 wood=3000",
        "BUILD id=tower type=tower x=0 y=0",
        "UPGRADE id=tower", "UPGRADE id=tower", "UPGRADE id=tower",
        "REPORT mode=inspect id=tower",
        "REPORT mode=summary",
        "EXIT",
    ])
    add_case("05_func_demolish_refund", "functional", "Refund twenty-five percent of invested stock.", [
        "INIT gold=3000 mana=2000 wood=2000",
        "BUILD id=shop type=shop x=6 y=7 tier=2",
        "UPGRADE id=shop",
        "DEMOLISH id=shop",
        "REPORT mode=summary",
        "REPORT mode=stats",
        "EXIT",
    ])
    add_case("06_func_step_production", "functional", "Five ticks of production, upkeep, and growth.", [
        "INIT gold=1000 mana=900 wood=700 pop=24 happy=4800",
        "BUILD id=shop type=shop x=1 y=0 tier=1",
        "BUILD id=park type=park x=2 y=0 tier=2",
        "BUILD id=tower type=tower x=3 y=0 tier=1",
        "STEP n=5",
        "REPORT mode=summary",
        "REPORT mode=stats",
        "EXIT",
    ])
    add_case("07_func_filter_sort", "functional", "Composite filters, sort keys, and limits.", [
        "INIT gold=5000 mana=4000 wood=4000",
        "BUILD id=a_shop type=shop x=0 y=0 tier=3",
        "BUILD id=b_shop type=shop x=1 y=0 tier=1",
        "BUILD id=c_park type=park x=2 y=0 tier=2",
        "BUILD id=d_tower type=tower x=3 y=0 tier=1",
        "REPORT mode=list type=shop sort=tier order=asc",
        "REPORT mode=list type=all sort=value order=desc limit=3",
        "REPORT mode=list tier=2 sort=id order=desc",
        "EXIT",
    ])
    add_case("08_func_stats_metrics", "functional", "Even and odd median branches plus inspection.", [
        "INIT gold=5000 mana=4000 wood=4000",
        "BUILD id=s1 type=shop x=10 y=10 tier=1",
        "BUILD id=s2 type=shop x=11 y=10 tier=2",
        "BUILD id=s3 type=park x=12 y=10 tier=3",
        "BUILD id=s4 type=tavern x=13 y=10 tier=1",
        "REPORT mode=stats",
        "REPORT mode=inspect id=s3",
        "DEMOLISH id=s1",
        "REPORT mode=stats",
        "EXIT",
    ])
    add_case("09_func_leaderboard_ties", "functional", "Top-K order with value and tier tie-breaks.", [
        "INIT gold=6000 mana=5000 wood=5000",
        "BUILD id=tie_a type=shop x=4 y=4 tier=2",
        "BUILD id=tie_b type=shop x=4 y=6 tier=2",
        "BUILD id=tie_c type=park x=4 y=8 tier=3",
        "BUILD id=tie_d type=tower x=9 y=9 tier=1",
        "REPORT mode=leaderboard limit=3",
        "REPORT mode=leaderboard limit=10",
        "EXIT",
    ])
    add_case("10_func_undo_chain", "functional", "Nested snapshots restore across command types.", [
        "INIT gold=3000 mana=2000 wood=2000",
        "BUILD id=x type=tavern x=7 y=7",
        "UPGRADE id=x",
        "STEP n=2",
        "DEMOLISH id=x",
        "REPORT mode=summary",
        "UNDO n=3",
        "REPORT mode=summary",
        "UNDO n=1",
        "REPORT mode=list sort=id order=asc",
        "EXIT",
    ])
    add_case("11_edge_empty", "boundary", "All report modes over an empty registry.", [
        "INIT gold=0 mana=0 wood=0 pop=0 happy=0",
        "REPORT mode=list",
        "REPORT mode=leaderboard limit=4",
        "REPORT mode=stats",
        "REPORT mode=summary",
        "EXIT",
    ])
    add_case("12_edge_thresholds", "boundary", "Exact costs and inclusive bounds.", [
        "INIT gold=180 mana=80 wood=60 pop=20 happy=9995",
        "BUILD id=exact type=shop x=19 y=19 tier=1",
        "BUILD id=too_x type=shop x=20 y=0",
        "BUILD id=too_y type=shop x=0 y=20",
        "BUILD id=t0 type=shop x=2 y=2 tier=0",
        "BUILD id=t4 type=shop x=3 y=3 tier=4",
        "STEP n=1",
        "REPORT mode=list limit=0",
        "REPORT mode=summary",
        "EXIT",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "Zero stock, negative values, and clamped joy.", [
        "INIT gold=0 mana=0 wood=0 pop=0 happy=0",
        "BUILD id=empty type=park x=0 y=0",
        "INIT gold=-1 mana=50 wood=50",
        "INIT gold=0 mana=-1 wood=50",
        "INIT gold=0 mana=0 wood=-1 happy=-1",
        "INIT gold=0 mana=0 wood=0 pop=-5",
        "INIT gold=0 mana=0 wood=0 pop=0 happy=0",
        "BUILD id=park type=park x=0 y=0",
        "STEP n=1",
        "REPORT mode=summary",
        "EXIT",
    ])
    add_case("14_edge_single_and_ties", "boundary", "Single-row reports and complete ties.", [
        "INIT gold=3000 mana=2000 wood=2000",
        "BUILD id=solo type=shrine x=8 y=8 tier=1",
        "REPORT mode=stats",
        "REPORT mode=leaderboard limit=1",
        "BUILD id=twin_a type=park x=0 y=0 tier=1",
        "BUILD id=twin_b type=park x=0 y=2 tier=1",
        "BUILD id=twin_c type=park x=0 y=4 tier=1",
        "REPORT mode=leaderboard limit=3",
        "REPORT mode=stats",
        "EXIT",
    ])
    add_case("15_edge_occupancy_bounds", "boundary", "Duplicate ids, occupied cells, and corners.", [
        "INIT gold=4000 mana=3000 wood=3000",
        "BUILD id=corner type=shop x=0 y=0",
        "BUILD id=corner type=tavern x=1 y=1",
        "BUILD id=other type=tavern x=0 y=0",
        "BUILD id=far type=park x=19 y=19",
        "BUILD id=bounds type=tower x=19 y=20",
        "REPORT mode=list sort=id order=asc",
        "EXIT",
    ])
    add_case("16_cf_early_exits", "control_flow", "EXIT short-circuits remaining input.", [
        "", "INIT", "   ", "BUILD id=early type=shop x=1 y=2",
        "REPORT mode=summary", "EXIT", "BUILD id=late type=shop x=3 y=4",
        "REPORT mode=stats",
    ])
    add_case("17_cf_loop_continue_break", "control_flow", "Errors continue the loop; QUIT breaks it.", [
        "INIT",
        "REPORT mode=list type=shop",
        "BUILD id=a type=shop x=0 y=0",
        "BUILD id=a type=shop x=1 y=1",
        "REPORT mode=list type=tower",
        "REPORT mode=list type=shop sort=tier order=asc limit=1",
        "STEP n=2",
        "QUIT",
        "REPORT mode=summary",
    ])
    add_case("18_err_syntax_args", "error_handling", "Malformed tokens, duplicates, and unknown surface.", [
        "INIT",
        "BUILD id",
        "BUILD id=a id=b",
        "BUILD id=a type=shop x=0 y=0 extra=1",
        "WIBBLE id=a",
        "STEP n=two",
        "REPORT mode=unknown",
        "REPORT id=a",
        "UPGRADE",
        "EXIT",
    ])
    add_case("19_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.", [
        "INIT gold=1000 mana=1000 wood=1000",
        "BUILD id=rich type=tower x=4 y=4",
        "BUILD id=ok type=shop x=5 y=5",
        "UPGRADE id=missing",
        "UPGRADE id=ok",
        "DEMOLISH id=missing",
        "UNDO n=20",
        "DEMOLISH id=ok",
        "REPORT mode=list sort=id order=asc",
        "EXIT",
    ])
    scale = seed_town(1000000, 1000000, 1000000, 120, 6000)
    ids = building_ids(160)
    for index, identifier in enumerate(ids):
        scale.append("BUILD id=%s type=%s x=%d y=%d tier=%d"
                     % (identifier, TYPES[index % 5], index % 20, index // 20,
                        rng.randint(1, 3)))
    for index in range(120):
        scale.append("UPGRADE id=" + ids[index])
    for _ in range(80):
        scale.append("STEP n=%d" % rng.randint(1, 3))
    for index in range(100):
        mode = ["summary", "stats", "list", "leaderboard"][index % 4]
        if mode == "list":
            scale.append("REPORT mode=list type=%s sort=value order=desc limit=7"
                         % TYPES[index % 5])
        elif mode == "leaderboard":
            scale.append("REPORT mode=leaderboard limit=%d" % (index % 8 + 1))
        else:
            scale.append("REPORT mode=" + mode)
    for _ in range(60):
        scale.append("UNDO n=%d" % rng.randint(1, 3))
    for index in range(79):
        if index % 3 == 0:
            scale.append("REPORT mode=inspect id=missing%02d" % index)
        elif index % 3 == 1:
            scale.append("BUILD id=s%03d type=shop x=0 y=0" % index)
        else:
            scale.append("REPORT mode=list type=tavern tier=%d" % (index % 4))
    assert len(scale) == 600
    scale.append("EXIT")
    add_case("20_stress_scale", "stress", "Six hundred deterministic mixed-policy commands.", scale)

    churn = seed_town(900000, 900000, 900000, 200, 5000)
    for cycle in range(80):
        identifier = "c" + str(cycle).zfill(3)
        kind = TYPES[(cycle * 3) % 5]
        churn.extend([
            "BUILD id=%s type=%s x=%d y=%d" % (identifier, kind, cycle % 20, cycle // 20),
            "UPGRADE id=" + identifier,
            "STEP n=1",
            "REPORT mode=inspect id=" + identifier,
            "DEMOLISH id=" + identifier,
            "UNDO n=1",
        ])
    for index in range(100):
        churn.append("REPORT mode=%s" % ["summary", "stats", "leaderboard"][index % 3])
    for _ in range(20):
        churn.append("UNDO n=%d" % rng.randint(1, 5))
    assert 500 <= len(churn) <= 800
    churn.append("EXIT")
    add_case("21_stress_adversarial_churn", "stress", "Interleaved create/upgrade/tick/remove/undo cycles.", churn)

    payload = {
        "schema_version": "2.0",
        "task_id": "p030_fantasy_town_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(payload, handle, indent=2, ensure_ascii=True)
        handle.write("\n")
    print("generated %d cases" % len(manifest))


if __name__ == "__main__":
    main()
