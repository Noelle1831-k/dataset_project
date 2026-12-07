"""Deterministic case generator for the Breakneck Racer test corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
RECORDS = []


def emit(case_id, tag, lines, description):
    """Write one stdin case and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
    })


def register(car, speed, accel, grip):
    return "REGISTER car=%s speed=%d accel=%d grip=%d" % (car, speed, accel, grip)


emit("01_smoke_basic", "smoke", [
    register("vortex", 300, 80, 70),
    "RACE car=vortex track=neon mode=push",
    "LEADERBOARD k=3",
    "EXIT",
], "Register one car, race it and rank the field.")

emit("02_smoke_workflow", "smoke", [
    register("vortex", 310, 85, 65),
    register("bolt", 260, 95, 55),
    "TUNE car=bolt speed=20 grip=10",
    "RACE car=vortex track=neon mode=push",
    "RACE car=bolt track=neon mode=steady",
    "FILTER min_points=0 status=ready",
    "LEADERBOARD k=2 sort=best",
    "ROLLBACK n=1",
    "LEADERBOARD k=2",
    "EXIT",
], "Exercise tuning, two races, filtering and rollback in one workflow.")

emit("03_func_register", "functional", [
    register("alpha", 100, 10, 10),
    register("beta", 400, 100, 100),
    register("alpha", 200, 20, 20),
    register("Bad", 200, 20, 20),
    register("gamma", 99, 20, 20),
    register("gamma", 101, 20, 20),
    register("gamma", 100, 9, 10),
    register("gamma", 101, 10, 10),
    register("gamma", 100, 10, 9),
    register("gamma", 100, 10, 10),
    "REGISTER speed=200 accel=20 grip=20",
    "REGISTER car=gamma speed=200 accel=20 grip=20 extra=1",
    register("gamma", 200, 20, 20),
    "FILTER",
    "LEADERBOARD k=4",
    "EXIT",
], "Registration bounds, duplicate detection and malformed key sets.")

emit("04_func_tune", "functional", [
    register("apex", 300, 50, 60),
    "TUNE car=apex speed=40",
    "TUNE car=apex speed=40",
    "TUNE car=apex grip=-40",
    "TUNE car=apex grip=-10",
    "TUNE car=apex",
    "TUNE car=apex speed=0",
    "TUNE car=apex speed=50",
    "TUNE car=none speed=1",
    "RACE car=apex track=ridge mode=push",
    "TUNE car=apex repair=15",
    "FILTER min_points=0",
    "LEADERBOARD k=2 sort=points",
    "EXIT",
], "Tuning deltas, no-op rejection, range guards and repair policy.")

emit("05_func_race_modes", "functional", [
    register("rush", 330, 80, 70),
    register("cruise", 330, 80, 70),
    register("green", 330, 80, 70),
    "RACE car=rush track=hairpin mode=push",
    "RACE car=cruise track=hairpin mode=steady",
    "RACE car=green track=hairpin mode=eco",
    "RACE car=rush track=hairpin mode=push",
    "RACE car=rush track=hairpin mode=push",
    "RACE car=rush track=hairpin mode=push",
    "RACE car=rush track=hairpin mode=push",
    "FILTER status=all",
    "LEADERBOARD k=3 sort=best",
    "EXIT",
], "Compare push, steady and eco outcomes and force a DNF.")

emit("06_func_rollback", "functional", [
    register("a", 200, 20, 20),
    register("b", 250, 40, 40),
    register("c", 300, 60, 60),
    "ROLLBACK n=1",
    "LEADERBOARD k=3",
    register("c", 320, 70, 65),
    "TUNE car=c speed=20 grip=10",
    "RACE car=c track=spiral mode=steady",
    "ROLLBACK n=2",
    "FILTER",
    "ROLLBACK n=9",
    "ROLLBACK n=2",
    "LEADERBOARD k=2",
    "EXIT",
], "Exact undo of registration, tuning and race history with recovery.")

emit("07_func_filter", "functional", [
    register("rook", 100, 10, 10),
    register("knight", 220, 35, 30),
    register("bishop", 300, 60, 55),
    register("queen", 380, 85, 80),
    register("pawn", 150, 20, 15),
    "RACE car=rook track=ice mode=push",
    "RACE car=rook track=ice mode=push",
    "RACE car=rook track=ice mode=push",
    "RACE car=rook track=ice mode=push",
    "RACE car=knight track=ice mode=steady",
    "RACE car=bishop track=dune mode=push",
    "RACE car=queen track=dune mode=eco",
    "TUNE car=rook repair=40",
    "FILTER status=ready",
    "FILTER status=retired",
    "FILTER min_points=1 min_races=1",
    "FILTER min_points=1200",
    "FILTER status=bogus",
    "EXIT",
], "Predicate combinations, retired status and empty result sets.")

emit("08_func_leaderboard", "functional", [
    register("zulu", 240, 40, 40),
    register("alpha", 240, 40, 40),
    register("mike", 240, 40, 40),
    "RACE car=zulu track=ring mode=steady",
    "RACE car=alpha track=ring mode=steady",
    "RACE car=mike track=ring mode=steady",
    "RACE car=alpha track=ring mode=push",
    "RACE car=mike track=ring mode=eco",
    "LEADERBOARD k=3 sort=points",
    "LEADERBOARD k=3 sort=best",
    "LEADERBOARD k=3 sort=races",
    "LEADERBOARD k=1",
    "LEADERBOARD k=0",
    "EXIT",
], "Tied results, descending keys and ascending id tie-breaks.")

emit("09_func_cross_state", "functional", [
    register("comet", 280, 55, 50),
    "TUNE car=comet speed=40 grip=20",
    "RACE car=comet track=summit mode=push",
    "FILTER min_races=1",
    "ROLLBACK n=1",
    "FILTER min_races=1",
    "RACE car=comet track=summit mode=eco",
    "RACE car=comet track=valley mode=steady",
    "LEADERBOARD k=2 sort=races",
    "TUNE car=comet repair=30",
    "FILTER min_points=1 status=ready",
    "EXIT",
], "Car counters stay coherent across race, undo and requery cycles.")

emit("10_func_tracks", "functional", [
    register("falcon", 360, 90, 75),
    register("heron", 180, 30, 25),
    "RACE car=falcon track=coastal mode=push",
    "RACE car=falcon track=coastal mode=steady",
    "RACE car=falcon track=alpine mode=eco",
    "RACE car=heron track=coastal mode=push",
    "RACE car=heron track=alpine mode=steady",
    "RACE car=heron track=desert mode=eco",
    "LEADERBOARD k=2 sort=best",
    "FILTER min_points=1000",
    "EXIT",
], "Track signatures and mode interactions across three circuits.")

emit("11_edge_empty", "boundary", [
    "",
    "   ",
    "LEADERBOARD k=1",
    "FILTER",
    "ROLLBACK n=1",
    "TUNE car=ghost repair=1",
    "RACE car=ghost track=neon mode=push",
    "EXIT",
], "Empty repository branches for every query and mutation.")

emit("12_edge_thresholds", "boundary", [
    register("floor", 100, 10, 10),
    register("ceiling", 400, 100, 100),
    "TUNE car=floor speed=40 grip=40",
    "TUNE car=ceiling speed=-40",
    "TUNE car=ceiling speed=40",
    "TUNE car=ceiling speed=1",
    "TUNE car=floor grip=-40",
    "RACE car=ceiling track=edge mode=steady",
    register("crash", 100, 10, 10),
    "RACE car=crash track=edge mode=push",
    "RACE car=crash track=edge mode=push",
    "RACE car=crash track=edge mode=push",
    "RACE car=crash track=edge mode=push",
    "RACE car=crash track=edge mode=push",
    "FILTER status=retired",
    "TUNE car=crash repair=40",
    "FILTER status=ready",
    "LEADERBOARD k=10",
    "EXIT",
], "Exact min/max bounds, DNF crossing, repair and K limits.")

emit("13_edge_zero_neg", "boundary", [
    register("zero", 100, 10, 10),
    "TUNE car=zero speed=-40",
    "TUNE car=zero speed=-0",
    "TUNE car=zero repair=0",
    "TUNE car=zero repair=-1",
    "TUNE car=zero speed=+40",
    "TUNE car=zero speed=40 grip=40",
    "ROLLBACK n=0",
    "ROLLBACK n=-1",
    "ROLLBACK n=33",
    "FILTER min_points=-1",
    "FILTER min_races=-2",
    "LEADERBOARD k=0",
    "LEADERBOARD k=11",
    "LEADERBOARD k=1 sort=damage",
    "LEADERBOARD k=1",
    "EXIT",
], "Signed-zero, negative and oversized integer rejection paths.")

emit("14_edge_ties", "boundary", [
    register("tie_a", 220, 40, 40),
    register("tie_b", 220, 40, 40),
    register("tie_c", 220, 40, 40),
    "RACE car=tie_c track=loop mode=steady",
    "RACE car=tie_b track=loop mode=steady",
    "RACE car=tie_a track=loop mode=steady",
    "LEADERBOARD k=2 sort=points",
    "LEADERBOARD k=2 sort=races",
    "LEADERBOARD k=2 sort=best",
    "ROLLBACK n=1",
    "FILTER min_races=1",
    "EXIT",
], "Identical cars force every multi-key tie-break to car id.")

emit("15_cf_early_exits", "control_flow", [
    register("early", 260, 50, 45),
    "RACE car=early track=dawn mode=push",
    "EXIT junk=1",
    "EXIT",
    "REGISTER car=ignored speed=200 accel=20 grip=20",
    "LEADERBOARD k=1",
], "EXIT argument guard followed by a terminal early exit.")

emit("16_cf_loop_continue_break", "control_flow", [
    "",
    "nonsense",
    register("flow", 200, 20, 20),
    "",
    "FILTER",
    "REGISTER car=flow speed=300 accel=30 grip=30",
    "TUNE car=flow speed=40",
    "TUNE car=flow grip=-40",
    "",
    "RACE car=flow track=wind mode=push",
    "LOWER car=flow",
    "FILTER min_points=0",
    "EXIT",
    "RACE car=flow track=wind mode=eco",
], "Blank lines, unknown commands and alternating valid branches.")

emit("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "REGISTER car=alpha",
    "REGISTER car=alpha speed=x accel=10 grip=10",
    "REGISTER car=alpha speed=200 accel=10 grip=10 car=beta",
    "REGISTER car=alpha speed=200 accel=10 grip=10 extra=1",
    "REGISTER car=ALPHA speed=200 accel=10 grip=10",
    "RACE car=alpha track=a mode=boost",
    "LEADERBOARD k=0",
    "LEADERBOARD k=2 sort=damage",
    "FILTER status=",
    register("alpha", 200, 20, 20),
    "RACE car=alpha track=a mode=push",
    "LEADERBOARD k=1",
    "EXIT",
], "Syntax and argument errors followed by a clean recovery path.")

emit("18_err_domain_recovery", "error_handling", [
    register("brick", 100, 10, 10),
    register("brick", 100, 10, 10),
    "TUNE car=missing speed=1",
    "TUNE car=brick speed=0",
    "TUNE car=brick repair=40",
    "RACE car=brick track=wall mode=push",
    "RACE car=brick track=wall mode=push",
    "RACE car=brick track=wall mode=push",
    "RACE car=brick track=wall mode=push",
    "RACE car=brick track=wall mode=push",
    "RACE car=brick track=wall mode=push",
    "RACE car=brick track=wall mode=eco",
    "TUNE car=brick repair=40",
    "RACE car=brick track=wall mode=eco",
    "ROLLBACK n=50",
    "FILTER status=retired",
    register("recover", 210, 30, 30),
    "LEADERBOARD k=2",
    "EXIT",
], "Duplicate, no-op, retired and rollback failures with recovery.")

stress = [register("car%02d" % i, 200 + i * 3, 30 + i % 50, 30 + i % 40) for i in range(48)]
tracks = ["neon", "alpine", "coastal", "desert", "summit", "ice"]
modes = ["push", "steady", "eco"]
for cycle in range(5):
    for i in range(48):
        car = "car%02d" % i
        stress.append("TUNE car=%s repair=40" % car)
        stress.append("RACE car=%s track=%s mode=%s" % (car, tracks[(i + cycle) % 6], modes[cycle % 3]))
for _ in range(80):
    stress.append("FILTER min_points=%d status=%s" % (RNG.randrange(0, 5000),
                  RNG.choice(["all", "ready", "retired"])))
for _ in range(60):
    stress.append("LEADERBOARD k=%d sort=%s" % (RNG.randint(1, 10),
                  RNG.choice(["points", "best", "races"])))
for bad in ["FILTER min_points=-1", "LEADERBOARD k=0", "ROLLBACK n=99"]:
    stress.append(bad)
stress.append("LEADERBOARD k=10")
stress.append("EXIT")
emit("19_stress_scale", "stress", stress,
     "48 cars, 240 races and 140 aggregate queries with fixed seed 7777.")

churn = []
for cycle in range(40):
    car = "churn%02d" % cycle
    churn.append(register(car, 180 + cycle, 20 + cycle % 40, 20 + cycle % 30))
    churn.append("TUNE car=%s speed=%d grip=%d repair=10" % (car, cycle % 41 - 20, cycle % 21 - 10))
    churn.append("RACE car=%s track=%s mode=%s" % (car, tracks[cycle % 6], modes[cycle % 3]))
    churn.append("FILTER min_points=0")
    churn.append("ROLLBACK n=2")
    churn.append("FILTER")
    churn.append("ROLLBACK n=1")
    churn.append("LEADERBOARD k=3 sort=points")
churn.extend(["ROLLBACK n=99", "TUNE car=missing speed=1", "LEADERBOARD k=10", "EXIT"])
emit("20_stress_adversarial_churn", "stress", churn,
     "Interleaved create, tune, race, undo and query churn cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p012_breakneck_racer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": RECORDS,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(RECORDS))
