"""Deterministic generator for the Project Monitor semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p057_project_monitor"

CASE_SPECS = []


def add_case(case_id, tag, description, lines):
    CASE_SPECS.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def basic_lines():
    return [
        "INIT 2000",
        "ADD ALPHA 400 6 3",
        "ADD BETA 250 4 5",
        "STATE ALPHA",
        "STATE BETA",
        "STATS",
        "QUIT",
    ]


def workflow_lines():
    return [
        "INIT 3000",
        "ADD CORE 600 8 4",
        "ADD EDGE 300 5 2",
        "ALLOC CORE 50",
        "ALLOC EDGE 20",
        "TICK 2",
        "RANK 2",
        "TICK 2",
        "RANK 0",
        "STATS",
        "STATE CORE",
    ]


def init_add_lines():
    return [
        "INIT 1000",
        "ADD P1 400 10 3",
        "ADD P2 600 12 1",
        "ADD P3 1 5 5",
        "ADD P2 10 10 10",
        "STATE P1",
        "STATE P2",
        "STATS",
        "ADD P4 0 5 5",
        "ADD P5 1000001 5 5",
        "ADD P6 5 100001 5",
        "ADD P7 5 5 6",
        "ADD P8 5 5 0",
    ]


def alloc_tick_lines():
    return [
        "INIT 5000",
        "ADD A 1000 20 4",
        "ALLOC A 10",
        "TICK 2",
        "STATE A",
        "ALLOC A 60",
        "TICK 3",
        "STATE A",
        "ALLOC A 100",
        "TICK 2",
        "STATE A",
        "TICK 4",
        "STATE A",
        "STATS",
    ]


def drop_refund_lines():
    return [
        "INIT 900",
        "ADD R1 300 5 2",
        "ADD R2 300 5 2",
        "ADD R3 300 6 3",
        "DROP R2",
        "ADD R4 300 7 1",
        "STATS",
        "DROP R9",
        "DROP R1",
        "STATS",
        "ADD R1 500 9 4",
        "STATE R1",
        "STATS",
    ]


def undo_layers_lines():
    return [
        "INIT 2000",
        "ADD U1 500 10 3",
        "ADD U2 500 10 3",
        "ALLOC U1 30",
        "TICK 2",
        "UNDO",
        "UNDO",
        "STATE U1",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
    ]


def rank_ties_lines():
    return [
        "INIT 4000",
        "ADD T1 100 9 3",
        "ADD T2 100 9 3",
        "ADD T3 100 9 3",
        "ADD T4 100 9 3",
        "ALLOC T1 20",
        "ALLOC T2 20",
        "ALLOC T3 20",
        "ALLOC T4 10",
        "TICK 2",
        "RANK 0",
        "RANK 2",
        "RANK 1",
        "RANK 9",
        "STATS",
    ]


def stats_aggregate_lines():
    return [
        "INIT 3000",
        "ADD S1 100 3 1",
        "ADD S2 100 20 2",
        "ADD S3 100 20 3",
        "ALLOC S1 100",
        "ALLOC S2 50",
        "ALLOC S3 0",
        "TICK 4",
        "STATE S1",
        "STATE S2",
        "STATE S3",
        "STATS",
        "RANK 0",
    ]


def state_detail_lines():
    return [
        "INIT 2500",
        "ADD D1 800 4 5",
        "ALLOC D1 100",
        "TICK 2",
        "STATE D1",
        "TICK 1",
        "STATE D1",
        "TICK 4",
        "STATE D1",
        "ALLOC D1 10",
        "STATE D1",
        "STATS",
    ]


def cross_state_lines():
    return [
        "INIT 1500",
        "ADD C1 400 6 2",
        "ALLOC C1 25",
        "ADD C2 400 6 2",
        "ALLOC C2 25",
        "TICK 2",
        "DROP C1",
        "STATS",
        "UNDO",
        "STATS",
        "RANK 1",
        "TICK 3",
        "RANK 0",
        "STATS",
    ]


def edge_empty_lines():
    return ["   ", "", "\t\t", ""]


def edge_threshold_lines():
    return [
        "INIT 101",
        "ADD T1 100 100 1",
        "ADD T2 1 100 5",
        "ALLOC T1 100",
        "TICK 3",
        "STATE T1",
        "TICK 1",
        "STATE T1",
        "ALLOC T1 5",
        "TICK 99",
        "STATE T2",
        "TICK 1",
        "STATE T2",
        "STATS",
    ]


def edge_extremes_lines():
    return [
        "INIT 0",
        "ADD Z1 1 1 1",
        "TICK 1",
        "INIT -1",
        "INIT 1000000001",
        "INIT 1000000000",
        "ADD Z1 1000000 100000 5",
        "TICK 0",
        "TICK -3",
        "TICK 10000",
        "ALLOC Z1 101",
        "ALLOC Z1 -1",
        "ALLOC Z1 0",
        "STATE Z1",
        "ADD Z2 999999999 1 1",
        "STATS",
    ]


def edge_single_tie_lines():
    return [
        "INIT 50",
        "ADD SOLO 50 3 4",
        "ALLOC SOLO 7",
        "TICK 3",
        "RANK 0",
        "STATE SOLO",
        "STATS",
        "ADD SOLO 1 3 4",
        "RANK 0",
    ]


def cf_early_exit_lines():
    return [
        "INIT 800",
        "ADD E1 100 5 1",
        "QUIT",
        "ADD E2 100 5 1",
        "STATS",
    ]


def cf_loop_lines():
    return [
        "INIT 6000",
        "ADD L1 100 6 1",
        "ADD L2 100 6 1",
        "ADD L3 100 6 3",
        "ALLOC L1 5",
        "ALLOC L2 40",
        "ALLOC L3 100",
        "TICK 1",
        "TICK 1",
        "TICK 1",
        "STATE L1",
        "STATE L2",
        "STATE L3",
        "TICK 1",
        "STATE L1",
        "STATE L2",
        "STATE L3",
        "TICK 1",
        "STATE L1",
        "STATE L2",
        "STATE L3",
        "TICK 1",
        "STATE L1",
        "STATE L2",
        "STATE L3",
        "STATS",
        "RANK 0",
    ]


def err_syntax_lines():
    return [
        "INIT 500",
        "ADD",
        "ADD X",
        "ADD X 10 10",
        "ADD X 10 10 10 10",
        "TICK abc",
        "TICK 1 2",
        "RANK",
        "RANK x",
        "RANK 1 2",
        "STATS extra",
        "STATE",
        "STATE X Y",
        "ALLOC X",
        "ALLOC X 1 2",
        "UNDO now",
        "DROP",
        "DROP X Y",
        "INIT",
        "INIT 10 20",
        "FLY 1",
        "add X 10 10 10",
        "stats",
    ]


def err_domain_lines():
    return [
        "INIT 700",
        "UNDO",
        "ALLOC NOPE 10",
        "STATE NOPE",
        "DROP NOPE",
        "ADD G1 400 3 2",
        "ADD G1 100 3 2",
        "ADD G2 300 3 2",
        "ADD G3 10 3 2",
        "ALLOC G1 100",
        "TICK 3",
        "STATE G1",
        "ALLOC G1 10",
        "ADD G4 1 3 2",
        "DROP G2",
        "ADD G5 300 3 2",
        "STATS",
        "RANK 0",
        "STATE G5",
    ]


def stress_lines(total, seed, churn):
    rnd = random.Random(seed)
    ids = ["P%02d" % (index + 1) for index in range(12)]
    lines = ["INIT 5000000"]
    while len(lines) < total:
        roll = rnd.random()
        pid = ids[rnd.randrange(len(ids))]
        if roll < 0.20:
            lines.append("ADD {0} {1} {2} {3}".format(
                pid, rnd.randrange(1, 900), rnd.randrange(4, 60), rnd.randrange(1, 6)))
        elif roll < 0.42:
            lines.append("ALLOC {0} {1}".format(pid, rnd.randrange(0, 101)))
        elif roll < 0.62:
            lines.append("TICK {0}".format(rnd.randrange(1, 6)))
        elif roll < 0.72:
            lines.append("STATE {0}".format(pid))
        elif roll < 0.80:
            lines.append("DROP {0}".format(pid))
        elif roll < 0.86:
            lines.append("UNDO")
        elif roll < 0.94:
            lines.append("RANK {0}".format(rnd.randrange(0, 5)))
        elif roll < 0.97:
            lines.append("STATS")
        else:
            junk = rnd.randrange(4)
            if junk == 0:
                lines.append("ADD {0} -5 9 3".format(pid))
            elif junk == 1:
                lines.append("ALLOC {0} 150".format(pid))
            elif junk == 2:
                lines.append("TICK 0")
            else:
                lines.append("BOGUS {0}".format(pid))
    if churn:
        lines.append("STATS")
    return lines


add_case("01_smoke_basic", "smoke", "init, two projects, state and stats", basic_lines())
add_case("02_smoke_workflow", "smoke", "full allocate/tick/rank workflow", workflow_lines())
add_case("03_func_init_add", "functional", "init plus add validation branches", init_add_lines())
add_case("04_func_alloc_tick", "functional", "allocation driven progress and spend", alloc_tick_lines())
add_case("05_func_drop_refund", "functional", "drop refunds budget and frees identifier", drop_refund_lines())
add_case("06_func_undo_layers", "functional", "stacked undo across add/alloc/tick", undo_layers_lines())
add_case("07_func_rank_ties", "functional", "rank ordering with score ties", rank_ties_lines())
add_case("08_func_stats_aggregate", "functional", "status split and aggregate averages", stats_aggregate_lines())
add_case("09_func_state_detail", "functional", "single project lifecycle detail", state_detail_lines())
add_case("10_func_cross_state", "functional", "cross command state coherence", cross_state_lines())
add_case("11_edge_empty", "boundary", "whitespace only stream produces no output", edge_empty_lines())
add_case("12_edge_thresholds", "boundary", "exact budget, deadline and progress boundaries", edge_threshold_lines())
add_case("13_edge_zero_neg_extremes", "boundary", "zero, negative and extreme integers", edge_extremes_lines())
add_case("14_edge_single_and_ties", "boundary", "single project portfolio and duplicate id", edge_single_tie_lines())
add_case("15_cf_early_exits", "control_flow", "quit short circuits the remaining stream", cf_early_exit_lines())
add_case("16_cf_loop_continue_break", "control_flow", "per tick loop skips finished projects and caps", cf_loop_lines())
add_case("17_err_syntax_args", "error_handling", "malformed arity, tokens and commands", err_syntax_lines())
add_case("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", err_domain_lines())
add_case("19_stress_scale", "stress", "600 command deterministic scale run", stress_lines(600, 7001, False))
add_case("20_stress_adversarial_churn", "stress", "400 command churn of add/update/drop/undo", stress_lines(400, 9026, True))
add_case("21_edge_eof_no_quit", "boundary", "stream ends at EOF without quit token", workflow_lines()[:-1])
add_case("22_func_rank_then_state", "functional", "ranked listing followed by detail re-read", rank_ties_lines()[:-1] + ["STATE T2", "STATS"])


def write_cases():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for spec in CASE_SPECS:
        name = spec["id"]
        in_file = "cases/{0}.in".format(name)
        path = os.path.join(BASE, in_file)
        text = "\n".join(spec["lines"])
        if text:
            text += "\n"
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": name,
            "tag": spec["tag"],
            "in_file": in_file,
            "out_file": "cases/{0}.out".format(name),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": spec["description"],
        })
    manifest_path = os.path.join(BASE, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(CASE_SPECS)


if __name__ == "__main__":
    total = write_cases()
    print("generated {0} cases".format(total))
