"""Deterministic case generator for the Space Shooter protocol."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines, timeout_ms=2000):
    """Write one input file and register its manifest entry."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    name = case_id + ".in"
    (CASE_DIR / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Initialize, inspect state, spawn and fire.", [
    "INIT power=40 hull=50 shield=20",
    "REPORT mode=state",
    "SPAWN id=scout1 type=scout x=100 y=200 hp=20",
    "FIRE id=scout1 damage=5",
    "REPORT mode=enemies",
    "QUIT",
])

add("02_smoke_workflow", "smoke", "A compact kill, move, upgrade and report flow.", [
    "INIT power=50 hull=40 shield=10",
    "SPAWN id=s1 type=scout x=200 y=300 hp=20",
    "FIRE id=s1 damage=50",
    "MOVE dx=10 dy=-20",
    "UPGRADE stat=power amount=1",
    "REPORT mode=state",
    "REPORT mode=stats",
    "EXIT",
])

add("03_func_init_report", "functional", "INIT resets ship state and supports bounds.", [
    "INIT power=100 hull=1 shield=0",
    "REPORT mode=state",
    "REPORT mode=stats",
    "INIT power=1 hull=100 shield=100",
    "REPORT mode=state",
    "QUIT",
])

add("04_func_spawn_fire", "functional", "Three enemy classes, partial hits and one kill.", [
    "INIT power=100 hull=80 shield=30",
    "SPAWN id=alpha type=scout x=10 y=20 hp=20",
    "SPAWN id=beta type=fighter x=300 y=400 hp=51",
    "SPAWN id=boss1 type=boss x=900 y=100 hp=100",
    "FIRE id=alpha damage=20",
    "FIRE id=beta damage=1",
    "FIRE id=boss1 damage=60",
    "REPORT mode=enemies",
    "QUIT",
])

add("05_func_move_fuel", "functional", "Fuel costs, zero movement and diagonal travel.", [
    "INIT power=10 hull=10 shield=0",
    "MOVE dx=0 dy=0",
    "MOVE dx=100 dy=-100",
    "MOVE dx=100 dy=100",
    "MOVE dx=-100 dy=-100",
    "REPORT mode=state",
    "QUIT",
])

add("06_func_upgrade_credits", "functional", "Boss rewards fund capped ship upgrades.", [
    "INIT power=100 hull=100 shield=0",
    "SPAWN id=b0 type=boss x=500 y=100 hp=500",
    "FIRE id=b0 damage=100",
    "FIRE id=b0 damage=100",
    "FIRE id=b0 damage=100",
    "FIRE id=b0 damage=100",
    "FIRE id=b0 damage=100",
    "UPGRADE stat=shield amount=10",
    "UPGRADE stat=power amount=10",
    "UPGRADE stat=hull amount=1",
    "REPORT mode=state",
    "QUIT",
])

add("07_func_rollback_chain", "functional", "Nested rollback restores journal checkpoints.", [
    "INIT power=30 hull=30 shield=10",
    "SPAWN id=a type=scout x=50 y=50 hp=10",
    "MOVE dx=30 dy=40",
    "FIRE id=a damage=10",
    "REPORT mode=state",
    "ROLLBACK steps=2",
    "REPORT mode=state",
    "FIRE id=a damage=10",
    "ROLLBACK steps=1",
    "REPORT mode=enemies",
    "QUIT",
])

add("08_func_filter_scan", "functional", "Filter by class, lifecycle and hp floor.", [
    "INIT power=100 hull=90 shield=40",
    "SPAWN id=a1 type=scout x=10 y=10 hp=30",
    "SPAWN id=a2 type=scout x=20 y=20 hp=80",
    "SPAWN id=b1 type=fighter x=30 y=30 hp=60",
    "SPAWN id=c1 type=boss x=40 y=40 hp=120",
    "FIRE id=a1 damage=30",
    "REPORT mode=enemies type=scout",
    "REPORT mode=enemies status=destroyed",
    "REPORT mode=enemies type=fighter minhp=30",
    "REPORT mode=enemies status=active minhp=61",
    "QUIT",
])

add("09_func_leaderboard", "functional", "Top-K ordering by hp, class rank and id.", [
    "INIT power=100 hull=90 shield=20",
    "SPAWN id=z1 type=scout x=0 y=0 hp=50",
    "SPAWN id=a1 type=fighter x=0 y=1 hp=50",
    "SPAWN id=m1 type=boss x=0 y=2 hp=50",
    "SPAWN id=b1 type=scout x=0 y=3 hp=10",
    "SPAWN id=a0 type=fighter x=0 y=4 hp=50",
    "REPORT mode=top k=3",
    "FIRE id=m1 damage=50",
    "REPORT mode=top k=4",
    "QUIT",
])

add("10_func_stats_median", "functional", "Mean and median shift as targets are destroyed.", [
    "INIT power=100 hull=70 shield=10",
    "SPAWN id=h10 type=scout x=1 y=1 hp=10",
    "SPAWN id=h20 type=scout x=1 y=2 hp=20",
    "SPAWN id=h30 type=scout x=1 y=3 hp=30",
    "SPAWN id=h40 type=scout x=1 y=4 hp=40",
    "REPORT mode=stats",
    "FIRE id=h10 damage=10",
    "REPORT mode=stats",
    "FIRE id=h20 damage=20",
    "REPORT mode=stats",
    "FIRE id=h30 damage=30",
    "FIRE id=h40 damage=40",
    "REPORT mode=stats",
    "QUIT",
])

add("11_edge_empty", "boundary", "Empty reports, ignored blanks and immediate exit.", [
    "",
    "   ",
    "INIT power=1 hull=1 shield=0",
    "",
    "REPORT mode=enemies",
    "REPORT mode=stats",
    "REPORT mode=top k=5",
    "REPORT mode=state",
    "EXIT",
    "",
])

add("12_edge_thresholds", "boundary", "Exact inclusive and exclusive boundary sweeps.", [
    "INIT power=30 hull=10 shield=0",
    "SPAWN id=t1 type=scout x=1000 y=0 hp=30",
    "FIRE id=t1 damage=30",
    "FIRE id=x1 damage=31",
    "SPAWN id=t2 type=boss x=0 y=1000 hp=500",
    "SPAWN id=t3 type=scout x=1001 y=0 hp=1",
    "SPAWN id=t4 type=scout x=0 y=0 hp=501",
    "MOVE dx=100 dy=0",
    "MOVE dx=100 dy=0",
    "MOVE dx=100 dy=0",
    "MOVE dx=100 dy=0",
    "MOVE dx=100 dy=0",
    "MOVE dx=1 dy=0",
    "REPORT mode=state",
    "QUIT",
])

add("13_edge_zero_neg_extremes", "boundary", "Zero damage, negative coordinates and recovery.", [
    "INIT power=1 hull=1 shield=0",
    "MOVE dx=-100 dy=0",
    "MOVE dx=-1000 dy=0",
    "FIRE id=none damage=0",
    "SPAWN id=_a type=scout x=0 y=0 hp=0",
    "SPAWN id=_b type=scout x=0 y=0 hp=1",
    "FIRE id=_b damage=1",
    "MOVE dx=-100 dy=-100",
    "MOVE dx=-100 dy=-100",
    "REPORT mode=state",
    "QUIT",
])

add("14_edge_single_and_ties", "boundary", "Single records and multi-key class ties.", [
    "INIT power=100 hull=50 shield=50",
    "SPAWN id=solo type=scout x=500 y=500 hp=1",
    "REPORT mode=stats",
    "FIRE id=solo damage=1",
    "SPAWN id=ta type=scout x=1 y=1 hp=40",
    "SPAWN id=tb type=fighter x=2 y=2 hp=40",
    "SPAWN id=tc type=boss x=3 y=3 hp=40",
    "REPORT mode=top k=10",
    "REPORT mode=enemies status=active",
    "QUIT",
])

add("15_cf_early_exits", "control_flow", "QUIT with args is rejected before EXIT stops.", [
    "",
    "INIT power=20 hull=20 shield=5",
    "QUIT bonus=1",
    "REPORT mode=state",
    "EXIT",
    "SPAWN id=late type=scout x=1 y=1 hp=1",
])

add("16_cf_loop_continue_break", "control_flow", "Guard clauses, alternating reports and EOF.", [
    "REPORT mode=state",
    "DANCE now=1",
    "EXIT step=1",
    "",
    "INIT power=15 hull=25 shield=35",
    "REPORT mode=enemies",
    "MOVE dx=1 dy=0",
    "REPORT mode=state",
    "REPORT mode=bogus",
    "FIRE id=ghost damage=1",
    "SPAWN id=live type=fighter x=250 y=750 hp=20",
    "FIRE id=live damage=20",
    "REPORT mode=top k=1",
])

add("17_err_syntax_args", "error_handling", "Malformed tokens, types and arguments recover.", [
    "INIT power=1 hull=2",
    "INIT power=x hull=1 shield=1",
    "SPAWN id=9bad type=scout x=0 y=0 hp=1",
    "SPAWN id=ok type=unknown x=0 y=0 hp=1",
    "SPAWN id=ok type=scout x=1001 y=0 hp=1",
    "REPORT mode=odd",
    "INIT power=50 hull=50 shield=5 extra=1",
    "INIT power=50 hull=50 shield=5",
    "SPAWN id=ok type=scout x=0 y=0 hp=1",
    "FIRE id=ok damage=1 extra=2",
    "@@@",
    "FIRE id=ok damage=2",
    "REPORT",
    "REPORT mode=state",
    "QUIT",
])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery actions.", [
    "INIT power=20 hull=20 shield=20",
    "FIRE id=missing damage=1",
    "SPAWN id=x1 type=scout x=0 y=0 hp=10",
    "SPAWN id=x1 type=fighter x=0 y=0 hp=10",
    "FIRE id=x1 damage=10",
    "FIRE id=x1 damage=1",
    "ROLLBACK steps=1",
    "MOVE dx=100 dy=100",
    "MOVE dx=100 dy=100",
    "MOVE dx=100 dy=100",
    "MOVE dx=100 dy=100",
    "MOVE dx=100 dy=100",
    "MOVE dx=1 dy=1",
    "UPGRADE stat=power amount=1",
    "ROLLBACK steps=1",
    "REPORT mode=state",
    "QUIT",
])

scale = ["INIT power=100 hull=90 shield=30"]
kinds = ["scout", "fighter", "boss"]
for i in range(1, 181):
    kind = kinds[i % 3]
    scale.append(
        f"SPAWN id=e{i} type={kind} x={RNG.randrange(0, 1001)} "
        f"y={RNG.randrange(0, 1001)} hp={RNG.randrange(10, 81)}"
    )
    scale.append(f"FIRE id=e{i} damage={RNG.randrange(10, 101)}")
    if i % 5 == 0:
        scale.append(f"MOVE dx={RNG.randrange(-20, 21)} dy={RNG.randrange(-20, 21)}")
    if i % 20 == 0:
        scale.append("REPORT mode=stats")
    if i % 40 == 0:
        scale.append("REPORT mode=top k=5")
        scale.append("ROLLBACK steps=2")
    if i % 10 == 0:
        scale.append("REPORT mode=state")
scale.append("REPORT mode=stats")
scale.append("QUIT")
add("19_stress_scale", "stress", "Six hundred varied commands over 180 targets.", scale, 3000)

churn = ["INIT power=100 hull=90 shield=20"]
for i in range(1, 121):
    churn.append(f"SPAWN id=c{i} type={kinds[i % 3]} x={i % 1001} y={(i * 7) % 1001} hp=20")
    churn.append(f"FIRE id=c{i} damage={20 + (i % 5)}")
    if i % 3 == 0:
        churn.append(f"MOVE dx={i % 11 - 5} dy={i % 7 - 3}")
    if i % 8 == 0:
        churn.append("REPORT mode=enemies status=active")
    if i % 10 == 0:
        churn.append("ROLLBACK steps=2")
        churn.append("REPORT mode=stats")
    if i % 15 == 0:
        churn.append("UPGRADE stat=shield amount=1")
churn.append("REPORT mode=top k=10")
churn.append("REPORT mode=state")
churn.append("QUIT")
add("20_stress_adversarial_churn", "stress", "Interleaved create, fire, move, rollback and reports.",
    churn, 3000)

add("21_func_report_matrix", "functional", "Every report mode across populated and empty filters.", [
    "INIT power=80 hull=60 shield=40",
    "SPAWN id=n1 type=scout x=10 y=20 hp=25",
    "SPAWN id=n2 type=fighter x=30 y=40 hp=75",
    "SPAWN id=n3 type=boss x=50 y=60 hp=200",
    "REPORT mode=state",
    "REPORT mode=stats",
    "REPORT mode=enemies",
    "REPORT mode=enemies type=boss",
    "REPORT mode=enemies status=destroyed",
    "REPORT mode=top k=2",
    "QUIT",
])

add("22_func_cross_state", "functional", "Cross-command state and journal interaction.", [
    "INIT power=60 hull=70 shield=20",
    "SPAWN id=q1 type=fighter x=100 y=100 hp=30",
    "MOVE dx=20 dy=30",
    "FIRE id=q1 damage=10",
    "UPGRADE stat=power amount=1",
    "ROLLBACK steps=3",
    "REPORT mode=state",
    "SPAWN id=q2 type=boss x=600 y=600 hp=200",
    "FIRE id=q2 damage=60",
    "FIRE id=q2 damage=60",
    "ROLLBACK steps=1",
    "REPORT mode=enemies",
    "QUIT",
])

manifest = {
    "schema_version": "2.0",
    "task_id": "p396_space_shooter",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES)} cases")
