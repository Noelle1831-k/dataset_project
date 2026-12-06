"""Deterministic generator for the semantic-preservation case suite.

Writes tests/cases/*.in plus tests/manifest.json. Expected outputs are produced
by the Python oracle via `smoke_runner.py --record-oracle`.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p078_traffic_predictor_plus"
RNG = random.Random(2026)
CASES = []


def add_case(cid, tag, description, lines):
    body = "\n".join(lines)
    if body:
        body += "\n"
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "description": description,
            "body": body,
        }
    )


def pick(seq):
    return seq[RNG.randrange(len(seq))]


def stress_scale():
    """Roughly 700 commands across a 12-node, 40-segment network."""
    lines = []
    nodes = ["N" + str(i) for i in range(12)]
    segments = []
    for i in range(40):
        sid = "S%02d" % i
        frm = pick(nodes)
        to = pick(nodes)
        while to == frm:
            to = pick(nodes)
        lines.append("ADD %s %s %s %d %d" % (sid, frm, to, RNG.randint(40, 900),
                                            RNG.randint(80, 3000)))
        segments.append(sid)
    while len(lines) < 700:
        roll = RNG.randrange(100)
        sid = pick(segments)
        hour = RNG.randrange(24)
        if roll < 38:
            lines.append("OBS %s %d %d" % (sid, hour, RNG.randint(0, 100000)))
        elif roll < 48:
            lines.append("INC %s %d %d" % (sid, hour, RNG.randint(1, 5)))
        elif roll < 62:
            lines.append("PRED %s %d" % (sid, hour))
        elif roll < 78:
            lines.append("ROUTE %s %s %d" % (pick(nodes), pick(nodes), hour))
        elif roll < 88:
            lines.append("RANK %d %d" % (RNG.randint(1, 12), hour))
        elif roll < 94:
            lines.append("STATS %d" % hour)
        elif roll < 99:
            lines.append("UNDO")
        else:
            lines.append("ADD T%03d %s %s %d %d" % (len(lines), pick(nodes),
                                                    pick(nodes), RNG.randint(1, 700),
                                                    RNG.randint(50, 2500)))
    return lines


def stress_churn():
    """Interleaved add/update/delete-by-undo/query adversarial churn."""
    lines = []
    pool = ["C" + str(i) for i in range(18)]
    nodes = ["A", "B", "C", "D", "E", "F"]
    for i in range(140):
        roll = RNG.randrange(100)
        sid = pick(pool)
        hour = RNG.randrange(24)
        if roll < 30:
            lines.append("ADD %s %s %s %d %d" % (sid, pick(nodes), pick(nodes),
                                                 RNG.randint(1, 500),
                                                 RNG.randint(20, 900)))
        elif roll < 55:
            lines.append("OBS %s %d %d" % (sid, hour, RNG.randint(0, 40000)))
        elif roll < 68:
            lines.append("INC %s %d %d" % (sid, hour, RNG.randint(1, 5)))
        elif roll < 78:
            lines.append("UNDO")
        elif roll < 88:
            lines.append("RANK %d %d" % (RNG.randint(1, 9), hour))
        elif roll < 95:
            lines.append("ROUTE %s %s %d" % (pick(nodes), pick(nodes), hour))
        elif roll < 98:
            lines.append("PRED %s %d" % (sid, hour))
        else:
            lines.append("STATS %d" % hour)
    return lines


def build_cases():
    add_case("01_smoke_basic", "smoke",
             "Register a segment then probe prediction and stats", [
                 "ADD S1 A B 400 1200",
                 "PRED S1 8",
                 "STATS 8",
             ])
    add_case("02_smoke_workflow", "smoke",
             "Add, observe, incident, predict, route and rank", [
                 "ADD S1 A B 400 1200",
                 "ADD S2 B C 600 900",
                 "ADD S3 A C 2000 1500",
                 "OBS S1 8 600",
                 "OBS S1 9 900",
                 "OBS S2 9 800",
                 "INC S2 9 4",
                 "PRED S1 9",
                 "PRED S2 9",
                 "ROUTE A C 9",
                 "RANK 3 9",
                 "STATS 9",
             ])

    add_case("03_func_observations", "functional",
             "Averaging several observations of one hour with floor division", [
                 "ADD S1 A B 500 1000",
                 "OBS S1 6 100",
                 "OBS S1 6 250",
                 "OBS S1 6 333",
                 "PRED S1 6",
                 "OBS S1 6 999",
                 "PRED S1 6",
                 "STATS 6",
             ])
    add_case("04_func_incident_decay", "functional",
             "Incident penalty decays over a five-hour window", [
                 "ADD S1 A B 500 1000",
                 "OBS S1 10 800",
                 "OBS S1 11 800",
                 "OBS S1 12 900",
                 "INC S1 10 5",
                 "INC S1 11 2",
                 "PRED S1 9",
                 "PRED S1 10",
                 "PRED S1 11",
                 "PRED S1 12",
                 "PRED S1 13",
                 "PRED S1 14",
                 "PRED S1 15",
             ])
    add_case("05_func_trend", "functional",
             "Positive, flat and negative signed trend arithmetic", [
                 "ADD UP A B 500 1000",
                 "ADD DOWN C D 500 1000",
                 "ADD FLAT E F 500 1000",
                 "OBS UP 4 200",
                 "OBS UP 5 600",
                 "OBS DOWN 4 900",
                 "OBS DOWN 5 300",
                 "OBS FLAT 4 500",
                 "OBS FLAT 5 500",
                 "PRED UP 5",
                 "PRED DOWN 5",
                 "PRED FLAT 5",
                 "PRED DOWN 6",
             ])
    add_case("06_func_routing_basic", "functional",
             "Dijkstra chooses the cheaper of two corridors", [
                 "ADD E1 A B 100 3000",
                 "ADD E2 B D 100 3000",
                 "ADD E3 A C 100 3000",
                 "ADD E4 C D 100 3000",
                 "ADD E5 A D 500 1000",
                 "OBS E5 7 3000",
                 "OBS E1 7 500",
                 "ROUTE A D 7",
                 "ROUTE A B 7",
                 "ROUTE B A 7",
                 "ROUTE A Z 7",
                 "ROUTE D D 7",
             ])
    add_case("07_func_routing_tiebreak", "functional",
             "Equal cost paths resolve by hop count then node-id order", [
                 "ADD L1 A B 100 5000",
                 "ADD L2 B E 100 5000",
                 "ADD R1 A C 100 5000",
                 "ADD R2 C D 100 5000",
                 "ADD R3 D E 100 5000",
                 "ROUTE A E 3",
                 "ADD X1 A A 3000 5000",
                 "ADD X2 Z E 50 5000",
                 "ROUTE A E 4",
                 "ROUTE A E 5",
                 "RANK 5 3",
             ])
    add_case("08_func_ranking_ties", "functional",
             "Ranking ties fall back to ascending segment id", [
                 "ADD B1 A B 400 1000",
                 "ADD A1 B C 400 1000",
                 "ADD C1 C D 400 1000",
                 "ADD Z1 D E 400 1000",
                 "OBS A1 9 500",
                 "OBS B1 9 500",
                 "OBS C1 9 500",
                 "OBS Z1 9 500",
                 "RANK 2 9",
                 "RANK 4 9",
                 "RANK 9 9",
                 "STATS 9",
             ])
    add_case("09_func_undo_chain", "functional",
             "Undo replays add, observe and incident transitions in reverse", [
                 "ADD S1 A B 100 1000",
                 "OBS S1 5 100",
                 "OBS S1 5 300",
                 "INC S1 5 3",
                 "PRED S1 5",
                 "UNDO",
                 "PRED S1 5",
                 "UNDO",
                 "PRED S1 5",
                 "UNDO",
                 "PRED S1 5",
                 "UNDO",
                 "STATS 5",
                 "UNDO",
             ])
    add_case("10_func_cross_state", "functional",
             "Routing reacts to recorded flow and to an undo of that flow", [
                 "ADD S1 A B 100 1000",
                 "ADD S2 B C 100 1000",
                 "ADD S3 A C 400 1000",
                 "OBS S1 2 950",
                 "OBS S2 2 950",
                 "PRED S1 2",
                 "ROUTE A C 2",
                 "OBS S3 2 100",
                 "ROUTE A C 2",
                 "UNDO",
                 "ROUTE A C 2",
                 "UNDO",
                 "UNDO",
                 "ROUTE A C 2",
                 "STATS 2",
             ])

    add_case("11_edge_empty", "boundary",
             "Empty and whitespace-only stdin produces no output", [
                 "",
                 "   ",
                 "\t",
                 "",
             ])
    add_case("12_edge_thresholds", "boundary",
             "Inclusive numeric bounds, hour 0/23 and unit capacity", [
                 "ADD MIN A B 1 1",
                 "ADD MAX C D 1000000 1000000",
                 "OBS MIN 0 0",
                 "OBS MIN 23 100000",
                 "OBS MAX 0 1000000",
                 "PRED MIN 0",
                 "PRED MIN 23",
                 "PRED MAX 0",
                 "PRED MAX 23",
                 "RANK 1 23",
                 "STATS 0",
                 "STATS 23",
                 "ADD Z A B 1000000 1",
                 "OBS Z 1 100000",
                 "PRED Z 1",
             ])
    add_case("13_edge_zero_neg_extremes", "boundary",
             "Zero flow, negative trend magnitude and score clamping", [
                 "ADD Z1 A B 300 1",
                 "OBS Z1 0 100000",
                 "PRED Z1 0",
                 "OBS Z1 1 0",
                 "PRED Z1 1",
                 "PRED Z1 23",
                 "INC Z1 23 5",
                 "PRED Z1 23",
                 "ADD Z2 B C 300 1000000",
                 "OBS Z2 5 0",
                 "PRED Z2 5",
                 "PRED Z2 6",
                 "STATS 23",
             ])
    add_case("14_edge_single_and_ties", "boundary",
             "Single segment network plus three-way score tie", [
                 "PRED NOPE 0",
                 "STATS 0",
                 "ADD ONE A B 5 100",
                 "PRED ONE 0",
                 "ROUTE A B 0",
                 "STATS 0",
                 "ADD T2 C D 5 100",
                 "ADD T1 E F 5 100",
                 "ADD T3 G H 5 100",
                 "OBS T1 4 50",
                 "OBS T2 4 50",
                 "OBS T3 4 50",
                 "RANK 3 4",
             ])

    add_case("15_cf_early_exits", "control_flow",
             "Guard clauses short-circuit bad commands before valid work", [
                 "PRED",
                 "PRED A",
                 "PRED A B C",
                 "ADD",
                 "ADD S1 A B 0 100",
                 "ADD S1 A B 100 -5",
                 "ADD S1 A B 100 100",
                 "OBS S1",
                 "QUIT",
                 "ADD LATE X Y 1 1",
                 "STATS 0",
             ])
    add_case("16_cf_loop_continue_break", "control_flow",
             "Out-of-window incidents are skipped, then a long chain routes", [
                 "ADD S1 A B 120 800",
                 "ADD S2 B C 120 800",
                 "ADD S3 C D 120 800",
                 "ADD S4 D E 120 800",
                 "ADD S5 E F 900 800",
                 "INC S1 0 5",
                 "INC S2 1 4",
                 "INC S3 2 3",
                 "INC S4 3 2",
                 "INC S5 4 1",
                 "INC S5 5 5",
                 "INC S5 6 5",
                 "INC S5 7 5",
                 "INC S5 8 5",
                 "INC S5 9 5",
                 "INC S5 10 5",
                 "INC S5 11 5",
                 "INC S5 12 5",
                 "INC S5 13 5",
                 "INC S5 14 5",
                 "INC S5 15 5",
                 "INC S5 16 5",
                 "INC S5 17 5",
                 "INC S5 18 5",
                 "INC S5 19 5",
                 "INC S5 20 5",
                 "INC S5 21 5",
                 "INC S5 22 5",
                 "INC S5 23 5",
                 "OBS S1 20 100",
                 "OBS S2 20 300",
                 "OBS S3 20 300",
                 "OBS S4 20 300",
                 "OBS S5 20 300",
                 "PRED S1 20",
                 "PRED S5 20",
                 "ROUTE A F 20",
                 "RANK 2 20",
                 "STATS 20",
             ])

    add_case("17_err_syntax_args", "error_handling",
             "Unknown verbs, wrong arity, malformed ids and junk numbers", [
                 "HELLO",
                 "add S1 A B 1 1",
                 "ADD S1 A B 100",
                 "ADD S1 A B 100 100 EXTRA",
                 "ADD S1 A B 1.5 100",
                 "ADD S1 A B abc 100",
                 "ADD bad#id A B 100 100",
                 "ADD toolongidentifier12345 A B 100 100",
                 "ADD S1 A B 100 100",
                 "ROUTE A B",
                 "ROUTE A B 24",
                 "OBS S1 24 10",
                 "OBS S1 -1 10",
                 "INC S1 5 0",
                 "INC S1 5 6",
                 "STATS",
                 "RANK 0 0",
                 "UNDO",
                 "QUIT",
                 "STATS 0",
             ])
    add_case("18_err_domain_recovery", "error_handling",
             "Domain violations are followed by valid recovery commands", [
                 "ADD S1 A B 100 100",
                 "OBS S9 1 10",
                 "INC S9 1 3",
                 "PRED S9 1",
                 "OBS S1 1 200",
                 "INC S1 1 2",
                 "ADD S2 B C 100 100",
                 "OBS S2 1 400",
                 "PRED S2 1",
                 "ROUTE A C 1",
                 "RANK 2 1",
                 "UNDO",
                 "ROUTE A C 1",
                 "STATS 1",
                 "ADD S2 B C 50 50",
                 "OBS S2 1 0",
                 "STATS 1",
             ])
    add_case("19_stress_scale", "stress",
             "700 deterministic commands over a 12-node network", stress_scale())
    add_case("20_stress_adversarial_churn", "stress",
             "Churn of adds, observations, incidents and undos", stress_churn())


def write_cases():
    build_cases()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        name = case["id"] + ".in"
        path = os.path.join(CASES_DIR, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["body"])
        manifest["cases"].append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": "cases/" + name,
                "out_file": "cases/" + case["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    target = os.path.join(HERE, "manifest.json")
    with open(target, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases:", len(manifest["cases"]))


if __name__ == "__main__":
    write_cases()
