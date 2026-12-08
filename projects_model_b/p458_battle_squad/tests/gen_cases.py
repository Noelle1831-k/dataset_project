#!/usr/bin/env python3
"""Generate the deterministic Battle Squad conformance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
ENTRIES = []


def add(case_id, tag, lines, description):
    """Write one input file and reserve its manifest entry."""
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    ENTRIES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def recruit(uid, name, role, power, stamina, cost):
    return (
        f"RECRUIT id={uid} name={name} role={role} power={power} "
        f"stamina={stamina} cost={cost}"
    )


add(
    "01_smoke_basic",
    "smoke",
    [
        recruit("a1", "Alpha", "vanguard", 70, 90, 4),
        recruit("a2", "Bolt", "ranger", 55, 60, 3),
        "ROSTER",
        "STATS",
        "EXIT",
    ],
    "Two recruits followed by roster and aggregate inspection.",
)

add(
    "02_smoke_workflow",
    "smoke",
    [
        recruit("a1", "Alpha", "vanguard", 70, 90, 4),
        recruit("a2", "Bolt", "ranger", 55, 60, 3),
        recruit("a3", "Cura", "medic", 40, 120, 5),
        "UPDATE id=a2 power=80",
        "DRILL wave=2",
        "DRILL wave=5",
        "ROSTER sort=power order=desc",
        "STATS",
        "ROLLBACK steps=1",
        "DRILL wave=2",
        "REMOVE id=a1",
        "ROLLBACK",
        "STATS",
        "EXIT",
    ],
    "End-to-end recruit, update, drill, rollback and removal workflow.",
)

add(
    "03_func_recruit",
    "functional",
    [
        recruit("v1", "Valkyrie", "vanguard", 120, 180, 8),
        recruit("r1", "Raven", "ranger", 150, 90, 7),
        recruit("m1", "Mender", "medic", 70, 160, 6),
        recruit("v1", "Clone", "vanguard", 1, 1, 1),
        "RECRUIT id=x1 name=X role=wizard power=5 stamina=5 cost=2",
        "ROSTER",
        "STATS",
        "EXIT",
    ],
    "All three roles, a duplicate id, and an invalid role.",
)

add(
    "04_func_update",
    "functional",
    [
        recruit("u1", "Uma", "vanguard", 10, 20, 2),
        recruit("u2", "Ulysses", "ranger", 30, 40, 4),
        "UPDATE id=u1 power=999",
        "UPDATE id=u2 stamina=0 cost=99",
        "UPDATE id=u1 power=25 stamina=40 cost=1",
        "UPDATE id=u2 power=0",
        "ROSTER sort=stamina order=desc",
        "STATS",
        "EXIT",
    ],
    "Single-field, multi-field, zero and maximum update branches.",
)

add(
    "05_func_remove",
    "functional",
    [
        recruit("d1", "Dax", "vanguard", 90, 100, 5),
        recruit("d2", "Dune", "ranger", 110, 70, 6),
        recruit("d3", "Dove", "medic", 50, 130, 4),
        "REMOVE id=d2",
        "ROSTER",
        "DRILL wave=1",
        "REMOVE id=d2",
        "REMOVE id=d3",
        "ROLLBACK steps=1",
        "ROSTER",
        "DRILL wave=2",
        "STATS",
        "EXIT",
    ],
    "Removal, repeated missing removal, and rollback restoration.",
)

add(
    "06_func_drill",
    "functional",
    [
        recruit("h1", "Heavy", "vanguard", 300, 400, 9),
        recruit("q1", "Quick", "ranger", 300, 250, 8),
        recruit("s1", "Sage", "medic", 300, 350, 7),
        "DRILL wave=1",
        "DRILL wave=4",
        "DRILL wave=10",
        "DRILL wave=20",
        "ROSTER sort=power order=desc",
        "STATS",
        "EXIT",
    ],
    "Four drill waves exercising win/loss margins and score floors.",
)

add(
    "07_func_rollback",
    "functional",
    [
        recruit("b1", "Bane", "vanguard", 80, 80, 4),
        recruit("b2", "Brisk", "ranger", 80, 80, 4),
        "UPDATE id=b2 power=150",
        "DRILL wave=3",
        "ROLLBACK steps=2",
        "STATS",
        "ROLLBACK steps=1",
        "ROSTER",
        "ROLLBACK steps=16",
        "DRILL wave=1",
        "STATS",
        "EXIT",
    ],
    "Multi-step rollback chains, history trim, and unreachable history.",
)

add(
    "08_func_roster",
    "functional",
    [
        recruit("f1", "Falcon", "ranger", 10, 50, 9),
        recruit("f2", "Frost", "medic", 40, 80, 3),
        recruit("f3", "Flint", "vanguard", 75, 60, 7),
        recruit("f4", "Fury", "ranger", 120, 40, 5),
        recruit("f5", "Fern", "medic", 240, 20, 2),
        recruit("f6", "Forge", "vanguard", 500, 100, 8),
        "ROSTER role=ranger",
        "ROSTER min_power=50 max_power=250 sort=cost",
        "ROSTER active=0",
        "ROSTER role=medic sort=stamina order=desc limit=3",
        "ROSTER min_power=500 max_power=500",
        "STATS",
        "EXIT",
    ],
    "Role, active, range, sort, order and limit filter combinations.",
)

add(
    "09_func_sort_ties",
    "functional",
    [
        recruit("t3", "TieC", "ranger", 50, 50, 5),
        recruit("t1", "TieA", "vanguard", 50, 50, 5),
        recruit("t2", "TieB", "medic", 50, 50, 5),
        "ROSTER sort=power order=desc",
        "ROSTER sort=cost order=desc limit=2",
        "ROSTER sort=id order=desc",
        "ROSTER sort=id order=asc limit=1",
        "EXIT",
    ],
    "Stable id tie-breaking under descending primary sorts.",
)

add(
    "10_func_stats",
    "functional",
    [
        recruit("m1", "Minimum", "medic", 0, 10, 1),
        recruit("m2", "Middle", "vanguard", 50, 50, 2),
        recruit("m3", "High", "ranger", 200, 80, 3),
        recruit("m4", "Extreme", "vanguard", 999, 999, 4),
        "DRILL wave=1",
        "DRILL wave=20",
        "STATS",
        "ROSTER sort=power",
        "EXIT",
    ],
    "Mean, lower median, p90 and outlier rollups over mixed powers.",
)

add(
    "11_edge_empty",
    "boundary",
    [
        "",
        "   ",
        "ROSTER",
        "ROSTER role=medic",
        "STATS",
        "DRILL",
        "ROLLBACK",
        "ROLLBACK steps=16",
        "STATS",
        "EXIT",
    ],
    "Empty registry queries, drill guard, and absent rollback history.",
)

add(
    "12_edge_thresholds",
    "boundary",
    [
        recruit("p0", "Zero", "vanguard", 0, 0, 1),
        recruit("p9", "Max", "ranger", 999, 999, 99),
        "UPDATE id=p0 power=999",
        "ROSTER min_power=999 max_power=999 sort=power",
        "ROSTER limit=1",
        "DRILL wave=1",
        "DRILL wave=20",
        "RECRUIT id=pX name=Over role=medic power=1000 stamina=1 cost=1",
        "DRILL wave=21",
        "ROSTER limit=0",
        "ROSTER min_power=999 max_power=0",
        "EXIT",
    ],
    "Exact 0/999 power and 1/99 cost edges with out-of-range rejects.",
)

add(
    "13_edge_zero_neg_extremes",
    "boundary",
    [
        "RECRUIT id=neg name=Neg role=vanguard power=-1 stamina=5 cost=3",
        "RECRUIT id=ncost name=NoCost role=ranger power=5 stamina=5 cost=0",
        "RECRUIT id=bad! name=Bad role=medic power=5 stamina=5 cost=1",
        recruit("ok", "Zero", "medic", 0, 0, 1),
        "UPDATE id=ok power=-5",
        "UPDATE id=ok stamina=999 cost=99",
        "ROSTER",
        "DRILL wave=20",
        "STATS",
        "EXIT",
    ],
    "Negative integers, zero cost, malformed id, and zero-stat recovery.",
)

add(
    "14_edge_single_and_ties",
    "boundary",
    [
        recruit("solo", "Solo", "vanguard", 10, 10, 1),
        "ROSTER",
        "STATS",
        "ROLLBACK steps=1",
        "STATS",
        "DRILL",
        recruit("t2", "T2", "ranger", 50, 50, 5),
        recruit("t1", "T1", "ranger", 50, 50, 5),
        recruit("t3", "T3", "ranger", 50, 50, 5),
        "ROSTER sort=power order=desc",
        "ROSTER sort=id order=desc limit=2",
        "STATS",
        "EXIT",
    ],
    "One-unit state, full rollback to empty, then equal-key ties.",
)

add(
    "15_cf_early_exits",
    "control_flow",
    [
        "STATS",
        "ROSTER role=vanguard",
        "   ",
        "EXIT",
        recruit("ignored", "Ignored", "medic", 9, 9, 9),
        "STATS",
    ],
    "Blank-line continuation and immediate EXIT short-circuit.",
)

add(
    "16_cf_loop_continue_break",
    "control_flow",
    [
        recruit("c1", "Circuit", "ranger", 20, 20, 2),
        "UPDATE id=c1 power=9",
        "DRILL",
        "ROSTER sort=cost",
        "RECRUIT id=c2 name=C2 role=wizard power=8 stamina=8 cost=8",
        "UPDATE id=c1 stamina=7",
        "ROSTER sort=id",
        "STATS",
        "QUIT",
        "DRILL wave=20",
    ],
    "Continue after a rejection, alternate branches, then QUIT break.",
)

add(
    "17_err_syntax_args",
    "error_handling",
    [
        "BOGUS id=a",
        "RECRUIT id=a name=Alpha role=vanguard power=1 stamina=1",
        "RECRUIT id=b name=Beta role=wizard power=1 stamina=1 cost=1",
        "RECRUIT id=c name=Gamma role=ranger power=-1 stamina=1 cost=1",
        "RECRUIT id=d name=Delta role=medic power=1 stamina=1 cost=0",
        "RECRUIT id=e name=Echo role=medic power=1 stamina=1 cost=1 cost=2",
        "RECRUIT id=f name= role=medic power=1 stamina=1 cost=1",
        "RECRUIT id=g name=Golf role=medic power=1 stamina=1 cost=1 extra=2",
        "UPDATE id=h power=abc",
        "UPDATE power=5",
        "ROSTER sort=bogus",
        "ROSTER order=sideways",
        "STATS extra=1",
        recruit("rec", "Recovered", "medic", 1, 1, 1),
        "ROSTER",
        "EXIT",
    ],
    "Syntax, missing, duplicate, unknown, type and option rejections.",
)

add(
    "18_err_domain_recovery",
    "error_handling",
    [
        recruit("d1", "D1", "vanguard", 30, 30, 3),
        "RECRUIT id=d1 name=Again role=ranger power=9 stamina=9 cost=9",
        "UPDATE id=zz power=9",
        "REMOVE id=zz",
        "ROLLBACK steps=1",
        "DRILL",
        "ROLLBACK steps=9",
        "STATS",
        recruit("d2", "D2", "ranger", 100, 80, 4),
        "UPDATE id=d2 cost=5",
        "DRILL wave=3",
        "ROSTER",
        "STATS",
        "EXIT",
    ],
    "Duplicate, missing, empty and history failures followed by recovery.",
)

scale = []
for i in range(120):
    role = ("vanguard", "ranger", "medic")[i % 3]
    scale.append(recruit(f"u{i:03d}", f"Unit{i}", role, (i * 7) % 1000, (i * 11) % 1000, (i % 99) + 1))
for i in range(120):
    scale.append(f"UPDATE id=u{i:03d} power={(i * 13) % 1000} stamina={(i * 17) % 1000}")
for i in range(100):
    scale.append(f"DRILL wave={(i % 20) + 1}")
for i in range(80):
    scale.append(
        f"ROSTER role={('vanguard', 'ranger', 'medic')[i % 3]} "
        f"min_power={(i * 9) % 500} sort=power order={( 'asc', 'desc')[i % 2]} limit={i % 20 + 1}"
    )
for _ in range(40):
    scale.append("STATS")
for _ in range(40):
    scale.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
for i in range(40):
    scale.append(f"REMOVE id=u{i + 60:03d}")
for i in range(60):
    role = ("vanguard", "ranger", "medic")[i % 3]
    scale.append(recruit(f"u{i + 120:03d}", f"Later{i}", role, i * 5, i * 3, (i % 99) + 1))
scale.append("ROSTER sort=id limit=100")
scale.append("STATS")
scale.append("EXIT")
add("19_stress_scale", "stress", scale, "600-command deterministic scale run.")

churn = [recruit(f"base{i:03d}", f"Base{i}", ("vanguard", "ranger", "medic")[i % 3], i * 4, i * 3, i % 99 + 1) for i in range(40)]
for i in range(120):
    churn.append(f"UPDATE id=base{i % 40:03d} power={RNG.randint(0, 999)}")
    churn.append(f"ROSTER limit={RNG.randint(1, 9)}")
    churn.append(f"DRILL wave={RNG.randint(1, 20)}")
    churn.append("ROLLBACK steps=1")
    churn.append(f"REMOVE id=base{RNG.randint(0, 39):03d}")
    role = ("vanguard", "ranger", "medic")[RNG.randint(0, 2)]
    churn.append(recruit(f"c{i:03d}", f"Churn{i}", role, RNG.randint(0, 999), RNG.randint(0, 999), RNG.randint(1, 99)))
churn.append("STATS")
churn.append("ROSTER sort=power order=desc limit=10")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn, "760-command interleaved mutation and rollback cycles.")

CASES.mkdir(parents=True, exist_ok=True)
manifest = {
    "schema_version": "2.0",
    "task_id": "p458_battle_squad",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8"
)
print(f"generated {len(ENTRIES)} cases")
