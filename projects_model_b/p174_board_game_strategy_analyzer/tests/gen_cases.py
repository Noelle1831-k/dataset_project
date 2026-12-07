"""Deterministic case generator; fixed seed 7777."""
import json
import random
from pathlib import Path
ROOT = Path(__file__).resolve().parent
rng = random.Random(7777)
cases = []
def add(cid, tag, lines, desc):
    text = "\n".join(lines).rstrip("\n") + "\n"
    (ROOT / "cases" / f"{cid}.in").write_text(text, encoding="utf-8")
    cases.append({"id": cid, "tag": tag, "in_file": f"cases/{cid}.in",
                  "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
                  "timeout_ms": 2000, "description": desc})
reg = lambda i, n, a, g, w: f"REGISTER id={i} name={n} archetype={a} games={g} wins={w}"
upd = lambda i, g, w: f"UPDATE id={i} games={g} wins={w}"
add("01_smoke_basic", "smoke", [reg("S1", "Rush", "AGGRO", 10, 6), reg("S2", "Wall", "CONTROL", 8, 3),
    "FILTER archetype=ALL", "LEADERBOARD k=2", "REPORT", "EXIT"], "Basic register, filter, rank and report.")
add("02_smoke_workflow", "smoke", ["REGISTER id=S1 name=Rush archetype=AGGRO games=12 wins=7",
    "UPDATE id=S1 games=4 wins=3", "FILTER id=S1", "ROLLBACK n=2", "REMOVE id=S1", "REPORT", "EXIT"],
    "Full mutation and undo workflow.")
add("03_func_register_detail", "functional", [reg("A1", "Tempo", "TEMPO", 9, 4), reg("A2", "Econ", "ECON", 15, 9),
    "FILTER id=A1", "FILTER id=A2", "FILTER archetype=TEMPO", "REPORT"], "Registration detail and archetype lookup.")
add("04_func_update_rates", "functional", [reg("U1", "Rush", "AGGRO", 10, 5), reg("U2", "Wall", "CONTROL", 7, 2),
    upd("U1", 5, 3), upd("U2", 3, 2), upd("U1", -2, -1), "REPORT", "LEADERBOARD k=2"], "Signed updates and rate movement.")
add("05_func_remove_lookup", "functional", [reg("R1", "A", "AGGRO", 5, 3), reg("R2", "B", "ECON", 5, 2),
    "REMOVE id=R1", "FILTER archetype=ALL", "FILTER id=R1", "REMOVE id=R2", "REPORT"], "Removal and missing lookup recovery.")
add("06_func_rollback_chain", "functional", [reg("C1", "A", "AGGRO", 8, 5), reg("C2", "B", "CONTROL", 6, 3),
    upd("C1", 2, 1), "REMOVE id=C2", "ROLLBACK n=1", "FILTER archetype=ALL", "ROLLBACK n=10", "REPORT"],
    "Nested snapshots and over-depth rollback.")
add("07_func_filter_sort", "functional", [reg("F2", "Two", "CONTROL", 10, 5), reg("F1", "One", "CONTROL", 6, 3),
    reg("F3", "Three", "AGGRO", 4, 4), "FILTER archetype=CONTROL", "FILTER archetype=ALL", "FILTER archetype=ECON"],
    "Filter ordering with zero and tie outcomes.")
add("08_func_leaderboard_ties", "functional", [reg("B", "Bee", "ECON", 10, 5), reg("A", "Aye", "AGGRO", 10, 5),
    reg("C", "See", "TEMPO", 10, 5), reg("D", "Dee", "CONTROL", 5, 2), "LEADERBOARD k=2", "LEADERBOARD k=9"],
    "Tie breaks by games then id and oversized K.")
add("09_func_report_metrics", "functional", [reg("M1", "A", "AGGRO", 10, 0), reg("M2", "B", "CONTROL", 10, 3),
    reg("M3", "C", "ECON", 10, 7), reg("M4", "D", "TEMPO", 10, 10), "REPORT"], "Mean and lower-median rollup.")
add("10_func_state_sequence", "functional", [reg("X1", "A", "AGGRO", 3, 1), upd("X1", 2, 2), "FILTER id=X1",
    "LEADERBOARD k=1", reg("X2", "B", "CONTROL", 4, 4), "REMOVE id=X1", "ROLLBACK n=2", "REPORT"], "Cross-command state sequence.")
add("11_edge_empty", "boundary", ["", "   ", "FILTER archetype=ALL", "LEADERBOARD k=0", "REPORT", "ROLLBACK n=0", "EXIT"],
    "Empty store and zero bounds.")
add("12_edge_thresholds", "boundary", [reg("T0", "Zero", "AGGRO", 10, 0), reg("T1", "Low", "CONTROL", 10, 1),
    reg("T2", "Exact", "ECON", 3, 2), reg("T3", "Full", "TEMPO", 1, 1), reg("T4", "None", "AGGRO", 0, 0),
    "LEADERBOARD k=5", "LEADERBOARD k=1", "REPORT"], "Exact 0, 1000, 6666 and 10000 basis-point boundaries.")
add("13_edge_zero_neg_extremes", "boundary", [reg("Z0", "Zero", "ECON", 0, 0), upd("Z0", 3, 1),
    upd("Z0", -1, 0), upd("Z0", 0, -5), reg("Z1", "Max", "AGGRO", 0, 1), reg("Z2", "Neg", "TEMPO", -1, 0),
    "ROLLBACK n=3", "REPORT"], "Zero games and negative/invalid extremes.")
add("14_edge_single_and_ties", "boundary", [reg("A", "A", "AGGRO", 10, 5), reg("B", "B", "CONTROL", 10, 5),
    reg("C", "C", "ECON", 10, 5), "LEADERBOARD k=2", "LEADERBOARD k=10", "FILTER archetype=ALL", "REPORT"],
    "Single-rate ties and K clipping.")
add("15_cf_early_exits", "control_flow", [reg("E1", "A", "AGGRO", 2, 1), "FILTER archetype=ALL", "EXIT",
    "REMOVE id=E1", "REPORT"], "EXIT short-circuits trailing commands.")
add("16_cf_loop_continue_break", "control_flow", [reg("L1", "A", "AGGRO", 1, 0), upd("L1", 1, 1), upd("L1", -5, 0),
    upd("L1", 2, -1), upd("L1", 1, 1), reg("L2", "B", "CONTROL", 0, 0), "FILTER archetype=ALL", "LEADERBOARD k=1",
    "ROLLBACK n=2", "REPORT"], "Alternating valid and guarded mutations with recovery.")
add("17_err_syntax_args", "error_handling", ["REGISTER id=S1 name=A archetype=AGGRO games=3", "FILTER archetype",
    "UPDATE id=U1 games=1 wins=1 extra=x", "REGISTER id=A id=B name=C archetype=ECON games=1 wins=0",
    "NOTACOMMAND x=1", "REPORT"], "Missing, duplicate and unknown syntax arguments.")
add("18_err_domain_recovery", "error_handling", [reg("S1", "A", "AGGRO", 3, 1), reg("S1", "B", "ECON", 2, 2),
    reg("S2", "C", "UNKNOWN", 3, 1), "UPDATE id=S1 games=-9 wins=0", "UPDATE id=S1 games=1 wins=3",
    "REMOVE id=NOPE", reg("S3", "D", "CONTROL", 5, 2), "FILTER archetype=ALL", "REPORT"],
    "Domain and not-found errors followed by valid recovery.")
stress = []
for i in range(350):
    arts = ("AGGRO", "CONTROL", "ECON", "TEMPO")
    games = rng.randint(1, 60)
    wins = rng.randint(0, games)
    stress.append(reg(f"S{i:03d}", f"N{i}", arts[i % 4], games, wins))
for i in range(0, 350, 5):
    stress.append(upd(f"S{i:03d}", 2, 1))
for j in range(245):
    i = (j * 17) % 350
    stress.append(upd(f"S{i:03d}", 1, 0))
for a in ("AGGRO", "CONTROL", "ECON", "TEMPO"):
    for _ in range(5):
        stress.append(f"FILTER archetype={a}")
for k in range(1, 11):
    stress.append(f"LEADERBOARD k={k}")
for _ in range(5):
    stress.append("REPORT")
stress.append("EXIT")
add("19_stress_scale", "stress", stress, "700 deterministic mixed registry and query commands.")
churn = []
for c in range(45):
    ident = f"K{c:02d}"
    churn.append(reg(ident, f"Churn{c}", ("AGGRO", "CONTROL", "ECON", "TEMPO")[c % 4], 10 + c, 4 + c % 6))
    churn.append(upd(ident, 3, 2))
    churn.append(f"FILTER archetype={('AGGRO', 'CONTROL', 'ECON', 'TEMPO')[c % 4]}")
    churn.append(f"LEADERBOARD k={(c % 6) + 1}")
    if c % 7 == 0:
        churn.append(f"REMOVE id={ident}")
    if c % 11 == 0:
        churn.append("ROLLBACK n=2")
    if c % 13 == 0:
        churn.append("REPORT")
churn.extend(["FILTER archetype=ALL", "REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress", churn, "Interleaved create, update, remove, rollback and query churn.")
manifest = {"schema_version": "2.0", "task_id": "p174_board_game_strategy_analyzer",
            "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"wrote {len(cases)} cases")
