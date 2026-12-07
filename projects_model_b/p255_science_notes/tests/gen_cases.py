"""Generate the deterministic Science Notes conformance corpus and manifest."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)


def create(book, subject, title):
    return f"CREATE book={book} subject={subject} title={title}"


def note(nid, book, kind, words, tags="-", bookmark=0, highlight=0):
    return (f"NOTE nid={nid} book={book} kind={kind} words={words} tags={tags} "
            f"bookmark={bookmark} highlight={highlight}")


def update(nid, **fields):
    tail = " ".join(f"{key}={value}" for key, value in fields.items())
    return f"UPDATE nid={nid} {tail}".rstrip()


def query(**fields):
    tail = " ".join(f"{key}={value}" for key, value in fields.items())
    return f"QUERY {tail}".rstrip()


def rollback(steps):
    return f"ROLLBACK steps={steps}"


def seed_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", [
        create("B1", "biology", "Cells"),
        note("N1", "B1", "text", 320, "cell,lab", 1, 1),
        query(mode="stats"),
        "EXIT",
    ], "Minimal notebook, note, and aggregate report."))
    cases.append(("02_smoke_workflow", "smoke", [
        create("B2", "chemistry", "Reactions"),
        note("N2", "B2", "diagram", 85, "redox", 0, 1),
        update("N2", words=140, tags="redox,energy", bookmark=1),
        query(mode="filter", book="B2", tag="redox"),
        "QUIT",
    ], "Create-update-filter workflow and clean quit."))
    cases.append(("03_func_create", "functional", [
        create("B3", "physics", "Mechanics"),
        create("B4", "astronomy", "Orbits"),
        create("B3", "physics", "Again"),
        query(mode="stats"),
    ], "Notebook registration, duplicate rejection, and book counts."))
    cases.append(("04_func_note", "functional", [
        create("B5", "geology", "Strata"),
        note("N4", "B5", "text", 0),
        note("N5", "B5", "image", 99, "fossil,rock", 1, 0),
        note("N6", "B5", "diagram", 250000, "section", 0, 0),
        query(mode="filter", book="B5", limit=20),
    ], "All note kinds, tag defaults, and extreme legal word counts."))
    cases.append(("05_func_update", "functional", [
        create("B6", "neuroscience", "Signals"),
        note("N7", "B6", "text", 50, "axon", 0, 0),
        update("N7", words=51),
        update("N7", tags="axon,dendrite", highlight=1),
        update("N7", bookmark=1),
        query(mode="filter", book="B6", sort="score_desc"),
    ], "Partial updates preserve unsupplied fields."))
    cases.append(("06_func_remove", "functional", [
        create("B7", "ecology", "FoodWebs"),
        note("N8", "B7", "image", 30, "web"),
        note("N9", "B7", "text", 31, "web"),
        "REMOVE nid=N8",
        "REMOVE nid=N8",
        query(mode="filter", book="B7", tag="web"),
    ], "Removal, repeated-removal error, and post-removal scan."))
    cases.append(("07_func_rollback_chain", "functional", [
        create("B8", "genetics", "DNA"),
        note("N10", "B8", "text", 10, "base"),
        note("N11", "B8", "text", 20, "base"),
        update("N10", words=77),
        rollback(2),
        query(mode="filter", book="B8", sort="words_desc"),
        rollback(5),
        query(mode="stats"),
    ], "Multi-step snapshot rollback and replay to base state."))
    cases.append(("08_func_filter_sort", "functional", [
        create("B9", "botany", "Leaves"),
        note("N13", "B9", "text", 60, "leaf,light", 0, 1),
        note("N12", "B9", "image", 60, "leaf", 1, 0),
        note("N14", "B9", "diagram", 60, "leaf,vein", 0, 0),
        query(mode="filter", book="B9", sort="words_asc", limit=2),
        query(mode="filter", book="B9", sort="score_desc"),
        query(mode="filter", kind="text", minwords=60, maxwords=60),
    ], "Equal words, score ordering, lexical ties, and range predicates."))
    cases.append(("09_func_top_leaderboard", "functional", [
        create("BA", "zoology", "Fauna"),
        note("NA", "BA", "text", 100, "mammal", 0, 0),
        note("NB", "BA", "image", 100, "bird", 1, 0),
        note("NC", "BA", "diagram", 101, "-", 0, 1),
        query(mode="top", limit=2),
        query(mode="top", book="BA", kind="diagram", limit=9),
    ], "Leaderboard score ties, cutoffs, and kind-scoped ranks."))
    cases.append(("10_func_stats", "functional", [
        create("BB", "biochem", "Enzymes"),
        create("BC", "biochem", "Lipids"),
        note("ND", "BB", "text", 11),
        note("NE", "BB", "text", 22),
        note("NF", "BC", "text", 90),
        query(mode="stats"),
        query(mode="stats", book="BB"),
    ], "Global and scoped integer statistics with subject rollup."))
    cases.append(("11_edge_empty", "boundary", [
        "",
        "   ",
        query(mode="filter"),
        query(mode="top"),
        query(mode="stats"),
        "EOF",
    ], "Empty protocol stream and zero-data reports."))
    cases.append(("12_edge_thresholds", "boundary", [
        create("BD", "optics", "Rays"),
        note("NG", "BD", "text", 0),
        note("NH", "BD", "text", 10),
        note("NI", "BD", "text", 20),
        query(mode="filter", book="BD", minwords=10, maxwords=10),
        query(mode="filter", book="BD", minwords=0, maxwords=9),
        query(mode="filter", book="BD", minwords=10, maxwords=20, limit=1),
        query(mode="filter", book="BD", minwords=3, maxwords=2),
    ], "Exact lower, upper, equal, and inverted range boundaries."))
    cases.append(("13_edge_zero_neg_extremes", "boundary", [
        create("BE", "quantum", "States"),
        note("NJ", "BE", "text", 0, "-", 0, 0),
        note("NK", "BE", "text", 250000, "limit"),
        note("NL", "BE", "text", -1),
        note("NM", "BE", "text", 250001),
        update("NJ", words=250000),
        query(mode="top", limit=5),
    ], "Zero, maximum, negative, and overflow word boundaries."))
    cases.append(("14_edge_single_and_ties", "boundary", [
        create("BF", "optics", "Prism"),
        note("NN", "BF", "image", 42, "tie", 1, 0),
        note("NO", "BF", "text", 40, "tie", 0, 1),
        query(mode="filter", sort="score_desc", tag="tie"),
        query(mode="top", limit=20),
        rollback(1),
        query(mode="stats"),
    ], "Single-score tie chain and rollback to a singleton."))
    cases.append(("15_cf_early_exits", "control_flow", [
        "EXIT noise=1",
        create("BG", "mathematics", "Proofs"),
        query(mode="filter", limit=0),
        "QUIT extra=1",
        "QUIT",
        note("NP", "BG", "text", 3),
    ], "Argument guard on stop words and short-circuit termination."))
    cases.append(("16_cf_loop_continue_break", "control_flow", [
        create("BH", "computer_science", "Graphs"),
        "NOTE nid=NQ book=BH kind=tree words=4",
        note("NQ", "BH", "text", 4, "node"),
        note("NR", "BH", "image", 8, "edge", 1, 1),
        query(mode="filter", book="BH", kind="image"),
        "REMOVE nid=NS",
        "REMOVE nid=NQ",
        query(mode="filter", book="BH", sort="nid_asc"),
    ], "Error branches continue through alternating command paths."))
    cases.append(("17_err_syntax_args", "error_handling", [
        "CREATE",
        "CREATE book=BI subject=space",
        "CREATE book=BI subject=space title=Odyssey extra=1",
        "QUERY mode=unknown",
        "ROLLBACK steps=no",
        query(mode="filter", minwords=5, maxwords=1),
        query(mode="stats"),
    ], "Missing, malformed, unknown-key, and invalid-enum arguments."))
    cases.append(("18_err_domain_recovery", "error_handling", [
        create("BJ", "marine", "Reefs"),
        "NOTE nid=NT book=BJ kind=sonar words=7",
        "NOTE nid=NT book=BJ kind=text words=abc",
        "NOTE nid=NT book=BJ kind=text words=7 tags=a,a",
        note("NT", "BJ", "text", 7, "coral"),
        "NOTE nid=NT book=BJ kind=text words=9",
        "UPDATE nid=NU words=3",
        "REMOVE nid=NV",
        "ROLLBACK steps=-2",
        query(mode="filter", book="BJ"),
    ], "Semantic failures followed by valid recovery mutations."))
    return cases


def scale_case():
    commands = [create(f"B{i}", f"subject{i}", f"field{i}") for i in range(1, 5)]
    kinds = ("text", "image", "diagram")
    for index in range(300):
        tags = f"t{index % 9},s{index % 17}" if index % 3 else "-"
        commands.append(note(f"N{index:04d}", f"B{index % 4 + 1}", kinds[index % 3],
                             RNG.randrange(0, 401), tags, index % 2, (index // 2) % 2))
    for index in range(150):
        commands.append(update(f"N{index:04d}", words=RNG.randrange(0, 801),
                        tags=f"u{index % 7},v{index % 11}"))
    for index in range(100):
        commands.append(query(mode="filter", book=f"B{index % 4 + 1}",
                        minwords=index % 50, sort="score_desc", limit=12))
    for index in range(50):
        commands.append(f"REMOVE nid=N{index:04d}")
    commands.extend([query(mode="top", limit=15), query(mode="stats"),
                     rollback(7), query(mode="stats"), "EXIT"])
    return commands


def churn_case():
    commands = [create(f"C{i}", f"topic{i}", f"volume{i}") for i in range(1, 4)]
    kinds = ("text", "image", "diagram")
    for index in range(120):
        commands.append(note(f"M{index:04d}", f"C{index % 3 + 1}", kinds[index % 3],
                             RNG.randrange(1, 220), f"c{index % 5}", index % 2, 0))
    for index in range(160):
        if index % 4 == 3:
            commands.append(query(mode="filter", book=f"C{index % 3 + 1}",
                                  tag=f"c{index % 5}", limit=8))
        else:
            commands.append(update(f"M{index % 120:04d}", words=RNG.randrange(0, 300),
                            highlight=index % 2))
    for index in range(60):
        commands.append(f"REMOVE nid=M{index:04d}")
    for index in range(60):
        commands.append(rollback((1, 2, 5, 10, 0, 3)[index % 6]))
        if index % 7 == 0:
            commands.append(query(mode="stats", book=f"C{index % 3 + 1}"))
    commands.extend([query(mode="top", limit=10), "EXIT"])
    return commands


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = seed_cases()
    cases.append(("19_stress_scale", "stress", scale_case(), "608 deterministic commands across 300 notes."))
    cases.append(("20_stress_adversarial_churn", "stress", churn_case(),
                  "Interleaved create, mutate, remove, rollback, and query cycles."))
    entries = []
    for name, tag, commands, description in cases:
        path = os.path.join(CASES, name + ".in")
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write("\n".join(commands) + "\n")
        entries.append({
            "id": name, "tag": tag, "in_file": f"cases/{name}.in",
            "out_file": f"cases/{name}.out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description,
        })
    manifest = {"schema_version": "2.0", "task_id": "p255_science_notes",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
