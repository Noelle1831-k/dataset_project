"""Deterministic semantic-preservation case generator for Galactic Defender."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def write_case(case_id, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    body = text
    if body and not body.endswith("\n"):
        body += "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale():
    lines = ["INIT 10"]
    for i in range(1, 61):
        planet = (i * 3) % 10 + 1
        attack = (i * 7) % 80 + 5
        hull = (i * 11) % 120 + 10
        fuel = (i * 13) % 90 + 10
        lines.append("DEPLOY %d %d %d %d %d" % (i, planet, attack, hull, fuel))
    for turn in range(200):
        a = RNG.randint(1, 60)
        b = RNG.randint(1, 60)
        dest = RNG.randint(1, 10)
        lines.append("MOVE %d %d" % (a, dest))
        lines.append("ENGAGE %d %d" % (a, b))
        if turn % 2 == 0:
            lines.append("QUERY SHIP %d" % a)
        elif turn % 3 == 0:
            lines.append("QUERY TOP 8")
        else:
            lines.append("QUERY PLANET %d" % dest)
        if turn % 17 == 0:
            lines.append("QUERY STATS")
        if turn % 23 == 0:
            lines.append("UNDO %d" % RNG.randint(1, 3))
    return "\n".join(lines)


def stress_churn():
    lines = ["INIT 8"]
    for i in range(1, 46):
        lines.append("DEPLOY %d %d %d %d %d" % (
            i, (i % 8) + 1, 20 + (i % 45), 20 + (i % 70), 25 + (i % 60)
        ))
    next_id = 46
    for turn in range(130):
        action = turn % 6
        if action == 0:
            lines.append("DEPLOY %d %d %d %d %d" % (
                next_id, (next_id % 8) + 1, 30 + turn % 50,
                30 + turn % 80, 20 + turn % 70
            ))
            next_id += 1
        elif action == 1:
            lines.append("MOVE %d %d" % (
                RNG.randint(1, next_id - 1), RNG.randint(1, 8)
            ))
        elif action == 2:
            lines.append("ENGAGE %d %d" % (
                RNG.randint(1, next_id - 1), RNG.randint(1, next_id - 1)
            ))
        elif action == 3:
            lines.append("UNDO %d" % RNG.randint(1, 4))
        elif action == 4:
            choice = turn % 4
            if choice == 0:
                lines.append("QUERY SHIP %d" % RNG.randint(1, next_id + 2))
            elif choice == 1:
                lines.append("QUERY PLANET %d" % RNG.randint(1, 8))
            elif choice == 2:
                lines.append("QUERY TOP 7")
            else:
                lines.append("QUERY STATS")
        else:
            lines.append("DEPLOY %d %d 1 1 1" % (next_id - 1, turn % 8 + 1))
    return "\n".join(lines)


def build_cases():
    cases = []
    cases.append(write_case(
        "01_smoke_basic", "smoke",
        "INIT 4\nDEPLOY 101 1 40 60 30\nDEPLOY 102 2 25 35 20\n"
        "QUERY SHIP 101\nQUERY PLANET 1\nQUERY STATS\nQUIT",
        "Initialization, two deployments and every basic query shape."))
    cases.append(write_case(
        "02_smoke_workflow", "smoke",
        "INIT 5\nDEPLOY 1 1 30 40 20\nDEPLOY 2 2 15 25 12\n"
        "MOVE 1 5\nENGAGE 1 2\nUNDO 1\nMOVE 1 2\nENGAGE 1 2\n"
        "QUERY PLANET 2\nQUERY TOP 2\nQUIT",
        "Move, failed engagement, rollback and a successful combat workflow."))
    cases.append(write_case(
        "03_func_deploy_read", "functional",
        "INIT 3\nDEPLOY 5 1 11 21 31\nDEPLOY 6 2 12 22 32\n"
        "DEPLOY 7 3 13 23 33\nQUERY SHIP 5\nQUERY SHIP 6\n"
        "QUERY SHIP 7\nQUERY PLANET 2\nQUERY PLANET 3\nQUERY TOP 9",
        "Deployment records, entity lookup, planet scans and ranked listing."))
    cases.append(write_case(
        "04_func_ring_travel", "functional",
        "INIT 8\nDEPLOY 7 1 30 50 40\nMOVE 7 8\nQUERY SHIP 7\n"
        "MOVE 7 4\nQUERY SHIP 7\nMOVE 7 2\nQUERY SHIP 7\n"
        "MOVE 7 1\nQUERY PLANET 1\nQUERY PLANET 8",
        "Clockwise and counter-clockwise ring travel with fuel deductions."))
    cases.append(write_case(
        "05_func_combat_damage", "functional",
        "INIT 6\nDEPLOY 1 1 50 100 20\nDEPLOY 2 1 10 120 20\n"
        "ENGAGE 1 2\nQUERY SHIP 2\nENGAGE 1 2\nQUERY SHIP 2\n"
        "ENGAGE 1 2\nQUERY SHIP 1\nQUERY SHIP 2\nQUERY TOP 2",
        "Repeated combat, local planet defense and target hull depletion."))
    cases.append(write_case(
        "06_func_destroy_kills", "functional",
        "INIT 6\nDEPLOY 11 3 99 200 10\nDEPLOY 12 3 5 40 10\n"
        "ENGAGE 11 12\nQUERY SHIP 12\nQUERY SHIP 11\n"
        "ENGAGE 11 12\nENGAGE 11 11\nQUERY TOP 3\nQUERY STATS",
        "Lethal strike, destruction flag, kill credit and dead-target guard."))
    cases.append(write_case(
        "07_func_undo_chain", "functional",
        "INIT 6\nDEPLOY 7 1 20 30 10\nDEPLOY 8 3 25 45 15\n"
        "MOVE 8 2\nUNDO 1\nQUERY SHIP 8\nENGAGE 7 8\n"
        "UNDO 1\nQUERY SHIP 8\nUNDO 2\nQUERY STATS\nUNDO 1",
        "Multi-step snapshot rollback across travel and combat mutations."))
    cases.append(write_case(
        "08_func_ranking_ties", "functional",
        "INIT 4\nDEPLOY 5 1 30 90 0\nDEPLOY 2 1 50 40 0\n"
        "DEPLOY 9 1 50 60 0\nDEPLOY 1 1 50 60 0\n"
        "QUERY TOP 5\nQUERY TOP 3\nQUERY TOP 1\nQUERY TOP 0",
        "Ranking by kills, attack, hull and ascending ID with exact ties."))
    cases.append(write_case(
        "09_func_stats_aggregate", "functional",
        "INIT 3\nDEPLOY 1 1 10 20 5\nDEPLOY 2 1 20 30 6\n"
        "DEPLOY 3 2 30 40 7\nDEPLOY 4 2 40 50 8\n"
        "DEPLOY 5 3 50 60 9\nQUERY STATS\nENGAGE 2 1\nQUERY STATS\n"
        "QUERY TOP 5",
        "Totals, floor mean, odd median, best planet and post-combat sums."))
    cases.append(write_case(
        "10_func_cross_state", "functional",
        "INIT 2\nDEPLOY 1 1 70 80 12\nDEPLOY 2 2 20 30 5\n"
        "MOVE 1 2\nENGAGE 1 2\nUNDO 1\nQUERY SHIP 1\n"
        "QUERY STATS\nQUERY TOP 2\nINIT 3\nDEPLOY 9 3 15 25 5\n"
        "QUERY PLANET 3\nQUERY TOP 2\nQUERY STATS",
        "Cross-command state, undo restoration and initialization reset."))
    cases.append(write_case(
        "11_edge_empty", "boundary", "\n   \n\t\n\n",
        "Whitespace-only stdin exits zero without output."))
    cases.append(write_case(
        "12_edge_thresholds", "boundary",
        "INIT 4\nDEPLOY 1 1 10 10 0\nMOVE 1 2\nDEPLOY 2 1 99 10 3\n"
        "MOVE 2 2\nQUERY SHIP 2\nDEPLOY 3 2 5 5 0\nENGAGE 2 3\n"
        "QUERY SHIP 3\nQUERY TOP 0\nQUERY TOP 99\nUNDO 4\n"
        "QUERY STATS\nQUERY SHIP 2",
        "Exact fuel cost, one-unit shortfall, lethal hull and query bounds."))
    cases.append(write_case(
        "13_edge_zero_neg_extremes", "boundary",
        "INIT 1\nDEPLOY 1 1 1 1 0\nMOVE 1 1\nMOVE 1 2\n"
        "ENGAGE 1 1\nQUERY SHIP 1\nDEPLOY -1 1 10 10 0\n"
        "QUERY TOP -1\nUNDO 0\nQUERY STATS\nDEPLOY 2 1 1 1 0\n"
        "QUERY TOP 2\nQUERY STATS",
        "Single-planet ring, zero fuel, negative tokens and minimum values."))
    cases.append(write_case(
        "14_edge_single_and_ties", "boundary",
        "INIT 1\nDEPLOY 4 1 20 20 0\nDEPLOY 3 1 20 20 0\n"
        "DEPLOY 2 1 20 20 0\nDEPLOY 1 1 20 20 0\nQUERY TOP 10\n"
        "ENGAGE 1 2\nENGAGE 1 3\nENGAGE 1 4\nQUERY TOP 4\n"
        "QUERY STATS",
        "Single planet, four-way tie, ID tie-break and kill-count reranking."))
    cases.append(write_case(
        "15_cf_early_exits", "control_flow",
        "\nQUERY STATS\nBOGUS\nINIT 3\nDEPLOY 1 1 10\n"
        "DEPLOY 2 1 10 10 5\nENGAGE 2 2\nQUERY SHIP 2\n"
        "DEPLOY 3 1 20 20 5\nENGAGE 3 2\nQUERY SHIP 3\nQUIT\n"
        "INIT 9\nQUERY STATS",
        "Pre-init guards, invalid early returns, self guard and clean exit."))
    cases.append(write_case(
        "16_cf_loop_continue_break", "control_flow",
        "INIT 5\nDEPLOY 11 1 10 20 5\nDEPLOY 12 1 20 30 6\n"
        "DEPLOY 13 1 30 40 7\nDEPLOY 14 1 40 50 8\n"
        "DEPLOY 15 1 50 60 9\nDEPLOY 21 2 60 70 10\n"
        "QUERY PLANET 1\nQUERY TOP 4\nENGAGE 15 11\n"
        "ENGAGE 15 12\nUNDO 1\nENGAGE 15 13\n"
        "QUERY TOP 8\nQUERY PLANET 1\nQUERY STATS\nQUERY TOP 1",
        "Sorted scans, ranking loops, alternating combat and rollback loop."))
    cases.append(write_case(
        "17_err_syntax_args", "error_handling",
        "INIT\nINIT x\nINIT 3 extra\nINIT 3\nDEPLOY 1 2 10\n"
        "DEPLOY 1 x 10 10 5\nDEPLOY 1 1 10x 10 5\n"
        "DEPLOY 1 1 +30 -5 0\nDEPLOY 8 1 +20 +30 +5\n"
        "MOVE\nMOVE q 2\nENGAGE 1\nUNDO\nQUERY\n"
        "QUERY BOGUS 1\nQUERY SHIP\nQUERY SHIP 8\nQUIT",
        "Malformed shapes, strict integers, signed values and recovery."))
    cases.append(write_case(
        "18_err_domain_recovery", "error_handling",
        "INIT 4\nDEPLOY 5 1 10 20 8\nDEPLOY 5 2 10 20 8\n"
        "DEPLOY 6 5 10 20 8\nMOVE 99 2\nDEPLOY 6 1 15 20 6\n"
        "ENGAGE 5 5\nENGAGE 5 6\nUNDO 1\nQUERY SHIP 6\n"
        "DEPLOY 7 1 99 90 0\nENGAGE 7 5\nENGAGE 7 5\n"
        "MOVE 5 2\nUNDO 99\nUNDO 1\nQUERY SHIP 5\nQUERY STATS",
        "Duplicate, planet, self, death and history errors followed by valid work."))
    cases.append(write_case(
        "19_stress_scale", "stress", stress_scale(),
        "Sixty deployments and 600 mixed deterministic operations at scale."))
    cases.append(write_case(
        "20_stress_adversarial_churn", "stress", stress_churn(),
        "Interleaved adds, moves, combat, undo, queries and duplicate deploys."))
    return cases


def main():
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p130_galactic_defender",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
