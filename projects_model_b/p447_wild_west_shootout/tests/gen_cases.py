"""Generate 20 deterministic protocol cases and the Model-B manifest."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)


def reg(ident, name, role, hp, ammo, acc, bounty, weapon=None):
    line = (f"REGISTER id={ident} name={name} role={role} hp={hp} "
            f"ammo={ammo} acc={acc} bounty={bounty}")
    return line + (f" weapon={weapon}" if weapon else "")


def engage(attacker, target, weapon, shots, distance):
    return (f"ENGAGE id={attacker} target={target} weapon={weapon} "
            f"shots={shots} distance={distance}")


CASES.mkdir(parents=True, exist_ok=True)
manifest = []


def add(case_id, tag, description, lines):
    """Write one input case and append its manifest record."""
    body = "\n".join(lines) + "\n"
    (CASES / f"{case_id}.in").write_text(body, encoding="utf-8")
    manifest.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Register a lawman and outlaw, then inspect state.",
    [reg("d1", "Doc", "deputy", 100, 6, 7200, 400),
     reg("r1", "Ringo", "outlaw", 90, 5, 6400, 600),
     "FILTER sort=id",
     "LEADERBOARD metric=bounty limit=2",
     "EXIT"])

add("02_smoke_workflow", "smoke", "Short duel followed by update and rollback.",
    [reg("d1", "Doc", "deputy", 100, 6, 7200, 400),
     reg("r1", "Ringo", "outlaw", 90, 5, 6400, 600),
     engage("d1", "r1", "revolver", 2, "near"),
     "UPDATE id=d1 field=ammo value=5",
     "ROLLBACK steps=1",
     "FILTER role=deputy",
     "LEADERBOARD metric=hp limit=2",
     "QUIT"])

add("03_func_register_update", "functional", "Exercise all single-field updates.",
    [reg("c1", "Cody", "cowboy", 70, 6, 5500, 120, "revolver"),
     reg("c2", "Mara", "deputy", 110, 4, 8000, 250, "rifle"),
     reg("c3", "Vex", "outlaw", 80, 5, 6500, 900, "shotgun"),
     "UPDATE id=c1 field=hp value=95",
     "UPDATE id=c1 field=ammo value=12",
     "UPDATE id=c1 field=acc value=7100",
     "UPDATE id=c1 field=bounty value=600",
     "UPDATE id=c2 field=weapon value=shotgun",
     "UPDATE id=c2 field=role value=cowboy",
     "UPDATE id=c3 field=weapon value=rifle",
     "FILTER sort=hp order=desc limit=3",
     "EXIT"])

add("04_func_engage_volley", "functional", "Resolve multi-shot weapon and distance branches.",
    [reg("a1", "Ace", "deputy", 120, 10, 9000, 300, "rifle"),
     reg("t1", "Tusk", "outlaw", 50, 2, 4000, 450, "revolver"),
     engage("a1", "t1", "rifle", 2, "near"),
     engage("a1", "t1", "shotgun", 2, "mid"),
     "FILTER status=down",
     "LEADERBOARD metric=kills",
     "EXIT"])

add("05_func_remove_rollback", "functional", "Removal followed by exact restoration.",
    [reg("a", "Ada", "deputy", 90, 5, 7000, 200),
     reg("b", "Boone", "outlaw", 85, 4, 6800, 700),
     reg("c", "Cass", "townsfolk", 60, 2, 3000, 50),
     "REMOVE id=b",
     "FILTER sort=id",
     "ROLLBACK steps=1",
     "FILTER sort=id",
     "REMOVE id=a",
     "FILTER sort=id",
     "ROLLBACK steps=1",
     "EXIT"])

add("06_func_filter_predicates", "functional", "Cover role, weapon, HP range, and status filters.",
    [reg("f1", "Flint", "deputy", 60, 6, 7600, 150, "revolver"),
     reg("f2", "Hawk", "outlaw", 75, 8, 8200, 500, "rifle"),
     reg("f3", "Ira", "deputy", 90, 5, 6000, 320, "shotgun"),
     reg("f4", "June", "townsfolk", 55, 3, 3500, 20, "revolver"),
     reg("f5", "Kade", "outlaw", 40, 4, 9500, 880, "shotgun"),
     reg("f6", "Lena", "deputy", 100, 6, 7100, 260, "rifle"),
     engage("f1", "f5", "revolver", 2, "near"),
     "FILTER role=deputy",
     "FILTER weapon=shotgun",
     "FILTER min_hp=60 max_hp=90",
     "FILTER status=down",
     "FILTER role=outlaw weapon=rifle sort=bounty order=desc",
     "EXIT"])

add("07_func_sort_ties", "functional", "Equal metrics verify stable ID and name tie breaks.",
    [reg("t1", "Zulu", "cowboy", 80, 5, 6000, 100),
     reg("t2", "Alpha", "outlaw", 80, 5, 6000, 100),
     reg("t3", "Bronco", "deputy", 80, 5, 6000, 100),
     reg("t4", "Cody", "townsfolk", 80, 5, 6000, 100),
     "FILTER sort=hp order=asc",
     "FILTER sort=hp order=desc",
     "FILTER sort=name order=asc",
     "FILTER sort=name order=desc",
     "FILTER sort=bounty order=desc limit=2",
     "EXIT"])

add("08_func_leaderboard_metrics", "functional", "Rank across all five metrics.",
    [reg("m1", "Mae", "deputy", 140, 3, 9900, 50),
     reg("m2", "Ned", "outlaw", 30, 9, 8800, 900),
     reg("m3", "Otis", "cowboy", 190, 4, 4200, 400),
     reg("m4", "Pearl", "townsfolk", 75, 7, 6100, 250),
     "LEADERBOARD metric=hp limit=4",
     "LEADERBOARD metric=bounty limit=3",
     "LEADERBOARD metric=accuracy limit=2",
     "LEADERBOARD metric=kills limit=4",
     "LEADERBOARD metric=score limit=4",
     "EXIT"])

add("09_func_rollback_chain", "functional", "Nested rollback chain and over-replay rejection.",
    [reg("j1", "Jake", "cowboy", 90, 5, 6500, 100),
     reg("j2", "Kit", "outlaw", 80, 5, 7000, 220),
     reg("j3", "Lulu", "deputy", 70, 3, 5800, 60),
     "UPDATE id=j1 field=hp value=120",
     "REMOVE id=j2",
     engage("j1", "j3", "revolver", 1, "far"),
     "ROLLBACK steps=1",
     "FILTER sort=id",
     "ROLLBACK steps=2",
     "FILTER sort=id",
     "ROLLBACK steps=99",
     "FILTER sort=id",
     "EXIT"])

add("10_func_cross_command_state", "functional", "Update, duel, and ranking share one state.",
    [reg("x1", "Wyatt", "deputy", 130, 6, 8500, 200, "revolver"),
     reg("x2", "Dex", "outlaw", 60, 4, 5000, 640, "shotgun"),
     "UPDATE id=x1 field=weapon value=rifle",
     "UPDATE id=x1 field=bounty value=900",
     "UPDATE id=x2 field=hp value=45",
     engage("x1", "x2", "rifle", 2, "mid"),
     "FILTER status=up sort=score order=desc",
     "LEADERBOARD metric=score limit=2",
     "EXIT"])

add("11_edge_empty", "boundary", "Empty registry queries and absent history.",
    ["FILTER",
     "LEADERBOARD metric=score",
     "ROLLBACK steps=1",
     reg("one", "One", "cowboy", 1, 0, 0, 0),
     "FILTER",
     "EXIT"])

add("12_edge_thresholds", "boundary", "Exact minimum, maximum, and inclusive bounds.",
    [reg("min", "Min", "townsfolk", 1, 0, 0, 0),
     reg("max", "Max", "deputy", 200, 50, 10000, 1000000),
     "FILTER min_hp=1 max_hp=1",
     "FILTER min_hp=200 max_hp=200",
     "FILTER min_hp=2 max_hp=199",
     "UPDATE id=min field=hp value=1",
     "UPDATE id=min field=hp value=201",
     "UPDATE id=min field=ammo value=0",
     "UPDATE id=min field=acc value=10000",
     "UPDATE id=min field=bounty value=1000000",
     engage("min", "max", "revolver", 0, "near"),
     "FILTER min_hp=100 max_hp=200 sort=hp order=desc",
     "LEADERBOARD metric=bounty",
     "EXIT"])

add("13_edge_zero_neg_extremes", "boundary", "Zero values and negative numeric rejection.",
    [reg("zero", "Zero", "townsfolk", 1, 0, 0, 0),
     reg("full", "Full", "deputy", 200, 50, 10000, 1000000),
     "UPDATE id=full field=bounty value=0",
     "UPDATE id=full field=acc value=10000",
     "UPDATE id=full field=hp value=-5",
     reg("bad", "Neg", "cowboy", -1, 0, 0, 0),
     "UPDATE id=zero field=ammo value=-1",
     "FILTER min_hp=0 max_hp=200 sort=score order=desc",
     "LEADERBOARD metric=accuracy",
     "EXIT"])

add("14_edge_single_and_ties", "boundary", "Single-entity queries and one-row limits.",
    [reg("solo", "Solo", "outlaw", 1, 0, 10000, 1000000),
     "FILTER min_hp=1",
     "FILTER sort=name order=desc",
     "FILTER limit=1",
     "LEADERBOARD metric=accuracy limit=1",
     "LEADERBOARD metric=score limit=1",
     "EXIT"])

add("15_cf_early_exits", "control_flow", "Blank/comment lines and immediate EXIT short circuit.",
    ["", "# a comment is ignored", reg("e1", "Early", "cowboy", 50, 2, 5000, 10),
     "FILTER",
     "EXIT",
     reg("late", "Late", "outlaw", 99, 9, 9999, 999),
     "FILTER"])

add("16_cf_loop_continue_break", "control_flow", "Alternating invalid and valid commands, then stop.",
    ["# guard clauses should continue the loop",
     "",
     "BOGUS x=1",
     reg("c1", "Cora", "deputy", 75, 4, 7000, 200),
     "FILTER sort=hp",
     reg("c2", "C2", "outlaw", 65, 3, 6600, 300),
     reg("c2", "C2", "outlaw", 65, 3, 6600, 300),
     "UPDATE id=c1 field=hp value=88",
     engage("c1", "c2", "revolver", 1, "near"),
     "ROLLBACK steps=09",
     "LEADERBOARD metric=hp",
     "EXIT"])

add("17_err_syntax_args", "error_handling", "Syntax, arity, unknown-key, and type failures recover.",
    ["BOGUS x=1",
     "REGISTER id=b1 name=Bad role=cowboy hp=10 ammo=2 acc=500 bounty=0 extra=1",
     "REGISTER id=b2 name=Bad hp=10 ammo=2 acc=500 bounty=0",
     "REGISTER id=b3 name=Bad role=cowboy hp=abc ammo=2 acc=500 bounty=0",
     reg("", "Blank", "cowboy", 10, 2, 500, 0),
     "REGISTER id=b4 name=Bad role=cowboy hp=10 ammo=2 acc=500 bounty=0 extra",
     "REGISTER id=b5 id=b6 name=Bad role=cowboy hp=10 ammo=2 acc=500 bounty=0",
     "UPDATE id=b7 field=hp",
     reg("good", "Good", "cowboy", 10, 2, 500, 0),
     "FILTER sort=bogus",
     "LEADERBOARD metric=bogus",
     "FILTER",
     "EXIT"])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery mutations.",
    [reg("o1", "O1", "outlaw", 100, 2, 10000, 100),
     reg("tiny", "Tiny", "townsfolk", 1, 1, 100, 77),
     reg("o3", "O3", "deputy", 70, 3, 6000, 30),
     "REGISTER id=o4 name=O4 role=marshal hp=50 ammo=2 acc=500 bounty=0",
     "REGISTER id=o5 name=O5 role=cowboy hp=50 ammo=2 acc=500 bounty=0 weapon=slingshot",
     reg("o1", "Dup", "cowboy", 20, 1, 100, 0),
     engage("o1", "ghost", "revolver", 1, "near"),
     engage("o1", "o1", "revolver", 1, "near"),
     engage("o1", "tiny", "revolver", 3, "far"),
     engage("o1", "tiny", "shotgun", 1, "near"),
     "UPDATE id=tiny field=hp value=1",
     "UPDATE id=o1 field=ammo value=6",
     "ROLLBACK steps=99",
     "REMOVE id=ghost",
     "FILTER status=down",
     "LEADERBOARD metric=kills",
     "REMOVE id=o3",
     "EXIT"])


def active_line(active, rng):
    """Choose one active identifier for a generated mutation."""
    return rng.choice(sorted(active))


rng = RNG
scale = [reg(f"c{i:02d}", f"C{i:02d}", rng.choice(
    ["cowboy", "outlaw", "deputy", "townsfolk"]), rng.randint(20, 180),
    rng.randint(4, 20), rng.randint(4000, 10000), rng.randint(0, 900000))
    for i in range(24)]
active = {f"c{i:02d}" for i in range(24)}
next_id = 24
for step in range(600):
    if step % 13 == 0:
        scale.append("FILTER role=deputy min_hp=20 max_hp=180 "
                     "sort=score order=desc limit=8")
    elif step % 17 == 0:
        scale.append("LEADERBOARD metric=bounty limit=10")
    elif step % 23 == 0:
        scale.append(f"ROLLBACK steps={rng.randint(1, 3)}")
    elif step % 29 == 0:
        victim = active_line(active, RNG)
        active.discard(victim)
        scale.append(f"REMOVE id={victim}")
    elif step % 7 == 0:
        first = active_line(active, RNG)
        second = active_line(active, RNG)
        scale.append(engage(first, second, RNG.choice(
            ["revolver", "shotgun", "rifle"]), RNG.randint(1, 3),
            RNG.choice(["near", "mid", "far"])))
    elif step % 11 == 0:
        pick = active_line(active, RNG)
        scale.append(f"UPDATE id={pick} field=ammo "
                     f"value={RNG.randint(0, 20)}")
    else:
        if len(active) < 18:
            ident = f"c{next_id:02d}"
            next_id += 1
            active.add(ident)
            scale.append(reg(ident, f"C{next_id:02d}", RNG.choice(
                ["cowboy", "outlaw", "deputy"]), RNG.randint(20, 180),
                RNG.randint(4, 20), RNG.randint(4000, 10000),
                RNG.randint(0, 900000)))
        else:
            pick = active_line(active, RNG)
            field = RNG.choice(["hp", "acc", "bounty", "weapon"])
            if field == "hp":
                value = str(RNG.randint(20, 200))
            elif field == "acc":
                value = str(RNG.randint(0, 10000))
            elif field == "bounty":
                value = str(RNG.randint(0, 1000000))
            else:
                value = RNG.choice(["revolver", "shotgun", "rifle"])
            scale.append(f"UPDATE id={pick} field={field} value={value}")
scale.append("EXIT")
add("19_stress_scale", "stress", "624-command mixed workload over a growing registry.",
    scale)

churn = [reg(f"d{i}", f"D{i}", "cowboy", 80 + i, 8, 7000, 100 + i * 10)
         for i in range(8)]
active = {f"d{i}" for i in range(8)}
next_id = 8
for cycle in range(70):
    if cycle % 3 == 0:
        ident = f"d{next_id}"
        next_id += 1
        active.add(ident)
        churn.append(reg(ident, f"D{next_id}", RNG.choice(
            ["cowboy", "outlaw", "deputy", "townsfolk"]),
            RNG.randint(30, 150), RNG.randint(2, 12),
            RNG.randint(5000, 10000), RNG.randint(0, 100000)))
    first = active_line(active, RNG)
    second = active_line(active, RNG)
    churn.append(f"UPDATE id={first} field=ammo value={RNG.randint(1, 12)}")
    churn.append(engage(first, second, RNG.choice(
        ["revolver", "shotgun", "rifle"]), RNG.randint(1, 2),
        RNG.choice(["near", "mid", "far"])))
    churn.append("FILTER status=up sort=score order=desc limit=6")
    victim = active_line(active, RNG)
    active.discard(victim)
    churn.append(f"REMOVE id={victim}")
    churn.append("ROLLBACK steps=1")
    active.add(victim)
    churn.append("LEADERBOARD metric=score limit=5")
    churn.append(f"UPDATE id={active_line(active, RNG)} field=hp "
                 f"value={RNG.randint(20, 150)}")
    if cycle % 11 == 0:
        churn.append("ENGAGE id=missing target=none weapon=revolver "
                     "shots=1 distance=near")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress",
    "560 interleaved create/update/remove/rollback/query cycles.", churn)

manifest_path = HERE / "manifest.json"
manifest_path.write_text(json.dumps({
    "schema_version": "2.0",
    "task_id": "p447_wild_west_shootout",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest,
}, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(manifest)} cases")
