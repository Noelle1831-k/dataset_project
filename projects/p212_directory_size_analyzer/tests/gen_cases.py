"""Deterministic generator for the 22 semantic-preservation cases."""

import json
import os
import random

TASK_ID = "p212_directory_size_analyzer"
BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MAX_BYTES = 1000000000000


def add(did, name, size, owner, depth):
    return "ADD %d %s %d %s %d" % (did, name, size, owner, depth)


def update(did, size):
    return "UPDATE %d %d" % (did, size)


def delete(did):
    return "DEL %d" % did


def purge(owner):
    return "PURGE %s" % owner


def query(low, high, owner):
    return "QUERY %d %d %s" % (low, high, owner)


def top(k):
    return "TOP %d" % k


def seed_table(limit, start=1, step=1):
    owners = ["alice", "bob", "carol", "dave", "erin"]
    lines = []
    did = start
    for index in range(limit):
        size = (index * 137 + 61) % 5000
        owner = owners[index % len(owners)]
        lines.append(add(did, "d%03d" % did, size, owner, index % 6))
        did += step
    return lines


def functional_add_update():
    lines = [add(1, "root", 0, "alice", 0)]
    lines += [add(2, "media", 250, "alice", 1), add(3, "cache", 999, "bob", 2)]
    lines += [add(4, "logs", 1000000000000, "bob", 3), add(5, "tmp", 1, "carol", 0)]
    lines += [update(1, 4096), update(3, 0), update(4, 999999999999), update(5, 2)]
    lines += [update(99, 10), top(4), query(0, 4096, "*"), query(999999999999, 999999999999, "bob")]
    lines += ["STATS", "QUIT"]
    return lines


def functional_delete_purge():
    lines = seed_table(6)
    lines += [delete(2), delete(4), delete(2), purge("carol"), purge("nobody")]
    lines += [top(6), query(0, 5000, "*"), query(0, 5000, "bob"), "STATS", "QUIT"]
    return lines


def functional_undo_stack():
    lines = seed_table(4)
    lines += [update(1, 7777), delete(2), purge("bob"), add(9, "fresh", 55, "zoe", 4)]
    lines += ["UNDO", "STATS", "UNDO", "UNDO", "UNDO", "UNDO", "STATS", "UNDO", "QUIT"]
    return lines


def functional_query_filters():
    lines = [add(1, "a", 100, "alice", 0), add(2, "b", 200, "bob", 1)]
    lines += [add(3, "c", 300, "alice", 2), add(4, "d", 400, "bob", 3)]
    lines += [add(5, "e", 500, "carol", 4)]
    lines += [query(100, 500, "*"), query(200, 400, "*"), query(200, 400, "alice")]
    lines += [query(201, 399, "*"), query(500, 100, "*"), query(0, 0, "*")]
    lines += [query(100, 100, "alice"), query(101, 199, "*"), "QUIT"]
    return lines


def functional_top_ranking():
    lines = [add(7, "zeta", 900, "alice", 1), add(3, "alpha", 900, "bob", 1)]
    lines += [add(5, "alpha", 900, "carol", 1), add(9, "beta", 900, "dave", 1)]
    lines += [add(2, "omega", 1800, "erin", 2), add(1, "tiny", 10, "alice", 0)]
    lines += [top(1), top(3), top(9), top(0), top(100), "QUIT"]
    return lines


def functional_stats_median():
    lines = [add(1, "one", 7, "alice", 1), add(2, "two", 11, "bob", 2)]
    lines += [add(3, "three", 13, "carol", 3), add(4, "four", 21, "dave", 4)]
    lines += ["STATS", add(5, "five", 1000, "erin", 5), "STATS"]
    lines += [delete(5), delete(4), "STATS", delete(3), delete(2), delete(1), "STATS", "QUIT"]
    return lines


def functional_cross_state():
    lines = [add(10, "alpha", 1200, "alice", 1), add(11, "beta", 450, "bob", 2)]
    lines += [top(2), update(11, 5000), top(2), delete(10)]
    lines += [add(12, "gamma", 800, "alice", 1), "UNDO", query(0, 9000, "*")]
    lines += [purge("bob"), "UNDO", "UNDO", "STATS", top(3), "QUIT"]
    return lines


def functional_purge_undo():
    lines = [add(20, "p1", 100, "team", 0), add(21, "p2", 200, "team", 1)]
    lines += [add(22, "p3", 300, "team", 2), add(23, "p4", 400, "other", 1)]
    lines += [purge("team"), query(0, 5000, "*"), "UNDO", query(0, 5000, "*")]
    lines += [top(4), "STATS", "UNDO", "QUIT"]
    return lines


def edge_empty():
    return ["", "   ", "\t  \t", "QUIT"]


def edge_thresholds():
    lines = [add(1, "z", 0, "a", 0), add(2, "m", MAX_BYTES, "a", 32)]
    lines += [add(3, "n", 100, "b", 1), query(0, 0, "*"), query(MAX_BYTES, MAX_BYTES, "*")]
    lines += [query(0, MAX_BYTES, "*"), update(1, MAX_BYTES), "STATS", top(3)]
    lines += [update(2, 0), "STATS", query(1, MAX_BYTES, "b"), "QUIT"]
    return lines


def edge_zero_neg_extremes():
    lines = ["ADD 0 zero 0 a 0", "ADD -1 neg 10 a 0", "ADD 1 x -5 a 0"]
    lines += ["ADD 2 y 007 a 0", "ADD 3 z 1000000000001 a 0", "ADD 4 w 10 a 33"]
    lines += ["ADD 5 v 10 a -1", "ADD 6 good 0 a 0", "UPDATE 6 0", "UPDATE 6 -7"]
    lines += ["TOP -1", "TOP 0", "TOP 1000000001", "QUERY -1 5 *", "QUERY 5 -1 *"]
    lines += ["STATS", "QUIT"]
    return lines


def edge_single_and_ties():
    lines = [add(1, "only", 42, "solo", 1), "STATS", top(1), query(42, 42, "*")]
    lines += [add(2, "twin", 42, "solo", 1), add(3, "twin", 42, "solo", 1)]
    lines += [top(3), "STATS", "UNDO", "UNDO", top(2), "QUIT"]
    return lines


def cf_early_exits():
    lines = ["ADD 1 a 10 x 0", "ADD 0 b 10 x 0", "ADD 2 b 20 y 1", "TOP 0", "TOP 2"]
    lines += ["QUIT", "ADD 3 ignored 1 x 0", "STATS"]
    return lines


def cf_loop_continue_break():
    lines = [add(i, "n%02d" % i, i * 100, "own%d" % (i % 3), i % 4) for i in range(1, 9)]
    lines += [top(2), query(200, 700, "*"), query(250, 650, "own1")]
    lines += [purge("own2"), query(0, 900, "*"), "UNDO", "STATS"]
    lines += [delete(8), delete(7), top(5), "QUIT"]
    return lines


def err_syntax_args():
    lines = ["NOPE", "add 1 a 5 b 0", "ADD 1 a", "ADD 1 a 5 b", "ADD 1 a 5 b 0 extra"]
    lines += ["UPDATE 1", "UPDATE", "DEL", "DEL 1 2", "PURGE", "UNDO 1", "QUERY 0 1"]
    lines += ["QUERY 0 1 * extra", "TOP", "STATS 1", "ADD 1 bad!name 5 b 0"]
    lines += ["ADD 1 a 5 bad owner 0", "ADD 1 a 5 b 0", "STATS", "QUIT"]
    return lines


def err_domain_recovery():
    lines = [add(1, "a", 10, "alice", 0), add(1, "b", 20, "bob", 1)]
    lines += [update(9, 1), delete(9), purge("ghost"), "UNDO", add(2, "c", 30, "alice", 1)]
    lines += [update(2, 31), delete(2), "UNDO", "UNDO", "UNDO", "UNDO", "STATS"]
    lines += [query(0, 100, "*"), "QUIT"]
    return lines


def boundary_history_cap():
    lines = [add(1, "cap", 0, "alice", 0)]
    for step in range(1, 71):
        lines.append(update(1, step))
    for _ in range(70):
        lines.append("UNDO")
    lines.append("STATS")
    return lines + ["QUIT"]


def func_wildcard_mix():
    lines = [add(1, "a", 0, "alice", 0), add(2, "b", 50, "bob", 1)]
    lines += [add(3, "c", 100, "alice_x", 2), add(4, "d", 150, "carol-1", 3)]
    lines += [query(0, 200, "alice"), query(0, 200, "*"), query(50, 100, "bob")]
    lines += [query(0, 200, "alice_x"), query(0, 200, "carol-1"), top(2)]
    lines += ["STATS", purge("alice"), "UNDO", query(0, 200, "alice"), "QUIT"]
    return lines


def stress_scale():
    rng = random.Random(2026)
    lines = []
    live = {}
    for did in range(1, 181):
        size = rng.randint(0, 900000)
        owner = "u%d" % (did % 9)
        name = "dir%03d" % did
        lines.append(add(did, name, size, owner, did % 7))
        live[did] = size
    ids = list(live.keys())
    for step in range(320):
        mode = rng.randint(0, 9)
        key = ids[rng.randint(0, len(ids) - 1)] if ids else 0
        if mode <= 2 and key in live:
            size = rng.randint(0, 900000)
            lines.append(update(key, size))
            live[key] = size
        elif mode <= 4:
            new_id = 400 + step
            owner = "u%d" % (step % 11)
            lines.append(add(new_id, "gen%03d" % new_id, rng.randint(0, 900000), owner, step % 8))
            live[new_id] = 1
            ids.append(new_id)
        elif mode <= 5 and key in live:
            lines.append(delete(key))
            del live[key]
        elif mode <= 6:
            lines.append(query(rng.randint(0, 50000), rng.randint(400000, 900000), "*"))
        elif mode <= 7:
            lines.append(top(rng.randint(1, 15)))
        elif mode <= 8:
            lines.append(purge("u%d" % (step % 9)))
        else:
            lines.append("STATS")
    lines += ["STATS", top(10), query(0, 900000, "*"), "QUIT"]
    return lines


def stress_adversarial_churn():
    rng = random.Random(2026)
    lines = seed_table(40)
    live = set(range(1, 41))
    next_id = 60
    journal = 0
    for step in range(460):
        mode = rng.randint(0, 11)
        if mode <= 1 and len(live) > 0:
            key = rng.choice(sorted(live))
            lines.append(delete(key))
            live.discard(key)
            journal += 1
        elif mode <= 3:
            key = rng.choice(sorted(live)) if live else 0
            if live:
                lines.append(update(key, rng.randint(0, 500000)))
                journal += 1
        elif mode <= 5:
            lines.append(add(next_id, "churn%03d" % next_id, rng.randint(0, 500000), "own%d" % (next_id % 7), next_id % 5))
            live.add(next_id)
            next_id += 1
            journal += 1
        elif mode <= 7:
            lines.append("UNDO")
            if journal > 0:
                journal -= 1
        elif mode <= 9:
            lines.append(query(rng.randint(0, 100000), rng.randint(200000, 500000), "*"))
        elif mode <= 10:
            lines.append(top(rng.randint(1, 8)))
        else:
            lines.append("STATS")
    lines += ["UNDO", "UNDO", "STATS", top(6), "QUIT"]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "add/rank/stats happy path",
     [add(1, "rootfs", 4096, "alice", 0), add(2, "media", 8192, "bob", 1),
      add(3, "cache", 512, "alice", 2), "STATS", top(2), "QUIT"]),
    ("02_smoke_workflow", "smoke", "create-update-query-delete round trip",
     [add(10, "docs", 1200, "alice", 1), add(11, "src", 3400, "bob", 2),
      update(10, 1500), query(1000, 4000, "*"), delete(11), top(5), "STATS", "QUIT"]),
    ("03_func_add_update", "functional", "add and update boundaries", functional_add_update()),
    ("04_func_delete_purge", "functional", "delete and owner purge", functional_delete_purge()),
    ("05_func_undo_stack", "functional", "four undo kinds in LIFO order", functional_undo_stack()),
    ("06_func_query_filters", "functional", "range and owner predicate matrix", functional_query_filters()),
    ("07_func_top_ranking", "functional", "ranking tie-break cascade", functional_top_ranking()),
    ("08_func_stats_median", "functional", "median and outlier aggregates", functional_stats_median()),
    ("09_func_cross_state", "functional", "interleaved commands sharing state", functional_cross_state()),
    ("10_func_purge_undo", "functional", "purge then full restore", functional_purge_undo()),
    ("11_edge_empty", "boundary", "blank and whitespace lines only", edge_empty()),
    ("12_edge_thresholds", "boundary", "0 and max byte thresholds", edge_thresholds()),
    ("13_edge_zero_neg_extremes", "boundary", "zero, negatives and overflow", edge_zero_neg_extremes()),
    ("14_edge_single_and_ties", "boundary", "single row and equal-size ties", edge_single_and_ties()),
    ("15_cf_early_exits", "control_flow", "guards and QUIT short circuit", cf_early_exits()),
    ("16_cf_loop_continue_break", "control_flow", "skip, truncate and drain loops", cf_loop_continue_break()),
    ("17_err_syntax_args", "error_handling", "unknown verbs and arity faults", err_syntax_args()),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by recovery", err_domain_recovery()),
    ("19_stress_scale", "stress", "500+ mixed commands over 200 dirs", stress_scale()),
    ("20_stress_adversarial_churn", "stress", "interleaved churn with undo", stress_adversarial_churn()),
    ("21_boundary_history_cap", "boundary", "history capped at 64 entries", boundary_history_cap()),
    ("22_func_wildcard_mix", "functional", "wildcard and owner isolation", func_wildcard_mix()),
]


def write_case(case_id, tag, description, lines):
    text = "\n".join(lines)
    if len(lines) > 0:
        text += "\n"
    in_path = os.path.join(CASES_DIR, case_id + ".in")
    with open(in_path, "w", encoding="utf-8") as handle:
        handle.write(text)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in CASES:
        entries.append(write_case(case_id, tag, description, lines))
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    out_path = os.path.join(BASE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
