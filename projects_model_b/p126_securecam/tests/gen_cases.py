"""Generate deterministic SecureCam protocol cases and manifest (seed 7777)."""

import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
MANIFEST = ROOT / "manifest.json"


def add_case(case_id, tag, body, description):
    """Write one input file and append its manifest entry."""
    path = CASES / f"{case_id}.in"
    path.write_text(body.rstrip("\n") + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def repeated(command, count):
    """Repeat a command line deterministically."""
    return [command for _ in range(count)]


def stress_scale(rng):
    """Build a 500-plus command mixed workload."""
    lines = []
    zones = ["lobby", "garage", "roof", "dock"]
    ids = [f"cam{i:02d}" for i in range(12)]
    for index, cid in enumerate(ids):
        lines.append(f"REGISTER {cid} {zones[index % len(zones)]} {(index % 5) + 1}")
    kinds = ["MOTION", "NETWORK", "ACCESS", "TAMPER"]
    statuses = ["ONLINE", "OFFLINE", "TAMPERED"]
    for step in range(570):
        roll = rng.randint(1, 100)
        cid = rng.choice(ids)
        if roll <= 44:
            lines.append(
                f"EVENT {cid} {rng.randint(1, 5)} {rng.choice(kinds)}"
            )
        elif roll <= 62:
            lines.append(
                f"UPDATE {cid} {rng.choice(statuses)} {rng.randint(1, 5)}"
            )
        elif roll <= 69:
            lines.append(f"REMOVE {cid}")
        elif roll <= 78:
            fresh = f"new{rng.randint(0, 30):02d}"
            lines.append(
                f"REGISTER {fresh} {rng.choice(zones)} {rng.randint(1, 5)}"
            )
        elif roll <= 93:
            zone = rng.choice(zones + ["*"])
            status = rng.choice(statuses + ["*"])
            sort = rng.choice(["risk", "id", "events"])
            top = rng.randint(1, 8)
            lines.append(
                f"FILTER zone={zone} status={status} minrisk={rng.randint(0, 80)} "
                f"sort={sort} top={top}"
            )
        elif roll <= 98:
            lines.append(f"REPORT")
        else:
            lines.append(f"ROLLBACK {rng.randint(1, 3)}")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


def stress_churn():
    """Build repeated create/update/remove/rollback/query cycles."""
    lines = []
    zones = ["vault", "corridor", "perimeter"]
    for index in range(35):
        cid = f"churn{index:02d}"
        priority = (index % 5) + 1
        lines.append(f"REGISTER {cid} {zones[index % 3]} {priority}")
        lines.append(f"EVENT {cid} {(index % 5) + 1} TAMPER")
        lines.append(f"UPDATE {cid} OFFLINE {((index + 1) % 5) + 1}")
        lines.append(f"REMOVE {cid}")
        lines.append("ROLLBACK 2")
        lines.append(f"FILTER zone={zones[index % 3]} sort=risk top=5")
        lines.append("ROLLBACK 1")
        lines.append("REPORT")
    lines.append("ROLLBACK 7")
    lines.append("FILTER sort=id top=10")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


def main():
    """Create all 20 covered cases and the schema-2.0 manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []

    cases.append(add_case(
        "01_smoke_basic", "smoke",
        "REGISTER cam-alpha north 2\nREGISTER cam-beta south 4\n"
        "FILTER\nREPORT\nEVENT cam-alpha 3 TAMPER\nFILTER sort=risk top=5\nEXIT",
        "Register, list, report, and score a basic event."
    ))
    cases.append(add_case(
        "02_smoke_workflow", "smoke",
        "REGISTER gate-01 lobby 3\nUPDATE gate-01 OFFLINE 4\n"
        "EVENT gate-01 4 ACCESS\nREGISTER door-02 lobby 2\n"
        "EVENT door-02 5 TAMPER\nEVENT gate-01 3 TAMPER\n"
        "FILTER zone=lobby sort=risk top=3\nREPORT\nROLLBACK 2\n"
        "FILTER sort=id top=10\nQUIT",
        "End-to-end camera lifecycle with rollback and quit."
    ))
    cases.append(add_case(
        "03_func_register_duplicates", "functional",
        "REGISTER cam-a north 2\nREGISTER cam-b north 4\n"
        "REGISTER cam-a west 1\nREGISTER CAM-C east 5\n"
        "UPDATE cam-b OFFLINE 3\nUPDATE cam-a online 2\n"
        "FILTER sort=id top=10\nREMOVE cam-c\nFILTER sort=id top=10\n"
        "REGISTER cam-c east 3\nREPORT\nEXIT",
        "Registration normalization, duplicate rejection, and reinsertion."
    ))
    cases.append(add_case(
        "04_func_update_state", "functional",
        "REGISTER u1 zone1 1\nREGISTER u2 zone1 3\n"
        "UPDATE u1 OFFLINE 5\nUPDATE u1 TAMPERED 2\n"
        "UPDATE u2 ONLINE 4\nUPDATE u1 OFFLINE 0\n"
        "UPDATE missing ONLINE 2\nFILTER status=TAMPERED top=5\n"
        "FILTER status=offline top=5\nREPORT\nEXIT",
        "Status and priority transitions with invalid recovery."
    ))
    cases.append(add_case(
        "05_func_event_scoring", "functional",
        "REGISTER e1 yard 1\nEVENT e1 5 TAMPER\nEVENT e1 5 TAMPER\n"
        "EVENT e1 4 ACCESS\nEVENT e1 3 TAMPER\nEVENT e1 5 TAMPER\n"
        "FILTER sort=risk\nREGISTER e2 gate 5\nUPDATE e2 TAMPERED 5\n"
        "EVENT e2 1 MOTION\nREPORT\nEXIT",
        "Exact event load arithmetic and alert threshold crossing."
    ))
    cases.append(add_case(
        "06_func_filter_sort_ties", "functional",
        "REGISTER t-a z 1\nREGISTER t-b z 1\nREGISTER t-c z 1\n"
        "EVENT t-a 2 ACCESS\nEVENT t-b 2 ACCESS\nEVENT t-c 2 ACCESS\n"
        "FILTER sort=risk top=2\nFILTER sort=id top=2\n"
        "FILTER sort=events top=2\nREPORT\nEXIT",
        "Equal-risk tie-breaking across all three sort modes."
    ))
    cases.append(add_case(
        "07_func_filter_predicates", "functional",
        "REGISTER f-a north 1\nREGISTER f-b south 2\n"
        "REGISTER f-c north 3\nREGISTER f-d north 4\n"
        "EVENT f-a 3 TAMPER\nEVENT f-b 2 ACCESS\n"
        "EVENT f-c 5 NETWORK\nEVENT f-d 5 TAMPER\n"
        "UPDATE f-c OFFLINE 3\nFILTER zone=north minrisk=15 sort=risk top=5\n"
        "FILTER status=online sort=id top=10\n"
        "FILTER minrisk=34 sort=events top=2\n"
        "FILTER zone=* status=* minrisk=100 top=3\nREPORT\nEXIT",
        "Zone, status, and minimum-risk conjunctions with empty results."
    ))
    cases.append(add_case(
        "08_func_report_statistics", "functional",
        "REGISTER s1 z 1\nREGISTER s2 z 1\nREGISTER s3 z 2\n"
        "REGISTER s4 z 4\nREGISTER s5 z 5\n"
        "EVENT s2 1 TAMPER\nEVENT s3 2 TAMPER\nEVENT s4 3 TAMPER\n"
        "EVENT s5 4 TAMPER\nUPDATE s5 TAMPERED 5\n"
        "FILTER sort=risk\nREPORT\nEXIT",
        "Mean, median, p90, and high-risk aggregation."
    ))
    cases.append(add_case(
        "09_func_rollback_chains", "functional",
        "REGISTER r1 z 1\nREGISTER r2 z 2\nEVENT r1 5 TAMPER\n"
        "UPDATE r2 TAMPERED 2\nROLLBACK 1\nFILTER sort=id\n"
        "ROLLBACK 3\nREPORT\nEVENT r1 2 MOTION\nREGISTER r3 z 3\n"
        "EVENT r3 4 ACCESS\nROLLBACK 2\nROLLBACK 1\nREPORT\nEXIT",
        "Nested snapshot replay, empty rollback, and post-replay state."
    ))
    cases.append(add_case(
        "10_func_cross_command_state", "functional",
        "REGISTER x1 dock 3\nREGISTER x2 dock 1\nEVENT x1 5 TAMPER\n"
        "REMOVE x1\nREGISTER x1 dock 2\nEVENT x1 2 ACCESS\n"
        "UPDATE x2 OFFLINE 4\nROLLBACK 2\nFILTER sort=id top=10\n"
        "ROLLBACK 2\nFILTER sort=id top=10\nREPORT\nEXIT",
        "Remove, recreate, journal replay, and identifier resurrection."
    ))
    cases.append(add_case(
        "11_edge_empty", "boundary",
        "\n   \nFILTER\nREPORT\nROLLBACK 1\n\nEXIT\nREPORT\nBOGUS",
        "Empty registry queries, blank-line skipping, and post-exit ignore."
    ))
    edge_threshold = [
        "REGISTER edge-a z 1",
        *repeated("EVENT edge-a 1 TAMPER", 19),
        "FILTER minrisk=99 top=1",
        "EVENT edge-a 1 TAMPER",
        "FILTER minrisk=100 top=1",
        "UPDATE edge-a TAMPERED 1",
        "FILTER status=TAMPERED top=1",
        "REGISTER edge-b z 5",
        *repeated("EVENT edge-b 5 TAMPER", 40),
        "FILTER minrisk=0 top=50",
        "REPORT",
        "EXIT",
    ]
    cases.append(add_case(
        "12_edge_thresholds", "boundary", "\n".join(edge_threshold),
        "Alert boundary at 99/100, status penalty, and risk cap."
    ))
    cases.append(add_case(
        "13_edge_zero_neg_extremes", "boundary",
        "REGISTER neg-a z 0\nREGISTER neg-a z 6\nREGISTER neg-a z -1\n"
        "REGISTER neg-b z 1\nEVENT neg-b 0 TAMPER\nEVENT neg-b 6 TAMPER\n"
        "EVENT neg-b -2 TAMPER\nFILTER minrisk=-1\nFILTER top=0\n"
        "FILTER top=51\nROLLBACK 0\nROLLBACK -1\nROLLBACK 101\n"
        "REGISTER neg-c z +2\nEVENT neg-c +1 MOTION\n"
        "FILTER minrisk=0 top=50\nREPORT\nEXIT",
        "Zero, negative, signed, and out-of-range numeric sweeps."
    ))
    cases.append(add_case(
        "14_edge_single_and_ties", "boundary",
        "REGISTER solo only 1\nEVENT solo 2 ACCESS\n"
        "FILTER sort=risk top=1\nREGISTER tie-a z 1\n"
        "REGISTER tie-b z 1\nEVENT tie-a 2 ACCESS\nEVENT tie-b 2 ACCESS\n"
        "FILTER sort=risk top=2\nFILTER sort=id top=2\n"
        "FILTER sort=events top=2\nREPORT\nEXIT",
        "Single-camera top-K and multi-key tied rankings."
    ))
    cases.append(add_case(
        "15_cf_early_exits", "control_flow",
        "REGISTER cf-a z 1\nFILTER sort=id\nEXIT\n"
        "UPDATE cf-a TAMPERED 5\nREPORT\nQUIT\nREGISTER cf-b z 2",
        "Early exit short-circuiting with unread trailing commands."
    ))
    cases.append(add_case(
        "16_cf_loop_continue_break", "control_flow",
        "\nREGISTER loop-a z 1\n   \nUPDATE loop-a ONLINE 3\n"
        "\nFILTER zone=z sort=risk top=1\n\t\nREPORT\nQUIT\n"
        "EVENT loop-a 5 TAMPER\nEXIT",
        "Blank-line continue behavior and explicit loop break."
    ))
    cases.append(add_case(
        "17_err_syntax_args", "error_handling",
        "BOGUS\nREGISTER\nREGISTER a b\nREGISTER a b 1 extra\n"
        "REGISTER !bad z 1\nREGISTER good bad!zone 1\n"
        "REGISTER good z abc\nREGISTER good z 0\n"
        "UPDATE nope BAD 1\nUPDATE nope ONLINE 1\n"
        "EVENT nope 1 WARP\nEVENT nope 2 MOTION\n"
        "FILTER zone=north=1\nFILTER frame=north\nFILTER sort=wat\n"
        "FILTER top=x\nREMOVE nope\nREPORT extra\nROLLBACK x\nEXIT",
        "Unknown commands, arity, identifiers, types, keys, and options."
    ))
    cases.append(add_case(
        "18_err_domain_recovery", "error_handling",
        "REGISTER ok z 2\nREGISTER ok z 3\nUPDATE ghost ONLINE 1\n"
        "EVENT ghost 4 TAMPER\nREMOVE ghost\nROLLBACK 3\n"
        "FILTER top=999\nEVENT ok 9 TAMPER\nUPDATE ok BAD 1\n"
        "EVENT ok 3 TAMPER\nUPDATE ok TAMPERED 4\n"
        "FILTER sort=risk\nREPORT\nROLLBACK 2\nFILTER sort=id\nREPORT\nEXIT",
        "Domain failures followed by valid recovery and replay."
    ))
    rng = random.Random(SEED)
    cases.append(add_case(
        "19_stress_scale", "stress", stress_scale(rng),
        "500-plus deterministic mixed command workload."
    ))
    cases.append(add_case(
        "20_stress_adversarial_churn", "stress", stress_churn(),
        "Interleaved create, update, remove, rollback, filter, report cycles."
    ))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p126_securecam",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases with seed {SEED}")


if __name__ == "__main__":
    main()
