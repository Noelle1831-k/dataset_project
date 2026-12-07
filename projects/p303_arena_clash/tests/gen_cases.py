"""Deterministic generator for the Arena Clash semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CASES = []


def emit(cid, tag, desc, cmds):
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })
    text = "\n".join(cmds)
    if text and not text.endswith("\n"):
        text += "\n"
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)


def roster(base, count, hp, atk, armor, speed):
    cmds = []
    for step in range(count):
        fid = base + step
        team = "RED" if step % 2 == 0 else "BLUE"
        cmds.append("ADD %d %s %d %d %d %d" % (fid, team, hp + step, atk, armor, speed))
    return cmds


def gen_stress_scale():
    rng = random.Random(2026)
    cmds = ["INIT TDM 10000"]
    cmds.extend(roster(1, 40, 60, 10, 3, 5))
    for step in range(560):
        roll = rng.randint(0, 99)
        who = rng.randint(1, 40)
        if roll < 34:
            cmds.append("ACT %d STRIKE %d" % (who, rng.randint(1, 40)))
        elif roll < 50:
            cmds.append("ACT %d GUARD" % who)
        elif roll < 60:
            cmds.append("ACT %d MOVE %d" % (who, rng.randint(1, 4)))
        elif roll < 74:
            cmds.append("TICK %d" % rng.randint(1, 3))
        elif roll < 83:
            cmds.append("QUERY %s %s" % (rng.choice(["ALL", "RED", "BLUE"]),
                                         rng.choice(["ANY", "1", "2", "3", "4"])))
        elif roll < 90:
            cmds.append("RANK %d" % rng.randint(1, 20))
        elif roll < 95:
            cmds.append("STATS")
        elif roll < 98:
            cmds.append("UNDO")
        else:
            cmds.append("STATE")
    cmds.append("STATS")
    cmds.append("QUIT")
    return cmds


def gen_churn():
    rng = random.Random(2027)
    cmds = ["INIT CTF 5000"]
    cmds.extend(roster(1, 6, 80, 15, 2, 12))
    fresh = 7
    for step in range(320):
        roll = rng.randint(0, 99)
        who = rng.randint(1, fresh - 1) if fresh > 1 else 1
        if roll < 12 and fresh <= 30:
            cmds.append("ADD %d %s %d %d %d %d" % (fresh, rng.choice(["RED", "BLUE"]),
                                                   rng.randint(40, 120), rng.randint(5, 40),
                                                   rng.randint(0, 8), rng.randint(2, 40)))
            fresh += 1
        elif roll < 40:
            cmds.append("ACT %d STRIKE %d" % (who, rng.randint(1, fresh - 1)))
        elif roll < 52:
            cmds.append("ACT %d GUARD" % who)
        elif roll < 62:
            cmds.append("ACT %d MOVE %d" % (who, rng.randint(1, 4)))
        elif roll < 76:
            cmds.append("TICK %d" % rng.randint(1, 2))
        elif roll < 86:
            cmds.append("UNDO")
        elif roll < 94:
            cmds.append("QUERY %s ANY" % rng.choice(["ALL", "RED", "BLUE"]))
        else:
            cmds.append("RANK %d" % rng.randint(1, 12))
    cmds.append("STATS")
    cmds.append("STATE")
    cmds.append("QUIT")
    return cmds


BASIC = [
    "INIT TDM 30",
    "ADD 10 RED 120 25 5 20",
    "ADD 20 BLUE 90 30 5 10",
    "STATS",
    "ACT 10 STRIKE 20",
    "TICK",
    "QUERY ALL ANY",
    "RANK 5",
    "STATE",
    "QUIT",
]

WORKFLOW = [
    "INIT CTF 40",
    "ADD 3 RED 140 22 8 16",
    "ADD 4 BLUE 140 22 8 16",
    "ACT 3 MOVE 4",
    "TICK 2",
    "ACT 4 MOVE 4",
    "TICK 2",
    "ACT 3 GUARD",
    "ACT 4 STRIKE 3",
    "QUERY ALL 4",
    "RANK 3",
    "STATS",
    "UNDO",
    "STATS",
    "STATE",
    "QUIT",
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)

    emit("01_smoke_basic", "smoke", "init, add, strike, tick, rank and state", BASIC)

    emit("02_smoke_workflow", "smoke", "capture-the-flag workflow with undo", WORKFLOW)

    emit("03_func_init_add", "functional", "roster building and duplicate rejection", [
        "INIT TDM 200",
        "ADD 7 RED 100 20 4 10",
        "ADD 8 BLUE 110 21 5 11",
        "ADD 7 RED 100 20 4 10",
        "ADD 9 RED 90 20 4 12",
        "QUERY ALL ANY",
        "QUERY RED ANY",
        "STATE",
        "QUIT",
    ])

    emit("04_func_strike_damage", "functional", "armor mitigation, speed bonus and elims", [
        "INIT TDM 100",
        "ADD 1 RED 100 40 10 20",
        "ADD 2 BLUE 60 30 5 12",
        "ACT 1 STRIKE 2",
        "ACT 1 STRIKE 2",
        "ACT 1 STRIKE 2",
        "STATS",
        "QUERY ALL ANY",
        "RANK 4",
        "QUIT",
    ])

    emit("05_func_guard_halving", "functional", "guard halves damage, expires on tick", [
        "INIT TDM 100",
        "ADD 1 RED 100 50 0 1",
        "ADD 2 BLUE 100 50 0 1",
        "ACT 2 GUARD",
        "ACT 2 GUARD",
        "ACT 1 STRIKE 2",
        "ACT 2 GUARD",
        "TICK",
        "ACT 1 STRIKE 2",
        "QUERY BLUE ANY",
        "STATS",
        "QUIT",
    ])

    emit("06_func_move_capture", "functional", "zone moves and CTF capture scoring", [
        "INIT CTF 20",
        "ADD 11 RED 100 10 0 30",
        "ADD 12 BLUE 100 10 0 30",
        "ACT 11 MOVE 4",
        "TICK 2",
        "ACT 12 MOVE 4",
        "TICK 2",
        "ACT 11 MOVE 2",
        "TICK",
        "STATE",
        "STATS",
        "RANK 2",
        "QUIT",
    ])

    emit("07_func_regen_budget", "functional", "third-tick regeneration and budget guard", [
        "INIT CTF 5",
        "ADD 1 RED 90 20 5 8",
        "ADD 2 BLUE 50 20 5 8",
        "ACT 2 STRIKE 1",
        "TICK 4",
        "QUERY RED ANY",
        "TICK 2",
        "STATS",
        "QUIT",
    ])

    emit("08_func_rank_ties", "functional", "multi-key ties broken by elims then id", [
        "INIT TDM 100",
        "ADD 30 RED 100 10 0 10",
        "ADD 20 BLUE 100 10 0 10",
        "ADD 10 RED 100 10 0 10",
        "ACT 30 GUARD",
        "ACT 20 GUARD",
        "ACT 10 GUARD",
        "RANK 3",
        "ACT 10 STRIKE 20",
        "ACT 10 STRIKE 20",
        "RANK 3",
        "QUIT",
    ])

    emit("09_func_undo_chain", "functional", "chained undo and failed-command immunity", [
        "INIT TDM 100",
        "ADD 1 RED 100 30 0 10",
        "ADD 2 BLUE 100 30 0 10",
        "ACT 1 STRIKE 2",
        "ACT 1 STRIKE 2",
        "ACT 1 STRIKE 99",
        "UNDO",
        "QUERY BLUE ANY",
        "UNDO",
        "QUERY BLUE ANY",
        "UNDO",
        "UNDO",
        "STATE",
        "QUIT",
    ])

    emit("10_func_query_filters", "functional", "team and zone predicate filtering", [
        "INIT CTF 100",
        "ADD 1 RED 100 10 0 10",
        "ADD 2 RED 100 10 0 10",
        "ADD 3 BLUE 100 10 0 10",
        "ADD 4 BLUE 100 10 0 10",
        "ACT 1 MOVE 2",
        "ACT 2 MOVE 3",
        "ACT 3 MOVE 4",
        "QUERY RED ANY",
        "QUERY BLUE 4",
        "QUERY ALL 1",
        "QUERY ALL 3",
        "QUIT",
    ])

    emit("11_edge_empty", "boundary", "empty and whitespace-only stdin survives", [
        "",
        "   ",
        "\t",
        "",
        "QUIT",
        "",
    ])

    emit("12_edge_thresholds", "boundary", "min damage clamp, hp 1 kill, budget edge", [
        "INIT TDM 2",
        "ADD 1 RED 1 0 0 1",
        "ADD 2 BLUE 5 0 999 1",
        "ADD 3 BLUE 5 10 0 1",
        "ACT 1 STRIKE 2",
        "ACT 1 GUARD",
        "ACT 3 STRIKE 1",
        "TICK",
        "TICK 2",
        "STATE",
        "QUERY ALL ANY",
        "RANK 3",
        "QUIT",
    ])

    emit("13_edge_zero_neg_extremes", "boundary", "signed tokens, zero bounds and upper limits", [
        "INIT TDM 100",
        "ADD +7 RED 9999 0 0 1",
        "ADD -3 BLUE 100 10 0 10",
        "ADD 0 RED 10 10 0 10",
        "ADD 8 BLUE 0 10 0 10",
        "ADD 9 RED 10 1000 0 10",
        "ACT +7 STRIKE 8",
        "ACT 9 MOVE 9",
        "ACT 9 MOVE 0",
        "ADD 10 RED 10 10 10 10",
        "STATE",
        "STATS",
        "QUIT",
    ])

    emit("14_edge_single_and_ties", "boundary", "one fighter plus duplicate id pressure", [
        "INIT TDM 10",
        "ADD 5 RED 50 10 0 4",
        "ACT 5 STRIKE 5",
        "RANK 64",
        "QUERY ALL ANY",
        "ADD 5 BLUE 50 10 0 4",
        "STATS",
        "STATE",
        "QUIT",
    ])

    emit("15_cf_early_exits", "control_flow", "guard clauses on dead and missing ids", [
        "INIT TDM 100",
        "ADD 1 RED 30 20 0 10",
        "ADD 2 BLUE 30 20 0 10",
        "ACT 1 STRIKE 2",
        "ACT 1 STRIKE 2",
        "ACT 2 STRIKE 1",
        "ACT 2 GUARD",
        "ACT 1 GUARD",
        "ACT 77 STRIKE 1",
        "QUERY ALL ANY",
        "RANK 2",
        "QUIT",
        "STATS",
    ])

    emit("16_cf_loop_continue_break", "control_flow", "long tick drains and guard reset loops", [
        "INIT CTF 400",
        "ADD 1 RED 200 10 2 30",
        "ADD 2 BLUE 200 10 2 30",
        "ADD 3 BLUE 200 10 2 30",
        "ACT 1 GUARD",
        "ACT 3 GUARD",
        "ACT 1 MOVE 4",
        "TICK 30",
        "ACT 1 GUARD",
        "TICK 12",
        "ACT 2 MOVE 4",
        "TICK 9",
        "QUERY BLUE ANY",
        "STATS",
        "STATE",
        "QUIT",
    ])

    emit("17_err_syntax_args", "error_handling", "argument counts, unknown commands, bad tokens", [
        "init tdm 20",
        "ADD 1",
        "ADD 1 RED 100 20 5 10 EXTRA",
        "add 2 blue 100 20 5 10",
        "BOGUS COMMAND",
        "TICK 0",
        "TICK 1001",
        "QUERY",
        "RANK",
        "UNDO NOW",
        "STATE",
        "STATS",
        "QUIT",
    ])

    emit("18_err_domain_recovery", "error_handling", "domain errors then successful recovery", [
        "INIT NOPE 10",
        "INIT tdm 50",
        "ADD 1 PURPLE 100 10 0 10",
        "ADD 2 BLUE 100 10 0 10",
        "ACT 1 STRIKE 2",
        "ADD 3 RED 100 10 0 10",
        "ACT 3 STRIKE 2",
        "ACT 3 STRIKE 1",
        "ACT 3 MOVE 5",
        "QUERY ALL ANY",
        "UNDO",
        "QUERY BLUE ANY",
        "STATS",
        "QUIT",
    ])

    emit("19_stress_scale", "stress", "560 mixed commands over a 40-fighter roster",
         gen_stress_scale())

    emit("20_stress_adversarial_churn", "stress", "interleaved add/strike/undo/tick churn",
         gen_churn())

    capacity = ["INIT TDM 100"]
    for fid in range(1, 65):
        capacity.append("ADD %d %s %d %d %d %d" % (fid, "RED" if fid % 2 else "BLUE",
                                                   40 + fid, 5, 1, fid % 7 + 1))
    capacity.extend([
        "ADD 65 RED 50 10 0 5",
        "STATE",
        "UNDO",
        "ADD 65 RED 50 10 0 5",
        "QUERY RED ANY",
        "RANK 5",
        "STATS",
        "QUIT",
    ])
    emit("21_boundary_capacity", "boundary", "64 fighter capacity then undo re-entry", capacity)

    emit("22_func_stats_winner", "functional", "winner flips from DRAW to RED", [
        "INIT TDM 100",
        "ADD 1 RED 100 40 0 20",
        "ADD 2 BLUE 100 40 0 20",
        "ACT 1 STRIKE 2",
        "ACT 2 STRIKE 1",
        "STATS",
        "ACT 1 STRIKE 2",
        "ACT 1 STRIKE 2",
        "STATS",
        "QUERY ALL ANY",
        "RANK 2",
        "QUIT",
    ])

    manifest = {
        "schema_version": "2.0",
        "task_id": "p303_arena_clash",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")


if __name__ == "__main__":
    main()
