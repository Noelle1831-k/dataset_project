from pathlib import Path
import json
import random

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p131_laser_defender",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def emit(name, tag, body, description, timeout_ms=2000):
    text = body.rstrip("\n") + "\n"
    path = CASES / (name + ".in")
    path.write_text(text, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


emit("01_smoke_basic", "smoke", """INIT 120 80 12 3
QUERY STATE
SPAWN E alpha 6 0 18 3
FIRE alpha 2
QUERY LIST
QUERY STATS
QUIT""", "Initialize, inspect, spawn, fire, and summarize.")

emit("02_smoke_workflow", "smoke", """INIT 100 60 5 2
SPAWN E drone1 4 1 12 3
SPAWN P cell -1 0 3 1
MOVE -1 0
FIRE drone1 2
QUERY STATE
QUERY RANK
QUERY STATS
UNDO 1
QUERY STATE
QUIT""", "A complete collect, attack, report, and rollback workflow.")

emit("03_func_spawn_fire", "functional", """INIT 200 100 20 8
SPAWN E target 40 0 15 20
SPAWN E side -8 2 30 2
FIRE target 3
QUERY STATE
QUERY RANK
FIRE side 1
QUERY STATS
QUIT""", "Exercise spawn validation, overkill scoring, and long-range combat.")

emit("04_func_undo_replay", "functional", """INIT 100 40 10 4
SPAWN E e1 7 7 20 5
FIRE e1 2
MOVE 2 -1
SHIELD 5
QUERY STATE
UNDO 3
QUERY STATE
UNDO 1
QUERY STATE
QUERY LIST
QUIT""", "Multi-step undo replays snapshots exactly.")

emit("05_func_rank_ties", "functional", """INIT 100 50 10 3
SPAWN E b 10 0 10 4
SPAWN E a 10 1 10 4
SPAWN E c 10 2 12 4
SPAWN E d 10 3 9 9
SPAWN E e 10 4 9 9
QUERY RANK
QUERY STATS
QUIT""", "Threat, hp, and ascending-id ranking tie-breaks.")

emit("06_func_move_collect", "functional", """INIT 100 20 0 1
SPAWN P boost 2 0 4 1
SPAWN P cell 0 3 1 3
SPAWN P shieldup -2 1 7 2
MOVE 2 0
MOVE -2 3
MOVE -2 -2
QUERY STATE
QUERY LIST
QUIT""", "Navigation collects all three power-up modes with clamping.")

emit("07_func_shield_combat", "functional", """INIT 150 80 0 3
SPAWN E gun 4 0 50 9
SHIELD 20
SHIELD 10
FIRE gun 2
FIRE gun 3
QUERY STATE
QUERY STATS
QUIT""", "Shield allocation absorbs repeated close-range retaliation.")

emit("08_func_query_near", "functional", """INIT 100 50 10 2
SPAWN E e1 2 2 10 2
SPAWN O o1 -3 1 5 0
SPAWN P p1 0 0 2 1
QUERY NEAR 0 0 3
QUERY NEAR 0 0 1
QUERY NEAR 50 50 4
QUERY LIST
QUIT""", "Chebyshev neighborhood filtering and ordering.")

emit("09_func_stats_median", "functional", """INIT 100 50 10 2
SPAWN E a -9 0 8 2
SPAWN E b 10 0 9 5
SPAWN E c -12 4 3 9
SPAWN E d 12 -4 12 4
QUERY STATS
QUERY LIST
QUERY RANK
QUIT""", "Integer averages, medians, maxima, and outlier counts.")

emit("10_func_cross_state", "functional", """INIT 80 30 5 2
SPAWN E a 1 0 3 1
SPAWN O wall 0 2 4 0
MOVE 0 1
FIRE a 1
MOVE 0 1
SHIELD 3
QUERY STATE
QUERY LIST
UNDO 2
QUERY STATE
QUERY LIST
QUIT""", "Cross-command state, blocking, and layered undo.")

emit("11_edge_empty", "boundary", """

   
\t
QUIT
""", "Whitespace-only input exits cleanly with no output.")

emit("12_edge_thresholds", "boundary", """INIT 10 10 0 1
SHIELD 5
SHIELD 1
MOVE 5 5
MOVE 5 0
SPAWN O wall 11 5 3 0
MOVE 1 0
QUERY STATE
QUERY STATS
QUIT""", "Exact energy, shield, movement, and blocking thresholds.")

emit("13_edge_zero_neg_extremes", "boundary", """INIT 10 100 0 1
SPAWN E low -100 -100 1 0
SPAWN O edge 100 100 20 0
FIRE low 1
MOVE -5 -5
QUERY NEAR -100 -100 200
QUERY STATS
QUERY STATE
QUIT""", "Negative coordinates, signed steps, and extreme distance.")

emit("14_edge_single_and_ties", "boundary", """INIT 100 20 0 4
SPAWN E one 0 0 10 3
QUERY RANK
SPAWN E tie_b 5 0 7 5
SPAWN E tie_a 5 1 7 5
QUERY RANK
QUERY STATS
QUERY LIST
QUIT""", "Single-entity and repeated-key ordering edge cases.")

emit("15_cf_early_exits", "control_flow", """QUERY STATE
FIRE nope 1
INIT 100 100 10 1
SPAWN E target 3 0 20 0
FIRE target 5
FIRE target 5
SHIELD 0
MOVE 0 0
SPAWN E bad 200 0 1 0
UNDO 9
QUERY STATE
QUIT""", "Guard clauses and early exits for every malformed command class.")

emit("16_cf_loop_continue_break", "control_flow", """INIT 100 50 0 1
SPAWN P p1 1 0 2 1
SPAWN P p2 2 0 1 3
SPAWN P p3 -1 1 3 2
MOVE 1 0
MOVE 1 0
MOVE -3 1
SPAWN O wall 0 2 2 0
MOVE 0 1
QUERY STATE
QUERY LIST
QUERY STATS
QUIT""", "Sequential collection, a blocked branch, and continued execution.")

emit("17_err_syntax_args", "error_handling", """INIT 100 50 10 2
SPAWN E okay 5 5 10 2
BOGUS
FIRE okay
FIRE okay x
FIRE @bad 1
MOVE
MOVE nope 1
SHIELD 2 3
QUERY
QUERY NEAR 0 0
QUERY UNKNOWN
QUERY STATE
QUIT""", "Syntax and argument failures recover without state mutation.")

emit("18_err_domain_recovery", "error_handling", """INIT 0 10 0 1
INIT 100 40 5 2
SPAWN E same 1 1 10 2
SPAWN E same 2 2 10 2
SPAWN Z bad 3 3 1 0
SPAWN E far 200 0 1 0
SPAWN O block 2 0 1 3
SPAWN P p 3 3 99 1
FIRE same 9
SHIELD 30
UNDO 1
QUERY STATE
SPAWN P q 4 4 2 1
QUERY LIST
QUIT""", "Domain errors, duplicate rejection, and successful recovery.")

rng = random.Random(2026)
scale = ["INIT 180 120 25 4"]
for index in range(30):
    kind = "O" if index % 7 == 0 else ("P" if index % 5 == 0 else "E")
    hp = rng.randint(1, 20)
    threat = 0 if kind == "O" else rng.randint(0 if kind == "E" else 1, 6)
    scale.append("SPAWN " + kind + " x" + str(index) + " " + str(rng.randint(-20, 20)) +
                 " " + str(rng.randint(-20, 20)) + " " + str(hp) + " " + str(threat))
for step in range(620):
    roll = rng.randint(0, 99)
    if roll < 5:
        scale.append("INIT " + str(rng.randint(40, 220)) + " " + str(rng.randint(20, 120)) +
                     " " + str(rng.randint(0, 30)) + " " + str(rng.randint(1, 8)))
    elif roll < 20:
        kind = rng.choice(["E", "E", "E", "O", "P"])
        hp = rng.randint(1, 30)
        threat = 0 if kind == "O" else rng.randint(0 if kind == "E" else 1, 5)
        scale.append("SPAWN " + kind + " g" + str(step) + " " + str(rng.randint(-50, 50)) +
                     " " + str(rng.randint(-50, 50)) + " " + str(hp) + " " + str(threat))
    elif roll < 42:
        target = rng.choice(["g" + str(step - 1), "x" + str(rng.randint(0, 29)), "missing"])
        scale.append("FIRE " + target + " " + str(rng.randint(1, 4)))
    elif roll < 63:
        scale.append("MOVE " + str(rng.randint(-5, 5)) + " " + str(rng.randint(-5, 5)))
    elif roll < 74:
        scale.append("SHIELD " + str(rng.randint(1, 12)))
    elif roll < 86:
        scale.append("UNDO " + str(rng.randint(1, 4)))
    elif roll < 94:
        scale.append("QUERY " + rng.choice(["STATE", "STATS", "RANK", "NEAR 0 0 8"]))
    else:
        scale.append("QUERY LIST")
scale.append("QUIT")
emit("19_stress_scale", "stress", "\n".join(scale), "620 generated operations after seeded setup.", 5000)

churn = ["INIT 120 80 15 3"]
for cycle in range(26):
    churn.append("SPAWN E e" + str(cycle) + " " + str(rng.randint(-9, 9)) + " " +
                 str(rng.randint(-9, 9)) + " " + str(rng.randint(6, 30)) + " " +
                 str(rng.randint(0, 5)))
    churn.append("SPAWN P p" + str(cycle) + " " + str(rng.randint(-6, 6)) + " " +
                 str(rng.randint(-6, 6)) + " " + str(rng.randint(1, 4)) + " " +
                 str(rng.randint(1, 3)))
    churn.append("MOVE " + str(rng.randint(-3, 3)) + " " + str(rng.randint(1, 3)))
    churn.append("FIRE e" + str(cycle) + " " + str(rng.randint(1, 3)))
    churn.append("SHIELD " + str(rng.randint(1, 5)))
    churn.append("QUERY " + rng.choice(["STATS", "RANK", "NEAR 0 0 5"]))
    churn.append("UNDO " + str(rng.randint(1, 3)))
    churn.append("QUERY STATE")
    if cycle % 9 == 8:
        churn.append("INIT 140 90 20 4")
churn.append("QUIT")
emit("20_stress_adversarial_churn", "stress", "\n".join(churn),
     "Interleaved spawn, move, fire, shield, query, and undo churn.", 5000)

manifest_path = ROOT / "manifest.json"
manifest_path.write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST["cases"]), "cases")
