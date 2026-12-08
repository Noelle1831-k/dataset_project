#!/usr/bin/env python3
"""Generate deterministic Model-B CLI cases and their manifest."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
CASE_ROWS = []


def emit(case_id, tag, lines, description):
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


BASE = [
    "REGISTER ember dragon 120 80 40",
    "REPORT",
    "LEADERBOARD 3",
    "FILTER dragon total ge 200",
    "EXIT",
]
emit("01_smoke_basic", "smoke", BASE, "Register, report, leaderboard, filter, exit")

emit("02_smoke_workflow", "smoke", [
    "REGISTER luna unicorn 300 200 100",
    "REGISTER ember dragon 250 180 70",
    "TRAIN luna power 50",
    "FILTER all total ge 600",
    "ROLLBACK 1",
    "REPORT",
    "REMOVE ember",
    "LEADERBOARD 2",
    "QUIT",
], "Training, rollback, removal, and quit workflow")

emit("03_func_register_train", "functional", [
    "REGISTER a dragon 10 20 30",
    "REGISTER b unicorn 9000 0 0",
    "REGISTER c phoenix 1 2 3",
    "TRAIN a bond 15",
    "TRAIN b power 1000",
    "TRAIN b power 1000",
    "TRAIN c speed 5",
    "TRAIN a power 0",
    "REPORT",
], "All species, training branches, clamping, and milestones")

emit("04_func_filter_ops", "functional", [
    "REGISTER ae dragon 100 200 300",
    "REGISTER be unicorn 250 150 50",
    "REGISTER ce phoenix 0 0 600",
    "FILTER all total eq 600",
    "FILTER all power ge 250",
    "FILTER all speed le 150",
    "FILTER all bond gt 500",
    "FILTER all total lt 600",
    "FILTER unicorn total ge 0",
], "Every filter comparison and species selection")

emit("05_func_sort_ties", "functional", [
    "REGISTER zeta dragon 100 100 100",
    "REGISTER alpha unicorn 150 100 50",
    "REGISTER mike phoenix 200 50 50",
    "REGISTER beta dragon 300 0 0",
    "FILTER all total ge 300",
    "LEADERBOARD 4",
    "REPORT",
], "Total descending with ascending id tie-breaks")

emit("06_func_leaderboard", "functional", [
    "REGISTER a dragon 100 100 100",
    "REGISTER b dragon 101 100 99",
    "REGISTER c dragon 102 100 98",
    "REGISTER d dragon 103 100 97",
    "LEADERBOARD 1",
    "LEADERBOARD 2",
    "LEADERBOARD 4",
    "LEADERBOARD 9",
    "FILTER dragon total lt 301",
], "Top-K truncation, empty tail, and sorted filtering")

emit("07_func_rollback_chain", "functional", [
    "REGISTER a dragon 10 20 30",
    "REGISTER b unicorn 40 50 60",
    "TRAIN b speed 10",
    "REMOVE a",
    "ROLLBACK 1",
    "REPORT",
    "ROLLBACK 2",
    "FILTER all total ge 0",
    "ROLLBACK 1",
    "LEADERBOARD 5",
], "Chained undo snapshots across register, train, and remove")

emit("08_func_metrics", "functional", [
    "REGISTER a dragon 0 0 0",
    "REGISTER b unicorn 100 100 100",
    "REGISTER c phoenix 200 200 200",
    "REGISTER d dragon 900 100 100",
    "REGISTER e unicorn 1 1 1",
    "REPORT",
    "TRAIN a power 10000",
    "REPORT",
], "Mean, even median, p90 percentile, and outlier rollup")

emit("09_func_remove_readd", "functional", [
    "REGISTER ghost phoenix 5 5 5",
    "REMOVE ghost",
    "REPORT",
    "REGISTER ghost phoenix 6 6 6",
    "TRAIN ghost bond 2",
    "ROLLBACK 1",
    "ROLLBACK 1",
    "ROLLBACK 1",
    "FILTER phoenix total ge 0",
], "Remove and re-register the same identifier across undo")

emit("10_func_mixed_policy", "functional", [
    "REGISTER lava dragon 8999 100 100",
    "TRAIN lava power 1",
    "TRAIN lava power 1",
    "FILTER dragon power ge 9000",
    "REGISTER max unicorn 10000 10000 10000",
    "TRAIN max power 1000",
    "TRAIN max bond 1000",
    "LEADERBOARD 3",
    "REPORT",
], "Policy threshold, clamping, and multi-command state")

emit("11_func_full_sweep", "functional", [
    "REGISTER aa dragon 1 1 1",
    "REGISTER bb unicorn 2 2 2",
    "REGISTER cc phoenix 3 3 3",
    "TRAIN aa power 4",
    "TRAIN bb speed 5",
    "TRAIN cc bond 6",
    "FILTER all power eq 5",
    "FILTER all speed ge 7",
    "FILTER all bond le 9",
    "LEADERBOARD 2",
    "REPORT",
    "ROLLBACK 3",
    "REPORT",
], "Cross-command state sweep with a three-step rollback")

emit("12_edge_empty", "boundary", [
    "",
    "   ",
    "REPORT",
    "FILTER all total ge 0",
    "FILTER all power le 10000",
    "LEADERBOARD 10",
    "ROLLBACK 1",
    "EXIT",
], "Empty registry outputs with a no-history error")

emit("13_edge_thresholds", "boundary", [
    "REGISTER under dragon 8999 0 0",
    "TRAIN under power 1",
    "REGISTER exact unicorn 9000 0 0",
    "FILTER all power eq 9000",
    "FILTER all power gt 9000",
    "FILTER all power ge 9000",
    "REGISTER ceiling phoenix 10000 0 0",
    "TRAIN ceiling power 1000",
    "REPORT",
], "Exact 9000 milestone and 10000 clamp boundaries")

emit("14_edge_zero_neg_extremes", "boundary", [
    "REGISTER zero dragon 0 0 0",
    "REGISTER huge unicorn 10000 10000 10000",
    "REGISTER neg phoenix -1 0 0",
    "REGISTER over phoenix 10001 0 0",
    "TRAIN zero power -5",
    "TRAIN zero speed 0",
    "TRAIN zero bond 1001",
    "FILTER all total eq 0",
    "FILTER all total ge 30000",
    "REPORT",
], "Zero values, maximum sums, and negative or oversized numbers")

emit("15_edge_single_and_ties", "boundary", [
    "REGISTER one dragon 0 0 0",
    "REPORT",
    "LEADERBOARD 1",
    "FILTER all total eq 0",
    "REGISTER two unicorn 1 1 1",
    "REGISTER tre phoenix 2 1 0",
    "FILTER all total eq 3",
    "LEADERBOARD 2",
    "REPORT",
], "Single pet, equal totals, and the zero leaderboard edge")

emit("16_cf_early_exits", "control_flow", [
    "REGISTER before dragon 1 2 3",
    "EXIT trailing",
    "REGISTER ignored unicorn 4 5 6",
    "REPORT",
    "QUIT",
], "Malformed exit continues, while a bare EXIT stops input")

emit("17_cf_loop_continue_break", "control_flow", [
    "REGISTER live dragon 10 10 10",
    "TRAIN live power",
    "FILTER all total ge",
    "REPORT extra",
    "TRAIN live power -1",
    "TRAIN live power 1",
    "FILTER bogus total eq 1",
    "FILTER all power gt 10",
    "LEADERBOARD 2 extra",
    "REMOVE live",
    "REPORT",
    "QUIT",
], "Error lines continue the loop and QUIT breaks immediately")

emit("18_err_syntax_args", "error_handling", [
    "REGISTER",
    "REGISTER only_id",
    "REGISTER nine dragon 1 2 3 4",
    "REGISTER bad-id dragon 1 2 3",
    "REGISTER caps Dragon 1 2 3",
    "TRAIN missing power 10",
    "TRAIN p dragon 10",
    "REMOVE",
    "ROLLBACK nope",
    "LEADERBOARD",
    "FILTER all",
    "FLY p",
    "REPORT",
], "Wrong arity, invalid tokens, unknown command, and empty report")

emit("19_err_domain_recovery", "error_handling", [
    "REGISTER hero dragon 10 10 10",
    "REGISTER hero unicorn 20 20 20",
    "TRAIN ghost power 1",
    "REMOVE ghost",
    "ROLLBACK 99",
    "TRAIN hero power 5",
    "TRAIN ghost power 5",
    "REGISTER ghost phoenix 1 1 1",
    "FILTER all total ge 20",
    "ROLLBACK 2",
    "REPORT",
    "LEADERBOARD 3",
], "Domain errors followed by successful recovery commands")




def build_scale():
    lines = []
    live = []
    for number in range(80):
        pet_id = "p%03d" % number
        species = ("dragon", "unicorn", "phoenix")[number % 3]
        power = (number * 131) % 10001
        speed = (number * 197) % 10001
        bond = (number * 223) % 10001
        lines.append("REGISTER %s %s %d %d %d" % (pet_id, species, power, speed, bond))
        live.append(pet_id)
    while len(lines) < 600:
        choice = RNG.randrange(5)
        if choice == 0:
            pet_id = "p%03d" % (len(live) + 100)
            species = RNG.choice(("dragon", "unicorn", "phoenix"))
            lines.append("REGISTER %s %s %d %d %d" % (
                pet_id, species, RNG.randrange(10001),
                RNG.randrange(10001), RNG.randrange(10001)))
            live.append(pet_id)
        elif choice == 1:
            pet_id = RNG.choice(live)
            lines.append("TRAIN %s %s %d" % (
                pet_id, RNG.choice(("power", "speed", "bond")), RNG.randrange(1001)))
        elif choice == 2:
            lines.append("REMOVE %s" % RNG.choice(live))
        elif choice == 3:
            lines.append("FILTER all %s %s %d" % (
                RNG.choice(("power", "speed", "bond", "total")),
                RNG.choice(("eq", "ge", "le", "gt", "lt")), RNG.randrange(30001)))
        else:
            lines.append("LEADERBOARD %d" % RNG.randrange(1, 12))
        if len(lines) % 61 == 0:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def build_churn():
    lines = []
    for number in range(40):
        lines.append("REGISTER c%02d %s %d %d %d" % (
            number, ("dragon", "unicorn", "phoenix")[number % 3],
            RNG.randrange(10001), RNG.randrange(10001), RNG.randrange(10001)))
    while len(lines) < 500:
        action = RNG.randrange(10)
        pet_id = "c%02d" % RNG.randrange(70)
        if action < 3:
            lines.append("TRAIN %s %s %d" % (
                pet_id, RNG.choice(("power", "speed", "bond")), RNG.randrange(1, 1201)))
        elif action < 5:
            lines.append("REMOVE %s" % pet_id)
        elif action == 5:
            lines.append("ROLLBACK %d" % RNG.randrange(1, 9))
        elif action == 6:
            lines.append("FILTER %s %s %s %d" % (
                RNG.choice(("all", "dragon", "unicorn", "phoenix")),
                RNG.choice(("power", "speed", "bond", "total")),
                RNG.choice(("eq", "ge", "le", "gt", "lt")), RNG.randrange(30001)))
        elif action == 7:
            lines.append("LEADERBOARD %d" % RNG.randrange(1, 20))
        elif action == 8:
            lines.append("REPORT")
        else:
            lines.append("REGISTER c%02d %s %d %d %d" % (
                RNG.randrange(70, 120),
                RNG.choice(("dragon", "unicorn", "phoenix")),
                RNG.randrange(10001), RNG.randrange(10001), RNG.randrange(10001)))
    lines.append("QUIT")
    return lines


emit("20_stress_scale", "stress", build_scale(), "Six hundred deterministic scale commands")
emit("21_stress_adversarial_churn", "stress", build_churn(),
     "Interleaved churn, errors, undo, and queries")

with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump({
        "schema_version": "2.0",
        "task_id": "p170_fantasy_pet_trainer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }, handle, indent=2)
    handle.write("\n")

print("generated %d cases in %s" % (len(CASE_ROWS), CASES))
