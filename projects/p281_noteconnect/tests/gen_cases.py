#!/usr/bin/env python3
"""Generate deterministic NoteConnect semantic-preservation cases."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASE_DIR = BASE / "cases"
CASE_DIR.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)
CASES = []


def add_case(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASE_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Create, link, inspect and summarize two notes.", [
    "ADD 1 alpha work 10",
    "ADD 2 beta work -5",
    "LINK 1 2",
    "QUERY NOTE 1",
    "QUERY STATS",
    "QUIT",
])
add_case("02_smoke_workflow", "smoke", "Tagged CRUD, graph navigation and undo.", [
    "ADD 7 first core 4",
    "ADD 8 second core 9",
    "ADD 9 third side 6",
    "LINK 7 8",
    "LINK 8 9",
    "UPDATE 7 revised core 12",
    "QUERY NOTE 8",
    "QUERY PATH 7 9",
    "UNDO",
    "QUERY STATS",
])
add_case("03_func_crud", "functional", "Create, update, delete and filtered listing.", [
    "ADD 10 alpha core 5",
    "ADD 11 beta core 8",
    "QUERY NOTE 10",
    "UPDATE 10 alpha2 core 12",
    "QUERY NOTE 10",
    "DELETE 11",
    "QUERY LIST core",
    "QUERY STATS",
])
add_case("04_func_links", "functional", "Link, unlink, relink and route recomputation.", [
    "ADD 20 alpha net 3",
    "ADD 21 beta net 6",
    "ADD 22 gamma net -2",
    "LINK 20 21",
    "LINK 21 22",
    "QUERY NOTE 21",
    "UNLINK 20 21",
    "QUERY NOTE 20",
    "LINK 20 22",
    "QUERY PATH 20 22",
    "QUERY STATS",
])
add_case("05_func_ordering", "functional", "Ranking resolves score, degree and id ties.", [
    "ADD 1 aa x 9",
    "ADD 2 bb x 9",
    "ADD 3 cc y 9",
    "ADD 4 dd z 8",
    "ADD 5 ee q -1",
    "LINK 3 1",
    "LINK 3 2",
    "LINK 1 2",
    "QUERY RANK 4",
    "QUERY RANK 99",
    "QUERY LIST *",
])
add_case("06_func_paths", "functional", "Deterministic BFS, isolated node and same endpoint.", [
    "ADD 1 n1 p 1",
    "ADD 2 n2 p 2",
    "ADD 3 n3 p 3",
    "ADD 4 n4 p 4",
    "ADD 5 n5 p 5",
    "ADD 6 n6 p 6",
    "LINK 1 3",
    "LINK 3 5",
    "LINK 5 2",
    "LINK 1 4",
    "LINK 4 2",
    "QUERY PATH 1 2",
    "QUERY PATH 5 6",
    "QUERY PATH 6 6",
])
add_case("07_func_suggest", "functional", "Recommendation affinity from shared neighbors and tags.", [
    "ADD 1 a core 10",
    "ADD 2 b core 5",
    "ADD 3 c core 7",
    "ADD 4 d side 6",
    "ADD 5 e core 2",
    "ADD 6 f side 1",
    "LINK 1 2",
    "LINK 2 3",
    "LINK 2 4",
    "LINK 1 6",
    "QUERY SUGGEST 1 5",
    "QUERY SUGGEST 6 2",
])
add_case("08_func_undo", "functional", "Exact inverse replay for update and delete with links.", [
    "ADD 30 old30 one 1",
    "ADD 31 old31 two 2",
    "LINK 30 31",
    "UPDATE 30 new30 one 9",
    "UNDO",
    "QUERY NOTE 30",
    "DELETE 31",
    "QUERY NOTE 30",
    "UNDO",
    "QUERY NOTE 30",
    "QUERY NOTE 31",
])
add_case("09_func_stats", "functional", "Components and degree aggregates before and after delete.", [
    "ADD 40 a t 3",
    "ADD 41 b t 4",
    "ADD 42 c t 5",
    "ADD 43 d u -3",
    "ADD 44 e u -4",
    "ADD 45 f v 11",
    "LINK 40 41",
    "LINK 41 42",
    "LINK 43 44",
    "QUERY STATS",
    "DELETE 41",
    "QUERY STATS",
])
add_case("10_func_tags", "functional", "Case-sensitive tag filters and wildcard listing.", [
    "ADD 50 one work 5",
    "ADD 51 two work 8",
    "ADD 52 three home 6",
    "ADD 53 four Home 7",
    "LINK 50 51",
    "QUERY LIST work",
    "QUERY LIST Home",
    "QUERY LIST absent",
    "QUERY LIST *",
])
add_case("11_edge_empty", "boundary", "Only whitespace and blank lines produce no output.", [
    "   ",
    "\t",
    "",
    "  \t  ",
])
add_case("12_edge_thresholds", "boundary", "Exact id, score, limit, self-link and path boundaries.", [
    "ADD 1 low work -1000",
    "ADD 2 high work 1000",
    "ADD 3 zero Work 0",
    "QUERY RANK 1",
    "QUERY RANK 2",
    "QUERY RANK 1000001",
    "QUERY NOTE 1",
    "QUERY NOTE 0",
    "QUERY NOTE 1000000001",
    "ADD 4 bad work 1001",
    "ADD 5 bad work -1001",
    "LINK 1 1",
    "QUERY PATH 1 1",
    "QUERY STATS",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Negative mean truncation and zero-link density.", [
    "ADD 60 neg1 n -7",
    "ADD 61 neg2 n -2",
    "ADD 62 neg3 n -9",
    "QUERY RANK 3",
    "QUERY STATS",
    "DELETE 62",
    "QUERY STATS",
    "UNDO",
    "QUERY LIST n",
])
add_case("14_edge_single_ties", "boundary", "Single-note graph and four-way score tie.", [
    "ADD 70 solo only 0",
    "QUERY NOTE 70",
    "QUERY RANK 5",
    "QUERY PATH 70 70",
    "QUERY SUGGEST 70 3",
    "QUERY STATS",
    "ADD 71 tie x 4",
    "ADD 72 tie x 4",
    "ADD 73 tie x 4",
    "ADD 74 tie x 4",
    "QUERY RANK 10",
])
add_case("15_cf_early_exits", "control_flow", "Guard clauses and syntax exits followed by valid work.", [
    "ADD",
    "ADD 80",
    "ADD 80 x t 1",
    "ADD 81 y t two",
    "QUERY",
    "QUERY NOTE",
    "QUERY NOTE 80",
    "QUIT now",
    "QUERY RANK 1",
    "QUERY PATH 80 81",
])
add_case("16_cf_loop_continue_break", "control_flow", "Graph traversal loops, filtering, undo and relinking.", [
    "ADD 90 n0 chain 0",
    "ADD 91 n1 chain 1",
    "ADD 92 n2 chain 2",
    "ADD 93 n3 other 3",
    "ADD 94 n4 other 4",
    "LINK 90 91",
    "LINK 91 92",
    "LINK 92 93",
    "LINK 93 94",
    "QUERY PATH 90 94",
    "QUERY LIST chain",
    "QUERY LIST other",
    "DELETE 92",
    "QUERY PATH 90 94",
    "UNDO",
    "UNLINK 91 92",
    "QUERY PATH 90 92",
    "LINK 90 92",
    "QUERY SUGGEST 90 3",
])
add_case("17_err_syntax_args", "error_handling", "Syntax, type, range and unknown errors then recovery.", [
    "BOGUS 1 2",
    "ADD 1 2 3",
    "ADD 100 ok tag nope",
    "ADD 101 bad tag 10 extra",
    "UPDATE 100 only tag",
    "DELETE 100 2",
    "LINK 100",
    "UNLINK 100 101 9",
    "QUERY UNKNOWN 1",
    "QUERY NOTE 100 extra",
    "QUERY RANK zero",
    "QUERY SUGGEST 100 0",
    "ADD 100 good tag 7",
    "QUERY NOTE 100",
])
add_case("18_err_domain_recovery", "error_handling", "Domain failures followed by successful compensating actions.", [    "DELETE 200",
    "UPDATE 200 a b 1",
    "LINK 200 201",
    "ADD 200 a b 1",
    "ADD 200 duplicate b 2",
    "ADD 201 c d 3",
    "LINK 200 200",
    "LINK 200 201",
    "LINK 200 201",
    "UNLINK 200 201",
    "UNDO",
    "QUERY NOTE 200",
    "UNDO",
    "UNDO",
    "UNDO",
    "QUERY STATS",
])

lines = []
pool = list(range(100, 160))
for note_id in pool:
    lines.append("ADD %d n%d t%d %d" % (note_id, note_id, note_id % 5, (note_id * 7) % 201 - 100))
next_id = 1000
for _ in range(520):
    choice = RNG.randrange(10)
    if choice <= 1 and len(pool) < 120:
        note_id = next_id
        next_id += 1
        pool.append(note_id)
        lines.append("ADD %d n%d t%d %d" % (note_id, note_id, note_id % 5, (note_id * 11) % 201 - 100))
    elif choice == 2 and len(pool) >= 2:
        first = pool[RNG.randrange(len(pool))]
        second = pool[RNG.randrange(len(pool))]
        if first == second:
            second = pool[(pool.index(first) + 1) % len(pool)]
        lines.append("LINK %d %d" % (first, second))
    elif choice == 3 and len(pool) >= 2:
        first = pool[RNG.randrange(len(pool))]
        second = pool[RNG.randrange(len(pool))]
        lines.append("QUERY PATH %d %d" % (first, second))
    elif choice == 4 and pool:
        note_id = pool[RNG.randrange(len(pool))]
        lines.append("UPDATE %d u%d t%d %d" % (note_id, note_id, RNG.randrange(5), RNG.randrange(-50, 51)))
    elif choice == 5:
        lines.append("QUERY RANK %d" % RNG.randrange(1, 20))
    elif choice == 6:
        lines.append("QUERY STATS")
    elif choice == 7 and pool:
        note_id = pool[RNG.randrange(len(pool))]
        lines.append("QUERY NOTE %d" % note_id)
    elif choice == 8 and len(pool) >= 2:
        first = pool[RNG.randrange(len(pool))]
        second = pool[RNG.randrange(len(pool))]
        lines.append("UNLINK %d %d" % (first, second))
    else:
        lines.append("QUERY LIST t%d" % RNG.randrange(5))
lines.append("QUERY STATS")
add_case("19_stress_scale", "stress", "580-command deterministic scale workload.", lines)

lines = []
pool = []
next_id = 300
for step in range(560):
    choice = RNG.randrange(9)
    if choice == 0 and len(pool) < 30:
        note_id = next_id
        next_id += 1
        pool.append(note_id)
        lines.append("ADD %d ch%d tag%d %d" % (note_id, note_id, note_id % 4, RNG.randrange(-20, 21)))
    elif choice == 1 and pool:
        note_id = pool[RNG.randrange(len(pool))]
        lines.append("UPDATE %d ch%d tag%d %d" % (note_id, note_id, RNG.randrange(4), RNG.randrange(-20, 21)))
    elif choice == 2 and len(pool) >= 2:
        first = pool[RNG.randrange(len(pool))]
        second = pool[RNG.randrange(len(pool))]
        lines.append("LINK %d %d" % (first, second))
    elif choice == 3 and len(pool) >= 2:
        first = pool[RNG.randrange(len(pool))]
        second = pool[RNG.randrange(len(pool))]
        lines.append("UNLINK %d %d" % (first, second))
    elif choice == 4 and pool:
        note_id = pool.pop(RNG.randrange(len(pool)))
        lines.append("DELETE %d" % note_id)
    elif choice == 5:
        lines.append("UNDO")
    elif choice == 6 and pool:
        lines.append("QUERY NOTE %d" % pool[RNG.randrange(len(pool))])
    elif choice == 7:
        lines.append("QUERY RANK %d" % RNG.randrange(1, 8))
    else:
        lines.append("QUERY STATS")
lines.append("QUERY LIST *")
add_case("20_stress_adversarial_churn", "stress", "560-command churn across CRUD, undo and queries.", lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p281_noteconnect",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
