"""Generate the deterministic Laser Defender semantic test corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
SPECS = []


def add(name, tag, lines, description):
    path = "cases/" + name + ".in"
    (CASES / (name + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    SPECS.append({
        "id": name, "tag": tag, "in_file": path, "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", [
    "INIT ORION 2", "SPAWN ZETA 25 2 3 4", "REPORT STATE", "FIRE ZETA 9 FOCUS",
    "REPORT SCORE", "EXIT"], "Minimal init-spawn-fire-report session")
add("02_smoke_workflow", "smoke", [
    "INIT VEGA 3", "", "SPAWN A 18 1 0 6", "SPAWN B 35 3 4 2", "SHIELD RAISE 12",
    "FIRE A 8 FOCUS", "TICK 2", "REPORT STATS", "REPORT LANES", "QUIT"], "Cross-command workflow")
add("03_func_spawn_fire", "functional", [
    "INIT CYGNUS 2", "SPAWN ALPHA 40 4 1 3", "SPAWN BETA 7 0 6 5",
    "FIRE ALPHA 12 FOCUS", "FIRE BETA 3 SPREAD", "FIRE BETA 2 SPREAD",
    "REPORT SCORE", "REPORT STATE"], "Spawn attributes and laser damage branches")
add("04_func_shields", "functional", [
    "INIT LYRA 1", "SHIELD RAISE 40", "SHIELD DEFLECT 3", "SPAWN RAM 9 2 0 9",
    "TICK 2", "SHIELD RECHARGE 12", "SHIELD RAISE 90", "SHIELD DEFLECT 9",
    "REPORT STATE"], "All shield modes with capping and recharge")
add("05_func_tick_breach", "functional", [
    "INIT DRACO 4", "SHIELD RAISE 10", "SPAWN BRUTE 40 5 0 10",
    "SPAWN FAR 20 1 5 2", "TICK 2", "TICK 1", "REPORT STATE", "REPORT SCORE"], "Barrier absorption and hull breach")
add("06_func_tick_deflect", "functional", [
    "INIT ARIES 2", "SHIELD DEFLECT 1", "SPAWN D1 5 1 0 10", "SPAWN D2 5 1 1 10",
    "TICK 3", "REPORT STATE", "REPORT LOG"], "Deflect charges consume one breach each")
add("07_func_undo_chain", "functional", [
    "INIT PEGASUS 3", "SPAWN C 30 2 2 3", "FIRE C 8 FOCUS", "SHIELD RAISE 20",
    "TICK 2", "UNDO 3", "REPORT STATE", "UNDO 1", "REPORT STATE", "REPORT LOG"], "Chained snapshot rollback")
add("08_func_reports", "functional", [
    "INIT PERSEUS 1", "SPAWN R1 12 0 2 4", "SPAWN R2 20 2 2 1", "FIRE R1 20 FOCUS",
    "REPORT STATE", "REPORT SCORE", "REPORT STATS", "REPORT LANES", "REPORT LOG"], "Every report formatter")
add("09_func_sort_ties", "functional", [
    "INIT TIES 2", "SPAWN Z 6 0 1 10", "SPAWN A 7 0 1 10", "SPAWN M 8 0 1 10",
    "TICK 2", "REPORT STATE", "REPORT LANES"], "Distance and ASCII id tie ordering")
add("10_func_powerups", "functional", [
    "INIT SALVAGE 2"] + sum((["SPAWN K%d 4 0 %d 3" % (i, i % 8),
                         "FIRE K%d 20 FOCUS" % i] for i in range(6)), []) + [
    "REPORT STATE", "REPORT SCORE", "REPORT STATS"], "Kill salvage upgrades lasers and barriers")
add("11_edge_empty", "boundary", [
    "", "   ", "REPORT STATE", "INIT EDGE 1", "", "SPAWN E 2 0 0 1",
    "TICK 0", "FIRE E 0 SPREAD", "REPORT STATE"], "Blank input and empty-arena guards")
add("12_edge_thresholds", "boundary", [
    "INIT LIMIT 5", "SPAWN MAX 200 50 7 10", "SPAWN MIN 1 0 0 1",
    "FIRE MAX 1 SPREAD", "SHIELD RAISE 100", "SHIELD DEFLECT 5",
    "SHIELD RECHARGE 50", "TICK 50", "REPORT STATE", "REPORT SCORE"], "Exact accepted parameter boundaries")
add("13_edge_zero_neg_extremes", "boundary", [
    "INIT EXTREME 1", "SPAWN NEG -1 0 0 1", "SPAWN Z 5 50 0 10",
    "FIRE Z -2 FOCUS", "FIRE Z 1 FOCUS", "TICK 3", "REPORT SCORE",
    "SPAWN Z 6 0 1 1", "REPORT STATE"], "Negative rejection, zero damage, score floor")
add("14_edge_single_and_ties", "boundary", [
    "INIT ONE 2", "SPAWN ONLY 10 0 3 2", "FIRE ONLY 3 SPREAD",
    "SPAWN T1 10 1 3 1", "SPAWN T2 11 1 3 1", "REPORT STATS",
    "UNDO 1", "REPORT STATS"], "Single entity and even-count median")
add("15_cf_early_exits", "control_flow", [
    "INIT EXIT 1", "REPORT STATE", "QUIT", "SPAWN NEVER 9 0 0 1",
    "REPORT SCORE"], "Quit stops the loop before trailing commands")
add("16_cf_loop_continue_break", "control_flow", [
    "", "INIT COLLAPSE 5", "SPAWN H1 10 8 0 10", "SPAWN H2 10 8 1 10",
    "SPAWN H3 10 8 2 10", "SPAWN H4 10 8 3 10", "TICK 50",
    "REPORT STATE", "SPAWN DEAD 5 0 0 1", "REPORT SCORE"], "Tick break on hull loss and blank-line continue")
add("17_err_syntax_args", "error_handling", [
    "INIT", "INIT X", "INIT BAD! 2", "INIT OK 0", "INIT OK 6", "INIT GOOD 2",
    "SPAWN", "SPAWN B 10 0 0", "SPAWN B ten 0 0 1", "SPAWN B 10 -1 0 1",
    "SPAWN B 10 0 8 1", "SPAWN B 10 0 0 11", "FIRE B 0 FOCUS", "FIRE B 4 SQUINT",
    "SHIELD RAISE 0", "SHIELD WRONG 1", "TICK -1", "UNDO 0", "REPORT NOPE",
    "WHAT"], "Arity, type, range, and keyword failures")
add("18_err_domain_recovery", "error_handling", [
    "SPAWN GHOST 5 0 0 1", "REPORT STATE", "FIRE GHOST 1 FOCUS", "INIT RECOVER 2",
    "SPAWN DUP 5 0 0 1", "SPAWN DUP 6 0 1 1", "FIRE MISSING 2 FOCUS",
    "SHIELD RECHARGE 5", "UNDO 1", "FIRE DUP 4 SPREAD",
    "SPAWN DUP 7 0 2 1", "REPORT SCORE"], "Domain errors followed by valid recovery")

stress = ["INIT GAUNTLET 3"]
ids = []
for i in range(599):
    pick = RNG.randrange(12)
    if pick < 5:
        ident = "S%d" % i
        ids.append(ident)
        stress.append("SPAWN %s %d %d %d %d" % (ident, RNG.randrange(2, 90),
            RNG.randrange(0, 12), RNG.randrange(0, 8), RNG.randrange(2, 9)))
    elif pick < 8 and ids:
        stress.append("FIRE %s %d %s" % (RNG.choice(ids), RNG.randrange(1, 21),
            "FOCUS" if RNG.randrange(2) else "SPREAD"))
    elif pick < 10:
        stress.append("TICK %d" % RNG.randrange(1, 4))
    elif pick < 11:
        stress.append("SHIELD %s %d" % (RNG.choice(("RAISE", "DEFLECT")), RNG.randrange(1, 9)))
    else:
        stress.append("REPORT %s" % RNG.choice(("STATE", "SCORE", "STATS", "LANES")))
stress.append("EXIT")
add("19_stress_scale", "stress", stress, "600-command deterministic mixed campaign")

churn = ["INIT CHURN 4"]
for round_no in range(14):
    base = round_no * 10
    churn += ["SPAWN C%d 7 1 %d 2" % (base, round_no % 8),
              "FIRE C%d 6 FOCUS" % base,
              "SPAWN C%d 20 2 %d 3" % (base + 1, (round_no + 3) % 8),
              "TICK 1", "UNDO 1", "SHIELD RAISE 4",
              "REPORT STATS"]
churn += ["REPORT STATE", "EXIT"]
add("20_stress_adversarial_churn", "stress", churn, "Interleaved create/fire/tick/undo/report churn")

(HERE / "manifest.json").write_text(json.dumps({
    "schema_version": "2.0", "task_id": "p131_laser_defender", "default_timeout_ms": 2000,
    "float_tol": None, "cases": SPECS}, indent=2) + "\n", encoding="utf-8")
print("generated", len(SPECS), "cases")
