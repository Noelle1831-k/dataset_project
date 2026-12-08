#!/usr/bin/env python3
"""Deterministic case generator for the Restaurant Manager cohort."""
import json
import random
from pathlib import Path

RNG = random.Random(7777)
TESTS = Path(__file__).resolve().parent
CASES = TESTS / "cases"
CASES.mkdir(parents=True, exist_ok=True)
ITEMS = []


def add(case_id, tag, description, lines):
    """Write one input file and queue its manifest record."""
    path = CASES / ("%s.in" % case_id)
    path.write_text("\n".join(lines).rstrip() + "\n", encoding="utf-8")
    ITEMS.append({
        "id": case_id, "tag": tag, "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", "INIT, one hire, one dish and one tick",
    ["INIT budget=100 seats=5", "STAFF ADD id=ann skill=40 wage=10",
     "MENU ADD id=soup price=12 cost=4 quality=60", "STEP n=1", "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "Small end-to-end workflow with rollback",
    ["INIT budget=250 seats=8", "STAFF ADD id=cook skill=70 wage=25",
     "MENU ADD id=pie price=20 cost=7 quality=80", "STEP n=2",
     "MENU REMOVE id=pie", "REPORT", "ROLLBACK n=2", "REPORT", "QUIT"])

add("03_func_init_staff", "functional", "Repeated INIT and staff lifecycle",
    ["STAFF ADD id=x skill=10 wage=5", "INIT budget=1000 seats=12",
     "STAFF ADD id=chef skill=65 wage=40", "STAFF ADD id=host skill=30 wage=15",
     "STAFF ADD id=chef skill=99 wage=1", "STAFF REMOVE id=host",
     "STAFF REMOVE id=ghost", "REPORT", "INIT budget=5 seats=1", "EXIT"])
add("04_func_menu", "functional", "Menu add, duplicate, remove and policy errors",
    ["INIT budget=500 seats=6", "MENU ADD id=a price=10 cost=3 quality=70",
     "MENU ADD id=b price=30 cost=11 quality=90", "MENU ADD id=a price=9 cost=2 quality=50",
     "MENU ADD id=c price=8 cost=9 quality=60", "MENU REMOVE id=b",
     "MENU REMOVE id=zz", "REPORT", "EXIT"])
add("05_func_step_econ", "functional", "Many deterministic ticks update economics",
    ["INIT budget=400 seats=10", "STAFF ADD id=s1 skill=50 wage=20",
     "STAFF ADD id=s2 skill=80 wage=35", "MENU ADD id=m1 price=15 cost=5 quality=65",
     "MENU ADD id=m2 price=25 cost=9 quality=85", "STEP n=1", "STEP n=4",
     "STEP n=10", "REPORT", "EXIT"])
add("06_func_remove", "functional", "Removal changes later tick demand and roster",
    ["INIT budget=300 seats=9", "STAFF ADD id=a skill=90 wage=40",
     "STAFF ADD id=b skill=10 wage=10", "MENU ADD id=x price=18 cost=6 quality=75",
     "STEP n=2", "STAFF REMOVE id=b", "STEP n=3", "MENU REMOVE id=x",
     "REPORT", "EXIT"])
add("07_func_rollback", "functional", "Nested rollback truncates and replays journal",
    ["INIT budget=600 seats=7", "STAFF ADD id=r1 skill=30 wage=12",
     "STEP n=2", "MENU ADD id=q price=11 cost=4 quality=55", "STEP n=1",
     "ROLLBACK n=1", "ROLLBACK n=2", "REPORT", "STAFF ADD id=r2 skill=80 wage=30",
     "MENU ADD id=z price=22 cost=8 quality=95", "STEP n=5", "ROLLBACK n=4",
     "REPORT", "EXIT"])
add("08_func_report_summary", "functional", "Summary means and medians after ticks",
    ["INIT budget=900 seats=14", "STAFF ADD id=one skill=45 wage=18",
     "STAFF ADD id=two skill=75 wage=33", "MENU ADD id=lo price=7 cost=2 quality=40",
     "MENU ADD id=mid price=14 cost=5 quality=60",
     "MENU ADD id=hi price=31 cost=10 quality=90", "STEP n=6", "REPORT", "EXIT"])
add("09_func_report_top", "functional", "Top-K ranking for every supported key",
    ["INIT budget=700 seats=5", "STAFF ADD id=s skill=60 wage=20",
     "MENU ADD id=m1 price=10 cost=4 quality=60", "MENU ADD id=m2 price=25 cost=10 quality=90",
     "MENU ADD id=m3 price=18 cost=2 quality=70", "STEP n=3",
     "REPORT TOP n=3 key=profit", "REPORT TOP n=2 key=revenue",
     "REPORT TOP n=9 key=sold", "REPORT TOP n=1 key=quality", "EXIT"])
add("10_func_report_filter", "functional", "Ranged filters on menu and staff",
    ["INIT budget=800 seats=11", "STAFF ADD id=a skill=5 wage=2",
     "STAFF ADD id=b skill=50 wage=10", "STAFF ADD id=c skill=95 wage=40",
     "MENU ADD id=p1 price=5 cost=1 quality=20", "MENU ADD id=p2 price=20 cost=6 quality=55",
     "MENU ADD id=p3 price=40 cost=12 quality=88", "REPORT FILTER kind=menu min=20 max=40",
     "REPORT FILTER kind=staff min=50 max=95",
     "REPORT FILTER kind=menu min=99 max=100", "EXIT"])

add("11_edge_empty", "boundary", "Empty roster/menu guards and empty reports",
    ["INIT budget=0 seats=1", "STEP n=1", "STAFF ADD id=a skill=0 wage=1000",
     "STEP n=1", "MENU ADD id=m price=1 cost=0 quality=0", "STEP n=1",
     "REPORT", "REPORT TOP n=1 key=profit", "REPORT FILTER kind=menu min=1 max=1",
     "STAFF REMOVE id=a", "MENU REMOVE id=m", "REPORT", "EXIT"])
add("12_edge_thresholds", "boundary", "Exact quality, cost, price and seat boundaries",
    ["INIT budget=1 seats=100", "STAFF ADD id=a skill=100 wage=0",
     "MENU ADD id=free price=1 cost=0 quality=100",
     "MENU ADD id=t50 price=10 cost=10 quality=50",
     "MENU ADD id=t75 price=1000 cost=1000 quality=75", "STEP n=1", "REPORT",
     "REPORT FILTER kind=menu min=1 max=1000", "REPORT TOP n=3 key=price", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Zero budget, maximum wages and negative finance",
    ["INIT budget=0 seats=1", "STAFF ADD id=big skill=1 wage=1000",
     "MENU ADD id=penny price=1 cost=0 quality=0", "STEP n=30", "REPORT",
     "STAFF REMOVE id=big", "STEP n=1", "ROLLBACK n=1", "REPORT", "EXIT"])
add("14_edge_single_and_ties", "boundary", "Single records and deterministic id tie-breaks",
    ["INIT budget=50 seats=2", "STAFF ADD id=only skill=0 wage=0",
     "MENU ADD id=z price=9 cost=1 quality=10", "MENU ADD id=a price=9 cost=1 quality=10",
     "MENU ADD id=m price=9 cost=1 quality=10", "STEP n=1",
     "REPORT TOP n=3 key=profit", "REPORT FILTER kind=staff min=0 max=0", "EXIT"])

add("15_cf_early_exits", "control_flow", "EXIT and QUIT stop immediately; blanks ignored",
    ["", "INIT budget=40 seats=3", "", "STAFF ADD id=a skill=20 wage=5",
     "MENU ADD id=m price=8 cost=2 quality=60", "STEP n=1", "REPORT", "EXIT",
     "REPORT", "STEP n=1", "QUIT", "INIT budget=9 seats=9"])
add("16_cf_loop_continue_break", "control_flow", "Repeated loop iterations, blanks and alternating guards",
    ["INIT budget=120 seats=4", "", "STAFF ADD id=a skill=45 wage=9", "",
     "MENU ADD id=m price=13 cost=4 quality=50", "STEP n=1", "STEP n=1",
     "ROLLBACK n=1", "STEP n=2", "REPORT FILTER kind=staff min=0 max=44",
     "REPORT FILTER kind=staff min=45 max=45", "REPORT TOP n=3 key=profit", "EXIT"])

add("17_err_syntax_args", "error_handling", "Malformed tokens, scalars and unknown commands",
    ["STEP n=1", "REPORT", "INIT budget=10", "INIT budget=10 seats=3 extra=4",
     "INIT budget=ten seats=3", "INIT budget=10 seats=3 seats=4",
     "STAFF ADD id=a skill=50", "STAFF ADD id=a skill=-1 wage=2",
     "STAFF ADD id=a skill=50 wage=2 junk", "MENU ADD id=m price=5 cost=2 quality=x",
     "REPORT TOP n=0 key=profit", "REPORT FILTER kind=menu min=9 max=2",
     "UNKNOWN x=1", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
    ["INIT budget=100 seats=4", "STAFF REMOVE id=none", "STAFF ADD id=a skill=101 wage=0",
     "STAFF ADD id=a skill=50 wage=10", "STAFF ADD id=a skill=60 wage=10",
     "MENU ADD id=m price=20 cost=30 quality=50", "MENU ADD id=m price=20 cost=5 quality=50",
     "STEP n=31", "STEP n=0", "STEP n=1", "ROLLBACK n=1", "ROLLBACK n=99",
     "STEP n=2", "REPORT", "EXIT"])

scale = ["INIT budget=5000 seats=20"]
for i in range(6):
    scale.append("STAFF ADD id=s%d skill=%d wage=%d" % (i, RNG.randint(0, 100), RNG.randint(0, 80)))
for i in range(8):
    scale.append("MENU ADD id=m%d price=%d cost=%d quality=%d" % (
        i, RNG.randint(5, 120), RNG.randint(0, 30), RNG.randint(0, 100)))
events = 14
uid = 0
for _ in range(540):
    pick = RNG.randrange(100)
    if pick < 58:
        count = RNG.randint(1, 3)
        scale.append("STEP n=%d" % count)
        events += 1
    elif pick < 72:
        choice = RNG.randrange(3)
        if choice == 0:
            scale.append("REPORT")
        elif choice == 1:
            scale.append("REPORT TOP n=%d key=%s" % (RNG.randint(1, 5), RNG.choice(["profit", "revenue", "sold", "quality", "price"])))
        else:
            scale.append("REPORT FILTER kind=menu min=%d max=%d" % (RNG.randint(0, 20), RNG.randint(80, 1000)))
    elif pick < 88:
        uid += 1
        if RNG.randrange(2):
            scale.append("STAFF ADD id=sx%d skill=%d wage=%d" % (uid, RNG.randint(0, 100), RNG.randint(0, 50)))
        else:
            scale.append("MENU ADD id=mx%d price=%d cost=%d quality=%d" % (
                uid, RNG.randint(5, 80), RNG.randint(0, 20), RNG.randint(0, 100)))
        events += 1
    else:
        count = RNG.randint(1, min(3, events))
        scale.append("ROLLBACK n=%d" % count)
        events -= count
scale.append("REPORT")
scale.append("EXIT")
add("19_stress_scale", "stress", "540 deterministic mixed commands at scale", scale)

churn = ["INIT budget=1200 seats=12", "STAFF ADD id=base skill=60 wage=20",
         "MENU ADD id=steady price=14 cost=5 quality=65"]
for i in range(46):
    churn.extend([
        "STAFF ADD id=z%d skill=%d wage=%d" % (i, RNG.randint(0, 100), RNG.randint(0, 40)),
        "MENU ADD id=w%d price=%d cost=%d quality=%d" % (
            i, RNG.randint(5, 60), RNG.randint(0, 15), RNG.randint(0, 100)),
        "STEP n=%d" % RNG.randint(1, 3),
        "REPORT TOP n=3 key=profit",
        "ROLLBACK n=2",
        "STAFF REMOVE id=z%d" % i,
        "MENU ADD id=w%d price=%d cost=%d quality=%d" % (
            i, RNG.randint(5, 60), RNG.randint(0, 15), RNG.randint(0, 100)),
        "STEP n=%d" % RNG.randint(1, 2),
        "REPORT FILTER kind=staff min=0 max=100",
        "ROLLBACK n=2",
    ])
churn.extend(["REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress", "Interleaved create, step, report, rollback and remove churn", churn)

manifest = {"schema_version": "2.0", "task_id": "p338_restaurant_manager",
            "default_timeout_ms": 2000, "float_tol": None, "cases": ITEMS}
(TESTS / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(ITEMS))
