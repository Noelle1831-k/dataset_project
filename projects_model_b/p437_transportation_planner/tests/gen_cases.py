"""Deterministic case generator for the transportation planner cohort."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777
rng = random.Random(SEED)


def emit(case_id, tag, lines, description):
    """Write one .in file and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    body = "\n".join(lines)
    if body and not body.endswith("\n"):
        body += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(body, encoding="ascii")
    entries.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


entries = []

# --- smoke -------------------------------------------------------------
emit(
    "01_smoke_basic",
    "smoke",
    [
        "ADD id=metro1 mode=TRAIN dist=18000 dur=32 cost=420",
        "ADD id=bus7 mode=BUS dist=9000 dur=41 cost=180",
        "ADD id=walk1 mode=WALK dist=1200 dur=15 cost=0",
        "FILTER",
        "REPORT",
        "INSPECT id=bus7",
        "EXIT",
    ],
    "Three adds followed by filter, report and inspect.",
)

emit(
    "02_smoke_workflow",
    "smoke",
    [
        "ADD id=car1 mode=CAR dist=15400 dur=26 cost=730",
        "ADD id=bike2 mode=BIKE dist=4200 dur=18 cost=0",
        "UPDATE id=car1 field=cost value=690",
        "REMOVE id=bike2",
        "ROLLBACK n=1",
        "RANK k=2",
        "REPORT",
        "EXIT",
    ],
    "Update, remove and rollback across a two-route workflow.",
)

# --- functional --------------------------------------------------------
emit(
    "03_func_add_dup",
    "functional",
    [
        "ADD id=a1 mode=BUS dist=6400 dur=25 cost=210",
        "ADD id=a1 mode=TRAIN dist=9000 dur=20 cost=500",
        "ADD id=A2 mode=BUS dist=800 dur=9 cost=90",
        "ADD id=2b mode=BUS dist=800 dur=9 cost=90",
        "ADD id=a3 mode=BOAT dist=800 dur=9 cost=90",
        "ADD id=a4 mode=BUS dist=0 dur=9 cost=90",
        "ADD id=a5 mode=BUS dist=1000001 dur=9 cost=90",
        "ADD id=a6 mode=BUS dist=800 dur=100001 cost=90",
        "ADD id=a7 mode=BUS dist=800 dur=9 cost=10000001",
        "ADD id=a8 mode=BUS dist=800 dur=9 cost=10000000",
        "FILTER sort=id",
    ],
    "Duplicate and out-of-range adds interleaved with one legal add.",
)

emit(
    "04_func_update_fields",
    "functional",
    [
        "ADD id=u1 mode=TRAIN dist=5000 dur=50 cost=900",
        "UPDATE id=u1 field=dist value=8000",
        "INSPECT id=u1",
        "UPDATE id=u1 field=dur value=25",
        "UPDATE id=u1 field=cost value=0",
        "INSPECT id=u1",
        "UPDATE id=u1 field=dist value=0",
        "UPDATE id=u1 field=dist value=1000001",
        "UPDATE id=u1 field=speed value=10",
        "UPDATE id=u1 field=dist value=abc",
        "UPDATE id=u1 field=dist",
        "UPDATE id=u2 field=dist value=50",
        "REPORT",
    ],
    "Every metric field updated plus invalid updates on a live route.",
)

emit(
    "05_func_remove_rollback",
    "functional",
    [
        "ADD id=r1 mode=BUS dist=3000 dur=18 cost=120",
        "ADD id=r2 mode=TRAIN dist=7000 dur=22 cost=300",
        "ADD id=r3 mode=CAR dist=9000 dur=16 cost=650",
        "ADD id=r4 mode=WALK dist=1500 dur=20 cost=0",
        "ADD id=r5 mode=BIKE dist=2600 dur=14 cost=40",
        "ADD id=r6 mode=BUS dist=4100 dur=26 cost=150",
        "REMOVE id=r3",
        "REMOVE id=r5",
        "ROLLBACK n=1",
        "INSPECT id=r5",
        "ROLLBACK n=2",
        "FILTER sort=id",
        "REPORT",
    ],
    "Two removes and a two-step rollback chain restoring five routes.",
)

emit(
    "06_func_filter_predicates",
    "functional",
    [
        "ADD id=f1 mode=BUS dist=5400 dur=24 cost=190",
        "ADD id=f2 mode=BUS dist=9100 dur=38 cost=240",
        "ADD id=f3 mode=TRAIN dist=15200 dur=27 cost=520",
        "ADD id=f4 mode=WALK dist=900 dur=12 cost=0",
        "ADD id=f5 mode=CAR dist=6800 dur=15 cost=880",
        "FILTER mode=BUS",
        "FILTER maxcost=200",
        "FILTER mindist=5000",
        "FILTER mode=BUS mindist=6000",
        "FILTER minscore=2000 sort=cost",
        "FILTER mode=TRAIN mindist=20000",
    ],
    "Single and combined filter predicates including an empty match.",
)

emit(
    "07_func_sort_modes",
    "functional",
    [
        "ADD id=s1 mode=CAR dist=12000 dur=19 cost=700",
        "ADD id=s2 mode=BUS dist=12000 dur=34 cost=210",
        "ADD id=s3 mode=WALK dist=1800 dur=24 cost=0",
        "ADD id=s4 mode=BIKE dist=4800 dur=21 cost=0",
        "ADD id=s5 mode=TRAIN dist=22000 dur=29 cost=610",
        "FILTER sort=dist",
        "FILTER sort=dur",
        "FILTER sort=cost",
        "FILTER sort=id",
        "FILTER sort=score k=2",
        "FILTER sort=cost k=3",
    ],
    "All five sort orders plus k truncation.",
)

emit(
    "08_func_rank_modes",
    "functional",
    [
        "ADD id=k1 mode=BUS dist=5200 dur=30 cost=160",
        "ADD id=k2 mode=BUS dist=7600 dur=28 cost=190",
        "ADD id=k3 mode=BUS dist=2300 dur=17 cost=80",
        "ADD id=k4 mode=TRAIN dist=18800 dur=26 cost=500",
        "ADD id=k5 mode=WALK dist=1100 dur=13 cost=0",
        "RANK k=3",
        "RANK mode=BUS k=2",
        "RANK mode=WALK k=10",
        "RANK mode=CAR",
        "RANK k=1",
    ],
    "Leaderboards with mode scoping, k limits and an empty pool.",
)

emit(
    "09_func_report_stats",
    "functional",
    [
        "ADD id=m1 mode=BUS dist=3333 dur=21 cost=145",
        "ADD id=m2 mode=TRAIN dist=8800 dur=24 cost=380",
        "ADD id=m3 mode=WALK dist=2100 dur=27 cost=0",
        "REPORT",
        "ADD id=m4 mode=CAR dist=14500 dur=18 cost=990",
        "REPORT",
        "REMOVE id=m1",
        "REPORT",
        "ADD id=m5 mode=BIKE dist=5050 dur=23 cost=35",
        "REPORT",
    ],
    "Odd, even and three-route report aggregates with median shifts.",
)

emit(
    "10_func_journal_chain",
    "functional",
    [
        "ADD id=j1 mode=BUS dist=4400 dur=20 cost=140",
        "ADD id=j2 mode=TRAIN dist=12000 dur=25 cost=450",
        "ADD id=j3 mode=CAR dist=6300 dur=14 cost=520",
        "UPDATE id=j2 field=cost value=410",
        "REMOVE id=j1",
        "UPDATE id=j3 field=dur value=12",
        "ROLLBACK n=2",
        "INSPECT id=j2",
        "ROLLBACK n=2",
        "REPORT",
        "ROLLBACK n=1",
        "ADD id=j4 mode=WALK dist=700 dur=9 cost=0",
        "FILTER sort=id",
    ],
    "Journal replay across updates, removal and a depleted stack.",
)

# --- boundary ----------------------------------------------------------
emit(
    "11_edge_empty",
    "boundary",
    [
        "",
        "FILTER",
        "RANK",
        "REPORT",
        "ROLLBACK n=1",
        "",
        "INSPECT id=zz",
        "ROLLBACK n=0",
        "FILTER k=1",
        "REPORT",
        "EXIT",
    ],
    "Empty registry queries and empty-stack rollback attempts.",
)

emit(
    "12_edge_thresholds",
    "boundary",
    [
        "ADD id=th1 mode=WALK dist=1000 dur=1 cost=0",
        "ADD id=th2 mode=BUS dist=1000000 dur=1 cost=0",
        "ADD id=th3 mode=CAR dist=1 dur=100000 cost=10000000",
        "ADD id=th4 mode=TRAIN dist=1000000 dur=100000 cost=10000000",
        "ADD id=th5 mode=BIKE dist=1 dur=1 cost=0",
        "FILTER minscore=9990",
        "FILTER minscore=9991",
        "FILTER minscore=10000",
        "FILTER maxcost=10000000 mindist=1",
        "REPORT",
    ],
    "Exact inclusive vs exclusive score and cost thresholds.",
)

emit(
    "13_edge_zero_neg_extremes",
    "boundary",
    [
        "ADD id=z1 mode=BUS dist=2500 dur=12 cost=0",
        "ADD id=z2 mode=TRAIN dist=2500 dur=12 cost=0",
        "FILTER maxcost=0 sort=id",
        "ADD id=z3 mode=BUS dist=-5 dur=12 cost=0",
        "ADD id=z4 mode=BUS dist=2500 dur=0 cost=0",
        "ADD id=z5 mode=BUS dist=2500 dur=12 cost=-1",
        "FILTER k=-1",
        "FILTER minscore=-1",
        "ROLLBACK n=-3",
        "REPORT",
        "ROLLBACK n=1",
        "INSPECT id=z2",
    ],
    "Zero fares, negative integers and zero-duration rejects.",
)

emit(
    "14_edge_single_and_ties",
    "boundary",
    [
        "ADD id=t3 mode=BUS dist=1000 dur=1 cost=0",
        "ADD id=t1 mode=BUS dist=1000 dur=1 cost=0",
        "ADD id=t2 mode=BUS dist=1000 dur=1 cost=1",
        "FILTER",
        "RANK k=5",
        "INSPECT id=t2",
        "REPORT",
        "REMOVE id=t1",
        "FILTER sort=id",
        "INSPECT id=t1",
    ],
    "Identical scores resolved by distance, duration and id tie-breaks.",
)

# --- control flow ------------------------------------------------------
emit(
    "15_cf_early_exits",
    "control_flow",
    [
        "ADD id=e1 mode=BUS dist=2200 dur=14 cost=90",
        "RANK k=1",
        "EXIT",
        "ADD id=e2 mode=CAR dist=5000 dur=10 cost=500",
        "REPORT",
        "GARBAGE",
    ],
    "EXIT stops the loop before trailing commands are read.",
)

emit(
    "16_cf_loop_continue_break",
    "control_flow",
    [
        "",
        "ADD id=c1 mode=BUS dist=1200 dur=11 cost=60",
        "   ",
        "BOGUS id=c1",
        "ADD id=c2 mode=BIKE dist=2400 dur=13 cost=0",
        "FILTER mode=BUS",
        "FILTER mode=BIKE",
        "ADD id=c3 mode=TRAIN dist=3100 dur=12 cost=180",
        "FILTER sort=id k=2",
        "QUIT",
        "FILTER",
    ],
    "Blank and invalid lines skipped while the loop keeps alternating.",
)

# --- error handling ----------------------------------------------------
emit(
    "17_err_syntax_args",
    "error_handling",
    [
        "ADD id=x",
        "add id=x mode=BUS dist=10 dur=10 cost=1",
        "ADD id=x mode=",
        "ADD id=x id=y mode=BUS dist=10 dur=10 cost=1",
        "ADD id=x mode=BUS dist=10 dur=10 cost=1 extra=2",
        "  ADD   id=x  mode=BUS  dist=10  dur=10  cost=1  ",
        "FILTER sort=bogus",
        "FILTER k=0",
        "BOGUS",
        "REPORT x=1",
        "ROLLBACK",
        "INSPECT",
        "EXIT",
    ],
    "Malformed tokens, missing fields, duplicate keys and bad keywords.",
)

emit(
    "18_err_domain_recovery",
    "error_handling",
    [
        "INSPECT id=missing",
        "REMOVE id=missing",
        "UPDATE id=missing field=dist value=10",
        "ADD id=rec1 mode=HYPERLOOP dist=900 dur=9 cost=90",
        "ADD id=rec1 mode=BUS dist=900 dur=9 cost=90",
        "ADD id=rec1 mode=TRAIN dist=1500 dur=11 cost=120",
        "ROLLBACK n=5",
        "FILTER",
        "UPDATE id=rec1 field=dur value=0",
        "UPDATE id=rec1 field=dur value=7",
        "REMOVE id=rec1",
        "FILTER",
        "ROLLBACK n=2",
        "FILTER",
        "REPORT",
        "EXIT",
    ],
    "Domain errors followed by valid recovery commands each time.",
)

# --- stress -----------------------------------------------------------
stress = ["ADD id=boot mode=BUS dist=1200 dur=10 cost=50"]
pool = ["r%02d" % i for i in range(1, 41)]
modes = ["BUS", "TRAIN", "CAR", "WALK", "BIKE"]
live = set()
for step in range(600):
    pick = rng.random()
    rid = rng.choice(pool)
    if pick < 0.45:
        mode = rng.choice(modes)
        dist = rng.randint(1, 40000)
        dur = rng.randint(1, 240)
        cost = rng.randint(0, 2500)
        stress.append("ADD id=%s mode=%s dist=%d dur=%d cost=%d" % (rid, mode, dist, dur, cost))
        live.add(rid)
    elif pick < 0.62:
        field = rng.choice(["dist", "dur", "cost"])
        if field == "dist":
            value = rng.randint(1, 40000)
        elif field == "dur":
            value = rng.randint(1, 240)
        else:
            value = rng.randint(0, 2500)
        stress.append("UPDATE id=%s field=%s value=%d" % (rid, field, value))
    elif pick < 0.72:
        stress.append("REMOVE id=%s" % rid)
        live.discard(rid)
    elif pick < 0.82:
        stress.append("FILTER mode=%s sort=%s k=%d" % (rng.choice(modes), rng.choice(["score", "dist", "dur", "cost", "id"]), rng.randint(1, 8)))
    elif pick < 0.9:
        stress.append("RANK k=%d" % rng.randint(1, 10))
    elif pick < 0.96:
        stress.append("REPORT")
    else:
        stress.append("INSPECT id=%s" % rid)
stress.append("REPORT")
stress.append("FILTER sort=score k=10")
stress.append("EXIT")
emit("19_stress_scale", "stress", stress, "Six hundred seeded commands plus closing report and filter.")

churn = ["ADD id=seed mode=BUS dist=1000 dur=10 cost=40"]
next_id = 0
for cycle in range(40):
    tag = "c%03d" % cycle
    for offset in range(3):
        rid = "%s_%d" % (tag, offset)
        churn.append(
            "ADD id=%s mode=%s dist=%d dur=%d cost=%d"
            % (
                rid,
                modes[(cycle + offset) % 5],
                rng.randint(500, 30000),
                rng.randint(5, 180),
                rng.randint(0, 1500),
            )
        )
    churn.append("UPDATE id=%s_0 field=cost value=%d" % (tag, rng.randint(0, 900)))
    churn.append("UPDATE id=%s_1 field=dur value=%d" % (tag, rng.randint(1, 120)))
    churn.append("REMOVE id=%s_2" % tag)
    churn.append("FILTER mode=%s k=4" % modes[cycle % 5])
    churn.append("ROLLBACK n=1")
    churn.append("RANK k=%d" % rng.randint(1, 6))
    churn.append("REPORT")
churn.append("FILTER sort=id k=12")
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress", churn, "Forty interleaved create/update/remove/rollback/query cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p437_transportation_planner",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": entries,
}

(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="ascii")
print("generated %d cases" % len(entries))
