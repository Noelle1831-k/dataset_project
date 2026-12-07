"""Deterministic case generator for the fantasy creature workshop."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = []


def add_case(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    CASES.append({"id": case_id, "tag": tag, "description": description, "text": text})


def creature(cid, name, head, body, wings, tail, color, pattern):
    return "ADD %s %s head:%d body:%d wings:%d tail:%d %s %s" % (
        cid, name, head, body, wings, tail, color, pattern)


add_case("01_smoke_basic", "smoke", "init, add two creatures, stats and top ranking", [
    "INIT 10 5000",
    creature("a1", "Sparky", 20, 18, 15, 12, "red", "striped"),
    creature("b2", "Ember", 25, 22, 20, 18, "gold", "swirl"),
    "STATS",
    "TOP 2 power",
    "QUIT",
])

add_case("02_smoke_workflow", "smoke", "add, update, list, delete, undo and rank", [
    "INIT 8 4000",
    creature("frost", "Fang", 30, 24, 18, 16, "silver", "spotted"),
    creature("moss", "Thorn", 12, 20, 26, 20, "green", "swirl"),
    "UPDATE frost wings 40",
    "LIST wings 20 100",
    "DELETE moss",
    "UNDO 1",
    "STATS",
    "TOP 2 total",
    "QUIT",
])

add_case("03_func_add_variants", "functional", "every color and pattern participates in metrics", [
    "INIT 12 100000",
    creature("r1", "Crim", 33, 21, 17, 9, "red", "plain"),
    creature("b1", "Azure", 24, 31, 12, 19, "blue", "striped"),
    creature("g1", "Verd", 18, 27, 22, 25, "green", "spotted"),
    creature("v1", "Ameth", 29, 16, 30, 11, "violet", "swirl"),
    creature("o1", "Aurum", 27, 25, 19, 14, "gold", "plain"),
    creature("s1", "Lunar", 21, 19, 28, 22, "silver", "striped"),
    "STATS",
    "TOP 3 charm",
    "TOP 2 cost",
    "QUIT",
])

add_case("04_func_update_metrics", "functional", "quality updates rewrite cost and stats in place", [
    "INIT 4 100000",
    creature("u1", "Wisp", 10, 10, 10, 10, "blue", "plain"),
    "UPDATE u1 head 60",
    "UPDATE u1 tail 45",
    "UPDATE u1 body 80",
    "STATS",
    "TOP 2 total",
    "UPDATE u1 head 5",
    "TOP 1 cost",
    "QUIT",
])

add_case("05_func_delete_budget", "functional", "deleting frees budget for a later build", [
    "INIT 4 900",
    creature("d1", "Boulder", 40, 40, 30, 30, "gold", "swirl"),
    "STATS",
    "ADD d2 Tiny head:5 body:5 wings:5 tail:5 plain plain",
    "DELETE d1",
    "ADD d3 Reef head:20 body:20 wings:20 tail:20 blue spotted",
    "UNDO 1",
    "STATS",
    "QUIT",
])

add_case("06_func_undo_stack", "functional", "multi-step undo replays exact inverses", [
    "INIT 6 100000",
    creature("h1", "Hex", 15, 25, 35, 45, "violet", "plain"),
    "UPDATE h1 body 90",
    creature("h2", "Nix", 50, 40, 30, 20, "red", "spotted"),
    "DELETE h1",
    "UNDO 1",
    "LIST body 1 100",
    "UNDO 3",
    "TOP 5 total",
    "UNDO 99",
    "STATS",
    "QUIT",
])

add_case("07_func_list_ranges", "functional", "inclusive slot quality ranges and ordering", [
    "INIT 10 100000",
    creature("l1", "One", 1, 50, 100, 40, "green", "plain"),
    creature("l2", "Two", 50, 1, 40, 100, "silver", "swirl"),
    creature("l3", "Three", 100, 100, 1, 50, "violet", "striped"),
    "LIST head 1 1",
    "LIST head 50 100",
    "LIST head 100 100",
    "LIST wings 40 40",
    "LIST tail 40 60",
    "LIST body 1 100",
    "QUIT",
])

add_case("08_func_top_ties", "functional", "identical metrics fall back to ascending identifier", [
    "INIT 10 100000",
    creature("t3", "Third", 20, 20, 20, 20, "gold", "spotted"),
    creature("t1", "First", 20, 20, 20, 20, "gold", "spotted"),
    creature("t4", "Fourth", 20, 20, 20, 20, "gold", "spotted"),
    creature("t2", "Second", 20, 20, 20, 20, "gold", "spotted"),
    "TOP 10 power",
    "TOP 2 total",
    "TOP 3 cost",
    "QUIT",
])

add_case("09_func_stats_aggregate", "functional", "mean, lower median, power range and tier buckets", [
    "INIT 10 100000",
    creature("s1", "Alpha", 10, 10, 10, 10, "red", "plain"),
    creature("s2", "Beta", 20, 20, 20, 20, "blue", "striped"),
    creature("s3", "Gamma", 30, 30, 30, 30, "green", "spotted"),
    creature("s4", "Delta", 40, 40, 40, 40, "gold", "swirl"),
    creature("s5", "Epsilon", 50, 50, 50, 50, "violet", "plain"),
    "STATS",
    "INIT 2 100000",
    creature("z1", "Zeta", 100, 100, 100, 100, "silver", "swirl"),
    "STATS",
    "QUIT",
])

add_case("10_func_cross_state", "functional", "interleaved mutation and rollback across commands", [
    "INIT 5 100000",
    creature("c1", "Ash", 12, 24, 36, 48, "red", "plain"),
    creature("c2", "Birch", 48, 36, 24, 12, "blue", "swirl"),
    "UPDATE c1 head 70",
    "DELETE c2",
    creature("c3", "Cedar", 22, 22, 22, 22, "green", " striped".strip()),
    "UNDO 2",
    "STATS",
    "LIST head 1 100",
    "TOP 1 total",
    "QUIT",
])

add_case("11_edge_empty", "boundary", "blank and whitespace-only input terminates silently", [
    "",
    "   ",
    "\t",
    "",
])

add_case("12_edge_thresholds", "boundary", "exact tier thresholds and 1/100 quality bounds", [
    "INIT 16 200000",
    creature("t179", "Below", 15, 16, 16, 11, "red", "plain"),
    creature("t180", "RareExact", 15, 15, 16, 12, "red", "plain"),
    creature("t181", "RareOver", 15, 17, 16, 11, "red", "plain"),
    creature("t279", "EpicBelow", 25, 22, 25, 17, "gold", "plain"),
    creature("t280", "EpicExact", 25, 21, 25, 18, "gold", "plain"),
    creature("t281", "EpicOver", 25, 21, 26, 17, "gold", "plain"),
    creature("t399", "LegBelow", 35, 31, 36, 27, "violet", "plain"),
    creature("t400", "LegExact", 35, 30, 36, 28, "violet", "plain"),
    creature("t401", "LegOver", 36, 30, 37, 26, "violet", "plain"),
    creature("qmin", "Min", 1, 1, 1, 1, "red", "plain"),
    creature("qmax", "Max", 100, 100, 100, 100, "gold", "swirl"),
    "STATS",
    "TOP 4 total",
    "LIST head 1 1",
    "QUIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "zero budgets, negatives, huge integers and undo zero", [
    "INIT 0 100",
    "INIT 3 0",
    "ADD z1 Zero head:1 body:1 wings:1 tail:1 red plain",
    "UNDO 0",
    "INIT 3 100000",
    "ADD z2 Neg head:-5 body:5 wings:5 tail:5 red plain",
    "ADD z3 Huge head:999999 body:5 wings:5 tail:5 red plain",
    "UPDATE z2 head 0",
    "UPDATE z2 head 101",
    "INIT 3 100000",
    "ADD z4 Min head:1 body:1 wings:1 tail:1 red plain",
    "DELETE z4",
    "UNDO 1",
    "UNDO 0",
    "STATS",
    "QUIT",
])

add_case("14_edge_single_and_ties", "boundary", "single element ranking and shared-metric ties", [
    "INIT 1 5000",
    creature("only", "Solo", 30, 20, 40, 10, "violet", "spotted"),
    "TOP 9 power",
    "LIST head 1 100",
    "STATS",
    "INIT 5 5000",
    creature("y1", "TieA", 18, 18, 18, 18, "silver", "plain"),
    creature("y2", "TieB", 18, 18, 18, 18, "silver", "plain"),
    creature("y3", "TieC", 18, 18, 18, 18, "silver", "plain"),
    "TOP 10 agility",
    "TOP 2 cost",
    "QUIT",
])

add_case("15_cf_early_exits", "control_flow", "not-initialised guards, duplicate terminal quit and junk tail", [
    "STATS",
    "ADD ghost Ghost head:5 body:5 wings:5 tail:5 red plain",
    "TOP 1 total",
    "INIT 4 1000",
    "ADD q1 Quick head:10 body:10 wings:10 tail:10 green plain",
    "QUIT",
    "ADD q2 After head:5 body:5 wings:5 tail:5 red plain",
    "STATS",
    "QUIT again",
])

add_case("16_cf_loop_continue_break", "control_flow", "undo drains stack, ranges skip values, repeated rollback", [
    "INIT 6 100000",
    creature("w1", "Wave", 10, 20, 30, 40, "blue", "plain"),
    creature("w2", "Wind", 20, 30, 40, 50, "green", "striped"),
    "UPDATE w1 head 90",
    "UPDATE w2 tail 99",
    "DELETE w1",
    "UNDO 1",
    "UNDO 2",
    "UNDO 5",
    "UNDO 3",
    "LIST head 1 9",
    "LIST head 10 20",
    "LIST head 21 100",
    "STATS",
    "QUIT",
])

add_case("17_err_syntax_args", "error_handling", "argument counts, numeric formats and domain tokens", [
    "INIT 5 1000",
    "ADD",
    "ADD e1 Name head:5 body:5 wings:5 tail:5 red",
    "ADD e1 Name head:5 body:5 wings:5 tail:5 red plain extra",
    "ADD e1 Name head:5 body:5 wings:5 tail:5 red nope",
    "ADD e1 Name head:5.0 body:5 wings:5 tail:5 red plain",
    "ADD e1 Name head:+5 body:5 wings:5 tail:5 red plain",
    "UPDATE e1 ear 50",
    "UPDATE e1 head abc",
    "LIST head 5",
    "LIST head 5 200",
    "TOP 2 speed",
    "TOP abc total",
    "STATS extra",
    "NOPE",
    "STATS",
    "QUIT",
])

add_case("18_err_domain_recovery", "error_handling", "duplicate/full/budget/noent errors then valid recovery", [
    "INIT 3 700",
    creature("f1", "First", 40, 40, 30, 30, "gold", "swirl"),
    "ADD f1 Again head:5 body:5 wings:5 tail:5 red plain",
    "ADD f2 Second head:20 body:20 wings:20 tail:20 blue plain",
    "ADD f3 Third head:10 body:10 wings:10 tail:10 green plain",
    "UPDATE f3 head 50",
    "DELETE missing",
    "ADD Bad_Name Name head:5 body:5 wings:5 tail:5 red plain",
    "ADD f4 BadColor head:5 body:5 wings:5 tail:5 orange plain",
    "ADD f5 BadPat head:5 body:5 wings:5 tail:5 red zigzag",
    "STATS",
    "UPDATE f2 head 21",
    "DELETE f1",
    "ADD f6 Fresh head:12 body:12 wings:12 tail:12 violet spotted",
    "TOP 2 cost",
    "LIST wings 1 100",
    "STATS",
    "QUIT",
])


def stress_case(case_id, tag, description, total_lines, seed, capacity, budget, id_pool):
    rng = random.Random(seed)
    slots = ("head", "body", "wings", "tail")
    colors = ("red", "blue", "green", "violet", "gold", "silver")
    patterns = ("plain", "striped", "spotted", "swirl")
    metrics = ("power", "agility", "charm", "cost", "total")
    names = ("Sprig", "Gloom", "Flicker", "Moss", "Quill", "Drift", "Crag", "Ember")
    lines = ["INIT %d %d" % (capacity, budget)]
    used = []
    while len(lines) < total_lines:
        roll = rng.random()
        if roll < 0.44:
            cid = "c%03d" % rng.randrange(id_pool)
            used.append(cid)
            name = names[rng.randrange(len(names))] + str(rng.randrange(100))
            qs = [rng.randint(1, 100) for _ in range(4)]
            lines.append(creature(cid, name, qs[0], qs[1], qs[2], qs[3],
                                  colors[rng.randrange(6)], patterns[rng.randrange(4)]))
        elif roll < 0.63 and used:
            cid = used[rng.randrange(len(used))]
            quality = rng.randint(1, 100)
            lines.append("UPDATE %s %s %d" % (cid, slots[rng.randrange(4)], quality))
        elif roll < 0.72 and used:
            cid = used[rng.randrange(len(used))]
            lines.append("DELETE " + cid)
        elif roll < 0.79:
            lines.append("UNDO %d" % rng.randint(0, 6))
        elif roll < 0.87:
            lo = rng.randint(1, 100)
            hi = min(100, lo + rng.randint(0, 40))
            lines.append("LIST %s %d %d" % (slots[rng.randrange(4)], lo, hi))
        elif roll < 0.95:
            lines.append("TOP %d %s" % (rng.randint(1, 12), metrics[rng.randrange(5)]))
        elif roll < 0.98:
            lines.append("STATS")
        else:
            lines.append("UPDATE %s head %d" % (used[rng.randrange(len(used))] if used else "ghost",
                                                rng.choice([0, 101, 555])))
    lines.append("QUIT")
    add_case(case_id, tag, description, lines)


stress_case("19_stress_scale", "stress", "560-command scale run with ranking and aggregation",
            560, 2026, 80, 300000, 90)
stress_case("20_stress_adversarial_churn", "stress",
            "600-command churn under tight capacity and budget",
            600, 77, 12, 5200, 25)


def main():
    cases_dir = os.path.join(HERE, "cases")
    os.makedirs(cases_dir, exist_ok=True)
    manifest_cases = []
    for entry in CASES:
        in_name = entry["id"] + ".in"
        path = os.path.join(cases_dir, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(entry["text"])
        manifest_cases.append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p168_fantasy_creature_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
