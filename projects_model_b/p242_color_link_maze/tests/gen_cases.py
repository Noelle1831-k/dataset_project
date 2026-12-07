"""Deterministic case generator for Color Link Maze (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
COLORS = ("RED", "BLUE", "GREEN", "YELLOW")
CASES.mkdir(parents=True, exist_ok=True)
rng = random.Random(7777)
records = []


def add(case_id, tag, lines, description):
    """Write one input file and append its manifest descriptor."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    records.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", [
    "INIT 3 3", "PLACE 1 RED 0 0", "PLACE 2 RED 0 1", "LINK 1 2",
    "EVAL", "QUERY STATS", "EXIT"], "basic place-link-evaluate cycle")
add("02_smoke_workflow", "smoke", [
    "INIT 4 4", "PLACE 1 BLUE 1 1", "PLACE 2 BLUE 1 2",
    "PLACE 3 GREEN 2 2", "PLACE 4 GREEN 2 3",
    "LINK 1 2", "LINK 3 4", "LINK 2 3", "EVAL", "UNDO",
    "QUERY TOP 3", "QUIT"], "multi-color workflow with rejection and rollback")
add("03_func_lifecycle", "functional", [
    "INIT 4 3", "PLACE 1 RED 0 0", "PLACE 2 RED 0 1",
    "PLACE 3 BLUE 1 1", "PLACE 4 BLUE 1 2",
    "LINK 1 2", "LINK 3 4", "EVAL", "QUERY BLOCKS", "QUERY LINKS", "EXIT"],
    "full listing after two disjoint links")
add("04_func_adjacency", "functional", [
    "INIT 2 2", "PLACE 1 RED 0 0", "PLACE 2 RED 0 1",
    "PLACE 3 RED 1 1", "PLACE 4 RED 1 0",
    "LINK 1 2", "LINK 2 3", "LINK 3 4", "LINK 4 1", "EVAL",
    "QUERY STATS", "EXIT"], "orthogonal cycle and degree rollup")
add("05_func_undo_chain", "functional", [
    "INIT 3 3", "PLACE 1 GREEN 0 0", "PLACE 2 GREEN 0 1",
    "LINK 1 2", "PLACE 3 YELLOW 2 2", "UNDO", "UNDO", "UNDO",
    "UNDO", "QUERY HISTORY", "QUERY STATS", "EXIT"],
    "four-deep rollback including empty recovery")
add("06_func_filter_color", "functional", [
    "INIT 4 4", "PLACE 1 BLUE 3 3", "PLACE 2 RED 0 2",
    "PLACE 3 BLUE 1 0", "PLACE 4 RED 2 2", "PLACE 5 BLUE 0 3",
    "QUERY BLOCKS color=BLUE", "QUERY BLOCKS", "QUERY TOP 4", "EXIT"],
    "color predicate filtering and ordered scan")
add("07_func_eval_bonus", "functional", [
    "INIT 3 4", "PLACE 1 RED 0 0", "PLACE 2 RED 0 1",
    "PLACE 3 RED 0 2", "PLACE 4 GREEN 2 0", "PLACE 5 GREEN 2 3",
    "LINK 1 2", "LINK 2 3", "LINK 4 5", "EVAL", "QUERY STATS", "EXIT"],
    "complete chain bonus versus disconnected pair")
add("08_func_leaderboard_ties", "functional", [
    "INIT 4 4", "PLACE 1 RED 0 0", "PLACE 2 RED 0 1",
    "PLACE 3 BLUE 1 0", "PLACE 4 BLUE 1 1",
    "LINK 1 2", "LINK 3 4", "QUERY TOP 2", "QUERY TOP 9", "EVAL", "EXIT"],
    "tie-breaking by color name and bounded top-k")
add("09_func_cross_state", "functional", [
    "INIT 5 5", "PLACE 1 YELLOW 2 2", "PLACE 2 YELLOW 2 3",
    "LINK 1 2", "UNDO", "PLACE 3 YELLOW 1 2", "LINK 3 1",
    "QUERY HISTORY", "QUERY BLOCKS color=YELLOW", "EVAL", "EXIT"],
    "state changes across link, undo and replacement block")
add("10_func_reset", "functional", [
    "INIT 3 3", "PLACE 1 RED 0 0", "LINK 1 1",
    "INIT 2 4", "QUERY STATS", "QUERY HISTORY", "EVAL", "QUIT"],
    "INIT clears entities and journal while preserving protocol flow")
add("11_edge_empty", "boundary", [
    "", "INIT 2 2", "", "EVAL", "QUERY BLOCKS", "QUERY LINKS",
    "QUERY TOP 3", "QUERY STATS", "QUERY HISTORY", "EXIT"],
    "empty maze and empty histories")
add("12_edge_thresholds", "boundary", [
    "INIT 1 1", "PLACE 1 RED 0 0", "QUERY STATS",
    "INIT 64 64", "PLACE 2 BLUE 63 63", "PLACE 3 GREEN 63 62",
    "LINK 2 3", "EVAL", "QUERY STATS", "EXIT"],
    "minimum and maximum dimension boundaries")
add("13_edge_zero_neg_extremes", "boundary", [
    "INIT 3 3", "PLACE 0 RED 1 1", "PLACE 1 RED -1 1",
    "PLACE 2 RED 1 99", "PLACE 3 RED 1 1", "LINK 9999 3",
    "LINK 3 3", "UNDO", "PLACE 4 BLUE 0 0", "QUERY STATS", "EXIT"],
    "zero, negative and extreme integer rejection")
add("14_edge_single_and_ties", "boundary", [
    "INIT 1 1", "PLACE 1 RED 0 0", "EVAL", "QUERY STATS",
    "QUERY TOP 1", "QUERY HISTORY", "EXIT"],
    "single block with zero degree and lower median")
add("15_cf_early_exits", "control_flow", [
    "INIT 2 2", "BOGUS", "PLACE 1 RED 0 0", "EXIT", "PLACE 2 BLUE 1 1",
    "EVAL"], "router short-circuits after EXIT")
add("16_cf_loop_continue", "control_flow", [
    "", "   ", "INIT 3 3", "PLACE 1 RED 0 0", "PLACE 1 RED 1 1",
    "PLACE 2 BLUE 2 2", "LINK 1 2", "QUERY STATS", "UNDO", "LINK 2 1",
    "EVAL", "QUERY HISTORY", "EOF"], "blank-line skips and recovery branches")
add("17_err_syntax_args", "error_handling", [
    "INIT", "INIT 2", "INIT x 3", "INIT 3 y", "INIT 65 2",
    "PLACE", "PLACE 1", "PLACE 1 RED", "PLACE 1 RED 0",
    "PLACE 1 PURPLE 0 0", "PLACE a RED 0 0", "INIT 2 2", "EXIT"],
    "arity, syntax and range diagnostics before recovery")
add("18_err_domain_recovery", "error_handling", [
    "INIT 3 3", "PLACE 1 RED 0 0", "PLACE 1 BLUE 1 1",
    "PLACE 2 BLUE 0 1", "PLACE 3 GREEN 0 1",
    "LINK 1 2", "LINK 1 1", "LINK 3 1", "LINK 2 1",
    "UNDO", "EVAL", "QUERY BLOCKS", "QUERY STATS", "EXIT"],
    "domain errors followed by valid mutations and rollback")

scale = ["INIT 24 24"]
for ident in range(1, 121):
    row, col = (ident - 1) // 12, (ident - 1) % 12
    scale.append("PLACE %d %s %d %d" % (ident, COLORS[ident % 4], row, col))
for ident in range(1, 109):
    if ident % 4 == 0:
        scale.append("LINK %d %d" % (ident, ident + 12))
    elif (ident - 1) % 12 < 11:
        scale.append("LINK %d %d" % (ident, ident + 12))
for step in range(210):
    scale.append(("EVAL", "QUERY STATS", "QUERY TOP 6")[step % 3])
for step in range(100):
    scale.append("UNDO")
scale.extend(["QUERY STATS", "QUERY HISTORY", "EXIT"])
add("19_stress_scale", "stress", scale, "balanced 120-block and 500+ command scale run")

churn = ["INIT 8 8"]
for ident in range(1, 41):
    row, col = (ident - 1) // 8, (ident - 1) % 8
    churn.append("PLACE %d %s %d %d" % (ident, COLORS[ident % 4], row, col))
for step in range(120):
    ident = rng.randint(1, 40)
    other = ident + 8 if ident <= 32 else ident - 1
    action = ("LINK", "UNDO", "EVAL", "QUERY STATS", "QUERY BLOCKS color=RED",
              "LINK", "UNDO", "QUERY TOP 5")[step % 8]
    if action == "LINK":
        churn.append("LINK %d %d" % (min(ident, other), max(ident, other)))
    elif action == "UNDO":
        churn.append("UNDO")
    else:
        churn.append(action)
churn.extend(["QUERY HISTORY", "QUERY STATS", "EXIT"])
add("20_stress_adversarial_churn", "stress", churn,
    "interleaved bookmark, rollback and aggregate cycles")

manifest = {
    "schema_version": "2.0", "task_id": "p242_color_link_maze",
    "default_timeout_ms": 2000, "float_tol": None, "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(records))
