"""Generate deterministic semantic-preservation cases for BattleZone."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)
ENTRIES = []


def add_case(name, tag, lines, description):
    lines = list(lines)
    if not lines or lines[-1] != "QUIT":
        lines.append("QUIT")
    text = "\n".join(lines) + "\n"
    (CASES / (name + ".in")).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "INIT 12 10",
    "DEPLOY T1 A 1 1 LT",
    "DEPLOY T2 B 9 8 HT",
    "QUERY T1",
    "MOVE T1 2 1",
    "STATS",
], "Initialize an arena, deploy two classes and inspect basic state.")

add_case("02_smoke_workflow", "smoke", [
    "INIT 14 14",
    "DEPLOY ALPHA A 2 2 MT",
    "DEPLOY BRAVO B 8 8 LT",
    "DROP MED 4 3 REP",
    "MOVE ALPHA 2 1",
    "MOVE BRAVO -3 -3",
    "FIRE ALPHA BRAVO",
    "FIRE BRAVO ALPHA",
    "QUERY ALPHA",
    "QUERY BRAVO",
    "UNDO",
    "STATS",
], "Exercise the primary deploy, pickup, fire, undo and stats workflow.")

add_case("03_func_deploy_drop_query", "functional", [
    "INIT 20 20",
    "DEPLOY A1 A 0 0 LT",
    "DEPLOY A2 A 19 0 MT",
    "DEPLOY B1 B 10 19 HT",
    "QUERY A1",
    "QUERY A2",
    "QUERY B1",
    "DROP P1 1 0 REP",
    "DROP P2 18 0 AMMO",
    "DROP P3 10 18 SHLD",
    "RANK 10",
    "STATS",
], "Deploy at corners, drop every supply kind and query all tanks.")

add_case("04_func_move_pickup", "functional", [
    "INIT 12 10",
    "DEPLOY REP A 4 3 LT",
    "DEPLOY EN B 4 4 HT",
    "FIRE EN REP",
    "DROP MED 5 3 REP",
    "MOVE REP 1 0",
    "QUERY REP",
    "DEPLOY AM A 1 1 MT",
    "DROP BOX 2 1 AMMO",
    "MOVE AM 1 0",
    "QUERY AM",
    "DEPLOY SH A 1 5 LT",
    "DROP VEST 1 6 SHLD",
    "MOVE SH 0 1",
    "QUERY SH",
], "Collect repair, ammo and shield power-ups after movement.")

add_case("05_func_fire_shield", "functional", [
    "INIT 10 10",
    "DEPLOY SH A 3 3 MT",
    "DEPLOY EN B 4 3 HT",
    "DROP V 3 4 SHLD",
    "MOVE SH 0 1",
    "FIRE EN SH",
    "FIRE EN SH",
    "DROP V2 5 5 SHLD",
    "MOVE SH 2 1",
    "FIRE SH EN",
    "QUERY SH",
    "RANK 5",
    "STATS",
], "Verify shield charging, absorption, armor subtraction and return fire.")

add_case("06_func_kill_destroy", "functional", [
    "INIT 12 12",
    "DEPLOY K1 A 2 1 HT",
    "DEPLOY K2 A 2 2 HT",
    "DEPLOY V B 3 3 LT",
    "FIRE K1 V",
    "FIRE K2 V",
    "QUERY V",
    "FIRE K1 V",
    "QUERY V",
    "STATS",
    "RANK 4",
], "Focus fire until a tank is destroyed and confirm its removal.")

add_case("07_func_undo_sequence", "functional", [
    "INIT 12 12",
    "DEPLOY U1 A 1 1 HT",
    "DEPLOY U2 B 4 1 LT",
    "DROP BOX 2 1 AMMO",
    "MOVE U1 1 0",
    "FIRE U1 U2",
    "QUERY U2",
    "UNDO",
    "QUERY U2",
    "UNDO",
    "QUERY U1",
    "UNDO",
    "QUERY U1",
    "UNDO",
    "QUERY U2",
    "UNDO",
    "QUERY U1",
    "UNDO",
    "STATS",
], "Roll back fire, movement, supply and deployment in exact order.")

add_case("08_func_rank_tiebreak", "functional", [
    "INIT 15 15",
    "DEPLOY K1 A 1 1 HT",
    "DEPLOY K2 A 2 1 HT",
    "DEPLOY V1 B 3 1 LT",
    "DEPLOY V2 B 4 1 LT",
    "DEPLOY K3 A 1 4 MT",
    "DEPLOY V3 B 2 4 LT",
    "FIRE K1 V1",
    "FIRE K2 V2",
    "FIRE K1 V1",
    "FIRE K2 V2",
    "FIRE K1 V1",
    "FIRE K2 V2",
    "FIRE K3 V3",
    "RANK 10",
    "RANK 2 A",
    "RANK 3 ALL LT",
    "RANK 0",
    "RANK 20 B ALL",
    "QUERY V3",
], "Rank by kills, damage, HP and identifier with kills and ties.")

add_case("09_func_filter_team_type", "functional", [
    "INIT 10 10",
    "DEPLOY A_LT A 1 1 LT",
    "DEPLOY A_MT A 3 1 MT",
    "DEPLOY A_HT A 5 1 HT",
    "DEPLOY B_LT B 7 1 LT",
    "DEPLOY B_MT B 1 5 MT",
    "DEPLOY B_HT B 5 5 HT",
    "RANK 10",
    "RANK 10 A",
    "RANK 10 B",
    "RANK 10 ALL MT",
    "RANK 10 A LT",
    "RANK 2 B HT",
], "Apply cross-product team and class filters while ranking.")

add_case("10_func_stats_aggregate", "functional", [
    "INIT 10 10",
    "DEPLOY A1 A 1 1 MT",
    "DEPLOY B1 B 4 1 LT",
    "DEPLOY A2 A 1 5 HT",
    "FIRE A1 B1",
    "FIRE B1 A1",
    "FIRE A1 B1",
    "DROP P 9 9 AMMO",
    "QUERY A1",
    "QUERY B1",
    "STATS",
    "UNDO",
    "STATS",
], "Aggregate team kills, damage, population and floor average health.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "\t",
    "QUIT",
], "Whitespace-only input terminates cleanly with empty output.")

add_case("12_edge_thresholds", "boundary", [
    "INIT 80 80",
    "DEPLOY EDGE_A A 0 0 LT",
    "DEPLOY EDGE_B B 79 79 LT",
    "MOVE EDGE_A 3 3",
    "MOVE EDGE_B -3 -3",
    "DEPLOY R1 A 10 10 LT",
    "DEPLOY R2 B 16 10 MT",
    "FIRE R1 R2",
    "FIRE R2 R1",
    "MOVE EDGE_A 3 0",
    "QUERY EDGE_A",
    "RANK 0",
    "RANK 1",
    "INIT 2 2",
    "DEPLOY P A 0 0 LT",
    "DEPLOY Q B 1 1 LT",
    "FIRE P Q",
    "QUERY Q",
], "Test maximum bounds, exact firing range, zero rank and minimum arena.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "INIT 4 4",
    "DEPLOY O A 0 0 LT",
    "DEPLOY E B 3 3 LT",
    "QUERY O",
    "MOVE O -1 0",
    "MOVE O 0 0",
    "MOVE E 1 0",
    "FIRE O E",
    "MOVE E -2 -2",
    "FIRE E O",
    "QUERY O",
    "DEPLOY N A 0 3 MT",
    "MOVE N 0 -3",
    "QUERY N",
    "STATS",
], "Exercise zero coordinates, negative vectors and boundary rejection.")

add_case("14_edge_single_ties", "boundary", [
    "INIT 8 8",
    "DEPLOY T1 A 0 0 LT",
    "DEPLOY T2 A 1 0 LT",
    "DEPLOY T3 A 2 0 LT",
    "DEPLOY T4 A 3 0 LT",
    "DEPLOY T5 A 4 0 LT",
    "DEPLOY T6 A 5 0 LT",
    "RANK 10",
    "RANK 4 ALL LT",
    "RANK 6",
], "Resolve a six-way tie with ascending identifiers under limits.")

add_case("15_cf_early_exits", "control_flow", [
    "STATS",
    "BOGUS",
    "QUERY X",
    "INIT 8 8",
    "DEPLOY A A 1 1 LT",
    "DEPLOY B B 7 1 LT",
    "FIRE A B",
    "FIRE A B",
    "MOVE A 3 0",
    "MOVE A 3 0",
    "MOVE A 3 0",
    "QUERY A",
    "RANK 1",
    "UNDO",
    "UNDO",
    "STATS",
], "Guard clauses stop work before initialization and at arena edges.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "INIT 20 20",
    "DEPLOY LOOP A 1 1 LT",
    "DEPLOY TGT B 6 1 LT",
] + [
    ("FIRE LOOP TGT" if i % 5 == 0 else
     "MOVE LOOP 1 0" if i % 5 == 1 else
     "MOVE LOOP -1 0" if i % 5 == 2 else
     "QUERY LOOP" if i % 5 == 3 else "STATS")
    for i in range(50)
], "Alternate fire, moves, queries and stats across many branches.")

add_case("17_err_syntax_args", "error_handling", [
    "INIT 10 10",
    "DEPLOY",
    "DEPLOY T A x 1 LT",
    "DEPLOY T A 1 1 ZZ",
    "DROP P 1 1 BAD",
    "MOVE T 4 0",
    "MOVE T x 0",
    "RANK",
    "RANK -1",
    "QUERY",
    "STATS 1",
    "UNDO 1",
    "QUIT now",
    "DEPLOY T A 1 1 LT",
    "STATS",
], "Malformed verbs, counts, integers and enums followed by recovery.")

add_case("18_err_domain_recovery", "error_handling", [
    "INIT 10 10",
    "DEPLOY T1 A 1 1 LT",
    "DEPLOY T2 A 2 1 MT",
    "DEPLOY E1 B 4 1 LT",
    "DEPLOY E2 B 5 2 HT",
    "DEPLOY T1 A 6 6 LT",
    "DEPLOY X C 1 2 LT",
    "DEPLOY X2 A 1 2 ZZ",
    "DEPLOY X3 A 10 1 LT",
    "DROP P1 3 1 AMMO",
    "DROP P1 3 2 REP",
    "DROP P2 10 0 REP",
    "DROP P3 3 3 BAD",
    "MOVE T1 0 0",
    "MOVE T1 1 0",
    "MOVE T1 -1 0",
    "MOVE NO 1 0",
    "FIRE T1 E1",
    "FIRE E1 E1",
    "FIRE E1 T2",
    "FIRE T2 E1",
    "FIRE T1 E1",
    "FIRE T1 E1",
    "FIRE E2 T1",
    "FIRE T1 E2",
    "DROP P4 1 2 AMMO",
    "MOVE T1 0 1",
    "UNDO",
    "QUERY T1",
    "STATS",
], "Domain violations including duplicates, bounds, occupancy and combat.")

stress = [
    "INIT 60 60",
]
for i in range(30):
    stress.append("DEPLOY T{:02d} {} {} {} {}".format(
        i, "A" if i % 2 == 0 else "B", 4 + (i % 10) * 5,
        4 + (i // 10) * 5, ("LT", "MT", "HT")[i % 3]))
body = []
for step in range(320):
    ident = "T{:02d}".format(RNG.randrange(30))
    dx = RNG.choice([-2, -1, 0, 1, 2])
    dy = RNG.choice([-2, -1, 0, 1, 2])
    body.append("MOVE {} {} {}".format(ident, dx, dy))
    target = "T{:02d}".format(RNG.randrange(30))
    body.append("FIRE {} {}".format(ident, target))
    if step % 9 == 0:
        body.append("DROP S{} {} {} {}".format(
            step, RNG.randrange(50), RNG.randrange(50),
            ("REP", "AMMO", "SHLD")[step % 3]))
    if step % 13 == 0:
        body.append("UNDO")
    if step % 23 == 0:
        body.append("RANK 5")
    if step % 29 == 0:
        body.append("STATS")
stress.extend(body[:670])
add_case("19_stress_scale", "stress", stress,
         "Six hundred plus deterministic commands over a 60x60 arena.")

churn = ["INIT 30 30"]
for step in range(560):
    if step % 11 == 0:
        churn.append("DEPLOY D{:03d} {} {} {} {}".format(
            step, "A" if step % 2 else "B", step % 30,
            (step * 7) % 30, ("LT", "MT", "HT")[step % 3]))
    elif step % 7 == 0:
        churn.append("FIRE T{:02d} T{:02d}".format(
            (step * 3) % 30, (step * 5 + 1) % 30))
    elif step % 5 == 0:
        churn.append("UNDO")
    elif step % 4 == 0:
        churn.append("MOVE T{:02d} {} {}".format(
            (step * 3) % 30, (step % 3) - 1, ((step + 1) % 3) - 1))
    elif step % 3 == 0:
        churn.append("QUERY T{:02d}".format((step * 3) % 30))
    else:
        churn.append("RANK 3 A LT" if step % 2 else "STATS")
if len(churn) < 500:
    churn.extend(["STATS"] * (500 - len(churn)))
add_case("20_stress_adversarial_churn", "stress", churn,
         "Interleaved deployment, movement, fire, undo and queries.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p455_battlezone",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(HERE / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(ENTRIES)))
