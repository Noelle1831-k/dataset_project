"""Generate the deterministic Model-B protocol case suite (seed 7777)."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = []
RNG = random.Random(7777)


def add(cid, tag, lines, description, timeout=2000):
    """Write one input file and register its manifest entry."""
    path = CASES / f"{cid}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": cid, "tag": tag, "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
        "timeout_ms": timeout, "description": description,
    })


def block(text):
    """Turn a triple-quoted fixture into command lines."""
    return [line for line in text.strip().splitlines() if line.strip()]


for stale in CASES.glob("*.out"):
    stale.unlink()

add("01_smoke_basic", "smoke", block("""
INIT terrain=plains supplies=300 morale=50
REGISTER id=a1 type=infantry strength=100 sector=2 stance=assault
REGISTER id=b2 type=cavalry strength=80 sector=5 stance=flank
FILTER sort=name
REPORT
EXIT
"""), "Basic initialization, roster creation, filter and report.")

add("02_smoke_workflow", "smoke", block("""
INIT terrain=forest supplies=220 morale=70
REGISTER id=alpha type=infantry strength=120 sector=1 stance=defend
REGISTER id=bravo type=cavalry strength=90 sector=1 stance=assault
UPDATE id=alpha strength=140 sector=2
FILTER type=infantry
ENGAGE sector=1 enemy=12
ROLLBACK steps=2
FILTER
REPORT
QUIT
"""), "Representative multi-command workflow with rollback.")

add("03_func_roster_lifecycle", "functional", block("""
INIT terrain=plains supplies=400 morale=55
REGISTER id=s1 type=infantry strength=100 sector=2 stance=assault
REGISTER id=s2 type=cavalry strength=80 sector=3 stance=flank
REGISTER id=s3 type=artillery strength=120 sector=2 stance=defend
UPDATE id=s2 strength=150 sector=4
FILTER type=cavalry
UPDATE id=s3 stance=assault
ROLLBACK steps=2
FILTER sort=name
REGISTER id=s2 type=infantry strength=5 sector=1 stance=defend
UPDATE id=s2 sector=6
FILTER sector=4
REPORT
EXIT
"""), "Registration, projection, duplicate and two-step rollback chain.")

add("04_func_filter_sort", "functional", block("""
INIT terrain=forest supplies=250 morale=65
REGISTER id=f1 type=infantry strength=60 sector=1 stance=defend
REGISTER id=f2 type=cavalry strength=90 sector=2 stance=assault
REGISTER id=f3 type=artillery strength=120 sector=2 stance=flank
REGISTER id=f4 type=infantry strength=30 sector=3 stance=flank
FILTER stance=assault
FILTER type=infantry sort=name
FILTER sector=2 sort=strength
FILTER min_strength=60 max_strength=120 sort=score top=2
FILTER min_strength=200
FILTER sort=name top=3
REPORT
"""), "Every predicate, all sort modes and empty filtering.")

add("05_func_update_projection", "functional", block("""
INIT terrain=hills supplies=150 morale=70
REGISTER id=u1 type=infantry strength=40 sector=1 stance=defend
UPDATE id=u1 strength=55
UPDATE id=u1 sector=5
UPDATE id=u1 stance=flank
FILTER sector=5
ROLLBACK steps=3
FILTER
UPDATE id=u1 strength=70 stance=assault
FILTER sort=score
EXIT
"""), "Single-field projection updates and rollback of a change chain.")

add("06_func_engagement_victory", "functional", block("""
INIT terrain=hills supplies=300 morale=80
REGISTER id=v1 type=infantry strength=120 sector=1 stance=assault
REGISTER id=v2 type=cavalry strength=90 sector=1 stance=flank
REGISTER id=v3 type=artillery strength=60 sector=2 stance=defend
ENGAGE sector=1 enemy=20
REPORT
FILTER sector=1 sort=score
ROLLBACK steps=1
REPORT
"""), "Sector victory with terrain and stance modifiers, then undo battle.")

add("07_func_engagement_defeat_draw", "functional", block("""
INIT terrain=plains supplies=20 morale=0
REGISTER id=d1 type=infantry strength=9 sector=4 stance=defend
ENGAGE sector=4 enemy=1
REPORT
ENGAGE sector=4 enemy=1
REPORT
UPDATE id=d1 strength=100
ENGAGE sector=4 enemy=5
REPORT
EXIT
"""), "Exact draw, subsequent defeat and recovery victory.")

add("08_func_rollback_chain", "functional", block("""
INIT terrain=forest supplies=250 morale=50
REGISTER id=r1 type=infantry strength=100 sector=1 stance=assault
REGISTER id=r2 type=cavalry strength=80 sector=1 stance=defend
ENGAGE sector=1 enemy=30
UPDATE id=r1 strength=130
FILTER
ROLLBACK steps=2
FILTER
ROLLBACK steps=1
REPORT
ROLLBACK steps=1
REGISTER id=r3 type=artillery strength=50 sector=2 stance=flank
REPORT
ROLLBACK steps=1
REPORT
EXIT
"""), "Nested undo snapshots, empty rollback and fresh mutation after rollback.")

add("09_func_report_stats", "functional", block("""
INIT terrain=desert supplies=700 morale=30
REGISTER id=m1 type=infantry strength=10 sector=1 stance=defend
REGISTER id=m2 type=cavalry strength=20 sector=1 stance=defend
REGISTER id=m3 type=artillery strength=30 sector=2 stance=assault
REGISTER id=m4 type=infantry strength=40 sector=3 stance=flank
REPORT
ENGAGE sector=1 enemy=1
REPORT
FILTER sort=score top=2
UPDATE id=m1 strength=100
REPORT
EXIT
"""), "Mean, even median, score rollups and top row after engagement.")

add("10_func_cross_state", "functional", block("""
INIT terrain=forest supplies=180 morale=60
REGISTER id=n1 type=infantry strength=70 sector=2 stance=assault
REGISTER id=n2 type=cavalry strength=110 sector=5 stance=flank
REGISTER id=n3 type=artillery strength=90 sector=2 stance=defend
FILTER sector=2 sort=strength top=1
ENGAGE sector=2 enemy=8
UPDATE id=n2 sector=2 stance=assault
FILTER sector=2 sort=score
ROLLBACK steps=2
FILTER sector=5
INIT terrain=desert supplies=90 morale=90
REPORT
REGISTER id=z1 type=infantry strength=5 sector=9 stance=defend
ENGAGE sector=9 enemy=1000
FILTER sector=9 sort=name
EXIT
"""), "Cross-sector state, journal clearing and re-initialization.")

add("11_edge_empty", "boundary", block("""
INIT terrain=desert supplies=0 morale=0
REPORT
FILTER
FILTER top=5
ENGAGE sector=1 enemy=1
ROLLBACK steps=1
FILTER min_strength=0 sort=strength
EXIT
"""), "Empty roster aggregates and empty-sector engagement errors.")

add("12_edge_thresholds", "boundary", block("""
INIT terrain=hills supplies=0 morale=100
REGISTER id=lo type=infantry strength=1 sector=9 stance=assault
REGISTER id=hi type=artillery strength=1000 sector=9 stance=flank
FILTER min_strength=1 max_strength=1
FILTER min_strength=1000 max_strength=1000
UPDATE id=lo strength=1000
FILTER sector=9 sort=strength
ENGAGE sector=9 enemy=1000
ROLLBACK steps=1
REPORT
"""), "Inclusive strength thresholds, sector 9, zero supplies and morale 100.")

add("13_edge_zero_neg_extremes", "boundary", block("""
INIT terrain=desert supplies=1000 morale=0
REGISTER id=z0 type=artillery strength=1 sector=1 stance=defend
ENGAGE sector=1 enemy=1
REPORT
UPDATE id=z0 strength=1000
FILTER min_strength=0 max_strength=0
FILTER min_strength=0 max_strength=1000 sort=score
ROLLBACK steps=1
FILTER min_strength=-1
REGISTER id=bad type=infantry strength=-5 sector=1 stance=defend
FILTER top=-1
REPORT
EXIT
"""), "Routed zero-strength squad plus negative numeric rejection.")

add("14_edge_single_and_ties", "boundary", block("""
INIT terrain=hills supplies=100 morale=10
REGISTER id=t1 type=cavalry strength=50 sector=2 stance=defend
REGISTER id=t2 type=infantry strength=50 sector=2 stance=defend
REGISTER id=t3 type=artillery strength=50 sector=2 stance=flank
FILTER sort=score top=2
FILTER sort=strength top=2
FILTER sort=name top=2
FILTER sector=2 min_strength=50 max_strength=50
REPORT
EXIT
"""), "Three-way score and strength ties resolved by identifier.")

add("15_cf_early_exits", "control_flow", block("""
FILTER
REGISTER id=x type=infantry strength=10 sector=1 stance=defend
INIT terrain=plains supplies=100 morale=50
EXIT extra=1
NOPE
FILTER
ROLLBACK steps=1
UPDATE id=ghost strength=2
REPORT
EXIT
REPORT
"""), "Pre-init guards, rejected EXIT arguments, unknown verb and terminal stop.")

add("16_cf_loop_continue_break", "control_flow", block("""
INIT terrain=plains supplies=90 morale=30
REGISTER id=q1 type=infantry strength=25 sector=7 stance=defend
REGISTER id=q2 type=cavalry strength=25 sector=8 stance=assault
FILTER min_strength=50 max_strength=10
FILTER type=infantry top=1
UPDATE id=q1 strength=50
FILTER min_strength=50
ENGAGE sector=7 enemy=10
FILTER sector=7 sort=score
UPDATE id=q2 sector=7 stance=flank
FILTER sector=7 sort=strength
ROLLBACK steps=1
FILTER sector=7
ROLLBACK steps=99
REPORT
EXIT
"""), "Short-circuit filter guards, alternating branches and bounded rollback.")

add("17_err_syntax_args", "error_handling", block("""
INIT terrain=plains
INIT terrain=lava supplies=10 morale=10
INIT terrain=plains supplies=100 morale=40
REGISTER id=c1 type=infantry strength
REGISTER id=c1 type=infantry strength=10 sector=1 stance=defend
REGISTER id=c1 type=infantry strength=20 sector=2 stance=flank
WALK
UPDATE id=c1
UPDATE id=c1 strength=11 sector=2 stance=defend extra=1
FILTER sort=height
FILTER top=0
ENGAGE sector=1 enemy=-1
ROLLBACK steps=0
UPDATE id=c1 strength=30 stance=assault
FILTER sort=score
ROLLBACK steps=1
REPORT
EXIT
"""), "Syntax, duplicate, unknown command, extra key and numeric errors with recovery.")

add("18_err_domain_recovery", "error_handling", block("""
INIT terrain=forest supplies=60 morale=40
REGISTER id=u1 type=infantry strength=20 sector=1 stance=defend
REGISTER id=u1 type=cavalry strength=20 sector=1 stance=assault
REGISTER id=U2 type=infantry strength=20 sector=1 stance=defend
REGISTER id=u2 type=artillery strength=20 sector=2 stance=defend
UPDATE id=ghost strength=99
UPDATE id=u1
FILTER min_strength=90 max_strength=20
ENGAGE sector=7 enemy=100
ENGAGE sector=1 enemy=100
ENGAGE sector=1 enemy=1000
ROLLBACK steps=99
ROLLBACK steps=1
REPORT
EXIT
"""), "Duplicate, identifier, not-found, empty sector, supply and rollback recovery.")

stress_ids = []
stress = ["INIT terrain=plains supplies=1000 morale=70"]
for i in range(40):
    sid = f"s{i:02d}"
    stress_ids.append(sid)
    unit = ("infantry", "cavalry", "artillery")[i % 3]
    stance = ("assault", "defend", "flank")[(i * 2) % 3]
    stress.append(f"REGISTER id={sid} type={unit} strength={(i * 13 + 7) % 200 + 1} sector={i % 9 + 1} stance={stance}")
for step in range(520):
    sid = stress_ids[RNG.randrange(len(stress_ids))]
    if step % 11 == 0:
        stress.append(f"UPDATE id={sid} strength={RNG.randint(1, 300)} sector={RNG.randint(1, 9)} stance={RNG.choice(('assault', 'defend', 'flank'))}")
    elif step % 5 == 0:
        stress.append(f"ENGAGE sector={RNG.randint(1, 9)} enemy={RNG.randint(1, 120)}")
    elif step % 7 == 0:
        stress.append(f"FILTER sector={RNG.randint(1, 9)} sort={RNG.choice(('name', 'strength', 'score'))} top={RNG.randint(1, 10)}")
    elif step % 13 == 0:
        stress.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
    elif step % 17 == 0:
        stress.append("REPORT")
    else:
        stress.append(f"UPDATE id={sid} strength={RNG.randint(1, 300)}")
stress.append("REPORT")
stress.append("EXIT")
add("19_stress_scale", "stress", stress, "Forty squads and 520 interleaved operations at scale.", 3000)

churn = ["INIT terrain=forest supplies=1000 morale=60"]
churn_ids = [f"c{i:02d}" for i in range(12)]
for i, sid in enumerate(churn_ids):
    churn.append(f"REGISTER id={sid} type={('infantry','cavalry','artillery')[i % 3]} strength={20 + i * 7} sector={i % 4 + 1} stance={('defend','assault','flank')[i % 3]}")
for step in range(160):
    sid = churn_ids[RNG.randrange(len(churn_ids))]
    churn.append(f"UPDATE id={sid} strength={RNG.randint(1, 250)} sector={RNG.randint(1, 9)} stance={RNG.choice(('assault', 'defend', 'flank'))}")
    churn.append(f"ENGAGE sector={RNG.randint(1, 9)} enemy={RNG.randint(1, 80)}")
    if step % 5 == 0:
        churn.append(f"FILTER sector={RNG.randint(1, 9)} sort=score top={RNG.randint(1, 5)}")
    churn.append("ROLLBACK steps=2")
    if step % 10 == 0:
        churn.append("REPORT")
churn.append("REPORT")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn, "Repeated create/update/engage/rollback churn with reports.", 3000)

manifest = {"schema_version": "2.0", "task_id": "p063_battlefield_commander",
            "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(MANIFEST)} cases")
