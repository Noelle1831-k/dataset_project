"""Generate the deterministic MenuExpress semantic-preservation suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
DEFAULT_TIMEOUT = 2000
rng = random.Random(7777)


def case(case_id, tag, description, lines):
    """Register one case definition and return it."""
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    }


def build_scale():
    """Build a 600-command deterministic scale workload."""
    lines = []
    for i in range(40):
        lines.append("REGISTER r=r%03d name=n%03d fee=%d min=%d eta=%d"
                     % (i, i, (i * 7) % 1000, (i * 3) % 800, 5 + (i % 60)))
    for i in range(80):
        lines.append("ADD_DISH r=r%03d d=d%03d name=x%03d price=%d prep=%d"
                     % (i % 40, i, i, 1000 + (i * 37) % 5000, i % 30))
    for i in range(140):
        rid = "r%03d" % (i % 40)
        did = "d%03d" % (i % 40 if i % 4 == 0 else (i % 40) + 40)
        mode = rng.choice(("delivery", "pickup"))
        lines.append("BUILD m=o%03d r=%s dishes=%s mode=%s" % (i, rid, did, mode))
    for i in range(140):
        lines.append("UPDATE m=o%03d status=SCHEDULED slot=%d"
                     % (i, rng.randrange(0, 1441)))
    for i in range(80):
        lines.append("UPDATE m=o%03d status=CONFIRMED" % i)
    for i in range(20, 60):
        target = "CANCELLED"
        lines.append("UPDATE m=o%03d status=%s" % (i, target))
    for i in range(50):
        lines.append("SEARCH sort=%s limit=%d min_total=%d"
                     % (("total", "eta", "id")[i % 3], 1 + i % 10, i * 3))
    for _ in range(10):
        lines.append("REPORT")
    for _ in range(20):
        lines.append("ROLLBACK n=1")
    lines.append("EXIT")
    return lines


def build_churn():
    """Build an interleaved create/update/query/rollback churn workload."""
    lines = []
    for i in range(30):
        lines.append("REGISTER r=c%02d name=c%02d fee=%d min=500 eta=%d"
                     % (i, i, (i * 13) % 900, 8 + i % 30))
    for i in range(60):
        lines.append("ADD_DISH r=c%02d d=q%02d name=q%02d price=%d prep=%d"
                     % (i % 30, i, i, 1200 + i * 7, i % 20))
    for cycle in range(120):
        rid = "c%02d" % (cycle % 30)
        did = "q%02d" % (cycle % 30 if cycle % 2 == 0 else (cycle % 30) + 30)
        lines.append("BUILD m=z%03d r=%s dishes=%s mode=%s"
                     % (cycle, rid, did, ("delivery", "pickup")[cycle % 2]))
        lines.append("UPDATE m=z%03d status=SCHEDULED slot=%d"
                     % (cycle, (cycle * 17) % 1441))
        if cycle % 3 == 0:
            lines.append("UPDATE m=z%03d status=CONFIRMED" % cycle)
        elif cycle % 3 == 1:
            lines.append("UPDATE m=z%03d status=CANCELLED" % cycle)
        lines.append("SEARCH r=%s sort=total limit=3" % rid)
        if cycle % 5 == 0:
            lines.append("ROLLBACK n=2")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def definitions():
    """Return all 20 case definitions in stable order."""
    return [
        case("01_smoke_basic", "smoke", "Register, add dishes, build, and inspect a menu.",
             ["REGISTER r=r1 name=Bella fee=500 min=1000 eta=25",
              "ADD_DISH r=r1 d=d1 name=Burger price=900 prep=12",
              "ADD_DISH r=r1 d=d2 name=Fries price=300 prep=6",
              "BUILD m=m1 r=r1 dishes=d1,d2 mode=delivery",
              "SEARCH", "REPORT", "EXIT"]),
        case("02_smoke_workflow", "smoke", "Schedule, confirm, search, and roll back.",
             ["REGISTER r=alpha name=Alpha fee=300 min=1000 eta=18",
              "ADD_DISH r=alpha d=a1 name=Stew price=1200 prep=15",
              "ADD_DISH r=alpha d=a2 name=Bread price=200 prep=2",
              "BUILD m=a1 r=alpha dishes=a1,a2 mode=delivery",
              "UPDATE m=a1 status=SCHEDULED slot=30",
              "UPDATE m=a1 status=CONFIRMED",
              "REPORT", "SEARCH sort=eta limit=2",
              "ROLLBACK n=2", "SEARCH status=CONFIRMED", "REPORT", "EXIT"]),
        case("03_func_register", "functional", "Restaurant bounds and duplicate handling.",
             ["REGISTER r=a name=One fee=0 min=0 eta=240",
              "REGISTER r=a name=Again fee=1 min=1 eta=1",
              "REGISTER r=b name=Two fee=100000 min=100000 eta=1",
              "REGISTER r=bad! name=X fee=1 min=1 eta=1",
              "REGISTER r=c name=Three fee=1 min=2",
              "REGISTER r=d name=Four fee=1 min=1 eta=0",
              "SEARCH", "REPORT", "EXIT"]),
        case("04_func_add_dish", "functional", "Dish creation, ownership, and conflicts.",
             ["REGISTER r=one name=One fee=100 min=500 eta=20",
              "REGISTER r=two name=Two fee=200 min=500 eta=30",
              "ADD_DISH r=one d=x name=X price=100 prep=0",
              "ADD_DISH r=one d=y name=Y price=100000 prep=120",
              "ADD_DISH r=one d=x name=Dup price=1 prep=1",
              "ADD_DISH r=missing d=z name=Z price=10 prep=1",
              "ADD_DISH r=two d=z name=Z price=0 prep=1",
              "REPORT", "SEARCH", "EXIT"]),
        case("05_func_build_delivery", "functional", "Delivery fee, maximum prep, and ETA.",
             ["REGISTER r=del name=Del fee=700 min=1000 eta=10",
              "ADD_DISH r=del d=p name=P price=500 prep=4",
              "ADD_DISH r=del d=q name=Q price=600 prep=7",
              "BUILD m=del1 r=del dishes=p,q mode=delivery",
              "SEARCH sort=total", "REPORT", "EXIT"]),
        case("06_func_build_pickup", "functional", "Pickup waives the fee and travel time.",
             ["REGISTER r=pick name=Pick fee=900 min=1000 eta=15",
              "ADD_DISH r=pick d=p1 name=P1 price=500 prep=2",
              "ADD_DISH r=pick d=p2 name=P2 price=600 prep=9",
              "BUILD m=p1 r=pick dishes=p1,p2 mode=pickup",
              "BUILD m=p2 r=pick dishes=p1 mode=delivery",
              "BUILD m=p3 r=pick dishes=p2 mode=pickup",
              "SEARCH mode=pickup sort=eta", "REPORT", "EXIT"]),
        case("07_func_update", "functional", "Status transitions and slot policy.",
             ["REGISTER r=u name=Up fee=400 min=100 eta=20",
              "ADD_DISH r=u d=u1 name=A price=600 prep=5",
              "ADD_DISH r=u d=u2 name=B price=400 prep=7",
              "BUILD m=u1 r=u dishes=u1,u2 mode=delivery",
              "UPDATE m=u1 status=SCHEDULED slot=0",
              "UPDATE m=u1 status=SCHEDULED slot=10",
              "UPDATE m=u1 status=CONFIRMED slot=5",
              "UPDATE m=u1 status=CONFIRMED",
              "UPDATE m=u1 status=CANCELLED",
              "UPDATE m=u1 status=SCHEDULED slot=2",
              "BUILD m=u2 r=u dishes=u1 mode=pickup",
              "UPDATE m=u2 status=CONFIRMED",
              "UPDATE m=u2 status=CANCELLED",
              "REPORT", "SEARCH status=CANCELLED sort=id", "EXIT"]),
        case("08_func_search", "functional", "Predicate combinations, sorting, and limit.",
             ["REGISTER r=s1 name=S1 fee=100 min=500 eta=12",
              "REGISTER r=s2 name=S2 fee=500 min=500 eta=28",
              "ADD_DISH r=s1 d=s11 name=A price=600 prep=3",
              "ADD_DISH r=s1 d=s12 name=B price=800 prep=8",
              "ADD_DISH r=s2 d=s21 name=C price=700 prep=1",
              "ADD_DISH r=s2 d=s22 name=D price=900 prep=6",
              "BUILD m=q1 r=s1 dishes=s11 mode=delivery",
              "BUILD m=q2 r=s1 dishes=s12,s11 mode=pickup",
              "BUILD m=q3 r=s2 dishes=s21,s22 mode=delivery",
              "BUILD m=q4 r=s2 dishes=s21 mode=delivery",
              "UPDATE m=q2 status=SCHEDULED slot=10",
              "UPDATE m=q4 status=SCHEDULED slot=20",
              "UPDATE m=q4 status=CONFIRMED",
              "SEARCH mode=delivery sort=total limit=2",
              "SEARCH min_total=800 max_total=1400 sort=eta limit=5",
              "SEARCH r=s1 status=DRAFT sort=id",
              "SEARCH status=CONFIRMED limit=1", "EXIT"]),
        case("09_func_report", "functional", "Confirmed revenue, median, p90, and top tie-break.",
             ["REGISTER r=ra name=Ra fee=100 min=100 eta=20",
              "REGISTER r=rb name=Rb fee=500 min=100 eta=30",
              "ADD_DISH r=ra d=aa name=A price=1000 prep=10",
              "ADD_DISH r=rb d=bb name=B price=1000 prep=5",
              "BUILD m=m1 r=ra dishes=aa mode=delivery",
              "BUILD m=m2 r=ra dishes=aa mode=pickup",
              "BUILD m=m3 r=rb dishes=bb mode=delivery",
              "BUILD m=m4 r=rb dishes=bb mode=delivery",
              "BUILD m=m5 r=ra dishes=aa mode=pickup",
              "UPDATE m=m1 status=SCHEDULED slot=3",
              "UPDATE m=m1 status=CONFIRMED",
              "UPDATE m=m2 status=SCHEDULED slot=4",
              "UPDATE m=m2 status=CONFIRMED",
              "UPDATE m=m3 status=SCHEDULED slot=5",
              "UPDATE m=m3 status=CONFIRMED",
              "UPDATE m=m4 status=CANCELLED",
              "REPORT", "EXIT"]),
        case("10_func_rollback", "functional", "Nested rollback chains, undo updates, and reuse ids.",
             ["REGISTER r=rb name=Rb fee=100 min=100 eta=10",
              "ADD_DISH r=rb d=r1 name=A price=500 prep=3",
              "ADD_DISH r=rb d=r2 name=B price=600 prep=4",
              "BUILD m=rm r=rb dishes=r1,r2 mode=delivery",
              "UPDATE m=rm status=SCHEDULED slot=15",
              "UPDATE m=rm status=CONFIRMED",
              "ROLLBACK n=1", "SEARCH status=SCHEDULED",
              "ROLLBACK n=2", "SEARCH",
              "BUILD m=rm r=rb dishes=r1,r2 mode=pickup",
              "UPDATE m=rm status=SCHEDULED slot=7",
              "UPDATE m=rm status=CONFIRMED",
              "ROLLBACK n=4", "BUILD m=rm2 r=rb dishes=r1 mode=pickup",
              "REPORT", "EXIT"]),
        case("11_edge_empty", "boundary", "Empty registry queries, rollback, and blank lines.",
             ["", "   ", "SEARCH", "REPORT", "ROLLBACK n=1",
              "SEARCH r=none", "REPORT", "", "EXIT"]),
        case("12_edge_thresholds", "boundary", "Exact minimum, slot, and fee boundaries.",
             ["REGISTER r=t name=T fee=100000 min=1000 eta=240",
              "ADD_DISH r=t d=t1 name=One price=1000 prep=120",
              "ADD_DISH r=t d=t2 name=Two price=999 prep=0",
              "BUILD m=t1 r=t dishes=t1 mode=delivery",
              "BUILD m=t2 r=t dishes=t2 mode=delivery",
              "UPDATE m=t1 status=SCHEDULED slot=1440",
              "UPDATE m=t1 status=SCHEDULED slot=1441",
              "UPDATE m=t1 status=CONFIRMED",
              "SEARCH min_total=101000 max_total=101000",
              "SEARCH limit=0", "SEARCH limit=50", "REPORT", "EXIT"]),
        case("13_edge_zero", "boundary", "Zero values, negative signs, and upper extremes.",
             ["REGISTER r=z name=Z fee=0 min=0 eta=1",
              "ADD_DISH r=z d=z1 name=One price=1 prep=0",
              "BUILD m=z1 r=z dishes=z1 mode=pickup",
              "UPDATE m=z1 status=SCHEDULED slot=0",
              "UPDATE m=z1 status=CONFIRMED",
              "REGISTER r=n name=N fee=-1 min=0 eta=1",
              "ADD_DISH r=z d=z2 name=Two price=0 prep=0",
              "ADD_DISH r=z d=z3 name=Three price=100001 prep=0",
              "ADD_DISH r=z d=z4 name=Four price=1 prep=121",
              "SEARCH min_total=0 max_total=1 sort=id",
              "SEARCH min_total=-1", "REPORT", "EXIT"]),
        case("14_edge_ties", "boundary", "Identical totals and ETAs use id tie-breakers.",
             ["REGISTER r=tie name=Tie fee=0 min=0 eta=10",
              "ADD_DISH r=tie d=only name=Only price=1000 prep=5",
              "BUILD m=aa r=tie dishes=only mode=delivery",
              "BUILD m=bb r=tie dishes=only mode=delivery",
              "BUILD m=cc r=tie dishes=only mode=delivery",
              "SEARCH sort=total limit=1",
              "SEARCH sort=eta limit=2",
              "SEARCH sort=id limit=50", "REPORT", "EXIT"]),
        case("15_cf_exit", "control_flow", "QUIT short-circuits later commands.",
             ["REGISTER r=early name=Early fee=0 min=0 eta=5",
              "ADD_DISH r=early d=e name=E price=100 prep=1",
              "BUILD m=e r=early dishes=e mode=pickup",
              "QUIT", "REPORT", "EXIT"]),
        case("16_cf_continue", "control_flow", "Blank lines and errors continue to later commands.",
             ["REGISTER R=Case name=Case fee=10 min=10 eta=10",
              "", "ADD_DISH r=Case d=c name=C price=10 prep=0",
              "BOGUS", "REGISTER r=Case name=Again fee=10 min=10 eta=10",
              "BUILD m=c r=Case dishes=c mode=pickup",
              "UPDATE m=c status=SCHEDULED slot=2",
              "UPDATE m=c status=SCHEDULED slot=3",
              "REPORT", "SEARCH sort=ETA", "exit"]),
        case("17_err_syntax", "error_handling", "Syntax, schema, and argument errors recover.",
             ["BOGUS", "REGISTER r=x r=y name=X fee=1 min=1 eta=1",
              "REGISTER r=x name=X fee=1 min=1 eta=1 junk",
              "REGISTER r=x name=X fee=1 min=1 eta=1 extra=1",
              "REGISTER r=x name=X fee=abc min=1 eta=1",
              "UPDATE m=x status=SCHEDULED",
              "REPORT x=1", "SEARCH limit=0 sort=bad",
              "REGISTER r=ok name=Ok fee=1 min=1 eta=1",
              "REPORT", "EXIT"]),
        case("18_err_domain", "error_handling", "Domain errors followed by valid recovery.",
             ["BUILD m=e1 r=none dishes=d1 mode=delivery",
              "UPDATE m=e1 status=SCHEDULED slot=1",
              "ADD_DISH r=none d=d1 name=D price=10 prep=1",
              "REGISTER r=rec name=Rec fee=50 min=100 eta=10",
              "REGISTER r=rec name=Rec2 fee=1 min=1 eta=1",
              "ADD_DISH r=rec d=d1 name=A price=90 prep=3",
              "ADD_DISH r=rec d=d1 name=Dup price=1 prep=1",
              "BUILD m=e1 r=rec dishes=d1 mode=delivery",
              "BUILD m=e2 r=rec dishes=d1 mode=pickup",
              "ADD_DISH r=rec d=d2 name=B price=100 prep=2",
              "BUILD m=e3 r=rec dishes=d1,d2 mode=pickup",
              "UPDATE m=e3 status=CONFIRMED",
              "UPDATE m=e3 status=SCHEDULED slot=5",
              "UPDATE m=e3 status=SCHEDULED slot=6",
              "UPDATE m=e3 status=CONFIRMED",
              "ROLLBACK n=10", "ROLLBACK n=1", "SEARCH", "REPORT", "EXIT"]),
        case("19_stress_scale", "stress", "Six hundred varied commands at scale.", build_scale()),
        case("20_stress_churn", "stress", "Interleaved build/update/search/rollback churn.", build_churn()),
    ]


def main():
    """Write case inputs and the manifest atomically enough for local runs."""
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p495_menuexpress",
        "default_timeout_ms": DEFAULT_TIMEOUT,
        "float_tol": None,
        "cases": [],
    }
    for item in definitions():
        path = CASES / (item["id"] + ".in")
        path.write_text("\n".join(item["lines"]) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": DEFAULT_TIMEOUT,
            "description": item["description"],
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
