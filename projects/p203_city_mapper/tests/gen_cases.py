"""Deterministic generator of the 20-case City Mapper semantic suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CASES = []


def add_case(cid, tag, description, text):
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "text": text,
        }
    )


def block(*rows):
    return "\n".join(rows) + "\n"


def gen_scale(rng):
    rows = []
    stops = ["A", "B", "C", "D", "E", "F", "G", "H"]
    modes = ["WALK", "BIKE", "BUS", "RAIL"]
    created = 0
    for _ in range(600):
        roll = rng.randrange(100)
        if created < 190 and (roll < 52 or created == 0):
            src = rng.choice(stops)
            dst = rng.choice(stops)
            if src == dst:
                dst = stops[(stops.index(src) + 1) % len(stops)]
            created += 1
            rows.append(
                "ADD %s %s %s %d %d"
                % (
                    rng.choice(modes),
                    src,
                    dst,
                    rng.randrange(50, 9000),
                    rng.randrange(20, 3600),
                )
            )
        elif roll < 64:
            leg_id = rng.randrange(1, created + 1)
            rows.append(
                "UPD %d %d %d"
                % (leg_id, rng.randrange(50, 9000), rng.randrange(20, 3600))
            )
        elif roll < 74:
            rows.append("DEL %d" % rng.randrange(1, created + 1))
        elif roll < 81:
            rows.append("UNDO")
        elif roll < 89:
            rows.append("LIST %s %d" % (rng.choice(modes), rng.randrange(0, 9000)))
        elif roll < 95:
            rows.append("RANK %s %d" % (rng.choice(modes), rng.randrange(1, 6)))
        elif roll < 98:
            rows.append("STATS")
        else:
            rows.append("ROUTE %s %s" % (rng.choice(stops), rng.choice(stops)))
    rows.append("QUIT")
    return block(*rows)


def gen_churn(rng):
    rows = []
    stops = ["A", "B", "C", "D", "E"]
    modes = ["WALK", "BIKE", "BUS"]
    created = 0
    for _ in range(450):
        roll = rng.randrange(100)
        if created < 150 and roll < 42:
            src = rng.choice(stops)
            dst = rng.choice(stops)
            if src == dst:
                dst = stops[0] if src != stops[0] else stops[1]
            created += 1
            rows.append(
                "ADD %s %s %s %d %d"
                % (rng.choice(modes), src, dst, rng.randrange(10, 5000), rng.randrange(5, 2000))
            )
        elif roll < 58:
            rows.append("DEL %d" % rng.randrange(1, created + 1))
        elif roll < 70:
            rows.append("UNDO")
        elif roll < 82:
            rows.append(
                "UPD %d %d %d"
                % (rng.randrange(1, created + 1), rng.randrange(10, 5000), rng.randrange(5, 2000))
            )
        elif roll < 90:
            rows.append("ROUTE %s %s" % (rng.choice(stops), rng.choice(stops)))
        elif roll < 96:
            rows.append("LIST %s %d" % (rng.choice(modes), rng.randrange(0, 5000)))
        else:
            rows.append("STATS")
    rows.append("UNDO")
    rows.append("QUIT")
    return block(*rows)


add_case(
    "01_smoke_basic",
    "smoke",
    "Create three legs, list a filtered mode and print aggregate statistics.",
    block(
        "ADD WALK A B 1200 900",
        "ADD BIKE A B 1200 300",
        "ADD BUS B C 3000 600",
        "LIST WALK 2000",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "02_smoke_workflow",
    "smoke",
    "Add, route, rank, update, delete and double undo across one stream.",
    block(
        "ADD WALK A B 800 600",
        "ADD WALK B C 700 500",
        "ADD BUS A C 5000 900",
        "ROUTE A C",
        "RANK WALK 3",
        "UPD 1 900 700",
        "DEL 3",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "03_func_add_list",
    "functional",
    "Cover ADD for every mode and LIST with inclusive and exclusive limits.",
    block(
        "ADD WALK A B 450 300",
        "ADD WALK B C 900 600",
        "ADD WALK C D 1500 1100",
        "ADD BIKE A B 450 120",
        "ADD BUS A D 6000 900",
        "ADD BUS D E 1200 400",
        "ADD RAIL A D 7000 700",
        "LIST WALK 900",
        "LIST BIKE 450",
        "LIST BUS 1199",
        "LIST RAIL 10000",
        "QUIT",
    ),
)

add_case(
    "04_func_update",
    "functional",
    "Update a leg so the best itinerary changes, then undo and re-rank.",
    block(
        "ADD BIKE A B 300 100",
        "ADD BIKE B C 300 100",
        "ADD BUS A C 1000 150",
        "UPD 1 400 120",
        "ROUTE A C",
        "RANK BIKE 5",
        "UPD 3 1000 400",
        "ROUTE A C",
        "UNDO",
        "RANK BIKE 3",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "05_func_delete_undo",
    "functional",
    "Delete the first hop, verify routing falls back, then restore it.",
    block(
        "ADD WALK A B 1000 400",
        "ADD WALK B C 1000 400",
        "ADD WALK A C 5000 900",
        "DEL 1",
        "ROUTE A C",
        "UNDO",
        "ROUTE A C",
        "DEL 2",
        "UNDO",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "06_func_route_direct",
    "functional",
    "Direct itineraries compete on duration and then on leg identifier.",
    block(
        "ADD WALK A B 500 300",
        "ADD BIKE A B 500 120",
        "ADD BUS A B 900 120",
        "ADD RAIL A B 2000 60",
        "ROUTE A B",
        "DEL 1",
        "ROUTE A B",
        "DEL 4",
        "ROUTE A B",
        "QUIT",
    ),
)

add_case(
    "07_func_route_transfer",
    "functional",
    "Two-leg transfers beat a slow direct leg and ties resolve lexicographically.",
    block(
        "ADD WALK A B 1000 100",
        "ADD WALK B C 1000 100",
        "ADD BUS A C 9000 500",
        "ROUTE A C",
        "ADD WALK A D 500 10",
        "ADD WALK D C 500 10",
        "ROUTE A C",
        "ADD WALK A E 500 10",
        "ADD WALK E C 500 10",
        "ROUTE A C",
        "QUIT",
    ),
)

add_case(
    "08_func_rank_ties",
    "functional",
    "Rank ties on equal rational speed, longer duration, then ascending id.",
    block(
        "ADD WALK A B 100 10",
        "ADD WALK C D 200 20",
        "ADD WALK E F 50 5",
        "ADD WALK G H 50 5",
        "ADD BIKE A B 100 10",
        "RANK WALK 10",
        "RANK WALK 2",
        "RANK BIKE 1",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "09_func_stats_median",
    "functional",
    "Odd counts exercise the upper median and integer mean of durations.",
    block(
        "ADD WALK A B 100 100",
        "ADD WALK B C 100 200",
        "ADD WALK C D 100 300",
        "ADD WALK D E 100 400",
        "ADD WALK E F 100 500",
        "ADD BUS A C 5000 120",
        "ADD BUS B D 6000 240",
        "ADD RAIL A E 20000 900",
        "STATS",
        "RANK WALK 3",
        "QUIT",
    ),
)

add_case(
    "10_func_cross_state",
    "functional",
    "Interleaved update, delete and undo change the itinerary after each step.",
    block(
        "ADD WALK A B 100 10",
        "ADD WALK B C 100 10",
        "ADD BUS A C 900 30",
        "UPD 3 800 20",
        "ROUTE A C",
        "UNDO",
        "ROUTE A C",
        "DEL 1",
        "ROUTE A C",
        "UNDO",
        "ROUTE A C",
        "UNDO",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "11_edge_empty",
    "boundary",
    "Whitespace-only stdin with no QUIT must terminate quietly at EOF.",
    "  \n\t\n\n   \n",
)

add_case(
    "12_edge_thresholds",
    "boundary",
    "Distance limit equal to the leg, one below it, zero, and k beyond count.",
    block(
        "ADD WALK A B 500 60",
        "ADD BUS A B 500 60",
        "LIST WALK 500",
        "LIST WALK 499",
        "LIST WALK 0",
        "RANK WALK 9",
        "ROUTE A B",
        "ROUTE A C",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero, negative text, above the cap and the exact maximum value.",
    block(
        "ADD WALK A B 0 10",
        "ADD WALK A B 10 0",
        "ADD WALK A B 1000000001 10",
        "ADD WALK A B -5 10",
        "ADD WALK A B 1000000000 1000000000",
        "UPD 5 0 10",
        "LIST WALK 1000000000",
        "RANK WALK 3",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    "One leg drives route, rank, list, delete and undo edge paths.",
    block(
        "ADD RAIL A B 1000 100",
        "RANK RAIL 1",
        "ROUTE A B",
        "ROUTE A A",
        "LIST RAIL 1000",
        "DEL 1",
        "LIST RAIL 1000",
        "RANK RAIL 1",
        "STATS",
        "UNDO",
        "ROUTE A B",
        "QUIT",
    ),
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    "Unknown commands, guard clauses and QUIT suppressing trailing lines.",
    block(
        "FOO bar",
        "ADD WALK A B 100",
        "ADD HOVER A B 100 10",
        "RANK FLY 2",
        "ADD WALK A B 100 10",
        "QUIT",
        "DEL 1",
        "LIST WALK 100",
    ),
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Filtered scans skip legs while transfer ties are resolved in loop order.",
    block(
        "ADD WALK A B 400 40",
        "ADD WALK B E 400 40",
        "ADD WALK A C 200 30",
        "ADD WALK C E 200 30",
        "ADD WALK A D 100 90",
        "ADD BIKE A B 1000 50",
        "LIST WALK 200",
        "LIST WALK 399",
        "ROUTE A E",
        "RANK WALK 4",
        "DEL 1",
        "ROUTE A E",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    "Wrong arity, malformed numbers, bad modes and invalid limits.",
    block(
        "ADD",
        "ADD WALK A B 100",
        "ADD HOVER A B 100 10",
        "ADD WALK A B abc 10",
        "ADD WALK A B -5 10",
        "ADD WALK A B 100 10 extra",
        "UPD 1 100",
        "UPD one 100 10",
        "DEL",
        "LIST WALK",
        "LIST WALK -1",
        "ROUTE A",
        "RANK WALK 0",
        "RANK WALK x",
        "STATS extra",
        "UNDO extra",
        "QUIT",
    ),
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    "Missing ids and empty history followed by valid recovery commands.",
    block(
        "DEL 7",
        "UPD 9 100 10",
        "UNDO",
        "ROUTE X Y",
        "ADD WALK A B 100 10",
        "DEL 1",
        "LIST WALK 1000",
        "UNDO",
        "LIST WALK 1000",
        "UPD 1 50 5",
        "ROUTE A B",
        "DEL 1",
        "DEL 1",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ),
)

add_case(
    "19_stress_scale",
    "stress",
    "Six hundred deterministic commands dominated by adds and filtered scans.",
    gen_scale(random.Random(2026)),
)

add_case(
    "20_stress_adversarial_churn",
    "stress",
    "Four hundred fifty interleaved adds, updates, deletes, undos and routes.",
    gen_churn(random.Random(777)),
)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for entry in CASES:
        text = entry["text"]
        path = os.path.join(CASES_DIR, entry["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append(
            {
                "id": entry["id"],
                "tag": entry["tag"],
                "in_file": entry["in_file"],
                "out_file": entry["out_file"],
                "expected_exit_code": entry["expected_exit_code"],
                "timeout_ms": entry["timeout_ms"],
                "description": entry["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p203_city_mapper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
