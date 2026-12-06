"""Deterministic generator for the NoteGraph semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

COLORS = ["red", "blue", "green", "amber", "violet"]
WORDS = ["alpha", "beta", "gamma", "delta", "theta", "kappa", "sigma", "omega"]


def cases_root():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    return CASES


SUITE = []


def add(case_id, tag, description, body):
    if isinstance(body, list):
        text = "\n".join(body)
        if text:
            text += "\n"
    else:
        text = body
    SUITE.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text,
    })


def node_line(nid, title, color, weight):
    return "NODE %s %s %s %d" % (nid, title, color, weight)


def edge_line(src, dst, label, weight):
    return "EDGE %s %s %s %d" % (src, dst, label, weight)


def smoke_cases():
    add("01_smoke_basic", "smoke", "Two nodes, one edge, path and stats", [
        node_line("a", "Alpha", "red", 10),
        node_line("b", "Beta", "blue", 20),
        edge_line("a", "b", "link", 5),
        "PATH a b",
        "STATS",
        "TOP 3",
    ])
    add("02_smoke_workflow", "smoke", "Create, mutate, undo and re-query", [
        node_line("root", "Root", "amber", 50),
        node_line("idea", "Idea", "green", 30),
        node_line("note", "Note", "violet", 70),
        edge_line("root", "idea", "spawns", 4),
        edge_line("idea", "note", "details", 6),
        "PATH root note",
        "DELEDGE root idea",
        "PATH root note",
        "UNDO",
        "PATH root note",
        "TOP 2",
    ])


def functional_cases():
    add("03_func_node_crud", "functional", "Node creation with duplicate and bad-field guards", [
        node_line("a", "Alpha", "red", 10),
        node_line("b", "Beta", "blue", 0),
        node_line("a", "Again", "green", 20),
        node_line("c", "Gamma", "pink", 5),
        node_line("d", "Delta", "amber", 1001),
        node_line("e", "Epsilon", "violet", 999),
        "TOP 10",
        "STATS",
    ])
    add("04_func_edge_crud", "functional", "Edge creation, self loop guard, deletion and re-add", [
        node_line("a", "Alpha", "red", 1),
        node_line("b", "Beta", "blue", 2),
        node_line("c", "Gamma", "green", 3),
        edge_line("a", "b", "one", 7),
        edge_line("a", "b", "two", 9),
        edge_line("a", "a", "self", 1),
        edge_line("a", "zz", "miss", 2),
        "DELEDGE a b",
        "DELEDGE a b",
        edge_line("b", "c", "two", 3),
        "PATH a c",
        "STATS",
    ])
    add("05_func_delnode_incident", "functional", "Delete node and count every incident edge", [
        node_line("hub", "Hub", "amber", 40),
        node_line("x", "Xray", "red", 10),
        node_line("y", "Yankee", "blue", 20),
        node_line("z", "Zulu", "green", 30),
        edge_line("hub", "x", "to_x", 1),
        edge_line("hub", "y", "to_y", 2),
        edge_line("z", "hub", "to_hub", 3),
        edge_line("x", "y", "side", 4),
        "DELNODE hub",
        "DELNODE hub",
        "PATH z x",
        "STATS",
        "TOP 9",
    ])
    add("06_func_path_weighted", "functional", "Direct heavy edge loses to a cheap two-hop route", [
        node_line("s", "Start", "red", 1),
        node_line("m", "Middle", "blue", 2),
        node_line("t", "Target", "green", 3),
        edge_line("s", "t", "direct", 90),
        edge_line("s", "m", "short", 4),
        edge_line("m", "t", "short", 5),
        "PATH s t",
        "DELEDGE s m",
        "PATH s t",
        "UNDO",
        "PATH s t",
        "PATH s s",
    ])
    add("07_func_path_tiebreak", "functional", "Equal cost and hops resolved by lexicographic ids", [
        node_line("a", "A", "red", 1),
        node_line("b", "B", "blue", 1),
        node_line("c", "C", "green", 1),
        node_line("m", "M", "amber", 1),
        node_line("z", "Z", "violet", 1),
        edge_line("a", "b", "p", 5),
        edge_line("b", "z", "p", 5),
        edge_line("a", "c", "p", 5),
        edge_line("c", "z", "p", 5),
        edge_line("a", "m", "p", 5),
        edge_line("m", "z", "p", 11),
        "PATH a z",
        "DELEDGE a b",
        "PATH a z",
        "UNDO",
        "PATH a z",
    ])
    add("08_func_top_ranking", "functional", "Ranking by indegree, weight and id tie-breaks", [
        node_line("n1", "One", "red", 10),
        node_line("n2", "Two", "blue", 10),
        node_line("n3", "Three", "green", 90),
        node_line("n4", "Four", "amber", 90),
        node_line("n5", "Five", "violet", 5),
        edge_line("n1", "n3", "e", 1),
        edge_line("n1", "n4", "e", 1),
        edge_line("n2", "n3", "e", 1),
        edge_line("n2", "n4", "e", 1),
        edge_line("n5", "n4", "e", 1),
        "TOP 10",
        "TOP 2",
        "TOP 1",
    ])
    add("09_func_stats_components", "functional", "Weak components, median and isolated counters", [
        node_line("a1", "A1", "red", 4),
        node_line("a2", "A2", "red", 8),
        node_line("a3", "A3", "red", 15),
        node_line("b1", "B1", "blue", 16),
        node_line("b2", "B2", "blue", 23),
        node_line("iso", "Iso", "green", 42),
        edge_line("a1", "a2", "e", 1),
        edge_line("a2", "a3", "e", 1),
        edge_line("b1", "b2", "e", 1),
        "STATS",
        "DELNODE iso",
        "STATS",
        "UNDO",
        "STATS",
    ])
    add("10_func_undo_chain", "functional", "Mixed mutations replayed in strict stack order", [
        node_line("a", "Alpha", "red", 10),
        node_line("b", "Beta", "blue", 20),
        edge_line("a", "b", "ab", 5),
        edge_line("b", "a", "ba", 6),
        "UNDO",
        "UNDO",
        "UNDO",
        "TOP 5",
        "STATS",
        node_line("c", "Gamma", "green", 30),
        "UNDO",
        "UNDO",
        "STATS",
    ])
    add("21_func_undo_deep", "functional", "Undo the entire history then hit the empty guard", [
        node_line("a", "Alpha", "red", 5),
        node_line("b", "Beta", "blue", 6),
        node_line("c", "Gamma", "green", 7),
        edge_line("a", "b", "e", 1),
        edge_line("b", "c", "e", 1),
        edge_line("c", "a", "e", 1),
        "DELNODE b",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "PATH a c",
        "TOP 4",
    ])
    add("22_edge_long_ids", "boundary", "Maximum length identifiers accepted, oversize rejected", [
        "NODE abcdefghijklmnop Txxxxxxxxxxxxxxxxxxxxxxx red 100",
        node_line("abcdefghijklmnop", "T", "amber", 100),
        "NODE abcdefghijklmnopq T17green 5",
        node_line("short", "S", "blue", 50),
        edge_line("abcdefghijklmnop", "short", "abcdefghijklmnop", 3),
        "PATH abcdefghijklmnop short",
        "TOP 2",
        "STATS",
    ])


def boundary_cases():
    add("11_edge_empty", "boundary", "Empty and whitespace-only input produce no output", "")
    add("12_edge_thresholds", "boundary", "Weight range ends, k clamp and k zero", [
        node_line("lo", "Low", "red", 0),
        node_line("hi", "High", "blue", 1000),
        node_line("bad", "Bad", "green", 1001),
        edge_line("lo", "hi", "max", 1000),
        edge_line("hi", "lo", "min", 1),
        "TOP 0",
        "TOP 1",
        "TOP 2",
        "TOP 99",
        "PATH lo hi",
        "STATS",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Negative, zero-padded and oversized integers", [
        node_line("a", "Alpha", "red", -0),
        node_line("b", "Beta", "blue", -5),
        edge_line("a", "b", "neg", -1),
        edge_line("a", "b", "zero", 0),
        node_line("c", "Gamma", "green", 999999999999),
        "TOP -3",
        "STATS",
        "PATH a b",
    ])
    add("14_edge_single_and_ties", "boundary", "One node, identical keys and self path", [
        node_line("solo", "Solo", "violet", 77),
        "TOP 5",
        "PATH solo solo",
        "DELNODE solo",
        "STATS",
        "UNDO",
        "STATS",
    ])


def control_cases():
    add("15_cf_early_exits", "control_flow", "Quit terminates the stream and trailing text is ignored", [
        "STATS",
        node_line("a", "Alpha", "red", 1),
        "QUIT",
        node_line("b", "Beta", "blue", 2),
        edge_line("a", "b", "e", 1),
        "TOP 3",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Blank lines skipped while alternating add and remove", [
        "",
        node_line("a", "Alpha", "red", 1),
        "   ",
        node_line("b", "Beta", "blue", 2),
        "",
        edge_line("a", "b", "e", 1),
        "PATH a b",
        "DELEDGE a b",
        "",
        "PATH a b",
        "UNDO",
        "PATH a b",
        "DELNODE b",
        "   ",
        "DELNODE b",
        "UNDO",
        "TOP 5",
        "STATS",
    ])


def error_cases():
    add("17_err_syntax_args", "error_handling", "Wrong arity, unknown commands and junk tokens", [
        "NODE",
        "NODE onlyone",
        "NODE a Alpha red",
        "NODE a Alpha red 1 extra",
        "EDGE a b",
        "PATH a",
        "PATH a b c",
        "TOP",
        "TOP x",
        "TOP 2 3",
        "STATS now",
        "UNDO now",
        "FROBNICATE a b",
        "NODE !bad Title red 5",
        "NODE ok Title red 5",
        "STATS",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands", [
        "PATH ghost ghost",
        node_line("a", "Alpha", "red", 10),
        "PATH a ghost",
        "DELNODE ghost",
        "DELEDGE a ghost",
        "UNDO",
        node_line("b", "Beta", "blue", 20),
        edge_line("a", "b", "e", 4),
        "TOP 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "TOP 1",
    ])


def stress_cases():
    rng = random.Random(2026)
    ids = ["n%02d" % i for i in range(1, 41)]
    body = []
    for i in range(1, 41):
        body.append(node_line(ids[i - 1], "Node%02d" % i, COLORS[i % len(COLORS)], rng.randrange(0, 1001)))
    pairs = []
    for src in ids:
        for dst in ids:
            if src != dst:
                pairs.append((src, dst))
    for _ in range(320):
        src, dst = pairs[rng.randrange(0, len(pairs))]
        body.append(edge_line(src, dst, WORDS[rng.randrange(0, len(WORDS))], rng.randrange(1, 1001)))
    for _ in range(160):
        op = rng.randrange(0, 4)
        pair = pairs[rng.randrange(0, len(pairs))]
        node_id = ids[rng.randrange(0, len(ids))]
        if op == 0:
            body.append("PATH %s %s" % pair)
        elif op == 1:
            body.append("TOP %d" % rng.randrange(0, 12))
        elif op == 2:
            body.append("STATS")
        else:
            body.append("DELEDGE %s %s" % pair)
    for _ in range(60):
        body.append(node_line(ids[rng.randrange(0, len(ids))], "Re%s" % rng.randrange(1, 99),
                              COLORS[rng.randrange(0, len(COLORS))], rng.randrange(0, 1001)))
    body.append("STATS")
    body.append("TOP 8")
    add("19_stress_scale", "stress", "Large deterministic build with paths, ranks and stats",
        body[:700])

    churn = []
    for i in range(1, 26):
        churn.append(node_line("c%02d" % i, "Churn%02d" % i, COLORS[i % len(COLORS)], rng.randrange(0, 500)))
    for step in range(230):
        a = "c%02d" % rng.randrange(1, 27)
        b = "c%02d" % rng.randrange(1, 27)
        kind = step % 6
        if kind == 0:
            churn.append(edge_line(a, b, "step", rng.randrange(1, 61)))
        elif kind == 1:
            churn.append("DELEDGE %s %s" % (a, b))
        elif kind == 2:
            churn.append("UNDO")
        elif kind == 3:
            churn.append("PATH %s %s" % (a, b))
        elif kind == 4:
            churn.append("TOP %d" % rng.randrange(1, 7))
        else:
            churn.append("STATS")
    churn.append("UNDO")
    churn.append("TOP 10")
    churn.append("STATS")
    add("20_stress_adversarial_churn", "stress", "Interleaved add, delete, undo and query churn", churn)


def write_suite():
    root = cases_root()
    for case in SUITE:
        path = os.path.join(root, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p248_notegraph",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in SUITE:
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    out_path = os.path.join(HERE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(SUITE)


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    total = write_suite()
    print("generated %d cases" % total)


if __name__ == "__main__":
    main()
