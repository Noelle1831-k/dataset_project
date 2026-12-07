#!/usr/bin/env python3
"""Deterministic case generator for p031_strategic_conqueror."""

import json
import os
import random

SEED = 2026
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

TERRAINS = ["PLAIN", "HILL", "FOREST", "MOUNTAIN", "FORT"]
UNITS = ["INFANTRY", "CAVALRY", "ARCHER"]
OWNERS = ["red", "blue", "green", "gold"]


def emit(name, tag, lines, desc):
    return {"id": name, "tag": tag, "lines": lines, "description": desc}


def world_block(prefix, owners):
    lines = []
    for i, owner in enumerate(owners):
        tid = "%s%d" % (prefix, i)
        terr = TERRAINS[i % len(TERRAINS)]
        troops = 20 + i * 15
        gold = 100 + i * 40
        lines.append("INIT %s %s %s %d %d" % (tid, owner, terr, troops, gold))
    return lines


def build_cases():
    rng = random.Random(SEED)
    cases = []

    basic = world_block("t", ["red", "blue"])
    basic += ["STATE t0", "QUERY red", "STATS", "QUIT"]
    cases.append(emit("01_smoke_basic", "smoke", basic, "Init, state, query and stats basics"))

    flow = world_block("f", ["red", "blue", "red"])
    flow += ["RECRUIT f0 10", "MOVE f0 f2 15", "ATTACK f0 f1 30 CAVALRY",
             "STATE f1", "QUERY red", "UNDO", "UNDO", "STATE f1", "QUIT"]
    cases.append(emit("02_smoke_workflow", "smoke", flow, "Training, transfer, battle and double undo"))


    c = world_block("r", ["red", "blue"])
    c += ["RECRUIT r0 40", "RECRUIT r0 100", "RECRUIT r0 5", "STATE r0",
          "QUERY red", "QUIT"]
    cases.append(emit("03_func_recruit_limits", "functional", c, "Recruit until gold runs out"))

    c = world_block("m", ["red", "red", "blue"])
    c += ["MOVE m0 m1 10", "MOVE m0 m2 5", "MOVE m0 m1 20", "MOVE m0 m1 999",
          "STATE m0", "STATE m1", "QUIT"]
    cases.append(emit("04_func_move_cost", "functional", c, "Move gold cost differs per terrain"))

    c = ["INIT w0 red PLAIN 30 200", "INIT w1 blue PLAIN 20 150",
         "RECRUIT w0 30", "ATTACK w0 w1 50 CAVALRY", "STATE w1", "QUERY red",
         "QUIT"]
    cases.append(emit("05_func_attack_win", "functional", c, "Cavalry conquest transfers owner and plunder"))

    c = ["INIT w0 red PLAIN 60 300", "INIT w1 blue FORT 40 400",
         "ATTACK w0 w1 50 INFANTRY", "STATE w0", "STATE w1", "QUIT"]
    cases.append(emit("06_func_attack_loss", "functional", c, "Fort defence repels infantry"))

    c = world_block("u", ["red", "blue", "green"])
    c += ["MOVE u0 u1 999", "RECRUIT u2 3", "ATTACK u0 u1 10 ARCHER",
          "UNDO", "UNDO", "UNDO", "STATE u2", "UNDO", "QUIT"]
    cases.append(emit("07_func_undo_chain", "functional", c, "Undo unwinds failed and successful mutations"))

    c = world_block("q", ["red", "blue", "red", "blue"])
    c += ["RECRUIT q0 25", "MOVE q0 q2 10", "QUERY red", "QUERY blue",
          "QUERY green", "QUIT"]
    cases.append(emit("08_func_query_aggregate", "functional", c, "Owner query aggregates count, troops and gold"))

    c = ["INIT a1 red PLAIN 40 100", "INIT a2 blue HILL 20 100",
         "INIT a3 green FOREST 10 100", "INIT a4 gold MOUNTAIN 5 100",
         "INIT a5 red FORT 2 100", "STATS", "QUIT"]
    cases.append(emit("09_func_ranking_ties", "functional", c, "Top three ordering with deterministic tie break"))

    c = ["INIT x0 red PLAIN 100 500", "INIT x1 blue HILL 50 300",
         "ATTACK x0 x1 60 CAVALRY", "RECRUIT x1 20", "MOVE x1 x0 999",
         "RECRUIT x0 5", "STATE x0", "STATE x1", "STATS", "QUIT"]
    cases.append(emit("10_func_cross_state", "functional", c, "Conquest then economy on the captured territory"))

    c = []
    cases.append(emit("11_edge_empty", "boundary", c, "Empty stdin exits cleanly"))

    c = ["INIT e0 red PLAIN 10 20", "INIT e1 blue PLAIN 10 20",
         "RECRUIT e0 10", "RECRUIT e0 11", "MOVE e0 e1 10", "MOVE e0 e1 11",
         "ATTACK e0 e1 10 INFANTRY", "ATTACK e0 e1 11 INFANTRY",
         "QUIT"]
    cases.append(emit("12_edge_thresholds", "boundary", c, "Exact equality boundaries for cost and combat"))

    c = ["INIT z0 red PLAIN 0 0", "INIT z1 blue HILL 0 0",
         "RECRUIT z0 0", "MOVE z0 z1 0", "ATTACK z0 z1 0 INFANTRY",
         "RECRUIT z0 -5", "INIT z2 red PLAIN -3 4", "STATE z0", "QUERY red",
         "STATS", "QUIT"]
    cases.append(emit("13_edge_zero_neg_extremes", "boundary", c, "Zero and negative numerics rejected"))

    c = ["INIT s0 red PLAIN 7 0", "INIT s1 blue PLAIN 7 0", "STATE s0",
         "STATS", "TOP s0", "QUERY red", "QUIT"]
    cases.append(emit("14_edge_single_and_ties", "boundary", c, "Single-territory world and equal-power ties"))

    c = ["ATTACK nope nope2 5 INFANTRY", "RECRUIT nope 5", "STATE nope",
         "QUERY nope", "INIT ok red PLAIN 10 50", "STATE ok", "QUIT"]
    cases.append(emit("15_cf_early_exits", "control_flow", c, "Guard clauses exit before state changes"))

    c = ["INIT c0 red PLAIN 200 900", "INIT c1 blue FORT 100 500",
         "INIT c2 green HILL 50 400", "INIT bad blue SWAMP 5 5",
         "INIT c0 red PLAIN 1 1", "RECRUIT c1 9999", "MOVE c2 c0 60",
         "ATTACK c1 c0 80 CAVALRY", "ATTACK c1 c0 40 ARCHER",
         "UNDO", "UNDO", "STATS", "QUIT"]
    cases.append(emit("16_cf_loop_continue_break", "control_flow", c, "Mixed guard branches with continue-style skips"))

    c = ["INIT", "INIT t0 red PLAIN abc 10", "INIT t1 red SWAMP 5 5",
         "INIT t0 blue HILL 5 5", "RECRUIT t0", "MOVE t0", "ATTACK t0 t1 3",
         "BOGUS arg", "STATE t1", "QUIT"]
    cases.append(emit("17_err_syntax_args", "error_handling", c, "Syntax, arity and type errors"))

    c = ["INIT d0 red PLAIN 40 100", "INIT d1 blue FOREST 30 100",
         "RECRUIT d0 10", "ATTACK d0 d1 999 INFANTRY", "MOVE d0 d1 500",
         "ATTACK d0 d1 5 WIZARD", "RECRUIT d0 9999", "STATE d0", "ATTACK d0 d1 26 CAVALRY",
         "STATE d1", "QUIT"]
    cases.append(emit("18_err_domain_recovery", "error_handling", c, "Domain errors followed by valid recovery"))

    stress = ["INIT", "INIT big0 red PLAIN 500 4000", "INIT big1 blue HILL 400 3000"]
    for i in range(2, 40):
        owner = OWNERS[i % 4]
        stress.append("INIT big%d %s %s %d %d" % (i, owner, TERRAINS[i % 5], 10 + i, 50 + i * 3))
    for i in range(400):
        tid = "big%d" % (i % 40)
        pick = i % 6
        if pick == 0:
            stress.append("RECRUIT %s %d" % (tid, 1 + i % 7))
        elif pick == 1:
            stress.append("MOVE %s big%d %d" % (tid, (i + 1) % 40, 1 + i % 5))
        elif pick == 2:
            stress.append("STATE %s" % tid)
        elif pick == 3:
            stress.append("QUERY %s" % OWNERS[i % 4])
        elif pick == 4:
            stress.append("ATTACK %s big%d %d %s" % (tid, (i + 2) % 40, 1 + i % 9, UNITS[i % 3]))
        else:
            stress.append("STATS")
    stress += ["UNDO", "UNDO", "STATS", "QUIT"]
    cases.append(emit("19_stress_scale", "stress", stress, "Seven hundred commands across forty territories"))

    churn = ["INIT", "INIT k0 red PLAIN 100 900", "INIT k1 blue FORT 80 700"]
    for i in range(500):
        tid = "k%d" % (i % 6)
        pick = i % 7
        if pick == 0:
            churn.append("INIT %s %s %s %d %d" % (tid, OWNERS[i % 4], TERRAINS[(i // 2) % 5], 5 + i % 20, 40 + i % 60))
        elif pick == 1:
            churn.append("RECRUIT k%d %d" % (i % 6, 1 + i % 4))
        elif pick == 2:
            churn.append("ATTACK k%d k%d %d %s" % (i % 6, (i + 1) % 6, 2 + i % 12, UNITS[i % 3]))
        elif pick == 3:
            churn.append("UNDO")
        elif pick == 4:
            churn.append("STATE k%d" % (i % 6))
        elif pick == 5:
            churn.append("QUERY %s" % OWNERS[i % 4])
        else:
            churn.append("STATS")
    churn += ["STATS", "QUIT"]
    cases.append(emit("20_stress_adversarial_churn", "stress", churn, "Interleaved churn with constant undo"))

    extra = ["INIT", "INIT p0 red PLAIN 3 6", "MOVE p0 p0 1", "ATTACK p0 p0 1 INFANTRY",
             "RECRUIT p0 1", "STATE p0", "QUIT"]
    cases.append(emit("21_func_self_target", "functional", extra, "Self-target guards for move and attack"))

    extra = ["INIT", "INIT q0 red PLAIN 10 10", "ATTACK q0 q0 1 INFANTRY",
             "UNDO", "UNDO", "UNDO", "QUIT"]
    cases.append(emit("22_err_undo_empty", "error_handling", extra, "Undo stack drained to empty"))

    extra = ["INIT", "INIT", "INIT r0 red PLAIN 1 2", "UNDO", "UNDO", "STATS", "QUIT"]
    cases.append(emit("23_func_reset_undo", "functional", extra, "Empty INIT reset is undoable"))

    extra = []
    for i in range(120):
        extra.append("INIT cap%d red PLAIN 1 10" % i)
    extra.append("QUIT")
    cases.append(emit("24_edge_capacity", "boundary", extra, "Territory capacity boundary sweep"))

    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p031_strategic_conqueror",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        text = "\n".join(case["lines"])
        if text:
            text += "\n"
        in_path = os.path.join(CASES, case["id"] + ".in")
        with open(in_path, "w", encoding="utf-8") as fh:
            fh.write(text)
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
