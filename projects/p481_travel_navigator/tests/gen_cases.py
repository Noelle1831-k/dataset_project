"""Deterministic generator for the Travel Navigator semantic suite.

Writes tests/cases/*.in and tests/manifest.json.  Expected outputs are
recorded by `infra/smoke_runner.py --record-oracle` from the Python engine.
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p481_travel_navigator"
CATS = ("city", "landmark", "food", "park", "transit", "hotel")
MODES = ("walk", "bus", "train", "ferry")


def write_case(cases, cid, tag, lines, description):
    os.makedirs(CASES_DIR, exist_ok=True)
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    cases.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def smoke_cases(cases):
    write_case(
        cases, "01_smoke_basic", "smoke",
        [
            "ADDPLACE 10 Alpha city",
            "ADDPLACE 11 Museum landmark",
            "ADDPLACE 12 Bistro food",
            "ADDROUTE 10 11 8 walk",
            "ADDROUTE 11 12 5 bus",
            "ADDROUTE 10 12 20 bus",
            "ROUTE 10 12",
            "NEARBY 10 2",
            "STATS",
            "QUIT",
        ],
        "three places, two-hop route and a nearby scan",
    )
    write_case(
        cases, "02_smoke_workflow", "smoke",
        [
            "ADDPLACE 1 OldTown city",
            "ADDPLACE 2 Gallery park",
            "ADDPLACE 3 Pier transit",
            "ADDPLACE 4 Inn hotel",
            "ADDROUTE 1 2 9 walk",
            "ADDROUTE 2 3 4 bus",
            "ADDROUTE 3 4 6 train",
            "MARK 2 1",
            "CONTACT 4 5550100",
            "ROUTE 1 4",
            "RANK 2",
            "STATS",
            "UNDO",
            "STATS",
            "QUIT",
        ],
        "full CRUD + mark + contact + rank workflow",
    )


def functional_cases(cases):
    write_case(
        cases, "03_func_places_crud", "functional",
        [
            "ADDPLACE 100 Hub city",
            "ADDPLACE 101 Cafe food",
            "ADDPLACE 102 Park park",
            "ADDROUTE 100 101 3 walk",
            "ADDROUTE 101 102 4 walk",
            "ADDPLACE 101 Twin food",
            "DELPLACE 101",
            "ROUTE 100 102",
            "ADDPLACE 101 Cafe food",
            "ADDROUTE 101 102 4 walk",
            "ADDROUTE 100 101 3 walk",
            "ROUTE 100 102",
            "STATS",
            "QUIT",
        ],
        "place create/duplicate/delete with incident route removal",
    )
    write_case(
        cases, "04_func_routes_path", "functional",
        [
            "ADDPLACE 1 A city",
            "ADDPLACE 2 B city",
            "ADDPLACE 3 C city",
            "ADDPLACE 4 D city",
            "ADDROUTE 1 2 30 bus",
            "ADDROUTE 2 4 30 train",
            "ADDROUTE 1 3 60 walk",
            "ADDROUTE 3 4 5 ferry",
            "ROUTE 1 4",
            "ROUTE 4 1",
            "ROUTE 2 3",
            "NEARBY 4 10",
            "QUIT",
        ],
        "directed-looking routes are undirected; cheaper detour wins",
    )
    write_case(
        cases, "05_func_dijkstra_ties", "functional",
        [
            "ADDPLACE 1 Start city",
            "ADDPLACE 2 Left transit",
            "ADDPLACE 3 Right transit",
            "ADDPLACE 4 End hotel",
            "ADDPLACE 5 Far park",
            "ADDROUTE 1 2 4 walk",
            "ADDROUTE 2 5 6 walk",
            "ADDROUTE 1 3 4 bus",
            "ADDROUTE 3 5 6 bus",
            "ADDROUTE 1 4 10 ferry",
            "ADDROUTE 2 4 6 walk",
            "ROUTE 1 5",
            "ROUTE 1 4",
            "ROUTE 1 2",
            "NEARBY 1 10",
            "QUIT",
        ],
        "equal-time ties prefer fewer hops then smaller predecessor id",
    )
    write_case(
        cases, "06_func_nearby", "functional",
        [
            "ADDPLACE 1 Base city",
            "ADDPLACE 2 N2 park",
            "ADDPLACE 3 N3 food",
            "ADDPLACE 4 N4 hotel",
            "ADDPLACE 5 N5 transit",
            "ADDPLACE 6 Island park",
            "ADDROUTE 1 2 7 walk",
            "ADDROUTE 1 3 7 bus",
            "ADDROUTE 3 4 2 walk",
            "ADDROUTE 1 5 9 ferry",
            "NEARBY 1 2",
            "NEARBY 1 3",
            "NEARBY 1 10",
            "NEARBY 6 4",
            "NEARBY 2 5",
            "QUIT",
        ],
        "nearby truncation, distance ties and unreachable islands",
    )
    write_case(
        cases, "07_func_ranking", "functional",
        [
            "ADDPLACE 1 Hub city",
            "ADDPLACE 2 Star landmark",
            "ADDPLACE 3 Leaf food",
            "ADDPLACE 4 Leaf2 park",
            "ADDPLACE 5 Solo hotel",
            "ADDROUTE 1 2 5 walk",
            "ADDROUTE 2 3 5 walk",
            "ADDROUTE 1 3 12 bus",
            "ADDROUTE 1 4 8 walk",
            "MARK 2 1",
            "RANK 3",
            "RANK 10",
            "RANK 1",
            "QUIT",
        ],
        "multi-key ranking: reach desc, landmark desc, degree desc, id asc",
    )
    write_case(
        cases, "08_func_undo_chain", "functional",
        [
            "ADDPLACE 1 A city",
            "ADDPLACE 2 B food",
            "ADDPLACE 3 C park",
            "ADDROUTE 1 2 5 walk",
            "ADDROUTE 2 3 6 walk",
            "MARK 3 1",
            "CONTACT 2 777",
            "DELPLACE 2",
            "UNDO",
            "ROUTE 1 3",
            "UNDO",
            "STATS",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
        "undo chain restores deleted place, routes, marks and contacts",
    )
    write_case(
        cases, "09_func_stats", "functional",
        [
            "ADDPLACE 1 One city",
            "ADDPLACE 2 Two food",
            "ADDPLACE 3 Three park",
            "ADDPLACE 4 Four hotel",
            "ADDPLACE 5 Five transit",
            "ADDROUTE 1 2 5 walk",
            "ADDROUTE 2 3 6 walk",
            "ADDROUTE 4 5 7 bus",
            "MARK 1 1",
            "MARK 5 1",
            "CONTACT 3 120",
            "STATS",
            "RANK 5",
            "NEARBY 4 5",
            "QUIT",
        ],
        "two components, integer mean minutes and landmark/contact counts",
    )
    write_case(
        cases, "10_func_cross_state", "functional",
        [
            "ADDPLACE 40 Port transit",
            "ADDPLACE 41 Market food",
            "ADDPLACE 42 Tower landmark",
            "ADDROUTE 40 41 11 ferry",
            "ADDROUTE 41 42 13 train",
            "ADDROUTE 40 42 40 bus",
            "ROUTE 40 42",
            "DELPLACE 41",
            "ROUTE 40 42",
            "STATS",
            "ADDPLACE 41 Market food",
            "ADDROUTE 41 42 2 walk",
            "ROUTE 40 42",
            "RANK 2",
            "QUIT",
        ],
        "cross-command state: detour disappears after delete, returns after add",
    )


def boundary_cases(cases):
    write_case(
        cases, "11_edge_empty", "boundary",
        ["", "   ", "\t", "", "QUIT", ""],
        "empty and whitespace-only stdin produces no output",
    )
    write_case(
        cases, "12_edge_thresholds", "boundary",
        [
            "ADDPLACE 1 Min city",
            "ADDPLACE 1000000 Max hotel",
            "ADDROUTE 1 1000000 100000 walk",
            "ADDROUTE 1 1000000 1 ferry",
            "ADDROUTE 1 1000000 100001 walk",
            "ADDPLACE 0 Zero city",
            "ADDPLACE 1000001 Over city",
            "NEARBY 1 1000",
            "RANK 1000",
            "RANK 1",
            "CONTACT 1 999999999",
            "CONTACT 1 1000000000",
            "MARK 1 1",
            "MARK 1 2",
            "STATS",
            "QUIT",
        ],
        "inclusive id/minute/k/phone bounds and just-over rejections",
    )
    write_case(
        cases, "13_edge_zero_neg_extremes", "boundary",
        [
            "ADDPLACE 007 Cafe food",
            "ADDPLACE +8 Park park",
            "ADDPLACE -9 Bad hotel",
            "ADDPLACE 10 Zero city",
            "ADDROUTE 7 8 0 walk",
            "ADDROUTE 7 8 -3 walk",
            "ADDROUTE 7 8 +4 bus",
            "CONTACT 7 0",
            "CONTACT 7 -5",
            "ADDPLACE 999999999999999 Huge city",
            "MARK 7 01",
            "STATS",
            "ROUTE 7 8",
            "QUIT",
        ],
        "leading zeros, signed tokens, zero minute and oversized numbers",
    )
    write_case(
        cases, "14_edge_single_and_ties", "boundary",
        [
            "ADDPLACE 7 Solo city",
            "ROUTE 7 7",
            "NEARBY 7 5",
            "RANK 5",
            "ADDPLACE 8 IsoA food",
            "ADDPLACE 9 IsoB park",
            "MARK 9 1",
            "RANK 5",
            "ADDROUTE 7 8 3 walk",
            "RANK 5",
            "ROUTE 7 9",
            "QUIT",
        ],
        "self route, empty nearby, isolated rank ties and unreachable target",
    )


def control_flow_cases(cases):
    write_case(
        cases, "15_cf_early_exits", "control_flow",
        [
            "addplace 20 lowercase city",
            "ADDPLACE",
            "ADDPLACE 20 Only city",
            "BOGUS 1 2",
            "ADDPLACE 20 Only city",
            "ADDPLACE 20 Dup city",
            "   ",
            "STATS extra",
            "STATS",
            "QUIT now",
            "STATS",
            "QUIT",
        ],
        "unknown commands, arity guards, QUIT ends the stream immediately",
    )
    write_case(
        cases, "16_cf_loop_continue_break", "control_flow",
        [
            "ADDPLACE 1 A city",
            "ADDPLACE 2 B food",
            "ADDPLACE 2 B2 food",
            "ADDROUTE 1 1 5 walk",
            "ADDROUTE 1 2 5 walk",
            "ADDROUTE 1 3 4 walk",
            "ADDROUTE 1 2 5 taxi",
            "ADDROUTE 1 2 5 walk",
            "ROUTE 1 3",
            "ROUTE 1 2",
            "ADDPLACE 3 C park",
            "ADDROUTE 2 3 4 walk",
            "ROUTE 1 3",
            "NEARBY 3 1",
            "QUIT",
        ],
        "duplicate/self/missing guards interleaved with retries",
    )


def error_cases(cases):
    write_case(
        cases, "17_err_syntax_args", "error_handling",
        [
            "ADDPLACE",
            "ADDPLACE 1",
            "ADDPLACE 1 Name",
            "ADDPLACE 1 Name city extra",
            "ADDROUTE 1 2 3",
            "ADDROUTE a 2 3 walk",
            "ADDROUTE 1 2 x walk",
            "DELPLACE",
            "DELPLACE x",
            "MARK 1",
            "MARK x 1",
            "CONTACT 1",
            "CONTACT 1 phone",
            "ROUTE 1",
            "ROUTE x 1",
            "NEARBY 1",
            "NEARBY 1 zero",
            "RANK",
            "RANK zero",
            "UNDO extra",
            "ADDPLACE 1 Name city",
            "ADDROUTE 1 1 3 walk",
            "STATS",
            "QUIT",
        ],
        "every command exercised with bad arity and bad integer tokens",
    )
    write_case(
        cases, "18_err_domain_recovery", "error_handling",
        [
            "ADDPLACE 5 Base city",
            "ADDPLACE 5 Dup food",
            "ADDPLACE 6 Odd spacefood",
            "ADDPLACE 7 Mode hotel",
            "ADDROUTE 5 6 5 glide",
            "ADDROUTE 5 99 5 walk",
            "ROUTE 5 99",
            "ROUTE 5 6",
            "UNDO",
            "UNDO",
            "UNDO",
            "ADDROUTE 5 6 5 walk",
            "ROUTE 5 6",
            "DELPLACE 99",
            "MARK 6 1",
            "NEARBY 5 1",
            "STATS",
            "QUIT",
        ],
        "domain errors followed by valid recovery commands",
    )


def stress_cases(cases):
    rng = random.Random(2026)
    lines = []
    for pid in range(1, 51):
        lines.append("ADDPLACE %d P%02d %s" % (pid, pid, CATS[pid % len(CATS)]))
    pairs = []
    for _ in range(120):
        src = rng.randint(1, 50)
        dst = rng.randint(1, 50)
        if src == dst:
            continue
        minutes = rng.randint(1, 90)
        mode = MODES[rng.randint(0, len(MODES) - 1)]
        pairs.append((src, dst))
        lines.append("ADDROUTE %d %d %d %s" % (src, dst, minutes, mode))
    for pid in range(51, 61):
        lines.append("ADDPLACE %d P%02d %s" % (pid, pid, CATS[pid % len(CATS)]))
    for _ in range(30):
        src = rng.randint(1, 60)
        dst = rng.randint(1, 60)
        lines.append("ROUTE %d %d" % (src, dst))
    for _ in range(25):
        pid = rng.randint(1, 60)
        lines.append("NEARBY %d %d" % (pid, rng.randint(1, 8)))
    for _ in range(15):
        lines.append("RANK %d" % rng.randint(1, 10))
    for _ in range(12):
        lines.append("MARK %d 1" % rng.randint(1, 60))
    for _ in range(10):
        lines.append("CONTACT %d %d" % (rng.randint(1, 60), rng.randint(1, 999999)))
    for _ in range(12):
        lines.append("ADDROUTE %d %d %d %s" % (rng.randint(1, 60), rng.randint(1, 60),
                                               rng.randint(1, 90), MODES[rng.randint(0, 3)]))
    for _ in range(20):
        lines.append("STATS")
    for _ in range(18):
        lines.append("UNDO")
    lines.append("QUIT")
    write_case(cases, "19_stress_scale", "stress", lines,
               "large deterministic graph with ~250 mixed commands")

    churn = []
    ids = [200 + i for i in range(24)]
    for pid in ids:
        churn.append("ADDPLACE %d C%02d %s" % (pid, pid - 200, CATS[pid % len(CATS)]))
    for step in range(200):
        kind = step % 9
        pid = ids[(step * 7) % len(ids)]
        other = ids[(step * 11 + 3) % len(ids)]
        if kind == 0:
            churn.append("ADDROUTE %d %d %d %s" % (pid, other, 1 + step % 40,
                                                   MODES[step % len(MODES)]))
        elif kind == 1:
            churn.append("MARK %d %d" % (pid, step % 2))
        elif kind == 2:
            churn.append("CONTACT %d %d" % (pid, (step * 37) % 1000000))
        elif kind == 3:
            churn.append("DELPLACE %d" % pid)
        elif kind == 4:
            churn.append("ADDPLACE %d C%02d %s" % (pid, step % 100, CATS[step % len(CATS)]))
        elif kind == 5:
            churn.append("ROUTE %d %d" % (pid, other))
        elif kind == 6:
            churn.append("NEARBY %d 4" % pid)
        elif kind == 7:
            churn.append("UNDO")
        else:
            churn.append("RANK 4")
    churn.append("STATS")
    churn.append("UNDO")
    churn.append("STATS")
    churn.append("QUIT")
    write_case(cases, "20_stress_adversarial_churn", "stress", churn,
               "600+ interleaved add/mark/delete/undo/query transitions")


def main():
    cases = []
    smoke_cases(cases)
    functional_cases(cases)
    boundary_cases(cases)
    control_flow_cases(cases)
    error_cases(cases)
    stress_cases(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    counts = {}
    for case in cases:
        counts[case["tag"]] = counts.get(case["tag"], 0) + 1
    print("cases=%d tags=%s" % (len(cases), sorted(counts.items())))


if __name__ == "__main__":
    main()
