#!/usr/bin/env python3
"""Generate deterministic Culture Explorer inputs and manifest."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
MEDIA = ["book", "music", "art", "film"]
CULTURES = ["japan", "ghana", "brazil", "france", "india", "egypt"]

def write_case(case_id, tag, lines, desc):
    os.makedirs(CASES, exist_ok=True)
    with open(os.path.join(CASES, case_id + ".in"), "w", encoding="utf-8") as stream:
        stream.write("\n".join(lines) + "\n")
    return {"id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": desc}

def register(item_id, title, medium, culture, year, score):
    return "REGISTER {} {} {} {} {} {}".format(item_id, title, medium, culture, year, score)

def build():
    rng = random.Random(7777)
    cases = []
    cases.append(write_case("01_smoke_basic", "smoke", [
        "REPORT", register("a1", "Genji", "book", "japan", 1010, 88),
        "INSPECT a1", "LEADERBOARD 5", "FILTER * * 0", "REPORT", "EXIT"],
        "Empty report, one registration, inspect, rank, filter, report."))
    cases.append(write_case("02_smoke_workflow", "smoke", [
        register("w1", "Djembe", "music", "ghana", 1950, 91),
        register("w2", "Carmen", "music", "france", 1875, 84),
        register("w3", "Ajanta", "art", "india", 600, 95),
        "UPDATE w2 90 1880", "REMOVE w1", "ROLLBACK 2",
        "FILTER music * 85", "REPORT", "EXIT"],
        "Full CRUD plus a two-step rollback and filtered query."))
    cases.append(write_case("03_func_register_inspect", "functional", [
        register("b1", "Ulysses", "book", "france", 1922, 77),
        "INSPECT b1", "REGISTER b1 Copy book japan 2000 10",
        "REGISTER b2 Noh music japan 1400 91", "REPORT", "EXIT"],
        "Registration, duplicate rejection, and inspection."))
    cases.append(write_case("04_func_filter_branches", "functional", [
        register("f1", "Rashomon", "film", "japan", 1950, 96),
        register("f2", "BlackGirl", "film", "france", 1966, 82),
        register("f3", "Raag", "music", "india", 1960, 75),
        "FILTER film * 80", "FILTER * japan 90", "FILTER music india 0",
        "FILTER art * 0", "FILTER film france 83", "EXIT"],
        "Wildcard filters, empty branch, and threshold boundary."))
    cases.append(write_case("05_func_sorting_ties", "functional", [
        register("t3", "TieC", "book", "japan", 1990, 88),
        register("t1", "TieA", "book", "japan", 1980, 88),
        register("t2", "TieB", "book", "japan", 2000, 88),
        register("t4", "High", "book", "japan", 2020, 99),
        "LEADERBOARD 3", "FILTER book japan 0", "EXIT"],
        "Score ties resolve by id in listings and year then id in rank."))
    cases.append(write_case("06_func_rollback_chain", "functional", [
        register("r1", "One", "art", "egypt", 1200, 40),
        register("r2", "Two", "art", "egypt", 1300, 50),
        "UPDATE r1 60 1250", "UPDATE r2 70 1350", "REMOVE r2",
        "ROLLBACK 1", "INSPECT r2", "ROLLBACK 3", "REPORT", "EXIT"],
        "Repeated rollback restores exact pre-mutation states."))
    cases.append(write_case("07_func_cross_state", "functional", [
        register("x1", "Calypso", "music", "brazil", 1940, 65),
        register("x2", "Samba", "music", "brazil", 1955, 85),
        "UPDATE x1 90 1945", "FILTER music brazil 70", "REMOVE x1",
        "FILTER music brazil 70", "ROLLBACK 2", "FILTER music brazil 70",
        "REPORT", "EXIT"],
        "Queries observe updates, removals, and restoration."))
    cases.append(write_case("08_func_leaderboard_limits", "functional", [
        register("l1", "L1", "book", "india", 1900, 70),
        register("l2", "L2", "book", "india", 1950, 70),
        register("l3", "L3", "book", "india", 1940, 90),
        register("l4", "L4", "book", "india", 1945, 60),
        "LEADERBOARD 1", "LEADERBOARD 2", "LEADERBOARD 99", "EXIT"],
        "Top-K truncation and multi-key tie ordering."))
    cases.append(write_case("09_func_report_metrics", "functional", [
        register("m1", "M1", "film", "ghana", 2000, 10),
        register("m2", "M2", "film", "ghana", 2001, 20),
        register("m3", "M3", "film", "france", 2002, 30),
        register("m4", "M4", "film", "france", 2003, 41),
        "REPORT", "REMOVE m1", "REPORT", "ROLLBACK 1", "REPORT", "EXIT"],
        "Integer mean and median across even and odd counts."))
    cases.append(write_case("10_func_remove_inspect", "functional", [
        register("d1", "D1", "art", "egypt", 1000, 0),
        register("d2", "D2", "art", "egypt", 2100, 100),
        "INSPECT d1", "INSPECT d2", "REMOVE d2", "INSPECT d2", "REPORT",
        "ROLLBACK 1", "INSPECT d2", "EXIT"],
        "Extreme score endpoints, removal, and rollback."))
    cases.append(write_case("11_edge_empty", "boundary", [
        "REPORT", "FILTER * * 0", "FILTER book japan 100", "LEADERBOARD 10",
        "INSPECT ghost", "ROLLBACK 1", "EXIT"],
        "Queries and rollback on a completely empty catalog."))
    cases.append(write_case("12_edge_thresholds", "boundary", [
        register("e0", "Zero", "music", "egypt", 1000, 0),
        register("e1", "One", "music", "egypt", 1001, 1),
        register("e50", "Fifty", "music", "egypt", 1500, 50),
        register("e99", "NinetyNine", "music", "egypt", 2099, 99),
        register("e100", "Hundred", "music", "egypt", 2100, 100),
        "FILTER music egypt 0", "FILTER music egypt 1", "FILTER music egypt 50",
        "FILTER music egypt 51", "FILTER music egypt 100", "EXIT"],
        "Exact score endpoints and just-outside thresholds."))
    cases.append(write_case("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER z1 Z book japan 999 10", "REGISTER z2 Z book japan 2101 10",
        "REGISTER z3 Z book japan 1000 -1", "REGISTER z4 Z book japan 1000 101",
        "REGISTER z5 Z scroll japan 1000 50", "UPDATE z5 -1 1000",
        "UPDATE z5 0 999", "LEADERBOARD 0", "FILTER * * -1", "EXIT"],
        "Negative values and both numeric domain extremes are rejected."))
    cases.append(write_case("14_edge_single_and_ties", "boundary", [
        register("s1", "Only", "book", "ghana", 2000, 50),
        "LEADERBOARD 1", "LEADERBOARD 2", "REPORT",
        register("s2", "Same", "book", "ghana", 2000, 50),
        "LEADERBOARD 2", "FILTER * * 50", "EXIT"],
        "Single entity, exact tie, and over-large K."))
    cases.append(write_case("15_cf_early_exits", "control_flow", [
        "REPORT", "EXIT", "REGISTER late Late book japan 2000 99",
        "REPORT", "INSPECT late"], "EXIT short-circuits trailing commands."))
    cases.append(write_case("16_cf_loop_continue_break", "control_flow", [

        "", "   ", "REPORT", "BOGUS thing", register("c1", "Flow", "film", "india", 1999, 77),
        "UPDATE c1 78 2000", "FILTER film india 78", "ROLLBACK 1", "QUIT",
        register("ignored", "Nope", "book", "japan", 2000, 1)],
        "Blank lines continue, invalid lines recover, QUIT stops the loop."))
    cases.append(write_case("17_err_syntax_args", "error_handling", [
        "WAT", "REGISTER only two", "REGISTER e1 T book japan 2000",
        "REGISTER e2 T book japan 2000 101", "UPDATE e2 50 2000",
        "UPDATE e2 50 2000 extra", "REMOVE", "ROLLBACK", "ROLLBACK 0",
        register("e2", "Valid", "book", "japan", 2000, 50), "INSPECT e2", "EXIT"],
        "Syntax, arity, and type errors followed by valid recovery."))
    cases.append(write_case("18_err_domain_recovery", "error_handling", [
        "UPDATE ghost 50 2000", "REMOVE ghost", "INSPECT ghost", "ROLLBACK 5",
        register("ok1", "Recovered", "art", "france", 1800, 62),
        "UPDATE ok1 70 1850", "FILTER art france 63", "REMOVE ok1",
        "ROLLBACK 2", "FILTER art france 63", "REPORT", "EXIT"],
        "Unknown ids and empty history recover without corrupting state."))
    stress = []
    for number in range(650):
        item_id = "st{}".format(number % 320)
        if number % 11 == 0:
            stress.append("FILTER {} * {}".format(MEDIA[rng.randrange(4)], rng.randrange(0, 101)))
        elif number % 17 == 0:
            stress.append("LEADERBOARD {}".format(rng.randrange(1, 20)))
        elif number % 23 == 0:
            stress.append("ROLLBACK {}".format(rng.randrange(1, 6)))
        elif number % 7 == 0:
            stress.append("UPDATE {} {} {}".format(item_id, rng.randrange(0, 101), rng.randrange(1000, 2101)))
        elif number % 13 == 0:
            stress.append("REMOVE " + item_id)
        else:
            stress.append(register(item_id, "T" + str(number), MEDIA[rng.randrange(4)],
                CULTURES[rng.randrange(6)], rng.randrange(1000, 2101), rng.randrange(0, 101)))
    stress.append("REPORT")
    stress.append("EXIT")
    cases.append(write_case("19_stress_scale", "stress", stress,
        "650 deterministic churn commands over a bounded id space."))
    churn = []
    for number in range(600):
        item_id = "ch{}".format(number % 80)
        mode = number % 10
        if mode < 3:
            churn.append(register(item_id, "C" + str(number), MEDIA[(number + 1) % 4],
                CULTURES[(number + 3) % 6], 1000 + (number % 1101), number % 101))
        elif mode < 7:
            churn.append("UPDATE {} {} {}".format(item_id, (number * 19) % 101,
                1000 + (number * 7) % 1101))
        elif mode == 7:
            churn.append("REMOVE " + item_id)
        elif mode == 8:
            churn.append("ROLLBACK " + str(1 + number % 4))
        else:
            churn.append("FILTER " + MEDIA[number % 4] + " * " + str(number % 80))
    churn.extend(["LEADERBOARD 12", "REPORT", "EXIT"])
    cases.append(write_case("20_stress_adversarial_churn", "stress", churn,
        "Interleaved create/update/remove/rollback/query cycles."))
    return cases

def main():
    cases = build()
    manifest = {"schema_version": "2.0", "task_id": "p486_culture_explorer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as stream:
        json.dump(manifest, stream, indent=2)
        stream.write("\n")
    print("generated", len(cases), "cases")

if __name__ == "__main__":
    main()
