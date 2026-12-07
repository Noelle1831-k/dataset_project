"""Deterministic case generator for the Science Concept Visualizer suite.

Run with a fixed seed only; no wall-clock or external state is consulted.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
DOMAINS = ("ATOM", "ECO", "CHEM", "ASTRO")
TAGS = ("-", "energy", "water", "bond", "orbit,energy", "star,orbit")
FIELDS = ("duration", "layers", "complexity", "title", "tags", "domain")


def scene_line(sid, domain="ATOM", title="orbit", dur=1000, layers=3,
               comp=500, tags="-"):
    return "ADD %s %s %s %d %d %d %s" % (sid, domain, title, dur, layers,
                                          comp, tags)


def make_case(cid, tag, description, lines, with_quit=True):
    text = "\n".join(lines)
    if with_quit:
        text += "\nQUIT\n"
    else:
        text += "\n"
    return {
        "id": cid,
        "tag": tag,
        "description": description,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "text": text,
    }


def smoke_and_functional_cases():
    cases = []
    cases.append(make_case("01_smoke_basic", "smoke", "Three adds, query, rank and stats", [
        "# smoke: basic catalog",
        "",
        scene_line("atom_h", "ATOM", "hydrogen", 1200, 3, 420, "energy,orbit"),
        scene_line("eco_p", "ECO", "pond", 5400, 8, 8200, "water"),
        scene_line("chem_w", "CHEM", "water", 2400, 4, 1500, "water,bond"),
        "QUERY * 0 999999 -",
        "RANK * 3 complexity",
        "STATS *",
    ]))
    cases.append(make_case("02_smoke_workflow", "smoke", "Mutation, link, delete and undo loop", [
        scene_line("a1", "ATOM", "fusion", 3000, 5, 600, "energy"),
        scene_line("b1", "ECO", "reef", 8000, 7, 900, "water"),
        scene_line("c1", "ASTRO", "comet", 15000, 2, 300, "-"),
        "UPD a1 duration 4500",
        "LINK a1 b1 12",
        "QUERY ATOM 0 5000 energy",
        "DEL b1",
        "STATS *",
        "UNDO 1",
        "STATS *",
        "RANK * 2 degree",
    ]))
    cases.append(make_case("03_func_add_update", "functional", "Every updatable field and revision growth", [
        scene_line("cell_1", "ATOM", "cell", 500, 2, 100, "energy"),
        "UPD cell_1 duration 900",
        "UPD cell_1 layers 6",
        "UPD cell_1 complexity 9500",
        "UPD cell_1 title nucleus",
        "UPD cell_1 tags energy,bond",
        "UPD cell_1 domain CHEM",
        "QUERY CHEM 0 900 bond",
        "STATS CHEM",
        "UPD cell_1 duration 5000",
        "STATS CHEM",
        "QUERY ATOM 0 999999 -",
    ]))
    cases.append(make_case("04_func_delete_undo", "functional", "Deletes are restored in reverse order", [
        scene_line("k1", "ATOM", "alpha", 1100, 1, 10, "-"),
        scene_line("k2", "ATOM", "beta", 1200, 2, 20, "-"),
        scene_line("k3", "ATOM", "gamma", 1300, 3, 30, "-"),
        scene_line("k4", "ECO", "delta", 1400, 4, 40, "water"),
        scene_line("k5", "ECO", "epsilon", 1500, 5, 50, "water"),
        "DEL k2",
        "DEL k4",
        "QUERY * 0 999999 -",
        "UNDO 1",
        "QUERY * 0 999999 -",
        "UNDO 1",
        "STATS *",
        "UNDO 1",
        "STATS ECO",
    ]))
    cases.append(make_case("05_func_query_filters", "functional", "Domain, inclusive window and tag combinations", [
        scene_line("q1", "ATOM", "ion", 100, 1, 5, "energy"),
        scene_line("q2", "ATOM", "bond", 5000, 2, 50, "bond"),
        scene_line("q3", "ATOM", "decay", 60000, 3, 500, "energy,bond"),
        scene_line("q4", "ECO", "marsh", 7200, 4, 700, "water"),
        scene_line("q5", "CHEM", "acid", 250, 5, 800, "water"),
        scene_line("q6", "ASTRO", "pulsar", 900000, 6, 900, "star"),
        "QUERY ATOM 0 60000 -",
        "QUERY ATOM 5000 60000 -",
        "QUERY ATOM 0 999999 energy",
        "QUERY * 100 5000 water",
        "QUERY ECO 0 999999 star",
        "QUERY * 800000 1000000 -",
    ]))
    cases.append(make_case("06_func_rank_ties", "functional", "Multi-key ranking with id tie-breaks", [
        scene_line("r1", "ATOM", "one", 4000, 3, 900, "-"),
        scene_line("r2", "ATOM", "two", 2000, 3, 900, "-"),
        scene_line("r3", "ATOM", "three", 4000, 5, 700, "-"),
        scene_line("r4", "ECO", "four", 1000, 9, 900, "water"),
        scene_line("r5", "ECO", "five", 8000, 1, 100, "water"),
        "RANK * 3 complexity",
        "RANK * 3 duration",
        "RANK * 3 layers",
        "RANK ATOM 2 complexity",
        "RANK * 99 complexity",
        "RANK ECO 1 duration",
    ]))
    cases.append(make_case("07_func_stats_aggregates", "functional", "Odd and even medians with integer floors", [
        scene_line("m1", "ATOM", "a", 300, 1, 10, "-"),
        scene_line("m2", "ATOM", "b", 500, 2, 20, "-"),
        scene_line("m3", "ATOM", "c", 700, 3, 30, "-"),
        scene_line("m4", "ECO", "d", 100, 4, 40, "water"),
        scene_line("m5", "ECO", "e", 200, 5, 50, "water"),
        scene_line("m6", "ECO", "f", 300, 6, 60, "water"),
        "STATS ATOM",
        "STATS ECO",
        "STATS *",
        "UPD m2 duration 1000",
        "STATS ATOM",
        "QUERY ATOM 300 700 -",
    ]))
    cases.append(make_case("08_func_link_degree", "functional", "Weighted edge replacement and degree ranking", [
        scene_line("x1", "ATOM", "a", 1000, 1, 10, "-"),
        scene_line("x2", "ATOM", "b", 1000, 1, 20, "-"),
        scene_line("x3", "ATOM", "c", 1000, 1, 30, "-"),
        "LINK x1 x2 5",
        "LINK x2 x1 7",
        "LINK x1 x2 5",
        "LINK x1 x2 9",
        "LINK x1 x1 3",
        "LINK x1 x3 1",
        "RANK * 3 degree",
        "STATS ATOM",
    ]))
    cases.append(make_case("09_func_revisions", "functional", "Revision counter survives update chains and undo", [
        scene_line("rev1", "PHYS", "invalid", 1000, 2, 3, "-"),
        scene_line("rev1", "ATOM", "alpha", 1000, 2, 3, "-"),
        "UPD rev1 title beta",
        "UPD rev1 title gamma",
        "UPD rev1 title delta",
        "UPD rev1 title epsilon",
        "UPD rev1 title zeta",
        "UPD rev1 title eta",
        "DEL rev1",
        "ADD rev1 ATOM theta 1200 2 4 -",
        "UPD rev1 title iota",
        "UNDO 1",
        "UNDO 1",
        "UPD rev1 title kappa",
    ]))
    cases.append(make_case("10_func_batch_undo", "functional", "Clamped multi-step undo restores snapshots", [
        scene_line("b1", "ATOM", "one", 1000, 1, 10, "-"),
        scene_line("b2", "ATOM", "two", 2000, 2, 20, "-"),
        scene_line("b3", "ATOM", "three", 3000, 3, 30, "-"),
        scene_line("b4", "ATOM", "four", 4000, 4, 40, "-"),
        scene_line("b5", "ATOM", "five", 5000, 5, 50, "-"),
        "UPD b1 layers 2",
        "UPD b2 layers 3",
        "UPD b3 layers 4",
        "UPD b4 layers 5",
        "UPD b5 layers 6",
        "UNDO 5",
        "QUERY * 0 999999 -",
        "UNDO 20",
        "STATS *",
    ]))
    return cases


def boundary_and_cf_cases():
    cases = []
    cases.append(make_case("11_edge_empty", "boundary", "Blank and comment-only input reaches EOF", [
        "",
        "   ",
        "# only comments here",
        "\t",
        "   # trailing comment",
    ], with_quit=False))
    cases.append(make_case("12_edge_thresholds", "boundary", "Exact inclusive thresholds for every numeric field", [
        scene_line("tlow", "ATOM", "low", 100, 1, 0, "-"),
        scene_line("thigh", "ATOM", "high", 600000, 64, 10000, "energy"),
        scene_line("tbad1", "ATOM", "short", 99, 1, 0, "-"),
        scene_line("tbad2", "ATOM", "long", 600001, 64, 0, "-"),
        scene_line("tbad3", "ATOM", "thin", 100, 0, 0, "-"),
        scene_line("tbad4", "ATOM", "thick", 100, 65, 0, "-"),
        scene_line("tbad5", "ATOM", "easy", 100, 1, 10001, "-"),
        "QUERY * 100 100 -",
        "QUERY * 600000 600000 -",
        "QUERY * 100 600000 -",
        "UPD tlow duration 99",
        "UPD tlow layers 65",
        "UPD thigh complexity 10000",
        "STATS *",
    ]))
    cases.append(make_case("13_edge_zero_neg_extremes", "boundary", "Zero, negative and overflowing integers", [
        "ADD z1 ATOM zero 0 1 0 -",
        "ADD z2 ATOM neg -5 1 0 -",
        "ADD z3 ATOM tiny 100 1 -1 -",
        "ADD z4 ATOM huge 999999999999999999999 1 0 -",
        scene_line("z5", "ATOM", "valid", 100, 1, 0, "-"),
        "QUERY * -100 100 -",
        "QUERY * -999999999999 999999999999 -",
        "QUERY * 0 0 -",
        "UPD z5 layers 0",
        "UPD z5 complexity -1",
        "UPD z5 duration 100",
        "STATS *",
    ]))
    cases.append(make_case("14_edge_single_and_ties", "boundary", "Single record with oversized rank request", [
        scene_line("solo", "ASTRO", "sol", 100000, 1, 7777, "star"),
        "RANK * 256 complexity",
        "RANK ASTRO 256 degree",
        "STATS ASTRO",
        "QUERY ASTRO 100000 100000 star",
        "DEL solo",
        "STATS ASTRO",
        "UNDO 1",
        "RANK * 1 duration",
    ]))
    cases.append(make_case("15_cf_early_exits", "control_flow", "Guard clauses, lowercase verbs and padded lines", [
        "   add  e1   ATOM  seed   4000  2  600  energy  ",
        "UpD e1 duration 4000",
        "ADD e1 ATOM dup 4000 2 600 energy",
        "ADD e2 ATOM bad",
        "upd e1 layers 3",
        "",
        "# comment before query",
        "   query  ATOM  0  9999  energy  ",
        "RaNk * 1 complexity",
        "QUIT done extra",
        scene_line("late", "ATOM", "never", 100, 1, 0, "-"),
        "STATS *",
    ]))
    cases.append(make_case("16_cf_loop_continue_break", "control_flow", "Filters skip records while scans continue", [
        scene_line("w1", "ATOM", "skip", 9000, 1, 100, "cold"),
        scene_line("w2", "ATOM", "keep", 1200, 2, 200, "energy"),
        scene_line("w3", "ECO", "skip", 1300, 3, 300, "cold"),
        scene_line("w4", "ECO", "keep", 1400, 4, 400, "water"),
        scene_line("w5", "CHEM", "keep", 1500, 5, 500, "bond"),
        scene_line("w6", "CHEM", "skip", 16000, 6, 600, "cold"),
        "QUERY * 1000 2000 energy",
        "QUERY * 1000 2000 water",
        "QUERY * 1000 2000 bond",
        "RANK * 4 complexity",
        "UPD w1 tags energy",
        "QUERY * 0 2000 energy",
        "UPD w3 tags water,bond",
        "RANK * 2 degree",
        "STATS *",
    ]))
    cases.append(make_case("17_err_syntax_args", "error_handling", "Bad verbs, arity, ids, numbers and fields", [
        "FLY x y",
        "ADD",
        "ADD bad1 ATOM onlytitle",
        "ADD a1 ATOM ok 1000 1 10 - extra",
        "ADD @bad ATOM title 1000 1 10 -",
        "ADD b1 BIO title 1000 1 10 -",
        "ADD c1 ATOM title 12x 1 10 -",
        "ADD d1 ATOM title 1000 1 10 a,,b",
        "UPD",
        "UPD a1",
        "UPD a1 color 5",
        "UPD a1 duration 10",
        "DEL a1 a2",
        "UNDO abc",
        "UNDO 65",
        "QUERY",
        "QUERY ATOM 0 1000 - extra",
        "RANK * 0 complexity",
        "RANK * 2 mystery",
        "STATS * extra",
        scene_line("a1", "ATOM", "ok", 1000, 1, 10, "-"),
        "QUERY * 0 1000 -",
        "STATS *",
    ]))
    cases.append(make_case("18_err_domain_recovery", "error_handling", "Every domain error followed by valid recovery", [
        "UPD ghost duration 1000",
        "DEL ghost",
        "LINK ghost a1 3",
        "UNDO 0",
        "UNDO 999",
        "UNDO -2",
        "QUERY * 10 5 -",
        "RANK BIO 2 complexity",
        "STATS BIO",
        "QUERY ATOM 0 1000 -",
        scene_line("a1", "ATOM", "first", 1000, 1, 10, "energy"),
        "ADD a1 ATOM second 1000 1 10 energy",
        "LINK a1 a1 5",
        "LINK a1 ghost 5",
        scene_line("a2", "ECO", "second", 2000, 2, 20, "water"),
        "LINK a1 a2 4",
        "LINK a1 a2 4",
        "UPD a1 tags energy,water",
        "QUERY * 0 3000 -",
        "RANK * 2 degree",
        "STATS *",
    ]))
    cases.append(make_case("21_func_cross_state", "functional", "Deletes cascade to edges and undo resurrects them", [
        scene_line("c1", "ATOM", "left", 1000, 1, 100, "energy"),
        scene_line("c2", "ATOM", "right", 2000, 2, 200, "energy"),
        scene_line("c3", "ECO", "third", 3000, 3, 300, "water"),
        "LINK c1 c2 11",
        "LINK c2 c3 5",
        "LINK c1 c3 2",
        "STATS *",
        "DEL c1",
        "STATS *",
        "RANK * 3 degree",
        "UNDO 1",
        "STATS *",
        "RANK * 3 degree",
        "UPD c2 domain ECO",
        "DEL c3",
        "UNDO 2",
        "QUERY ECO 0 999999 -",
    ]))
    cases.append(make_case("22_edge_tag_dedupe", "boundary", "Tag dedupe, limits and membership filters", [
        scene_line("g1", "CHEM", "mix", 1000, 1, 10, "a,a,b"),
        scene_line("g2", "CHEM", "full", 2000, 2, 20, "t1,t2,t3,t4,t5,t6,t7,t8"),
        scene_line("g3", "CHEM", "overflow", 3000, 3, 30, "t1,t2,t3,t4,t5,t6,t7,t8,t9"),
        scene_line("g4", "CHEM", "empty", 4000, 4, 40, "-"),
        "QUERY CHEM 0 999999 a",
        "QUERY CHEM 0 999999 b",
        "QUERY CHEM 0 999999 t8",
        "QUERY CHEM 0 999999 t9",
        "QUERY CHEM 0 999999 -",
        "UPD g1 tags a,~bad",
        "STATS CHEM",
    ]))
    return cases


def stress_cases():
    cases = []
    lines = []
    ids = []
    for i in range(120):
        sid = "s%03d" % i
        ids.append(sid)
        lines.append(scene_line(
            sid, DOMAINS[i % 4], "sc%d" % i,
            100 + (i * 7919) % 500000,
            1 + (i * 13) % 64,
            (i * 3571) % 10001,
            TAGS[i % len(TAGS)]))
        choices = ["*", DOMAINS[i % 4]]
        for step in range(2):
            low = RNG.randrange(0, 300000)
            high = low + RNG.randrange(0, 400000)
            lines.append("QUERY %s %d %d %s" % (choices[(i + step) % 2], low,
                                                high, TAGS[i % len(TAGS)]))
        if i % 2 == 0:
            lines.append("RANK %s %d %s" % (choices[i % 2], 1 + i % 20,
                                            FIELDS[i % 4]))
        if i % 4 == 0:
            lines.append("STATS %s" % choices[i % 2])
        if i % 3 == 0:
            lines.append("UPD %s layers %d" % (sid, 1 + (i * 5) % 64))
    for i in range(5):
        lines.append("LINK s%03d s%03d %d" % (i * 2, i * 2 + 1, i + 1))
    for i in range(5):
        lines.append("UNDO 1")
        lines.append("STATS *")
    for i in range(5):
        lines.append("DEL s%03d" % (119 - i))
        lines.append("QUERY ATOM 0 600000 -")
    cases.append(make_case("19_stress_scale", "stress", "Five hundred deterministic catalog operations", lines))
    churn = []
    seen = []
    counter = 0
    for step in range(120):
        op = RNG.randrange(0, 6)
        if op == 0 or len(seen) == 0:
            sid = "ch%03d" % counter
            counter += 1
            seen.append(sid)
            churn.append(scene_line(sid, DOMAINS[step % 4], "c%d" % step,
                                    100 + (step * 1237) % 500000,
                                    1 + step % 64,
                                    (step * 7919) % 10001,
                                    TAGS[step % len(TAGS)]))
        elif op == 1:
            sid = seen[RNG.randrange(0, len(seen))]
            field = FIELDS[step % 4]
            churn.append("UPD %s %s %d" % (sid, field, 1 + (step * 17) % 60))
        elif op == 2:
            sid = seen[RNG.randrange(0, len(seen))]
            churn.append("DEL %s" % sid)
        elif op == 3:
            churn.append("UNDO %d" % (1 + step % 3))
        elif op == 4:
            low = RNG.randrange(0, 400000)
            churn.append("QUERY %s %d %d %s" % (
                DOMAINS[step % 4], low, low + 200000,
                TAGS[step % len(TAGS)]))
        else:
            churn.append("STATS %s" % DOMAINS[step % 4])
        churn.append("RANK * %d complexity" % (1 + step % 5))
        churn.append("QUERY * 0 600000 -")
        width = 1000 + step * 977
        churn.append("QUERY %s %d %d -" % (DOMAINS[step % 4], width, width + 50000))
        if step % 2 == 0:
            churn.append("STATS *")
        else:
            churn.append("RANK %s 2 degree" % DOMAINS[step % 4])
    cases.append(make_case("20_stress_adversarial_churn", "stress", "Interleaved add, update, delete and undo churn", churn))
    return cases


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    cases = smoke_and_functional_cases()
    cases += boundary_and_cf_cases()
    cases += stress_cases()
    cases.sort(key=lambda item: item["id"])
    entries = []
    for item in cases:
        with open(os.path.join(CASE_DIR, item["id"] + ".in"), "w") as handle:
            handle.write(item["text"])
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": item["in_file"],
            "out_file": item["out_file"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p330_science_concept_visualizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
