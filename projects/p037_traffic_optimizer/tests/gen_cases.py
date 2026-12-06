"""Deterministic generator for the 20-case traffic optimizer semantic suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)
ENTRIES = []


def add_case(name, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    if not text.endswith("\n"):
        text += "\n"
    path = CASES / (name + ".in")
    path.write_text(text, encoding="utf-8")
    ENTRIES.append(
        {
            "id": name,
            "tag": tag,
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def graph_commands():
    return (
        "ADD 1 1 2 120 40 0 0\n"
        "ADD 2 2 4 180 50 2 0\n"
        "ADD 3 1 3 80 30 1 0\n"
        "ADD 4 3 4 240 60 0 1\n"
        "ADD 5 1 4 420 55 0 0\n"
        "ADD 6 2 3 90 45 3 1\n"
    )


def smoke_basic():
    return graph_commands() + "LIST 1 10\nROUTE 1 4 fastest\nSTATS\n"


def smoke_workflow():
    lines = graph_commands()
    lines += "UPDATE 2 4 2\nROUTE 1 4 fastest\nALT 1 4 fastest\n"
    lines += "DEL 1\nROUTE 1 4 fastest\nUNDO\nROUTE 1 4 shortest\nSTATS\n"
    return lines


def functional_add_update():
    lines = "ADD 10 1 2 500 100 2 0\nADD 11 2 3 250 50 1 0\n"
    lines += "UPDATE 10 7 1\nUPDATE 11 0 2\nLIST 1 10\nLIST 2 0\nSTATS\n"
    return lines


def functional_delete_undo():
    lines = graph_commands() + "DEL 2\nROUTE 1 4 shortest\nUNDO\nROUTE 1 4 shortest\n"
    lines += "DEL 2\nDEL 2\nUNDO\nUNDO\nLIST 2 10\n"
    return lines


def functional_fastest():
    lines = graph_commands()
    lines += "UPDATE 2 8 1\nUPDATE 4 0 0\nROUTE 1 4 fastest\n"
    lines += "ROUTE 2 4 fastest\nROUTE 1 3 fastest\n"
    return lines


def functional_shortest():
    lines = graph_commands()
    lines += "ROUTE 1 4 shortest\nROUTE 1 3 shortest\nROUTE 2 4 shortest\n"
    lines += "UPDATE 5 10 20\nROUTE 1 4 shortest\n"
    return lines


def functional_balanced():
    lines = graph_commands()
    lines += "ROUTE 1 4 balanced\nUPDATE 2 10 5\nUPDATE 4 0 0\n"
    lines += "ROUTE 1 4 balanced\nROUTE 2 4 balanced\n"
    return lines


def functional_alt_routes():
    lines = ""
    lines += "ADD 1 1 2 100 40 1 0\nADD 2 2 5 220 50 2 0\n"
    lines += "ADD 3 1 3 150 35 0 1\nADD 4 3 5 180 55 0 0\n"
    lines += "ADD 5 1 4 300 45 1 0\nADD 6 4 5 120 50 0 0\n"
    lines += "ADD 7 1 5 600 60 4 1\nALT 1 5 fastest\nALT 1 5 shortest\n"
    return lines


def functional_list_filter():
    lines = ""
    for road_id, dst, distance, speed, congestion, accidents in (
        (1, 2, 100, 50, 5, 1),
        (2, 2, 80, 40, 2, 0),
        (3, 3, 300, 60, 2, 2),
        (4, 2, 80, 30, 2, 0),
        (5, 4, 999, 10, 9, 3),
    ):
        lines += "ADD {0} 1 {1} {2} {3} {4} {5}\n".format(
            road_id, dst, distance, speed, congestion, accidents
        )
    lines += "ADD 6 2 1 70 20 0 0\nLIST 1 2\nLIST 1 5\nLIST 1 0\n"
    return lines


def functional_stats():
    lines = ""
    for road_id in range(1, 8):
        lines += "ADD {0} 1 {1} {2} {3} {4} {5}\n".format(
            road_id, 11 + road_id, 100 + road_id * 7, 30 + road_id, road_id % 4, road_id % 3
        )
    lines += "STATS\nUPDATE 3 10 20\nDEL 5\nSTATS\nUNDO\nSTATS\n"
    return lines


def boundary_empty():
    return "\n   \n\t\n"


def boundary_thresholds():
    lines = "ADD 1 1 2 1 1 0 0\nADD 2 2 3 1 1 10 20\n"
    lines += "UPDATE 1 10 20\nUPDATE 2 0 0\nADD 3 1 3 1000000 1000 10 20\n"
    lines += "LIST 1 10\nSTATS\n"
    return lines


def boundary_extremes():
    lines = "ADD 1 1 2 1 1000 0 0\nADD 2 2 1 1 1000 10 20\n"
    lines += "ROUTE 1 1 fastest\nROUTE 1 2 shortest\nROUTE 2 1 balanced\n"
    lines += "UPDATE 1 11 0\nUPDATE 1 0 21\nDEL -1\n"
    lines += "ADD 3 1 1 100 50 10 20\nLIST 1 10\nSTATS\n"
    return lines


def boundary_ties():
    lines = ""
    lines += "ADD 1 1 2 100 50 0 0\nADD 2 2 4 100 50 0 0\n"
    lines += "ADD 3 1 3 100 50 0 0\nADD 4 3 4 100 50 0 0\n"
    lines += "ADD 5 1 4 200 50 0 0\nADD 6 1 2 100 50 2 0\n"
    lines += "ADD 7 2 4 100 50 0 0\nROUTE 1 4 fastest\nALT 1 4 fastest\n"
    lines += "ADD 8 1 4 200 50 0 0\nROUTE 1 4 shortest\n"
    return lines


def control_early_exits():
    lines = "ROUTE 1 2 fastest\nADD 1 1 2 100 50 0 0\nROUTE 1 2 fastest\n"
    lines += "QUIT extra\nSTATS\nDEL 1\nADD 2 2 1 50 25 0 0\nROUTE 2 1 fastest\n"
    lines += "UNDO\nUNDO\nSTATS\nQUIT\nSTATS\n"
    return lines


def control_loops():
    lines = ""
    for i in range(1, 11):
        lines += "ADD {0} {0} {1} {2} {3} {4} 0\n".format(i, i + 1, i * 13, 20 + i, i % 5)
    for i in range(1, 11):
        if i % 2 == 0:
            lines += "UPDATE {0} {1} {2}\n".format(i, i % 11, i % 4)
            continue
        lines += "ROUTE 1 {0} fastest\n".format(i + 1)
    for i in range(1, 6):
        lines += "LIST {0} 10\n".format(i)
    lines += "UNDO\nUNDO\nUNDO\nUNDO\nUNDO\nUNDO\nSTATS\n"
    return lines


def error_syntax():
    lines = "ADD 1 2 3\nADD one 2 3 4 5 6 7\nADD 2 1 2 100 50 0 0 extra\n"
    lines += "UPDATE 2 0\nUPDATE 2 x 1\nDEL\nROUTE 1 2 quickest\n"
    lines += "ROUTE 1 x fastest\nLIST 1\nLIST 1 2 3\nNOPE 1\n"
    lines += "ROUTE 1 2 fastest\nSTATS\n"
    return lines


def error_domain_recovery():
    lines = "ADD 0 1 2 100 50 0 0\nADD 1 1001 2 100 50 0 0\n"
    lines += "ADD 1 1 2 0 50 0 0\nADD 1 1 2 100 0 0 0\n"
    lines += "ADD 1 1 2 100 50 -1 0\nADD 1 1 2 100 50 0 -2\n"
    lines += "ADD 1 1 2 100 50 0 0\nADD 1 1 2 100 50 0 0\n"
    lines += "UPDATE 999 0 0\nDEL 999\nUNDO\nROUTE 1 999 fastest\n"
    lines += "ADD 2 2 3 100 50 0 0\nROUTE 1 3 fastest\nSTATS\n"
    return lines


def stress_scale():
    rng = random.Random(77)
    lines = []
    road_id = 1
    for node in range(1, 21):
        for jump in (1, 2):
            if node + jump <= 20:
                lines.append(
                    "ADD {0} {1} {2} {3} {4} {5} {6}".format(
                        road_id,
                        node,
                        node + jump,
                        40 + rng.randrange(900),
                        20 + rng.randrange(80),
                        rng.randrange(11),
                        rng.randrange(4),
                    )
                )
                road_id += 1
    while len(lines) < 720:
        pick = rng.randrange(100)
        low = rng.randrange(1, 18)
        high = rng.randrange(low + 1, 21)
        if pick < 8:
            lines.append("UPDATE {0} {1} {2}".format(rng.randrange(1, road_id), rng.randrange(11), rng.randrange(21)))
        elif pick < 14:
            lines.append("LIST {0} 10".format(rng.randrange(1, 21)))
        elif pick < 18:
            lines.append("STATS")
            lines.append("UNDO")
        else:
            mode = ("fastest", "shortest", "balanced")[rng.randrange(3)]
            lines.append("ROUTE {0} {1} {2}".format(low, high, mode))
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def stress_churn():
    rng = random.Random(123)
    lines = []
    active_ids = []
    next_id = 1
    for step in range(560):
        action = rng.randrange(9)
        if action == 0 or action == 1:
            src = rng.randrange(1, 15)
            dst = rng.randrange(1, 15)
            if src == dst:
                dst = dst + 1 if dst < 15 else 1
            lines.append(
                "ADD {0} {1} {2} {3} {4} {5} {6}".format(
                    next_id,
                    src,
                    dst,
                    50 + rng.randrange(500),
                    20 + rng.randrange(60),
                    rng.randrange(11),
                    rng.randrange(5),
                )
            )
            active_ids.append(next_id)
            next_id += 1
        elif action == 2 and active_ids:
            rid = active_ids[rng.randrange(len(active_ids))]
            lines.append("UPDATE {0} {1} {2}".format(rid, rng.randrange(11), rng.randrange(6)))
        elif action == 3:
            lines.append("UNDO")
        elif action == 4:
            lines.append("LIST {0} 10".format(rng.randrange(1, 15)))
        elif action == 5:
            lines.append("STATS")
        elif action == 6:
            lines.append("DEL {0}".format(rng.randrange(1, max(2, next_id))))
        elif action == 7:
            lines.append("ALT {0} {1} fastest".format(rng.randrange(1, 8), rng.randrange(9, 16)))
        else:
            lines.append("ROUTE {0} {1} {2}".format(rng.randrange(1, 8), rng.randrange(9, 16), ("fastest", "shortest", "balanced")[rng.randrange(3)]))
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


add_case("01_smoke_basic", "smoke", smoke_basic(), "Add roads, list and compute one route")
add_case("02_smoke_workflow", "smoke", smoke_workflow(), "Update, route, alternative, delete and undo")
add_case("03_func_add_update", "functional", functional_add_update(), "Create and mutate traffic fields with listing and stats")
add_case("04_func_delete_undo", "functional", functional_delete_undo(), "Delete, unreachable route, restore through undo")
add_case("05_func_fastest", "functional", functional_fastest(), "Fastest preference reacts to congestion and accidents")
add_case("06_func_shortest", "functional", functional_shortest(), "Shortest preference ignores traffic delays")
add_case("07_func_balanced", "functional", functional_balanced(), "Balanced integer cost trades distance and travel time")
add_case("08_func_alt_routes", "functional", functional_alt_routes(), "Alternative path generation and ranking")
add_case("09_func_list_filter", "functional", functional_list_filter(), "Outgoing road filtering, ordering, and ties")
add_case("10_func_stats", "functional", functional_stats(), "Aggregate inventory statistics across mutations")
add_case("11_edge_empty", "boundary", boundary_empty(), "Whitespace-only input produces no output")
add_case("12_edge_thresholds", "boundary", boundary_thresholds(), "Exact range boundaries for congestion, accidents, speed")
add_case("13_edge_zero_neg_extremes", "boundary", boundary_extremes(), "Zero congestion, negative syntax, same-node routes")
add_case("14_edge_single_and_ties", "boundary", boundary_ties(), "Parallel equal-cost routes and deterministic ties")
add_case("15_cf_early_exits", "control_flow", control_early_exits(), "Early errors, QUIT guards, recovery and empty undo")
add_case("16_cf_loop_continue_break", "control_flow", control_loops(), "Alternating updates, repeated queries, deep undo drain")
add_case("17_err_syntax_args", "error_handling", error_syntax(), "Malformed counts, integers, commands and recovery")
add_case("18_err_domain_recovery", "error_handling", error_domain_recovery(), "Domain failures followed by valid commands")
add_case("19_stress_scale", "stress", stress_scale(), "720 deterministic mixed graph operations")
add_case("20_stress_adversarial_churn", "stress", stress_churn(), "560 interleaved add/update/del/undo/query operations")

manifest = {
    "schema_version": "2.0",
    "task_id": "p037_traffic_optimizer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(ENTRIES), "cases")
