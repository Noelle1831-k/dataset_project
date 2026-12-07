"""Generate deterministic NoteFlow acceptance cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)
COLORS = ("amber", "blue", "green", "rose", "slate", "violet")
CASES.mkdir(parents=True, exist_ok=True)


def write_case(name, tag, description, lines):
    """Write one input file and return its manifest entry."""
    text = "\n".join(lines).rstrip() + "\n"
    (CASES / (name + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def create(ident, title, color, priority, words):
    """Build one canonical CREATE line."""
    return "CREATE {} title={} color={} priority={} words={}".format(
        ident, title, color, priority, words)


def functional_case(name, description, lines):
    return write_case(name, "functional", description, lines)


cases = []
cases.append(write_case("01_smoke_basic", "smoke", "Create and inspect a single note.",
                        [create("seed", "welcome", "blue", 3, 42), "INSPECT seed", "EXIT"]))
cases.append(write_case(
    "02_smoke_workflow", "smoke", "Create, link, filter and update a small workspace.",
    [create("a", "ideas", "amber", 2, 55), create("b", "draft", "rose", 4, 90),
     "LINK a b", "FILTER dir=desc limit=2", "UPDATE a priority=5 words=70",
     "FILTER color=amber", "EXIT"]))

cases.append(functional_case(
    "03_func_create_update", "Exercise required fields and multi-field update.",
    [create("n1", "outline", "green", 2, 25), create("n2", "research", "slate", 5, 140),
     "UPDATE n1 title=outline_v2 color=violet priority=5 words=100",
     "INSPECT n1", "FILTER sort=words dir=asc", "EXIT"]))
cases.append(functional_case(
    "04_func_remove_inspect", "Removal hides notes and links while inspection rejects tombstones.",
    [create("keep", "keeper", "blue", 3, 60), create("drop", "dropped", "amber", 1, 10),
     "LINK keep drop", "FILTER linked=1", "REMOVE drop", "FILTER", "INSPECT keep",
     "INSPECT drop", "EXIT"]))
cases.append(functional_case(
    "05_func_link_score", "Directed flow links influence incoming and outgoing scores.",
    [create("hub", "hub", "rose", 2, 30), create("x", "leaf_x", "blue", 2, 30),
     create("y", "leaf_y", "green", 2, 30), "LINK hub x", "LINK hub y", "LINK x hub",
     "FILTER sort=score", "LINK y hub", "INSPECT hub", "EXIT"]))
cases.append(functional_case(
    "06_func_filter_color", "Color equality and title filters compose as an AND predicate.",
    [create("c1", "alpha", "blue", 1, 20), create("c2", "beta", "blue", 3, 80),
     create("c3", "gamma", "amber", 5, 200), "FILTER color=blue",
     "FILTER color=blue title=beta", "FILTER color=green", "EXIT"]))
cases.append(functional_case(
    "07_func_filter_range_sort", "Word ranges, priority and ascending secondary order.",
    [create("r1", "one", "slate", 2, 10), create("r2", "two", "slate", 4, 50),
     create("r3", "three", "slate", 2, 90), create("r4", "four", "slate", 4, 130),
     "FILTER min_words=50 max_words=130 sort=priority dir=asc",
     "FILTER priority=4 sort=words dir=desc limit=1", "EXIT"]))
cases.append(functional_case(
    "08_func_filter_linked", "Linked predicates switch on any active incident edge.",
    [create("solo", "solo", "violet", 1, 15), create("left", "left", "blue", 2, 45),
     create("right", "right", "green", 2, 45), "LINK left right", "FILTER linked=0",
     "FILTER linked=1", "REMOVE right", "FILTER linked=1", "EXIT"]))
cases.append(functional_case(
    "09_func_rollback_chain", "Nested rollbacks restore exact note and link snapshots.",
    [create("m1", "before", "amber", 2, 25), "UPDATE m1 words=50",
     "LINK m1 m2", create("m2", "target", "rose", 3, 35), "LINK m1 m2",
     "UPDATE m2 title=changed", "ROLLBACK 1", "FILTER", "ROLLBACK 2", "FILTER",
     "ROLLBACK 1", "FILTER", "EXIT"]))
cases.append(functional_case(
    "10_func_cross_state", "Commands after rollback see resurrected entities and counters.",
    [create("p", "parent", "green", 2, 40), create("q", "child", "amber", 3, 60),
     "LINK p q", "REMOVE q", "ROLLBACK 1", "INSPECT q", "UPDATE q words=100",
     "ROLLBACK 3", "FILTER linked=1", "EXIT"]))

cases.append(write_case(
    "11_edge_empty", "boundary", "Empty registry and absent identifiers remain graceful.",
    ["", "   ", "FILTER", "FILTER linked=1", "INSPECT ghost", "ROLLBACK 0",
     "FILTER limit=1", "EXIT"]))
cases.append(write_case(
    "12_edge_thresholds", "boundary", "Exact word, priority and limit boundaries.",
    [create("zero", "zero", "blue", 1, 0), create("low", "low", "blue", 1, 99),
     create("mid", "mid", "blue", 5, 100), create("high", "high", "blue", 5, 101),
     "FILTER min_words=100", "FILTER max_words=100", "FILTER min_words=100 max_words=100",
     "FILTER priority=1 limit=1", "FILTER min_words=0 max_words=100000",
     "FILTER linked=0 limit=3", "EXIT"]))
cases.append(write_case(
    "13_edge_zero_neg_extremes", "boundary", "Negative and oversized integers are rejected then recovered.",
    [create("bottom", "bottom", "slate", 1, 0), create("top", "top", "slate", 5, 100000),
     "UPDATE bottom words=-1", "UPDATE bottom priority=0", "UPDATE top priority=6",
     "FILTER min_words=-1", "FILTER max_words=100001", "FILTER limit=0",
     "ROLLBACK -1", "INSPECT bottom", "FILTER sort=words dir=desc limit=1", "EXIT"]))
cases.append(write_case(
    "14_edge_single_and_ties", "boundary", "Equal scores use identifier ascending ties.",
    [create("t3", "same", "rose", 3, 10), create("t1", "same", "rose", 3, 10),
     create("t2", "same", "rose", 3, 10), "FILTER sort=priority dir=desc limit=5",
     "FILTER sort=id dir=desc", "INSPECT t1", "INSPECT t2", "EXIT"]))

cases.append(write_case(
    "15_cf_early_exits", "control_flow", "EXIT and QUIT stop the loop immediately.",
    [create("early", "early", "blue", 2, 10), "FILTER", "QUIT",
     "CREATE ignored title=no color=blue priority=1 words=1", "EXIT"]))
cases.append(write_case(
    "16_cf_loop_continue_break", "control_flow", "Blank lines and failed guards do not disturb later state.",
    ["", "UPDATE missing words=1", "", "CREATE loop1 title=loop1 color=green priority=2 words=22",
     "FILTER min_words=23", "UPDATE loop1 words=23", "FILTER min_words=23",
     "ROLLBACK 9", "", "FILTER", "EXIT"]))

cases.append(write_case(
    "17_err_syntax_args", "error_handling", "Malformed syntax, fields and links recover in place.",
    ["CREATE", "CREATE bad! title=x color=blue priority=1 words=1",
     "CREATE ok title=x color=tan priority=1 words=1",
     "CREATE ok title=x color=blue priority=one words=1",
     "CREATE ok title=x color=blue priority=1 words=1 extra=2",
     "CREATE dup title=a color=blue priority=2 words=3",
     "CREATE dup title=b color=rose priority=2 words=3",
     "LINK dup dup", "LINK dup nowhere", "UPDATE dup unknown=1",
     "UPDATE dup", "FILTER nope=1", "FILTER limit=101",
     "CREATE recover title=recover color=green priority=1 words=7",
     "INSPECT recover", "EXIT"]))
cases.append(write_case(
    "18_err_domain_recovery", "error_handling", "Missing entities and over-deep rollback are non-fatal.",
    [create("one", "one", "amber", 1, 5), "REMOVE one", "REMOVE one", "INSPECT one",
     "LINK one two", "UPDATE two words=9", "ROLLBACK 1", "ROLLBACK 99",
     "ROLLBACK 1", "FILTER", "CREATE two title=two color=blue priority=1 words=9",
     "LINK one two", "FILTER linked=1", "EXIT"]))

stress = [create("s{:03d}".format(i), "note{}".format(i), COLORS[i % 6],
                 1 + (i % 5), (i * 37) % 1000) for i in range(45)]
links = set()
for _ in range(555):
    opcode = RNG.randrange(6)
    left = "s{:03d}".format(RNG.randrange(45))
    right = "s{:03d}".format(RNG.randrange(45))
    if opcode == 0:
        stress.append("UPDATE {} words={} priority={}".format(
            left, RNG.randrange(0, 100001), RNG.randrange(1, 6)))
    elif opcode == 1:
        stress.append("FILTER color={} sort=score limit={}".format(
            COLORS[RNG.randrange(6)], 1 + RNG.randrange(10)))
    elif opcode == 2:
        stress.append("FILTER min_words={} max_words={} sort=words dir=asc".format(
            RNG.randrange(0, 500), RNG.randrange(500, 100001)))
    elif opcode == 3:
        if left != right and (left, right) not in links:
            links.add((left, right))
            stress.append("LINK {} {}".format(left, right))
        else:
            stress.append("FILTER linked=1 limit=4")
    elif opcode == 4:
        stress.append("INSPECT " + left)
    else:
        stress.append("ROLLBACK " + str(RNG.randrange(0, 6)))
stress.append("FILTER sort=score limit=20")
stress.append("EXIT")
cases.append(write_case("19_stress_scale", "stress", "Hundreds of mixed valid operations over 45 notes.", stress))

churn = [create("c{:02d}".format(i), "churn{}".format(i), COLORS[i % 6],
                1 + (i % 5), (i * 19) % 300) for i in range(30)]
for step in range(470):
    slot = "c{:02d}".format(RNG.randrange(30))
    action = RNG.randrange(6)
    if action == 0:
        churn.append("UPDATE {} words={} color={}".format(
            slot, RNG.randrange(0, 1000), COLORS[RNG.randrange(6)]))
    elif action == 1:
        churn.append("REMOVE " + slot)
    elif action == 2:
        churn.append("ROLLBACK " + str(1 + RNG.randrange(4)))
    elif action == 3:
        churn.append("FILTER linked={} limit={}".format(
            RNG.randrange(2), 1 + RNG.randrange(8)))
    elif action == 4:
        churn.append("INSPECT " + slot)
    else:
        churn.append("FILTER color={} sort=id dir=asc limit=5".format(COLORS[RNG.randrange(6)]))
churn.append("FILTER sort=id dir=desc limit=10")
churn.append("EXIT")
cases.append(write_case("20_stress_adversarial_churn", "stress",
                        "Interleaved mutations, removals, rollbacks and queries.", churn))

manifest = {
    "schema_version": "2.0",
    "task_id": "p376_noteflow",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(cases)))
