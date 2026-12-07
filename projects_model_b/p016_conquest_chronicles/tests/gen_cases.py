"""Deterministic generator for Conquest Chronicles parity cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
CASES = []


def add_case(case_id, tag, lines, description):
    """Write one .in file and append its manifest entry."""
    name = case_id + ".in"
    with open(os.path.join(CASES_DIR, name), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def functional_batch():
    """Ten cases covering all commands and algorithm branches."""
    add_case("03_func_register", "functional", [
        "REGISTER 101 plains 300 900 100 1",
        "REGISTER 102 forest 450 600 50 2",
        "REGISTER 103 hills 0 0 0 0",
        "REGISTER 104 coast 1000 5000 5000 1",
        "REGISTER 102 plains 1 1 1 1",
        "REGISTER 105 forest 250 250 250 2",
        "REGISTER 106 hills 750 750 750 1",
    ], "Province creation, every terrain, duplicate rejection")
    add_case("04_func_muster", "functional", [
        "REGISTER 110 plains 100 1000 0 1",
        "MUSTER 110 100",
        "MUSTER 110 1",
        "MUSTER 110 50",
        "FILTER owner=1",
        "REPORT 5",
    ], "Muster costs, accumulation and resource depletion")
    add_case("05_func_march_conquer", "functional", [
        "REGISTER 120 plains 500 1000 5000 1",
        "REGISTER 121 plains 100 200 0 2",
        "MARCH 120 121 200",
        "FILTER owner=1",
        "REPORT",
    ], "Technology-weighted conquest branch")
    add_case("06_func_march_repel", "functional", [
        "REGISTER 130 plains 1000 1000 0 1",
        "REGISTER 131 hills 500 300 0 2",
        "MARCH 130 131 100",
        "MARCH 130 131 200",
        "FILTER owner=2",
    ], "Terrain defence and repel branch")
    add_case("07_func_filter", "functional", [
        "REGISTER 140 forest 100 600 10 1",
        "REGISTER 141 forest 500 100 20 2",
        "REGISTER 142 hills 300 300 30 0",
        "REGISTER 143 coast 50 900 40 1",
        "FILTER terrain=forest",
        "FILTER owner=2 min_garrison=400",
        "FILTER min_resource=200 max_resource=900 min_tech=10",
        "FILTER max_garrison=0",
    ], "Predicate combinations, ranges and empty scans")
    add_case("08_func_report", "functional", [
        "REGISTER 150 plains 100 100 0 1",
        "REGISTER 151 forest 50 250 0 2",
        "REGISTER 152 hills 100 100 0 1",
        "REGISTER 153 coast 100 100 1 0",
        "REGISTER 154 plains 0 250 0 2",
        "REPORT 10",
    ], "Mean, median, p90 and multi-key leaderboard")
    add_case("09_func_rollback", "functional", [
        "REGISTER 160 plains 100 900 0 1",
        "REGISTER 161 forest 200 0 0 2",
        "MUSTER 160 20",
        "MARCH 160 161 50",
        "ROLLBACK 1",
        "FILTER owner=1",
        "ROLLBACK 2",
        "REPORT",
        "ROLLBACK 0",
    ], "Nested rollback chain and zero-step restore")
    add_case("10_func_sort_ties", "functional", [
        "REGISTER 170 plains 20 220 0 1",
        "REGISTER 171 plains 100 100 0 2",
        "REGISTER 172 plains 100 100 0 0",
        "REGISTER 173 forest 60 100 8 1",
        "REGISTER 174 hills 0 250 0 2",
        "REPORT 10",
    ], "Score ties resolved by garrison then id")
    add_case("11_func_cross_state", "functional", [
        "REGISTER 180 plains 400 1200 1000 1",
        "REGISTER 181 forest 300 500 0 2",
        "MUSTER 180 100",
        "MARCH 180 181 400",
        "FILTER owner=1",
        "REPORT 2",
        "ROLLBACK 2",
        "REPORT 2",
        "ROLLBACK 2",
        "FILTER",
    ], "Cross-command state, report then rollback replay")
    add_case("12_func_mixed", "functional", [
        "REGISTER 190 coast 200 300 0 1",
        "REGISTER 191 hills 100 100 0 1",
        "REGISTER 192 forest 800 100 0 2",
        "MUSTER 190 50",
        "MARCH 190 192 50",
        "FILTER terrain=forest",
        "REPORT 3",
        "ROLLBACK 1",
        "FILTER min_garrison=100",
        "REPORT",
    ], "Full command mix with query after rollback")


def boundary_batch():
    """Four threshold, empty, extreme and tie cases."""
    add_case("13_edge_empty", "boundary", [
        "",
        "   ",
        "REPORT",
        "FILTER",
        "ROLLBACK 0",
        "REPORT 1",
        "FILTER owner=0",
    ], "Empty registry and blank-line handling")
    add_case("14_edge_thresholds", "boundary", [
        "REGISTER 500 plains 1000000 1000000 5000 1",
        "REGISTER 501 hills 0 300 0 2",
        "REGISTER 600 plains 100 0 0 2",
        "REGISTER 601 plains 500 0 0 1",
        "FILTER min_garrison=1000000 max_garrison=1000000",
        "FILTER min_tech=5000 max_tech=5000",
        "MUSTER 501 100",
        "MUSTER 501 1",
        "MARCH 601 600 100",
    ], "Exact min/max filters, exact muster cost, equal battle")
    add_case("15_edge_zero_neg_extremes", "boundary", [
        "REGISTER 700 forest 0 0 0 0",
        "FILTER min_garrison=0 max_garrison=0",
        "MUSTER 700 1",
        "MARCH 700 700 1",
        "REPORT 0",
        "ROLLBACK -1",
        "REGISTER 701 plains 999999999 0 0 1",
        "REGISTER 702 volcano 1 1 0 1",
        "REGISTER 703 plains 1 1 999999 1",
        "REGISTER 704 plains 1 1 1000000 3",
    ], "Zeros, negatives, oversized numbers and unknown terrain")
    add_case("16_edge_single_and_ties", "boundary", [
        "REGISTER 710 coast 5 7 11 1",
        "REPORT",
        "FILTER terrain=coast",
        "FILTER min_resource=7 max_resource=7",
        "ROLLBACK 0",
        "REGISTER 711 forest 5 7 11 2",
        "REPORT 5",
    ], "Single-entity report and duplicate-score tie scan")


def control_batch():
    """Two early-exit and loop-control cases."""
    add_case("17_cf_early_exits", "control_flow", [
        "REGISTER 800 plains 10 100 0 1",
        "REPORT",
        "EXIT",
        "REGISTER 801 forest 20 200 0 2",
        "REPORT 10",
    ], "EXIT terminates before trailing commands")
    add_case("18_cf_loop_continue_break", "control_flow", [
        "",
        "REGISTER 810 hills 10 100 0 1",
        "",
        "BOGUS",
        "FILTER owner=1",
        "",
        "MUSTER 810 5",
        "ROLLBACK 1",
        "REGISTER 811 forest 10 100 0 2",
        "FILTER owner=2",
        "QUIT",
        "REPORT",
    ], "Blank-line continue, guard recovery and QUIT break")


def error_batch():
    """Two malformed-input and domain-recovery cases."""
    add_case("19_err_syntax_args", "error_handling", [
        "BOGUS",
        "REGISTER 1 plains 100 100 10",
        "REGISTER x plains 100 100 10 1",
        "REGISTER 2 swamp 100 100 10 1",
        "REGISTER 3 plains -1 0 0 1",
        "REGISTER 4 plains 1.5 1 0 1",
        "FILTER owner",
        "FILTER owner=9",
        "FILTER bogus=1",
        "FILTER owner=1 owner=2",
        "REPORT 0",
        "ROLLBACK x",
        "REGISTER 5 plains 1 1 1 1",
    ], "Unknown commands, arity, token and predicate failures")
    add_case("20_err_domain_recovery", "error_handling", [
        "MUSTER 999 10",
        "REGISTER 900 plains 100 100 0 1",
        "REGISTER 900 forest 1 1 1 2",
        "MUSTER 900 100",
        "MUSTER 900 1",
        "MARCH 900 900 1",
        "REGISTER 901 plains 100 0 0 2",
        "MARCH 900 901 101",
        "ROLLBACK 99",
        "REPORT",
        "MUSTER 900 10",
        "ROLLBACK 1",
        "FILTER owner=1",
    ], "Domain errors followed by valid recovery commands")


def stress_scale():
    """A 600+ command deterministic scale exercise."""
    lines = []
    players = []
    for index in range(240):
        pid = 2000 + index
        owner = index % 3
        terrain = ("plains", "forest", "hills", "coast")[index % 4]
        garrison = RNG.randint(50, 800)
        resource = RNG.randint(1000, 4000)
        tech = RNG.randint(0, 400)
        lines.append("REGISTER %d %s %d %d %d %d" %
                     (pid, terrain, garrison, resource, tech, owner))
        if owner == 1:
            players.append(pid)
    for step in range(180):
        pid = players[step % len(players)]
        lines.append("MUSTER %d %d" % (pid, RNG.randint(1, 20)))
    rivals = [2000 + index for index in range(1, 240, 3)]
    for step in range(160):
        source = players[step % len(players)]
        target = rivals[(step * 7) % len(rivals)]
        lines.append("MARCH %d %d %d" % (source, target, RNG.randint(1, 60)))
    for step in range(50):
        if step % 2 == 0:
            lines.append("REPORT %d" % (1 + step % 10))
        else:
            lines.append("FILTER owner=%d min_garrison=%d" %
                         (step % 3, RNG.randint(0, 400)))
    lines.append("REPORT 10")
    add_case("21_stress_scale", "stress", lines,
             "630+ deterministic registrations, musters, marches and queries")


def stress_churn():
    """Eighteen interleaved mutation/query/rollback cycles."""
    lines = [
        "REGISTER 3000 plains 1000 9000 100 1",
        "REGISTER 3001 forest 900 9000 100 1",
        "REGISTER 3002 hills 800 5000 0 2",
        "REGISTER 3003 coast 700 5000 0 0",
    ]
    for cycle in range(70):
        player = 3000 + (cycle % 2)
        rival = 3002 + (cycle % 2)
        lines.append("MUSTER %d %d" % (player, RNG.randint(5, 25)))
        lines.append("MARCH %d %d %d" % (player, rival, RNG.randint(10, 80)))
        lines.append("FILTER owner=1 min_garrison=%d" % (cycle % 150))
        lines.append("REPORT %d" % (1 + cycle % 3))
        lines.append("ROLLBACK 2")
        lines.append("MUSTER %d 5" % player)
        lines.append("ROLLBACK 1")
        lines.append("FILTER terrain=%s" %
                     ("hills" if cycle % 2 == 0 else "forest"))
    lines.append("REPORT 10")
    add_case("22_stress_adversarial_churn", "stress", lines,
             "560 interleaved mutations, reports, filters and rollbacks")


def smoke_batch():
    """Two quick end-to-end smoke cases."""
    add_case("01_smoke_basic", "smoke", [
        "REGISTER 1 plains 300 900 100 1",
        "REGISTER 2 forest 450 600 50 2",
        "REPORT",
        "FILTER owner=1",
        "EXIT",
    ], "Basic registration and reporting")
    add_case("02_smoke_workflow", "smoke", [
        "REGISTER 10 hills 500 1200 200 1",
        "REGISTER 11 plains 180 300 0 2",
        "MUSTER 10 100",
        "FILTER min_garrison=500",
        "MARCH 10 11 300",
        "REPORT 5",
        "EXIT",
    ], "Muster, march and report workflow")


def main():
    """Generate every case file and the manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_batch()
    functional_batch()
    boundary_batch()
    control_batch()
    error_batch()
    stress_scale()
    stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p016_conquest_chronicles",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w",
              encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
