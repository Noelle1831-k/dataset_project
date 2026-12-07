"""Deterministic semantic-preservation case generator for the hunter engine."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
RECORDS = []


def add_case(case_id, tag, text, description):
    if not text.endswith("\n"):
        text += "\n"
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")


def joined(lines):
    return "\n".join(lines) + "\n"


SITES = ["S1", "S2", "S3", "S4", "S5"]
TREASURES = ["T01", "T02", "T03", "T04", "T05", "T06", "T07", "T08", "T09", "T10", "T11"]


add_case("01_smoke_basic", "smoke", joined([
    "INIT 60 40", "QUERY STATUS", "STATS", "QUIT"
]), "Initialize, inspect status and print aggregate statistics.")

add_case("02_smoke_workflow", "smoke", joined([
    "INIT 70 50", "DIVE S1", "SCAN", "COLLECT T01",
    "QUERY INVENTORY", "STATS", "QUIT"
]), "Basic dive, reveal and collect workflow.")

add_case("03_func_init_status", "functional", joined([
    "QUERY STATUS", "INIT 40 25", "QUERY STATUS", "DIVE S3",
    "QUERY STATUS", "INIT 12 8", "QUERY SITE S3",
    "QUERY TREASURE T05", "QUIT"
]), "Initialization boundaries and reset semantics across status queries.")

add_case("04_func_dive_scan_collect", "functional", joined([
    "INIT 200 60", "DIVE S5", "SCAN", "SCAN", "COLLECT T09",
    "COLLECT T10", "QUERY SITE S5", "DIVE S2", "SCAN", "SCAN",
    "RANK 5", "STATS", "QUIT"
]), "Exercise dives, ordered scans, collection and ranking at two sites.")

add_case("05_func_limit_recovery", "functional", joined([
    "INIT 100 8", "DIVE S4", "SCAN", "SCAN", "SCAN",
    "COLLECT T07", "COLLECT T08", "QUERY INVENTORY",
    "COLLECT T11", "STATS", "UNDO", "STATS", "QUIT"
]), "Capacity rejection recovery followed by undo and recount.")

add_case("06_func_undo_replay", "functional", joined([
    "INIT 150 40", "DIVE S2", "SCAN", "COLLECT T03", "UNDO",
    "QUERY INVENTORY", "UNDO", "QUERY STATUS", "SCAN", "SCAN",
    "COLLECT T03", "COLLECT T04", "UNDO", "UNDO", "UNDO",
    "QUERY STATUS", "STATS", "QUIT"
]), "Nested undo snapshots, replay and inverse state restoration.")

add_case("07_func_query_views", "functional", joined([
    "INIT 80 30", "DIVE S3", "SCAN", "QUERY TREASURE T05",
    "QUERY SITE S3", "QUERY SITES", "QUERY TREASURE T07",
    "QUERY INVENTORY", "QUERY BOGUS", "QUIT"
]), "All query views, hidden/visible status and malformed query kind.")

add_case("08_func_rank_ties", "functional", joined([
    "INIT 200 80", "DIVE S2", "SCAN", "SCAN", "DIVE S4",
    "SCAN", "SCAN", "SCAN", "DIVE S5", "SCAN", "SCAN",
    "RANK 10", "RANK 2", "QUIT"
]), "Multi-key rank ordering with value ties broken by weight and id.")

add_case("09_func_stats_aggregates", "functional", joined([
    "INIT 200 60", "DIVE S5", "SCAN", "SCAN", "COLLECT T10",
    "COLLECT T09", "STATS", "DIVE S2", "SCAN", "SCAN",
    "COLLECT T03", "COLLECT T04", "STATS", "UNDO", "STATS", "QUIT"
]), "Integer mean, odd/even-style median and aggregate totals after undo.")

add_case("10_func_cross_state", "functional", joined([
    "INIT 90 35", "DIVE S1", "SCAN", "SCAN", "COLLECT T02",
    "COLLECT T01", "QUERY INVENTORY", "DIVE S5", "SCAN",
    "COLLECT T09", "RANK 4", "UNDO", "QUERY STATUS", "STATS", "QUIT"
]), "Cross-command state sharing among collect, rank, undo and stats.")

add_case("11_edge_empty", "boundary", "\n   \n\t\n", "Whitespace-only stdin must produce no output and exit zero.")

add_case("12_edge_thresholds", "boundary", joined([
    "INIT 3 20", "DIVE S1", "SCAN", "UNDO", "INIT 5 20",
    "DIVE S1", "SCAN", "INIT 4 4", "DIVE S1", "SCAN",
    "INIT 50 4", "DIVE S1", "SCAN", "COLLECT T01",
    "COLLECT T02", "QUERY STATUS", "INIT 6 30", "DIVE S5",
    "SCAN", "SCAN", "QUIT"
]), "Exact oxygen, zero residue and exact capacity equality boundaries.")

add_case("13_edge_zero_neg_extremes", "boundary", joined([
    "INIT 0 10", "INIT -5 10", "INIT 10 0", "INIT 10 -1",
    "INIT +10 +5", "DIVE S9", "QUERY TREASURE T99",
    "COLLECT T01", "UNDO", "RANK -1", "RANK 0", "SCAN",
    "QUERY SITE S0", "QUIT"
]), "Zero, negative and signed inputs recover without corrupting state.")

add_case("14_edge_single_and_ties", "boundary", joined([
    "INIT 150 15", "DIVE S2", "SCAN", "SCAN", "DIVE S4",
    "SCAN", "SCAN", "SCAN", "RANK 8", "COLLECT T07",
    "STATS", "RANK 6", "UNDO", "QUERY STATUS", "QUIT"
]), "Single-item median, exact capacity and id tie-break among equal values.")

add_case("15_cf_early_exits", "control_flow", joined([
    "INIT 40 12", "COLLECT T01", "UNDO", "DIVE S3",
    "COLLECT T06", "SCAN", "COLLECT T06", "COLLECT T05",
    "COLLECT T06", "QUERY INVENTORY", "SCAN", "COLLECT T06",
    "UNDO", "SCAN", "COLLECT T06", "COLLECT T05",
    "QUERY STATUS", "QUIT"
]), "Guard-clause early exits: no site, no history, hidden, capacity, then recovery.")

add_case("16_cf_loop_continue_break", "control_flow", joined([
    "INIT 60 20", "DIVE S1", "SCAN", "SCAN", "SCAN",
    "SCAN", "SCAN", "COLLECT T02", "UNDO", "COLLECT T01",
    "UNDO", "SCAN", "COLLECT T01", "STATS", "QUIT"
]), "Scan-until-exhausted loop, repeated failures and alternating undo paths.")

add_case("17_err_syntax_args", "error_handling", joined([
    "INIT", "INIT 10", "INIT x 10", "INIT 10 y",
    "INIT 10 10 10", "INIT 30 10", "DIVE", "DIVE S1 extra",
    "SCAN extra", "COLLECT", "COLLECT T01 extra",
    "UNDO extra", "RANK 2 extra", "STATS extra", "QUERY",
    "BOGUS", "QUIT"
]), "Malformed command arity, non-integer arguments and unknown commands.")

add_case("18_err_domain_recovery", "error_handling", joined([
    "INIT 30 10", "DIVE S9", "DIVE S1", "SCAN", "COLLECT T99",
    "COLLECT T07", "QUERY SITE S9", "QUERY TREASURE T99",
    "RANK 101", "QUERY WAT", "UNDO extra", "UNDO", "QUERY STATUS",
    "SCAN", "COLLECT T01", "STATS", "QUIT"
]), "Domain errors followed by valid recovery commands and undo.")

lines = ["INIT 999999 1000"]
for index in range(620):
    roll = RNG.randrange(100)
    if roll < 30:
        lines.append("DIVE " + SITES[RNG.randrange(len(SITES))])
    elif roll < 55:
        lines.append("SCAN")
    elif roll < 69:
        lines.append("COLLECT " + TREASURES[RNG.randrange(len(TREASURES))])
    elif roll < 76:
        lines.append("UNDO")
    elif roll < 84:
        kind = RNG.randrange(4)
        if kind == 0:
            lines.append("QUERY SITE " + SITES[RNG.randrange(len(SITES))])
        elif kind == 1:
            lines.append("QUERY TREASURE " + TREASURES[RNG.randrange(len(TREASURES))])
        elif kind == 2:
            lines.append("QUERY INVENTORY")
        else:
            lines.append("QUERY SITES")
    elif roll < 90:
        lines.append("RANK " + str(RNG.randrange(1, 7)))
    elif roll < 96:
        lines.append("STATS")
    else:
        lines.append("QUERY STATUS")
lines.append("QUIT")
add_case("19_stress_scale", "stress", joined(lines), "620 deterministic mixed operations over the full world map.")

lines = ["INIT 600 100"]
for cycle in range(27):
    if cycle > 0:
        lines.append("INIT %d %d" % (500 + cycle * 7, 90 + cycle))
    lines.append("DIVE S1")
    lines.append("SCAN")
    lines.append("SCAN")
    lines.append("COLLECT T01")
    lines.append("COLLECT T02")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("DIVE S2")
    lines.append("SCAN")
    lines.append("SCAN")
    lines.append("COLLECT T03")
    lines.append("UNDO")
    lines.append("RANK 6")
    lines.append("DIVE S4")
    lines.append("SCAN")
    lines.append("SCAN")
    lines.append("SCAN")
    lines.append("UNDO")
    lines.append("QUERY INVENTORY")
    if cycle % 3 == 0:
        lines.append("QUERY STATUS")
lines.append("QUIT")
add_case("20_stress_adversarial_churn", "stress", joined(lines), "Interleaved reset, dive, scan, collect, undo and query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p103_underwater_treasure_hunter",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": RECORDS,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(RECORDS))
