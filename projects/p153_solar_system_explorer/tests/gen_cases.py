"""Deterministic generator for the solar-system semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CASES = []


def add_case(cid, tag, lines, description):
    os.makedirs(CASE_DIR, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def body(bid, name, kind, parent, orbit, radius, dist, year):
    return "ADD %s %s %s %s %d %d %d %d" % (bid, name, kind, parent, orbit, radius, dist, year)


BASE = [
    body("sun", "Sol", "PLANET", "-", 1, 696000, 0, -4600),
    body("mercury", "Mercury", "PLANET", "sun", 88, 2440, 57900000, -4600),
    body("venus", "Venus", "PLANET", "sun", 225, 6052, 108200000, -4600),
    body("earth", "Earth", "PLANET", "sun", 365, 6371, 149600000, -4600),
    body("luna", "Luna", "MOON", "earth", 27, 1737, 384400, -4600),
    body("mars", "Mars", "PLANET", "sun", 687, 3390, 227900000, -4600),
    body("phobos", "Phobos", "MOON", "mars", 1, 11, 9376, 1877),
    body("deimos", "Deimos", "MOON", "mars", 1, 6, 23463, 1877),
    body("ceres", "Ceres", "DWARF", "sun", 1682, 473, 413700000, 1801),
    body("halley", "Halley", "COMET", "sun", 27510, 11, 5000000000, -240),
]

add_case("01_smoke_basic", "smoke", BASE[:4] + ["LIST", "STATS"], "Four bodies, listing and totals")

add_case("02_smoke_workflow", "smoke", BASE[:6] + [
    "PATH luna",
    "SIM luna 100",
    "TOPK radius 3",
    "WINDOW distance 0 200000000",
    "UPDATE luna radius_km 1738",
    "UNDO",
    "STATS",
], "End-to-end workflow across every stage")

add_case("03_func_crud", "functional", [
    body("io", "Io", "MOON", "mars", 2, 1821, 421700, 1610),
    "UPDATE io name IoPrime",
    "UPDATE io kind MOON",
    "UPDATE io orbit_days 3",
    "LIST PARENT mars",
    "DEL io",
    "LIST PARENT mars",
    "DEL mars",
    "DEL phobos",
    "DEL deimos",
    "DEL mars",
    "LIST",
    "STATS",
], "Create, update, delete and child-guard cascade")

add_case("04_func_list_filters", "functional", BASE + [
    "LIST KIND MOON",
    "LIST KIND COMET",
    "LIST PARENT sun",
    "LIST PARENT -",
    "LIST PARENT earth",
    "LIST PARENT nowhere",
    "LIST KIND moon",
    "LIST KIND PLANET extra",
], "Listing with kind and parent predicates plus bad filters")

add_case("05_func_topk_ties", "functional", [
    body("aa", "Aa", "MOON", "-", 2, 500, 10, 2000),
    body("bb", "Bb", "MOON", "-", 2, 500, 20, 2000),
    body("cc", "Cc", "MOON", "-", 2, 500, 30, 2001),
    body("dd", "Dd", "MOON", "-", 2, 900, 40, 1999),
    "TOPK radius 3",
    "TOPK distance 10",
    "TOPK year 1",
    "TOPK radius 1",
    "TOPK orbit 100",
], "Ranking with duplicate metric values resolved by id")

add_case("06_func_sim_orbits", "functional", [
    body("fast", "Fast", "ASTEROID", "-", 1, 5, 100, 2000),
    body("three", "Three", "ASTEROID", "-", 3, 6, 200, 2000),
    body("long", "Long", "COMET", "-", 365, 7, 300, 2000),
    "SIM fast 0", "SIM fast 1", "SIM fast 999", "SIM three 3", "SIM three 100",
    "SIM long 364", "SIM long 365", "SIM long 730", "SIM long 1000000",
    "SIM missing 10", "SIM long -1", "SIM long 1.5",
], "Orbital period arithmetic including zero, multiple and remainder")

add_case("07_func_path_hierarchy", "functional", BASE + [
    "PATH sun",
    "PATH mercury",
    "PATH luna",
    "PATH phobos",
    "ADD rogue Rogue MOON luna 9 9 9 2000",
    "PATH rogue",
    "UPDATE sun parent earth",
    "UPDATE sun parent rogue",
    "PATH rogue",
], "Parent chain depth, re-root guard and cycle rejection")

add_case("08_func_window_agg", "functional", [
    body("w1", "W1", "MOON", "-", 1, 10, 100, -30),
    body("w2", "W2", "MOON", "-", 1, 20, 200, -20),
    body("w3", "W3", "MOON", "-", 1, 30, 300, -10),
    body("w4", "W4", "MOON", "-", 1, 40, 400, 0),
    "WINDOW radius 10 40",
    "WINDOW distance 100 100",
    "WINDOW year -30 -10",
    "WINDOW year 0 0",
    "WINDOW radius 11 19",
    "WINDOW year -20 -10",
    "WINDOW orbit 2 1",
    "WINDOW speed 1 2",
], "Window scans with odd/even medians and empty selections")

add_case("09_func_stats_median", "functional", [
    body("s1", "S1", "MOON", "-", 1, 10, 1, 2000),
    body("s2", "S2", "MOON", "-", 1, 20, 2, 2000),
    body("s3", "S3", "COMET", "-", 1, 30, 100, 2000),
    body("s4", "S4", "COMET", "-", 1, 40, 1000, 2000),
    "STATS",
    "DEL s1",
    "STATS",
    "TOPK radius 2",
    "DEL s2", "DEL s3", "DEL s4",
    "STATS",
], "Median floor behaviour, kind tally and deepest tie-break")

add_case("10_func_undo_chain", "functional", [
    "ADD a A0 PLANET - 1 10 100 2000",
    "ADD b B0 MOON a 2 20 200 2001",
    "UPDATE a name A1",
    "UPDATE a distance_km 555",
    "UPDATE b parent -",
    "DEL b",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "LIST",
    "STATS",
], "Stacked inverse replay until the history drains")

add_case("11_edge_empty", "boundary", ["", "   ", "\t", "  \t "], "Whitespace-only stdin")

add_case("12_edge_thresholds", "boundary", [
    body("t1", "T1", "PLANET", "-", 1, 1, 0, 1000000000000),
    "ADD t2 T2 PLANET - 0 1 0 0",
    "ADD t3 T3 PLANET - 1 0 0 0",
    "ADD t4 T4 PLANET - 1 1 -1 0",
    body("t5", "T5", "PLANET", "-", 1, 1, 0, -1000000000000),
    "ADD t6 T6 PLANET - 1 1 0 -1000000000001",
    "ADD t7 T7 PLANET - 1000000000000 1 0 0",
    "TOPK radius 100",
    "TOPK radius 101",
    "TOPK radius 0",
    "SIM t7 999999999999",
    "WINDOW year -1000000000000 -1000000000",
    "WINDOW distance 0 0",
    "LIST",
], "Exact inclusivity and integer magnitude boundaries")

add_case("13_edge_zero_neg_extremes", "boundary", [
    body("zero", "Zero", "ASTEROID", "-", 1, 1, 0, 0),
    body("neg", "Neg", "COMET", "-", 2, 2, 0, -1000000000000),
    body("big", "Big", "PLANET", "-", 1000000000000, 999999999999, 0, 1000000000000),
    "WINDOW year -1000000000000 0",
    "WINDOW distance 0 0",
    "STATS",
    "SIM big 1000000000000",
    "SIM neg 0",
    "TOPK year 3",
], "Zero distances, negative years and huge values")

add_case("14_edge_single_and_ties", "boundary", [
    body("only", "Only", "DWARF", "-", 5, 50, 500, 2000),
    "STATS", "LIST", "TOPK radius 5", "PATH only", "SIM only 7",
    body("alpha", "Alpha", "MOON", "-", 1, 7, 70, 2000),
    body("beta", "Beta", "MOON", "-", 1, 7, 70, 2000),
    "TOPK radius 2", "STATS", "WINDOW radius 7 7",
], "Single-record registry then root depth ties")

add_case("15_cf_early_exits", "control_flow", [
    "add lower Lower MOON - 1 1 1 1",
    "ADD lower Lower MOON - 1 1 1 1 extra",
    "ADD bad! Bad MOON - 1 1 1 1",
    "ADD n1 Wrong STAR - 1 1 1 1",
    "ADD n2 NoParent MOON ghost 1 1 1 1",
    "ADD ok1 Ok PLANET - 1 10 100 2000",
    "ADD ok2 Ok2 MOON ok1 2 20 200 2001",
    "UPDATE ok2 name",
    "UPDATE ok2 name Ok2b",
    "TOPK",
    "WINDOW radius 1",
    "SIM",
    "PATH",
    "STATS extra",
    "QUIT",
    "ADD never Never PLANET - 1 1 1 1",
], "Guard clauses that must return before mutating or looping")

add_case("16_cf_loop_continue_break", "control_flow", [
    "ADD root Root PLANET - 1 100 0 2000",
] + [body("m%d" % i, "M%d" % i, "MOON", "root", i + 1, 10 + i, 100 + i * 7, 2000 + i) for i in range(12)] + [
    "LIST PARENT root",
    "WINDOW radius 13 15",
    "WINDOW radius 100 200",
    "TOPK radius 2",
    "TOPK distance 4",
    "STATS",
    "DEL m0", "DEL m1", "DEL m2", "DEL m3", "DEL m4", "DEL m5",
    "DEL m6", "DEL m7", "DEL m8", "DEL m9", "DEL m10", "DEL m11",
    "LIST",
    "STATS",
], "Filtering loops that skip, break early and keep scanning")

add_case("17_err_syntax_args", "error_handling", [
    "ADD", "ADD a", "ADD a A", "ADD a A MOON", "ADD a A MOON - 1 1 1",
    "UPDATE", "UPDATE a", "UPDATE a name", "DEL", "DEL a b",
    "LIST KIND", "LIST PARENT", "LIST KIND MOON extra", "TOPK", "TOPK radius",
    "SIM", "SIM a", "PATH", "PATH a b", "WINDOW", "WINDOW radius 1",
    "WINDOW radius 1 2 3", "UNDO now", "STATS now", "QUIT now",
], "Arity and token-shape failures on every command")

add_case("18_err_domain_recovery", "error_handling", [
    "ADD a A MOON - 1 1 1 1",
    "ADD a Dup MOON - 1 1 1 1",
    "ADD b B STAR - 1 1 1 1",
    "ADD c C MOON ghost 1 1 1 1",
    "UPDATE a nope 1",
    "UPDATE a kind STAR",
    "UPDATE a parent a",
    "UPDATE ghost name X",
    "DEL ghost",
    "ADD child Child MOON a 2 2 2 2",
    "DEL a",
    "UPDATE child parent child",
    "WINDOW radius 5 1",
    "TOPK nope 2",
    "ADD d D PLANET - 1 4 4 4",
    "LIST",
    "STATS",
], "Domain errors followed by valid recovery traffic")

add_case("21_edge_rewire", "boundary", [
    body("p1", "P1", "PLANET", "-", 1, 10, 10, 2000),
    body("p2", "P2", "PLANET", "-", 1, 20, 20, 2000),
    body("p3", "P3", "PLANET", "-", 1, 30, 30, 2000),
    "ADD c1 C1 MOON p1 1 5 5 2000",
    "UPDATE p2 parent p1",
    "UPDATE p3 parent p2",
    "UPDATE c1 parent p3",
    "PATH c1",
    "UPDATE p1 parent c1",
    "UPDATE p2 parent p3",
    "PATH c1",
    "LIST PARENT p1",
    "STATS",
], "Rewiring the hierarchy while keeping acyclicity")

add_case("22_err_metric_range", "error_handling", [
    body("a", "A", "MOON", "-", 3, 15, 150, -5),
    body("b", "B", "MOON", "-", 3, 15, 150, 5),
    "TOPK radius -1",
    "TOPK radius 101",
    "TOPK speed 2",
    "TOPK radius abc",
    "TOPK radius 9999999999999",
    "WINDOW speed 1 2",
    "WINDOW radius 20 10",
    "WINDOW radius -1000000000001 0",
    "WINDOW radius abc 10",
    "SIM a -5",
    "SIM a 9999999999999",
    "LIST",
], "Metric, range and limit diagnostics with recovery")

stress_adds = []
names = ["Kepler", "Galileo", "Cassini", "Hubble", "Newton", "Halley", "Borealis", "Titan"]
kinds = ["MOON", "PLANET", "DWARF", "COMET", "ASTEROID"]
for i in range(40):
    parent = "-" if i < 6 else "b%02d" % RNG.randrange(0, i)
    stress_adds.append(body("b%02d" % i, "%s%d" % (names[i % 8], i), kinds[i % 5],
                            parent, RNG.randrange(1, 5000), RNG.randrange(1, 90000),
                            RNG.randrange(0, 50000000), RNG.randrange(-4000, 2100)))

scale_lines = list(stress_adds)
for i in range(560):
    pick = RNG.randrange(0, 100)
    if pick < 34:
        bid = "b%02d" % RNG.randrange(0, 40)
        field = ["radius_km", "distance_km", "orbit_days", "discovered"][RNG.randrange(0, 4)]
        scale_lines.append("UPDATE %s %s %d" % (bid, field, RNG.randrange(1, 100000)))
    elif pick < 56:
        scale_lines.append("TOPK %s %d" % (["radius", "distance", "orbit", "year"][RNG.randrange(0, 4)],
                                           RNG.randrange(1, 12)))
    elif pick < 76:
        lo = RNG.randrange(0, 30000)
        scale_lines.append("WINDOW radius %d %d" % (lo, lo + RNG.randrange(0, 40000)))
    elif pick < 88:
        scale_lines.append("LIST KIND %s" % kinds[RNG.randrange(0, 5)])
    elif pick < 96:
        scale_lines.append("PATH b%02d" % RNG.randrange(0, 40))
    else:
        scale_lines.append("STATS")
scale_lines.append("STATS")
add_case("19_stress_scale", "stress", scale_lines, "560+ deterministic mixed operations over 40 bodies")

churn = [body("r%02d" % i, "R%d" % i, "PLANET", "-", 10 + i, 100 + i, i * 10, 2000 - i) for i in range(5)]
for i in range(280):
    nid = "n%03d" % i
    parent = "r%02d" % RNG.randrange(0, 5)
    churn.append(body(nid, "N%d" % i, "MOON", parent, RNG.randrange(1, 90),
                      RNG.randrange(1, 900), RNG.randrange(0, 9000), RNG.randrange(-100, 2100)))
    churn.append("UPDATE %s name N%dx" % (nid, i))
    if i % 3 == 0:
        churn.append("DEL %s" % nid)
    if i % 4 == 0:
        churn.append("UNDO")
    if i % 5 == 0:
        churn.append("LIST PARENT %s" % parent)
    if i % 7 == 0:
        churn.append("TOPK radius 3")
    if i % 9 == 0:
        churn.append("STATS")
churn.append("LIST")
add_case("20_stress_adversarial_churn", "stress", churn, "Interleaved churn, rollbacks and reads")

with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump({
        "schema_version": "2.0",
        "task_id": "p153_solar_system_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }, handle, indent=2)
    handle.write("\n")

print("generated %d cases" % len(CASES))
