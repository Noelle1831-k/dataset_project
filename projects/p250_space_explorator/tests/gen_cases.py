"""Generate 22 deterministic semantic-preservation cases and the manifest."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = []


def case(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, lines))


def body(body_id, name, kind, dist, radius, moons):
    return "ADD {} {} {} {} {} {}".format(body_id, name, kind, dist, radius, moons)


case("01_smoke_basic", "smoke", "Add three bodies, list, rank and aggregate.", [
    body("sol", "Sol", "planet", 0, 69600, 0),
    body("earth", "Terra", "planet", 150, 6371, 1),
    body("luna", "Luna", "moon", 150, 1737, 0),
    "LIST ALL",
    "TOP score 2",
    "STATS",
])
case("02_smoke_workflow", "smoke", "CRUD plus undo, filtered list and tour.", [
    body("mars", "Mars", "planet", 228, 3390, 2),
    body("jupiter", "Jove", "planet", 778, 69911, 95),
    "UPDATE mars radius 3389",
    "DELETE jupiter",
    "UNDO",
    "LIST ALL",
    "ROUTE mars 300",
    "STATS",
])
case("03_func_add_update", "functional", "Every updatable field mutates the record.", [
    body("vesta", "Vesta", "asteroid", 353, 525, 0),
    "UPDATE vesta type dwarf",
    "UPDATE vesta name VestaPrime",
    "UPDATE vesta dist 350",
    "UPDATE vesta moons 1",
    "LIST ALL",
    "TOP radius 3",
])
case("04_func_delete_undo_chain", "functional", "Two deletes rolled back in reverse order.", [
    body("a1", "Alpha", "planet", 10, 100, 0),
    body("a2", "Beta", "moon", 20, 50, 1),
    "DELETE a1",
    "DELETE a2",
    "UNDO",
    "UNDO",
    "LIST ALL",
    "STATS",
    "TOP score 5",
])
case("05_func_list_filter", "functional", "Type filter and distance range scans.", [
    body("p1", "POne", "planet", 50, 10, 1),
    body("p2", "PTwo", "planet", 400, 20, 2),
    body("m1", "MOne", "moon", 120, 30, 0),
    body("m2", "MTwo", "moon", 600, 40, 3),
    body("c1", "COne", "comet", 900, 5, 0),
    body("d1", "DOne", "dwarf", 750, 15, 1),
    "LIST planet",
    "LIST ALL 500",
    "LIST comet",
    "LIST ALL 0",
])
case("06_func_top_ties", "functional", "Ranking tie-breaks by ascending id.", [
    body("t3", "TThree", "moon", 100, 10, 1),
    body("t1", "TOne", "moon", 100, 10, 1),
    body("t2", "TTwo", "moon", 100, 10, 1),
    "TOP score 3",
    "TOP dist 3",
    "TOP radius 100",
    "TOP moons 2",
])
case("07_func_route_greedy", "functional", "Nearest-hole greedy tour with budget and ties.", [
    body("r1", "ROne", "planet", 0, 10, 0),
    body("r2", "RTwo", "moon", 60, 10, 0),
    body("r3", "RThree", "moon", 130, 10, 0),
    body("r4", "RFour", "moon", 190, 10, 0),
    "ROUTE r1 250",
    body("s3", "SThree", "moon", 100, 5, 0),
    body("s1", "SOne", "planet", 0, 5, 0),
    body("s2", "STwo", "moon", 100, 5, 0),
    "ROUTE s1 100",
    "ROUTE r1 0",
])
case("08_func_stats_median", "functional", "Lower median and floor mean across odd/even counts.", [
    body("m1", "One", "planet", 100, 10, 1),
    body("m2", "Two", "planet", 200, 20, 2),
    body("m3", "Three", "planet", 300, 30, 0),
    "STATS",
    body("m4", "Four", "planet", 400, 40, 5),
    "STATS",
    "TOP score 1",
])
case("09_func_cross_state", "functional", "Updates, delete, undo and queries share one state.", [
    body("p1", "POne", "planet", 30, 100, 2),
    "UPDATE p1 moons 4",
    body("p2", "PTwo", "moon", 80, 40, 0),
    "DELETE p1",
    "UNDO",
    "TOP moons 2",
    "STATS",
    "ROUTE p2 100",
])
case("10_func_types", "functional", "All five legal body types participate.", [
    body("tp", "Pl", "planet", 1, 9, 1),
    body("tm", "Mo", "moon", 2, 8, 2),
    body("td", "Dw", "dwarf", 3, 7, 3),
    body("ta", "As", "asteroid", 4, 6, 4),
    body("tc", "Co", "comet", 5, 5, 5),
    "LIST ALL",
    "TOP moons 4",
    "STATS",
])
case("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.", ["", "   ", "\t"])
case("12_edge_thresholds", "boundary", "Exact min/max bounds and inclusive filters.", [
    body("maxb", "MaxBody", "planet", 100000, 100000, 1000),
    body("zerob", "ZeroBody", "comet", 0, 0, 0),
    "LIST ALL 0",
    "LIST ALL 100000",
    "TOP score 100",
    "UPDATE maxb dist 99999",
    "UPDATE maxb moons 1000",
    "ROUTE zerob 0",
    "STATS",
])
case("13_edge_zero_neg_extremes", "boundary", "Zero radii and negative derived scores.", [
    body("z1", "Z", "planet", 100000, 0, 0),
    body("z2", "ZZ", "asteroid", 99999, 0, 0),
    "TOP score 2",
    "TOP dist 2",
    "UPDATE z1 dist 0",
    "LIST ALL",
    "STATS",
])
case("14_edge_single_and_ties", "boundary", "Single record, empty filter and undo after delete.", [
    body("only", "Only", "planet", 42, 7, 3),
    "TOP score 1",
    "LIST ALL",
    "ROUTE only 0",
    "STATS",
    "DELETE only",
    "UNDO",
    "LIST moon",
])
case("15_cf_early_exits", "control_flow", "QUIT stops the loop before trailing commands.", [
    body("q1", "QOne", "planet", 7, 11, 2),
    "LIST ALL",
    "QUIT",
    "DELETE q1",
    "STATS",
])
case("16_cf_loop_continue_break", "control_flow", "Filter skips, tour break, undo continue.", [
    body("c1", "COne", "planet", 0, 10, 1),
    body("c2", "CTwo", "moon", 40, 20, 2),
    body("c3", "CThree", "moon", 90, 30, 3),
    body("c4", "CFour", "comet", 160, 40, 4),
    body("c5", "CFive", "dwarf", 150, 50, 5),
    "ROUTE c1 40",
    "LIST ALL 50",
    "TOP moons 2",
    "DELETE c2",
    "UNDO",
])
case("17_err_syntax_args", "error_handling", "Bad commands and arity errors recover cleanly.", [
    "BOGUS",
    "ADD",
    "ADD a",
    "ADD A1 Name planet 1 2 3",
    "ADD ok1 Name planet 1 2",
    "UPDATE",
    "DELETE",
    "LIST",
    "TOP",
    "ROUTE",
    "STATS extra",
    body("good", "Good", "planet", 1, 1, 1),
    "STATS",
])
case("18_err_domain_recovery", "error_handling", "Domain errors then a valid undo and add.", [
    body("dup", "Dup", "planet", 1, 2, 3),
    body("dup", "Dup2", "planet", 2, 3, 4),
    "UPDATE missing radius 10",
    "UPDATE dup color red",
    "UPDATE dup type gas",
    "UPDATE dup dist -1",
    body("bad", "Bad", "meteor", 10, 10, 0),
    "DELETE missing",
    "UNDO",
    "LIST ALL",
    body("new", "New", "moon", 5, 5, 5),
    "LIST moon",
])
case("19_stress_scale", "stress", "Six hundred deterministic mixed operations at scale.", [])
case("20_stress_adversarial_churn", "stress", "Five hundred interleaved mutations and undos.", [])
case("21_func_multi_undo", "functional", "Three stacked undos replay inverse transitions.", [
    body("u1", "UOne", "planet", 10, 100, 1),
    "UPDATE u1 dist 20",
    body("u2", "UTwo", "moon", 30, 50, 2),
    "DELETE u2",
    "UPDATE u1 name UOnePrime",
    "UNDO",
    "UNDO",
    "UNDO",
    "LIST ALL",
    "STATS",
])
case("22_func_queries_mixed", "functional", "Interleaved rank, route, filter and stats after edits.", [
    body("k1", "KOne", "planet", 0, 5000, 0),
    body("k2", "KTwo", "moon", 70, 900, 0),
    body("k3", "KThree", "dwarf", 140, 700, 1),
    "TOP radius 3",
    "UPDATE k2 radius 1200",
    "ROUTE k1 160",
    "LIST ALL 140",
    "STATS",
    "TOP score 2",
])


def build_stress_scale():
    rng = random.Random(2026)
    kinds = ["planet", "moon", "dwarf", "asteroid", "comet"]
    lines = []
    for i in range(90):
        lines.append(body("b{:03d}".format(i), "Body{}".format(i), kinds[i % 5],
                          rng.randint(0, 100000), rng.randint(0, 100000),
                          rng.randint(0, 1000)))
    for _ in range(510):
        op = rng.randint(0, 9)
        target = "b{:03d}".format(rng.randint(0, 89))
        if op <= 2:
            field = rng.choice(["dist", "radius", "moons", "type", "name"])
            if field == "type":
                value = rng.choice(kinds)
            elif field == "name":
                value = "N{}".format(rng.randint(0, 9999))
            else:
                value = str(rng.randint(0, 1000))
            lines.append("UPDATE {} {} {}".format(target, field, value))
        elif op == 3:
            lines.append("DELETE " + target)
        elif op == 4:
            lines.append("LIST " + rng.choice(["ALL"] + kinds))
        elif op == 5:
            lines.append("TOP {} {}".format(rng.choice(["score", "dist", "radius", "moons"]),
                                            rng.randint(1, 20)))
        elif op == 6:
            lines.append("STATS")
        elif op == 7:
            lines.append("ROUTE b000 {}".format(rng.randint(0, 5000)))
        elif op == 8:
            lines.append("LIST ALL {}".format(rng.randint(0, 100000)))
        else:
            lines.append("UNDO")
    return lines


def build_stress_churn():
    rng = random.Random(777)
    kinds = ["planet", "moon", "dwarf", "asteroid", "comet"]
    lines = []
    active = []
    serial = 0
    for _ in range(500):
        op = rng.randint(0, 11)
        if op <= 2 and serial < 200:
            new_id = "x{:03d}".format(serial)
            serial += 1
            lines.append(body(new_id, "X{}".format(serial), kinds[serial % 5],
                              rng.randint(0, 100000), rng.randint(0, 5000),
                              rng.randint(0, 500)))
            active.append(new_id)
        elif op <= 5 and len(active) > 0:
            target = active[rng.randint(0, len(active) - 1)]
            field = rng.choice(["dist", "radius", "moons"])
            lines.append("UPDATE {} {} {}".format(target, field, rng.randint(0, 5000)))
        elif op <= 7 and len(active) > 0:
            index = rng.randint(0, len(active) - 1)
            target = active.pop(index)
            lines.append("DELETE " + target)
        elif op <= 9:
            lines.append("UNDO")
        elif op == 10:
            mode = rng.randint(0, 2)
            if mode == 0:
                lines.append("LIST " + rng.choice(["ALL"] + kinds))
            elif mode == 1:
                lines.append("TOP {} {}".format(rng.choice(["score", "dist", "radius", "moons"]),
                                                rng.randint(1, 10)))
            else:
                lines.append("LIST ALL {}".format(rng.randint(0, 100000)))
        else:
            lines.append("STATS")
            lines.append("ROUTE x000 {}".format(rng.randint(0, 3000)))
    return lines


def materialize():
    os.makedirs(os.path.join(BASE, "cases"), exist_ok=True)
    for case_id, tag, description, lines in CASES:
        if case_id == "19_stress_scale":
            lines = build_stress_scale()
        elif case_id == "20_stress_adversarial_churn":
            lines = build_stress_churn()
        in_rel = "cases/{}.in".format(case_id)
        in_path = os.path.join(BASE, in_rel)
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
    entries = []
    for case_id, tag, description, lines in CASES:
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/{}.in".format(case_id),
            "out_file": "cases/{}.out".format(case_id),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p250_space_explorator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    materialize()
    print("generated {} cases".format(len(CASES)))
