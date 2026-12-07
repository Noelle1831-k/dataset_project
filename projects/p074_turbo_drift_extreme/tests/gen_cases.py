"""Deterministic generator for the Turbo Drift Extreme semantic test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TASK_ID = "p074_turbo_drift_extreme"
SEED = 2026


def case(case_id, tag, description, body):
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "body": body,
    }


def smoke_cases():
    basic = "\n".join(
        [
            "INIT 50 60",
            "ADD_CAR 1 comet 70 80",
            "ADD_CAR 2 viper 55 90",
            "QUERY ALL",
            "RANK",
            "STATS",
            "QUIT",
        ]
    )
    workflow = "\n".join(
        [
            "INIT 40 65",
            "ADD_CAR 3 aero 60 60",
            "DRIFT 3 2 75",
            "DRIFT 3 3 95",
            "DRIFT 3 1 90",
            "STEP 2",
            "QUERY 3",
            "RANK 2",
            "STATS",
            "QUIT",
        ]
    )
    return [
        case("01_smoke_basic", "smoke", "Init, two cars, list, rank and stats", basic),
        case("02_smoke_workflow", "smoke", "Drift combo then decay and report", workflow),
    ]


def functional_cases():
    add_query = "\n".join(
        [
            "INIT 30 40",
            "ADD_CAR 9 late 45 55",
            "ADD_CAR 4 early 80 20",
            "ADD_CAR 7 mid 10 95",
            "QUERY 4",
            "QUERY 9",
            "QUERY 7",
            "QUERY ALL",
            "RANK 3",
            "QUIT",
        ]
    )
    scoring = "\n".join(
        [
            "INIT 70 30",
            "ADD_CAR 1 gripcar 90 20",
            "ADD_CAR 2 powercar 20 90",
            "DRIFT 1 1 50",
            "DRIFT 1 2 60",
            "DRIFT 1 3 70",
            "DRIFT 1 4 80",
            "DRIFT 2 4 99",
            "QUERY 1",
            "QUERY 2",
            "STATS",
            "QUIT",
        ]
    )
    spin = "\n".join(
        [
            "INIT 55 55",
            "ADD_CAR 5 spinner 60 60",
            "DRIFT 5 1 12",
            "DRIFT 5 1 15",
            "QUERY 5",
            "DRIFT 5 2 40",
            "STEP 1",
            "QUERY 5",
            "DRIFT 5 2 40",
            "QUERY 5",
            "STATS",
            "QUIT",
        ]
    )
    decay = "\n".join(
        [
            "INIT 65 65",
            "ADD_CAR 1 dash 70 70",
            "ADD_CAR 2 ghost 40 40",
            "DRIFT 1 2 95",
            "DRIFT 1 2 95",
            "DRIFT 1 2 95",
            "QUERY ALL",
            "STEP 1",
            "QUERY ALL",
            "STEP 3",
            "QUERY ALL",
            "STEP 10",
            "QUERY ALL",
            "QUIT",
        ]
    )
    undo_one = "\n".join(
        [
            "INIT 50 50",
            "ADD_CAR 1 alpha 60 60",
            "DRIFT 1 2 80",
            "QUERY 1",
            "UNDO 1",
            "QUERY 1",
            "STATS",
            "UNDO 1",
            "QUERY ALL",
            "QUIT",
        ]
    )
    undo_multi = "\n".join(
        [
            "INIT 45 75",
            "ADD_CAR 1 one 50 50",
            "ADD_CAR 2 two 60 60",
            "DRIFT 1 3 85",
            "DRIFT 2 2 88",
            "STEP 4",
            "UNDO 2",
            "QUERY ALL",
            "STATS",
            "UNDO 3",
            "QUERY ALL",
            "STATS",
            "QUIT",
        ]
    )
    ties = "\n".join(
        [
            "INIT 50 50",
            "ADD_CAR 6 six 50 50",
            "ADD_CAR 2 two 50 50",
            "ADD_CAR 4 four 50 50",
            "DRIFT 6 1 60",
            "DRIFT 2 1 60",
            "DRIFT 4 1 60",
            "RANK 3",
            "STEP 5",
            "RANK 2",
            "QUERY ALL",
            "QUIT",
        ]
    )
    stats_flow = "\n".join(
        [
            "INIT 90 90",
            "STATS",
            "ADD_CAR 1 solo 99 99",
            "STATS",
            "DRIFT 1 4 100",
            "DRIFT 1 4 100",
            "STATS",
            "STEP 2",
            "STATS",
            "ADD_CAR 2 pair 30 30",
            "DRIFT 2 3 30",
            "STATS",
            "QUIT",
        ]
    )
    return [
        case("03_func_add_query", "functional", "Add out-of-order ids and query each", add_query),
        case("04_func_drift_scoring", "functional", "Tier and quality gain formula sweep", scoring),
        case("05_func_drift_spin", "functional", "Spin penalty, recovery tick, retry", spin),
        case("06_func_step_decay", "functional", "Combo decay across ticks and states", decay),
        case("07_func_undo_single", "functional", "Single undo restores prior score", undo_one),
        case("08_func_undo_multi", "functional", "Multi-step undo replay of snapshots", undo_multi),
        case("09_func_rank_ties", "functional", "Ranking with full score ties", ties),
        case("10_func_stats_flow", "functional", "Stats across empty, single and pair fleets", stats_flow),
    ]


def boundary_cases():
    empty = "\n   \n\t\n \n"
    thresholds = "\n".join(
        [
            "INIT 100 1",
            "ADD_CAR 1 edge 100 1",
            "DRIFT 1 1 19",
            "STEP 1",
            "DRIFT 1 1 20",
            "DRIFT 1 2 89",
            "DRIFT 1 2 90",
            "DRIFT 1 4 100",
            "DRIFT 1 5 100",
            "DRIFT 1 0 100",
            "DRIFT 1 1 101",
            "QUERY 1",
            "QUIT",
        ]
    )
    zero_neg = "\n".join(
        [
            "INIT 0 0",
            "INIT -5 50",
            "INIT 101 100",
            "INIT 1 1",
            "ADD_CAR 0 zero 50 50",
            "ADD_CAR -3 neg 50 50",
            "ADD_CAR 2 negstat -1 50",
            "ADD_CAR 3 bigstat 50 101",
            "ADD_CAR 4 ok 1 100",
            "ADD_CAR 5 huge 1000000001 50",
            "QUERY 4",
            "RANK 32",
            "STATS",
            "QUIT",
        ]
    )
    single = "\n".join(
        [
            "INIT 1 100",
            "ADD_CAR 1 lone 1 1",
            "QUERY 1",
            "QUERY ALL",
            "RANK 1",
            "RANK",
            "STATS",
            "STEP 1000",
            "QUERY 1",
            "STATS",
            "QUIT",
        ]
    )
    capacity = "\n".join(
        ["INIT 10 10"]
        + ["ADD_CAR %d c%d 50 50" % (i, i) for i in range(1, 35)]
        + ["QUERY ALL", "RANK 4", "STATS", "QUIT"]
    )
    return [
        case("11_edge_empty", "boundary", "Whitespace-only stdin yields no output", empty),
        case("12_edge_thresholds", "boundary", "Exact 19/20 and 89/90 boundaries", thresholds),
        case("13_edge_zero_neg_extremes", "boundary", "Zero, negative and extreme integers", zero_neg),
        case("14_edge_single_and_ties", "boundary", "Single car fleet and capacity overflow", single),
        case("15_edge_capacity", "boundary", "Fleet capacity limit at 32 cars", capacity),
    ]


def control_cases():
    early = "\n".join(
        [
            "INIT 20 20",
            "ADD_CAR 1 stop 50 50",
            "QUERY 1",
            "QUIT",
            "ADD_CAR 2 never 50 50",
            "DRIFT 1 4 100",
        ]
    )
    loops = "\n".join(
        [
            "INIT 80 40",
            "ADD_CAR 1 loop 80 40",
            "ADD_CAR 2 skip 40 80",
            "DRIFT 1 3 95",
            "STEP 1",
            "DRIFT 1 3 95",
            "STEP 1",
            "DRIFT 1 3 95",
            "STEP 1",
            "QUERY ALL",
            "DRIFT 2 1 10",
            "STEP 5",
            "DRIFT 2 1 10",
            "STEP 5",
            "DRIFT 2 4 99",
            "STEP 7",
            "QUERY ALL",
            "STATS",
            "QUIT",
        ]
    )
    guards = "\n".join(
        [
            "DRIFT 1 1 50",
            "ADD_CAR 1 pre 50 50",
            "INIT 30 70",
            "ADD_CAR 1 main 50 50",
            "DRIFT 1 2 50",
            "UNDO 1",
            "DRIFT 1 2 50",
            "RANK 0",
            "RANK 33",
            "STEP 0",
            "STEP 1001",
            "QUERY 99",
            "STATS",
            "QUIT",
        ]
    )
    return [
        case("16_cf_early_exit", "control_flow", "QUIT stops processing trailing input", early),
        case("17_cf_loop_branches", "control_flow", "Repeated drift/step loop branches", loops),
        case("18_cf_guard_recovery", "control_flow", "Guard clauses with rejection then recovery", guards),
    ]


def error_cases():
    syntax = "\n".join(
        [
            "INIT 50 60",
            "INIT 50",
            "INIT 50 60 extra",
            "INIT aa bb",
            "ADD_CAR 1",
            "ADD_CAR 1 name 50",
            "ADD_CAR 1 name 50 60 extra",
            "DRIFT 1 2",
            "DRIFT x 2 50",
            "STEP",
            "STEP abc",
            "UNDO",
            "UNDO zz",
            "QUERY",
            "RANK 1 2",
            "RANK top",
            "STATS extra",
            "BOGUS 1 2",
            "bogus",
            "INIT 50 60",
            "ADD_CAR 1 ok 50 50",
            "QUERY 1",
            "QUIT",
        ]
    )
    domain = "\n".join(
        [
            "INIT 50 60",
            "ADD_CAR 1 ok 50 50",
            "ADD_CAR 1 again 50 50",
            "QUERY 2",
            "DRIFT 2 1 50",
            "DRIFT 1 9 50",
            "DRIFT 1 1 0",
            "UNDO 5",
            "DRIFT 1 2 10",
            "DRIFT 1 2 50",
            "STEP 1",
            "DRIFT 1 2 50",
            "QUERY 1",
            "STATS",
            "UNDO 1",
            "UNDO 1",
            "QUERY 1",
            "QUIT",
        ]
    )
    return [
        case("19_err_syntax_args", "error_handling", "Bad arity, bad types, unknown commands", syntax),
        case("20_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", domain),
    ]


def build_scale(rng):
    lines = ["INIT 55 65"]
    for i in range(1, 25):
        lines.append(
            "ADD_CAR %d car%d %d %d" % (i, i, rng.randint(20, 100), rng.randint(20, 100))
        )
    count = 0
    while count < 560:
        pick = rng.randint(0, 9)
        cid = rng.randint(1, 26)
        if pick <= 3:
            lines.append("DRIFT %d %d %d" % (cid, rng.randint(1, 4), rng.randint(1, 100)))
        elif pick <= 5:
            lines.append("STEP %d" % rng.randint(1, 60))
        elif pick == 6:
            lines.append("QUERY %d" % cid)
        elif pick == 7:
            lines.append("QUERY ALL")
        elif pick == 8:
            lines.append("RANK %d" % rng.randint(1, 8))
        else:
            lines.append("STATS")
        count += 1
    lines.append("QUIT")
    return "\n".join(lines)


def build_churn(rng):
    lines = ["INIT 40 80"]
    live = []
    next_id = 1
    for _ in range(6):
        lines.append("ADD_CAR %d ch%d %d %d" % (next_id, next_id, rng.randint(30, 90), rng.randint(30, 90)))
        live.append(next_id)
        next_id += 1
    for _ in range(520):
        pick = rng.randint(0, 8)
        if pick == 0 and next_id <= 40:
            lines.append("ADD_CAR %d ch%d %d %d" % (next_id, next_id, rng.randint(30, 90), rng.randint(30, 90)))
            live.append(next_id)
            next_id += 1
        elif pick <= 3 and len(live) > 0:
            cid = live[rng.randint(0, len(live) - 1)]
            lines.append("DRIFT %d %d %d" % (cid, rng.randint(1, 4), rng.randint(1, 100)))
        elif pick == 4:
            lines.append("STEP %d" % rng.randint(1, 25))
        elif pick == 5:
            lines.append("UNDO %d" % rng.randint(1, 6))
        elif pick == 6:
            lines.append("QUERY %d" % rng.randint(1, max(next_id, 2)))
        elif pick == 7:
            lines.append("RANK %d" % rng.randint(1, 10))
        else:
            lines.append("STATS")
    lines.append("QUERY ALL")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def stress_cases():
    rng = random.Random(SEED)
    scale = build_scale(rng)
    churn = build_churn(rng)
    return [
        case("21_stress_scale", "stress", "560 mixed operations over 24 cars", scale),
        case("22_stress_adversarial_churn", "stress", "Add/drift/step/undo churn interleaving", churn),
    ]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    all_cases = smoke_cases() + functional_cases() + boundary_cases() + control_cases()
    all_cases += error_cases() + stress_cases()
    entries = []
    for item in all_cases:
        body = item["body"]
        if body.endswith("\n") is False:
            body = body + "\n"
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        path = os.path.join(CASE_DIR, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        entries.append(
            {
                "id": item["id"],
                "tag": item["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": item["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
