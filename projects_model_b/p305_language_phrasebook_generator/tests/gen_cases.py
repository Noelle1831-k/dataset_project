#!/usr/bin/env python3
"""Generate the deterministic twenty-case phrasebook conformance suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)

META = []


def reg(book, level=2, goal="travel"):
    return "REGISTER id=%s level=%d goal=%s" % (book, level, goal)


def add(book, word="hello", cat="greet", level=1):
    return "ADD id=%s text=%s cat=%s level=%d" % (book, word, cat, level)


def quiz(book, pid=1, ok=1):
    return "QUIZ id=%s pid=%d ok=%d" % (book, pid, ok)


def update(book, level=None, goal=None):
    bits = ["UPDATE id=" + book]
    if level is not None:
        bits.append("level=%d" % level)
    if goal is not None:
        bits.append("goal=" + goal)
    return " ".join(bits)


def rank(top=5, category=None, level=None):
    bits = ["LEADERBOARD top=%d" % top]
    if category is not None:
        bits.append("category=" + category)
    if level is not None:
        bits.append("level=%d" % level)
    return " ".join(bits)


def case(name, tag, lines, description):
    path = CASES / (name + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    META.append({"id": name, "tag": tag,
                 "in_file": "cases/" + name + ".in",
                 "out_file": "cases/" + name + ".out",
                 "expected_exit_code": 0, "timeout_ms": 2000,
                 "description": description})


case("01_smoke_basic", "smoke", [
    reg("b1"), add("b1"), quiz("b1"), rank(2), "EXIT"
], "Register one book, add and drill a phrase, then rank it.")

case("02_smoke_workflow", "smoke", [
    reg("a1", 1, "study"), reg("b2", 4, "travel"),
    add("a1", "thanks", "greet"), add("b2", "menu", "dine", 2),
    update("b2", 5, "daily"), quiz("a1"), quiz("b2", 1, 0),
    "ROLLBACK n=1", "REMOVE id=b2", rank(5), "QUIT"
], "Exercise create, add, update, quiz, rollback and removal together.")

case("03_func_register_scan", "functional", [
    reg("z9", 3, "work"), reg("a1", 1, "study"), reg("m4", 5, "daily"),
    add("z9", "report", "help"), add("a1", "book", "shop", 3),
    add("m4", "taxi", "transit", 4), rank(10), rank(2, level=1)
], "Registration and multi-key scans across three proficiency levels.")

case("04_func_add_pids", "functional", [
    reg("p1", 2, "travel"), add("p1", "hello", "greet", 1),
    add("p1", "water", "dine", 2), add("p1", "bus", "transit", 3),
    add("p1", "open", "shop", 4), add("p1", "help", "help", 5),
    rank(1, category="dine")
], "Phrase ids increase and category filtering selects whole books.")

case("05_func_update_modes", "functional", [
    reg("u1", 1, "travel"), update("u1", level=4),
    update("u1", goal="work"), update("u1", 5, "daily"),
    "LEADERBOARD top=3", update("u1"), "UPDATE id=u1 level=6"
], "Field-selective updates, an empty update and an out-of-range update.")

case("06_func_quiz_ranking", "functional", [
    reg("q1"), reg("q2"), reg("q3"), add("q1", "one"), add("q2", "two"),
    add("q3", "three"), quiz("q1", 1, 1), quiz("q2", 1, 1),
    quiz("q2", 1, 0), quiz("q3", 1, 1), quiz("q3", 1, 0),
    quiz("q3", 1, 0), rank(5)
], "Correct/attempt ratios drive descending mastery and tie breaks.")

case("07_func_filters_topk", "functional", [
    reg("f1", 2, "travel"), reg("f2", 2, "study"), reg("f3", 4, "work"),
    add("f1", "hello", "greet"), add("f2", "hello", "greet"),
    add("f3", "tea", "dine"), quiz("f1", 1, 1), quiz("f2", 1, 0),
    rank(1, "greet"), rank(2, level=2), rank(50, "dine")
], "Category plus level filtering and top-k truncation.")

case("08_func_rollback_chain", "functional", [
    reg("r1", 1, "travel"), add("r1", "hello"), add("r1", "tea", "dine"),
    update("r1", 5, "daily"), quiz("r1"), "ROLLBACK n=3", rank(3),
    add("r1", "map", "transit"), "ROLLBACK n=2", rank(3)
], "A three-entry rollback chain followed by a fresh mutation.")

case("09_func_remove_restore", "functional", [
    reg("x1", 3, "study"), add("x1", "alpha", "greet", 2),
    add("x1", "beta", "shop", 4), "REMOVE id=x1 pid=1",
    "LEADERBOARD", "ROLLBACK n=1", "REMOVE id=x1",
    "ROLLBACK n=1", rank(5, "shop")
], "Phrase and whole-book deletion are both undone by snapshots.")

case("10_func_cross_state", "functional", [
    reg("c1", 2, "travel"), add("c1", "hello", "greet"),
    add("c1", "menu", "dine", 3), "REMOVE id=c1 pid=1",
    add("c1", "train", "transit", 2), quiz("c1", 3, 1),
    "ROLLBACK n=1", quiz("c1", 2, 1), rank(5, level=2)
], "Cross-command state where removal does not recycle phrase ids.")

case("11_edge_empty", "boundary", [
    "", "   ", "\t", "LEADERBOARD", "ROLLBACK n=1", "EXIT"
], "Blank lines are ignored and empty aggregates remain zero.")

case("12_edge_thresholds", "boundary", [
    reg("t1", 1, "travel"), reg("t2", 5, "work"),
    add("t1", "a1", "greet", 1), add("t2", "z5", "help", 5),
    quiz("t1", 1, 0), quiz("t2", 1, 1), rank(1, level=1),
    rank(50, level=5), "ROLLBACK n=100", rank(5)
], "Exact level and top bounds plus an over-deep rollback.")

case("13_edge_zero_neg_extremes", "boundary", [
    "LEADERBOARD top=0", "LEADERBOARD top=-3", "LEADERBOARD level=6",
    reg("e1", 5, "daily"), add("e1", "x", "greet", 5),
    "QUIZ id=e1 pid=1 ok=-1", "QUIZ id=e1 pid=1 ok=2",
    "REMOVE id=e1 pid=0", "ROLLBACK n=0", "ROLLBACK n=-2",
    quiz("e1", 1, 1), rank(1, level=5)
], "Zero, negative and just-over-boundary numeric arguments.")

case("14_edge_single_ties", "boundary", [
    reg("b3"), reg("b1"), reg("b2"), add("b3", "same", "greet"),
    add("b1", "same", "greet"), add("b2", "same", "greet"),
    rank(2), rank(50)
], "Identical scores fall back to ascending book id with an even median.")

case("15_cf_early_exits", "control_flow", [
    "EXIT clean=1", reg("k1", 2, "study"), add("k1", "word", "help", 3),
    rank(4), "QUIT clean=1", update("k1", 4, "work"), "QUIT"
], "Malformed exit lines are rejected while clean EXIT and QUIT stop the loop.")

case("16_cf_loop_continue_break", "control_flow", [
    reg("l1", 2, "travel"), add("l1", "alpha"), "ADD id=l1 text=beta",
    "ADD id=l1 text=beta cat=oops", "ADD id=l1 text=beta cat=dine level=0",
    add("l1", "beta", "dine", 2), "QUIZ id=l1 pid=99 ok=1",
    quiz("l1", 2, 0), update("l1", goal="work"), "ROLLBACK n=1",
    rank(9, level=2), "ROLLBACK n=1", "EXIT"
], "Guard rejects continue to later alternatives before a clean exit.")

case("17_err_syntax_args", "error_handling", [
    "WAT", "ADD stray", "REGISTER id=b1 level", "REGISTER id=b1 level=2",
    "REGISTER id=b1 level=abc goal=travel", "LEADERBOARD top=abc",
    "ADD id=b1", "UPDATE id=b1", "REGISTER id=b1 level=2 goal=travel",
    add("b1", "ok", "greet"), rank(2), "EXIT"
], "Unknown commands, malformed tokens and missing or typed arguments recover.")

case("18_err_domain_recovery", "error_handling", [
    reg("b1", 2, "travel"), reg("b1", 2, "study"), add("b1", "hello", "greet"),
    "REMOVE id=b1 pid=2", "QUIZ id=none pid=1 ok=1", "ROLLBACK n=1",
    "ROLLBACK n=5", update("b1", 3, "work"), reg("b2", 1, "daily"),
    add("b2", "tea", "dine", 2), quiz("b2", 1, 1), rank(3), "EXIT"
], "Duplicate, missing, empty and over-deep domain failures recover cleanly.")

# Functional stress at exact deterministic scale.
lines19 = []
for i in range(20):
    book = "s%d" % i
    lines19.append(reg(book, (i % 5) + 1, ["travel", "study", "work", "daily"][i % 4]))
    for j in range(3):
        lines19.append(add(book, "w%d" % j, ["greet", "dine", "transit", "shop", "help"][(i + j) % 5], (j % 5) + 1))
counts = {("s%d" % i): 3 for i in range(20)}
while len(lines19) < 600:
    action = RNG.randrange(100)
    book = "s%d" % RNG.randrange(20)
    if action < 55 and counts[book] < 12:
        counts[book] += 1
        lines19.append(add(book, "w%d" % counts[book], ["greet", "dine", "transit", "shop", "help"][RNG.randrange(5)], RNG.randrange(1, 6)))
    elif action < 85 and counts[book] > 0:
        lines19.append(quiz(book, RNG.randrange(1, counts[book] + 1), RNG.randrange(2)))
    elif action < 94:
        lines19.append(update(book, RNG.randrange(1, 6)))
    else:
        lines19.append(rank(RNG.randrange(1, 11), None, RNG.randrange(1, 6)))
lines19.append("EXIT")
case("19_stress_scale", "stress", lines19,
     "Six hundred deterministic mixed mutations and leaderboard scans.")

# Adversarial create/update/remove/rollback churn.
lines20 = [reg("base1", 2, "travel"), add("base1", "seed", "greet")]
for i in range(60):
    book = "c%d" % i
    lines20.extend([
        reg(book, (i % 5) + 1, ["travel", "study", "work", "daily"][i % 4]),
        add(book, "one", "greet", 1), add(book, "two", "dine", 2),
        quiz(book, 1, i % 2), quiz(book, 2, 1), update(book, 5 if i % 2 else 1, "daily"),
        "REMOVE id=%s pid=1" % book, "ROLLBACK n=2",
        "REMOVE id=" + book, "ROLLBACK n=1", rank(7, "greet", (i % 5) + 1)
    ])
lines20 = lines20 + ["LEADERBOARD top=20", "EXIT"]
case("20_stress_adversarial_churn", "stress", lines20,
     "Interleaved create, drill, remove and rollback cycles with scans.")

manifest = {"schema_version": "2.0", "task_id": "p305_language_phrasebook_generator",
            "default_timeout_ms": 2000, "float_tol": None, "cases": META}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(META))
