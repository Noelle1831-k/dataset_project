"""Deterministic case generator for the Battle Royale Blitz protocol."""
import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
MANIFEST = os.path.join(ROOT, "tests", "manifest.json")
CASES = []


def add(case_id, tag, description, lines):
    """Register one newline-delimited protocol case."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_lines": lines,
    })


add("01_smoke_basic", "smoke", "Initialize, drop two players, fight, and report.", [
    "INIT size=100 zone=80",
    "REGISTER id=rook team=alpha weapon=rifle hp=120 armor=20 x=0 y=0",
    "REGISTER id=vex team=beta weapon=smg hp=90 armor=10 x=10 y=0",
    "QUERY mode=id id=rook",
    "ACT id=rook action=move dx=5 dy=5",
    "ACT id=rook action=attack target=vex",
    "QUERY mode=stats",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Cross-command workflow with storm, heal, rollback, and ranking.", [
    "INIT size=200 zone=150",
    "REGISTER id=apex team=alpha weapon=sniper hp=140 armor=35 x=-20 y=5 kits=2",
    "REGISTER id=bolt team=alpha weapon=smg hp=100 armor=15 x=5 y=5",
    "REGISTER id=cteam team=beta weapon=rifle hp=110 armor=25 x=40 y=-10",
    "REGISTER id=drift team=beta weapon=pistol hp=70 armor=0 x=200 y=200",
    "ACT id=apex action=attack target=cteam",
    "ACT id=cteam action=attack target=apex",
    "ZONE radius=100 damage=12",
    "ACT id=drift action=heal",
    "ACT id=bolt action=retire",
    "QUERY mode=top top=4",
    "ROLLBACK steps=2",
    "QUERY mode=stats",
    "QUERY mode=filter status=all sort=score limit=5",
    "EXIT",
])
add("03_func_register_defaults", "functional", "Registration defaults and normalized records.", [
    "INIT",
    "REGISTER id=a1",
    "REGISTER id=b2 weapon=smg team=beta",
    "REGISTER id=c3 hp=150 armor=100 kits=10 x=-100 y=100 weapon=sniper team=solo",
    "QUERY mode=id id=a1",
    "QUERY mode=filter sort=id status=all limit=100",
    "QUERY mode=stats",
    "EXIT",
])
add("04_func_moves_bounds", "functional", "Movement branches at the arena boundary.", [
    "INIT size=60",
    "REGISTER id=mover x=0 y=0 hp=100",
    "ACT id=mover action=move dx=10 dy=-20",
    "ACT id=mover action=move dx=-60 dy=60",
    "ACT id=mover action=move dx=0 dy=0",
    "ACT id=mover action=move dx=61 dy=0",
    "ACT id=mover action=move dx=-29 dy=0",
    "QUERY mode=id id=mover",
    "EXIT",
])
add("05_func_attack_weapons", "functional", "All weapon envelopes, armor mitigation, miss, and kill.", [
    "INIT size=250 zone=250",
    "REGISTER id=gun_p team=alpha weapon=pistol hp=100 x=0 y=0",
    "REGISTER id=gun_s team=alpha weapon=smg hp=100 x=30 y=0",
    "REGISTER id=gun_r team=beta weapon=rifle hp=80 armor=40 x=0 y=0",
    "REGISTER id=gun_n team=beta weapon=sniper hp=100 armor=100 x=100 y=0",
    "ACT id=gun_p action=attack target=gun_r",
    "ACT id=gun_s action=attack target=gun_n",
    "ACT id=gun_r action=attack target=gun_p",
    "ACT id=gun_n action=attack target=gun_s",
    "ACT id=gun_p action=attack target=gun_r",
    "ACT id=gun_r action=attack target=gun_n",
    "QUERY mode=filter status=all sort=hp limit=10",
    "EXIT",
])
add("06_func_heal_kits", "functional", "Healing, kit depletion, full-health rejection, and death.", [
    "INIT size=100",
    "REGISTER id=medic hp=40 kits=2 x=0 y=0",
    "REGISTER id=target hp=20 armor=0 x=5 y=0",
    "ACT id=medic action=heal",
    "ACT id=medic action=heal",
    "ACT id=medic action=heal",
    "ACT id=target action=heal",
    "ACT id=medic action=attack target=target",
    "QUERY mode=id id=medic",
    "QUERY mode=id id=target",
    "EXIT",
])
add("07_func_zone_damage", "functional", "Storm boundary is strict and true damage ignores armor.", [
    "INIT size=100 zone=100",
    "REGISTER id=inside hp=50 armor=50 x=6 y=8",
    "REGISTER id=edge hp=50 armor=100 x=10 y=0",
    "REGISTER id=outside hp=50 armor=100 x=11 y=0",
    "REGISTER id=far hp=20 x=-100 y=100",
    "ZONE radius=10 damage=30",
    "ZONE radius=10 damage=40",
    "ZONE radius=5 damage=50",
    "QUERY mode=filter status=all sort=id limit=10",
    "EXIT",
])
add("08_func_rollback_chain", "functional", "Multi-step snapshots, truncation, and empty-history diagnostics.", [
    "INIT size=100",
    "REGISTER id=r1 hp=100 x=0 y=0",
    "REGISTER id=r2 hp=100 x=10 y=0",
    "ACT id=r1 action=move dx=2 dy=3",
    "ACT id=r1 action=attack target=r2",
    "ZONE radius=50 damage=5",
    "ROLLBACK steps=1",
    "QUERY mode=id id=r2",
    "ROLLBACK steps=2",
    "QUERY mode=filter status=all sort=id limit=5",
    "ROLLBACK steps=99",
    "ROLLBACK",
    "EXIT",
])
add("09_func_filter_sort", "functional", "Filter predicates, limits, and each stable sort order.", [
    "INIT size=120",
    "REGISTER id=aa team=alpha weapon=rifle hp=70 x=0 y=0",
    "REGISTER id=ab team=alpha weapon=rifle hp=70 x=1 y=0",
    "REGISTER id=ac team=alpha weapon=smg hp=30 x=2 y=0",
    "REGISTER id=ba team=beta weapon=rifle hp=90 x=3 y=0",
    "REGISTER id=bb team=beta weapon=sniper hp=10 x=4 y=0",
    "REGISTER id=cc team=solo weapon=pistol hp=150 x=5 y=0",
    "QUERY mode=filter team=alpha status=all sort=hp limit=2",
    "QUERY mode=filter weapon=rifle minhp=20 maxhp=100 sort=score limit=100",
    "QUERY mode=filter status=dead sort=id",
    "QUERY mode=filter status=all team=beta sort=id limit=1",
    "EXIT",
])
add("10_func_leaderboard_ties", "functional", "Top-K ordering with score, kill, health, and id ties.", [
    "INIT size=150",
    "REGISTER id=tie_a team=solo weapon=rifle hp=100 armor=20 x=0 y=0",
    "REGISTER id=tie_b team=solo weapon=rifle hp=100 armor=20 x=1 y=0",
    "REGISTER id=tie_c team=solo weapon=rifle hp=100 armor=20 x=2 y=0",
    "REGISTER id=zero hp=1 armor=100 kits=10 x=3 y=0",
    "QUERY mode=top top=4 sort=score",
    "QUERY mode=top top=3 sort=hp",
    "QUERY mode=top top=2 sort=kills status=all",
    "REGISTER id=killer weapon=sniper hp=150 x=0 y=0",
    "ACT id=killer action=attack target=zero",
    "QUERY mode=top top=2 sort=kills",
    "EXIT",
])
add("11_edge_empty", "boundary", "Empty registry, empty filter, top-K, stats, and journal.", [
    "INIT size=50",
    "QUERY mode=filter",
    "QUERY mode=filter status=all sort=score",
    "QUERY mode=top top=20",
    "QUERY mode=stats",
    "ROLLBACK",
    "ROLLBACK steps=1",
    "EXIT",
])
add("12_edge_thresholds", "boundary", "Exact health, armor, kit, coordinate, zone, and damage bounds.", [
    "INIT size=50 zone=50",
    "REGISTER id=min_hp hp=1 armor=0 kits=0 x=-50 y=-50",
    "REGISTER id=max_hp hp=150 armor=100 kits=10 x=50 y=50",
    "REGISTER id=bad_hp hp=151 x=0 y=0",
    "REGISTER id=bad_armor armor=101 x=0 y=0",
    "REGISTER id=bad_coord x=-51 y=0",
    "ZONE radius=50 damage=5",
    "ZONE radius=49 damage=1",
    "ZONE radius=0 damage=1",
    "ZONE radius=1 damage=51",
    "ZONE radius=1 damage=50",
    "QUERY mode=stats",
    "EXIT",
])
add("13_edge_zero_neg_extremes", "boundary", "Negative positions and exact range boundaries.", [
    "INIT size=50",
    "REGISTER id=neg weapon=sniper team=alpha x=-50 y=-50 armor=0 hp=100",
    "REGISTER id=zero weapon=pistol team=beta x=0 y=0 hp=100 armor=100",
    "REGISTER id=near weapon=smg team=beta x=-20 y=0 hp=100",
    "REGISTER id=far weapon=rifle team=alpha x=50 y=50 hp=100",
    "ACT id=neg action=attack target=zero",
    "ACT id=zero action=attack target=near",
    "ACT id=near action=attack target=far",
    "ACT id=far action=attack target=neg",
    "ACT id=zero action=move dx=-1 dy=0",
    "ACT id=zero action=move dx=1 dy=0",
    "QUERY mode=filter status=all sort=id",
    "EXIT",
])
add("14_edge_single_and_ties", "boundary", "One-player median/p90 and ranking tie-breaks.", [
    "INIT size=80",
    "REGISTER id=solo_one hp=99 armor=1 kits=3 x=0 y=0",
    "QUERY mode=top top=1",
    "QUERY mode=stats",
    "REGISTER id=solo_two hp=99 armor=1 kits=3 x=5 y=0",
    "QUERY mode=top top=2 sort=score",
    "QUERY mode=filter status=all sort=hp limit=2",
    "EXIT",
])
add("15_cf_early_exits", "control_flow", "Invalid EXIT arguments then QUIT short-circuits trailing input.", [
    "INIT size=100",
    "REGISTER id=keep hp=100 x=0 y=0",
    "EXIT ignored=1",
    "QUERY mode=id id=keep",
    "QUIT",
    "REGISTER id=never hp=100 x=0 y=0",
    "QUERY mode=stats",
])
add("16_cf_loop_continue_break", "control_flow", "Alternating predicates, misses, hits, and recovery branches.", [
    "INIT size=100 zone=40",
    "REGISTER id=loop_a team=alpha weapon=smg hp=100 x=0 y=0",
    "REGISTER id=loop_b team=alpha weapon=rifle hp=100 x=10 y=0",
    "REGISTER id=loop_c team=beta weapon=pistol hp=80 x=40 y=0",
    "ACT id=loop_a action=attack target=loop_b",
    "ACT id=loop_a action=attack target=loop_c",
    "ACT id=loop_c action=attack target=loop_a",
    "QUERY mode=filter team=alpha status=alive sort=hp limit=10",
    "QUERY mode=filter team=beta status=dead sort=id",
    "ACT id=loop_a action=heal",
    "ACT id=loop_b action=attack target=loop_c",
    "ZONE radius=10 damage=20",
    "QUERY mode=top top=10 status=all",
    "QUERY mode=stats",
    "EXIT",
])
add("17_err_syntax_args", "error_handling", "Malformed lines and arguments followed by valid recovery.", [
    "INIT size=100",
    "BOGUS x=1",
    "INIT badtoken",
    "INIT size=abc",
    "INIT size=100 size=200",
    "REGISTER id=x1 unknown=7",
    "REGISTER id=UPPER",
    "REGISTER id=x1 hp=2.5",
    "ZONE radius=-1",
    "QUERY mode=unknown",
    "QUERY mode=filter sort=bogus",
    "REGISTER id=rec1 hp=50 x=0 y=0",
    "QUERY mode=id id=rec1",
    "EXIT trailing=1",
    "REGISTER id=rec2 hp=50 x=1 y=0",
    "QUERY mode=filter status=all sort=id",
    "EXIT",
])
add("18_err_domain_recovery", "error_handling", "Domain violations do not mutate state and recovery succeeds.", [
    "REGISTER id=early",
    "INIT size=100",
    "REGISTER id=dup hp=100 x=0 y=0",
    "REGISTER id=dup hp=100 x=1 y=0",
    "REGISTER id=low hp=0",
    "REGISTER id=badteam team=gamma",
    "ACT id=missing action=move dx=1 dy=1",
    "ACT id=dup action=move dx=0 dy=0",
    "ACT id=dup action=move dx=200 dy=0",
    "ACT id=dup action=heal kits=0",
    "QUERY mode=id id=missing",
    "ROLLBACK steps=0",
    "REGISTER id=friend_a team=alpha x=0 y=0 weapon=rifle",
    "REGISTER id=friend_b team=alpha x=2 y=0 weapon=smg",
    "ACT id=friend_a action=attack target=friend_b",
    "ACT id=friend_a action=move dx=1 dy=1",
    "QUERY mode=filter status=all sort=id",
    "ROLLBACK steps=1",
    "QUERY mode=stats",
    "EXIT",
])
add("19_stress_scale", "stress", "Six hundred mixed commands over a full arena.", [])
add("20_stress_adversarial_churn", "stress", "Interleaved create, update, retire, rollback, and query churn.", [])

rng = random.Random(7777)
stress = ["INIT size=1000 zone=1000"]
weapons = ["pistol", "smg", "rifle", "sniper"]
teams = ["alpha", "beta", "solo"]
ids = ["p%03d" % index for index in range(1, 61)]
for index, pid in enumerate(ids):
    x = rng.randint(-500, 500)
    y = rng.randint(-500, 500)
    stress.append("REGISTER id=%s weapon=%s team=%s hp=%d armor=%d x=%d y=%d kits=%d" % (
        pid, weapons[index % 4], teams[index % 3], rng.randint(40, 150),
        rng.randint(0, 60), x, y, rng.randint(0, 3)))
radius = 1000
for _ in range(540):
    roll = rng.randint(0, 99)
    actor = rng.choice(ids)
    target = rng.choice(ids)
    if roll < 34:
        stress.append("ACT id=%s action=move dx=%d dy=%d" % (
            actor, rng.randint(-30, 30), rng.randint(-30, 30)))
    elif roll < 55:
        stress.append("ACT id=%s action=attack target=%s" % (actor, target))
    elif roll < 64:
        stress.append("ACT id=%s action=heal" % actor)
    elif roll < 70:
        radius = max(1, radius - rng.randint(10, 45))
        stress.append("ZONE radius=%d damage=%d" % (radius, rng.randint(1, 30)))
    elif roll < 80:
        stress.append("QUERY mode=top top=%d sort=%s status=all" % (
            rng.randint(1, 10), rng.choice(["score", "kills", "hp"])))
    elif roll < 87:
        stress.append("QUERY mode=filter status=%s team=%s sort=%s limit=%d" % (
            rng.choice(["alive", "dead", "all"]), rng.choice(teams),
            rng.choice(["id", "score", "hp"]), rng.randint(1, 12)))
    elif roll < 93:
        stress.append("QUERY mode=stats")
    else:
        stress.append("ROLLBACK steps=%d" % rng.randint(1, 4))
stress.extend(["QUERY mode=stats", "QUERY mode=top top=20 status=all", "EXIT"])
CASES[18]["_lines"] = stress

churn = ["INIT size=120 zone=100"]
active = []
for index in range(12):
    pid = "c%03d" % index
    active.append(pid)
    churn.append("REGISTER id=%s team=%s weapon=%s hp=%d armor=%d x=%d y=%d kits=%d" % (
        pid, teams[index % 3], weapons[index % 4], rng.randint(30, 150),
        rng.randint(0, 80), rng.randint(-60, 60), rng.randint(-60, 60),
        rng.randint(0, 4)))
next_index = 12
for step in range(500):
    roll = rng.randint(0, 99)
    if step % 9 == 0 and next_index < 70:
        pid = "n%03d" % next_index
        next_index += 1
        active.append(pid)
        churn.append("REGISTER id=%s team=%s weapon=%s hp=%d armor=%d x=%d y=%d kits=%d" % (
            pid, rng.choice(teams), rng.choice(weapons), rng.randint(20, 150),
            rng.randint(0, 70), rng.randint(-80, 80), rng.randint(-80, 80),
            rng.randint(0, 5)))
    elif roll < 32 and active:
        actor = rng.choice(active)
        churn.append("ACT id=%s action=move dx=%d dy=%d" % (
            actor, rng.randint(-20, 20), rng.randint(-20, 20)))
    elif roll < 53 and len(active) > 1:
        actor = rng.choice(active)
        target = rng.choice(active)
        if actor != target:
            churn.append("ACT id=%s action=attack target=%s" % (actor, target))
        else:
            churn.append("ACT id=%s action=attack target=%s" % (actor, active[0]))
    elif roll < 62 and active:
        churn.append("ACT id=%s action=heal" % rng.choice(active))
    elif roll < 69 and active:
        actor = rng.choice(active)
        churn.append("ACT id=%s action=retire" % actor)
        active.remove(actor)
    elif roll < 76:
        churn.append("ROLLBACK steps=%d" % rng.randint(1, 5))
    elif roll < 88:
        churn.append("QUERY mode=top top=%d sort=%s status=all" % (
            rng.randint(1, 8), rng.choice(["score", "kills", "hp"])))
    elif roll < 94:
        churn.append("QUERY mode=filter status=%s sort=%s limit=%d" % (
            rng.choice(["alive", "dead", "all"]), rng.choice(["id", "score", "hp"]),
            rng.randint(1, 8)))
    else:
        churn.append("QUERY mode=stats")
churn.extend(["QUERY mode=stats", "QUERY mode=top top=5 status=all", "EXIT"])
CASES[19]["_lines"] = churn

manifest = {
    "schema_version": "2.0",
    "task_id": "p041_battle_royale_blitz",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}
os.makedirs(CASES_DIR, exist_ok=True)
for case in CASES:
    content = "\n".join(case["_lines"]).rstrip() + "\n"
    path = os.path.join(CASES_DIR, case["id"] + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(content)
    row = {key: value for key, value in case.items() if key != "_lines"}
    manifest["cases"].append(row)
with open(MANIFEST, "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASES))
