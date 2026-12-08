import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(7777)
records = []


def reg(node_id, ip, zone, kind, risk):
    return "REGISTER id=%s ip=%s zone=%s kind=%s risk=%d" % (node_id, ip, zone, kind, risk)


def add_case(case_id, tag, lines, description):
    records.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n")


add_case("01_smoke_basic", "smoke", [
    "",
    reg("a1", "192.168.1.10", "edge", "EDGE", 300),
    "INSPECT id=a1",
    "REPORT",
    "EXIT",
], "Register one node, inspect it, report, and exit.")

add_case("02_smoke_workflow", "smoke", [
    reg("w1", "10.10.0.5", "dmz", "CORE", 820),
    reg("w2", "10.10.0.6", "dmz", "IOT", 480),
    "UPDATE id=w1 state=ACKED",
    "FILTER zone=dmz sort=risk order=desc",
    "REPORT",
    "QUIT",
], "Short register-update-filter-report workflow.")

add_case("03_func_register_inspect", "functional", [
    reg("f1", "172.16.5.21", "north", "DB", 650),
    reg("f2", "172.16.5.22", "south", "USER", 0),
    "INSPECT id=f1",
    "INSPECT id=f2",
    "FILTER sort=id",
], "Registration fields and canonical inspection.")

add_case("04_func_update_policy", "functional", [
    reg("u1", "10.1.0.9", "ops", "EDGE", 400),
    "UPDATE id=u1 risk=760",
    "UPDATE id=u1 state=SUPPRESSED",
    "UPDATE id=u1 risk=990 state=OPEN",
    "INSPECT id=u1",
    "REPORT",
], "Risk/state updates, threshold alerts, and active metrics.")

add_case("05_func_remove", "functional", [
    reg("r1", "10.2.0.1", "lab", "IOT", 910),
    reg("r2", "10.2.0.2", "lab", "CORE", 530),
    "REMOVE id=r1",
    "REMOVE id=r2",
    "FILTER",
    "REPORT",
], "Removal and empty registry transitions.")

add_case("06_func_filter_sort_ties", "functional", [
    reg("t2", "10.3.0.2", "west", "EDGE", 700),
    reg("t1", "10.3.0.1", "west", "CORE", 700),
    reg("t3", "10.3.0.3", "east", "DB", 400),
    "FILTER sort=risk order=desc",
    "FILTER sort=zone order=asc limit=2",
    "FILTER sort=id order=desc limit=1",
], "Multi-key sort, descending primary keys, and limits.")

add_case("07_func_filter_predicates", "functional", [
    reg("p1", "10.4.0.1", "alpha", "EDGE", 100),
    reg("p2", "10.4.0.2", "alpha", "DB", 500),
    reg("p3", "10.4.0.3", "beta", "DB", 850),
    "UPDATE id=p1 state=ACKED",
    "FILTER zone=alpha",
    "FILTER kind=DB minrisk=500 maxrisk=1000",
    "FILTER state=ACKED order=asc",
    "FILTER minrisk=900",
], "Predicate combinations and range boundaries.")

add_case("08_func_report_stats", "functional", [
    reg("s1", "10.5.0.1", "z", "EDGE", 100),
    reg("s2", "10.5.0.2", "z", "CORE", 300),
    reg("s3", "10.5.0.3", "z", "DB", 500),
    reg("s4", "10.5.0.4", "z", "IOT", 700),
    reg("s5", "10.5.0.5", "z", "USER", 900),
    "REPORT",
    "UPDATE id=s3 state=SUPPRESSED",
    "UPDATE id=s5 risk=899",
    "REPORT",
], "Odd/even median, percentile, and suppression statistics.")

add_case("09_func_rollback_chain", "functional", [
    reg("b1", "10.6.0.1", "z", "EDGE", 200),
    reg("b2", "10.6.0.2", "z", "CORE", 400),
    "UPDATE id=b1 risk=800",
    "UPDATE id=b2 risk=950",
    "REPORT",
    "ROLLBACK rev=2",
    "REPORT",
    "ROLLBACK rev=0",
    "REPORT",
], "Rollback each revision and restore empty state.")

add_case("10_func_cross_state", "functional", [
    reg("c1", "10.7.0.1", "mix", "EDGE", 640),
    reg("c2", "10.7.0.2", "mix", "DB", 780),
    "UPDATE id=c1 state=SUPPRESSED",
    "UPDATE id=c2 state=ACKED",
    "FILTER state=ACKED sort=zone",
    "REPORT",
    "ROLLBACK rev=3",
    "FILTER",
], "Cross-command state and rollback recovery.")

add_case("11_edge_empty", "boundary", [
    "",
    "REPORT",
    "FILTER",
    "INSPECT id=missing",
    "ROLLBACK rev=0",
    "REPORT",
], "Empty registry queries and initial snapshot.")

add_case("12_edge_thresholds", "boundary", [
    reg("e749", "10.8.0.1", "z", "EDGE", 749),
    reg("e750", "10.8.0.2", "z", "EDGE", 750),
    reg("e899", "10.8.0.3", "z", "EDGE", 899),
    reg("e900", "10.8.0.4", "z", "EDGE", 900),
    "UPDATE id=e750 risk=749",
    "UPDATE id=e899 risk=900",
    "UPDATE id=e900 state=SUPPRESSED",
    "REPORT",
], "Exact 749/750 and 899/900 threshold sweeps.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    reg("n0", "10.9.0.1", "z", "USER", 0),
    reg("n1000", "10.9.0.2", "z", "CORE", 1000),
    "FILTER minrisk=1000 maxrisk=1000",
    "FILTER limit=0",
    "UPDATE id=n0 risk=-1",
    "UPDATE id=n1000 risk=1001",
    "RESET",
    "REPORT",
], "Zero/extreme risks and invalid extremes recover.")

add_case("14_edge_single_and_ties", "boundary", [
    reg("d3", "10.11.0.3", "q", "IOT", 500),
    reg("d1", "10.11.0.1", "q", "IOT", 500),
    reg("d2", "10.11.0.2", "q", "IOT", 500),
    "FILTER sort=risk order=desc limit=1",
    "FILTER sort=id order=asc limit=2",
    "REPORT",
], "Single-node limits and equal-key tie breaking.")

add_case("15_cf_early_exits", "control_flow", [
    "",
    "REPORT",
    "EXIT ignored=value",
    reg("never", "10.12.0.1", "z", "EDGE", 999),
    "INSPECT id=never",
], "Early exit leaves later commands unread.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "FILTER sort=id order=asc",
    reg("l1", "10.13.0.1", "z", "EDGE", 100),
    "",
    "FILTER zone=z kind=EDGE minrisk=0",
    "REPORT",
    "FILTER zone=missing",
    "UPDATE id=l1 state=ACKED",
    "FILTER state=ACKED order=desc",
    "QUIT extra=x",
], "Repeated scans, blank-line continue, and terminating quit.")

add_case("17_err_syntax_args", "error_handling", [
    "BOGUS x=1",
    "REGISTER id=n1",
    "REGISTER id=n1 ip=10.0.0.1 zone=z kind=EDGE risk=abc",
    "REGISTER id=n1 ip=10.0.0.1 zone=z kind=EDGE risk=300 extra=x",
    "REGISTER id=n1 ip=10.0.0.1 zone=z kind=EDGE risk=300",
    "UPDATE id=n1",
    "UPDATE id=n1 risk=800",
    "INSPECT id=n1",
], "Syntax/field failures followed by a valid sequence.")

add_case("18_err_domain_recovery", "error_handling", [
    "UPDATE id=ghost risk=500",
    "REMOVE id=ghost",
    "INSPECT id=ghost",
    "REGISTER id=x1 ip=10.20.0.1 zone=z kind=EDGE risk=300",
    "REGISTER id=x1 ip=10.20.0.2 zone=z kind=EDGE risk=300",
    "UPDATE id=x1 state=BROKEN",
    "UPDATE id=x1 risk=700",
    "ROLLBACK rev=999",
    "ROLLBACK rev=1",
    "REPORT",
], "Domain errors, duplicate id, and rollback recovery.")

scale = []
for i in range(1, 41):
    scale.append(reg("s%03d" % i, "10.30.0.%d" % i, "z%d" % (i % 5),
                    ("EDGE", "CORE", "DB", "IOT", "USER")[i % 5], rng.randint(0, 1000)))
for step in range(560):
    kind = rng.randrange(10)
    node_id = "s%03d" % rng.randint(1, 40)
    if kind < 3:
        scale.append("UPDATE id=%s risk=%d" % (node_id, rng.randint(0, 1000)))
    elif kind < 5:
        scale.append("UPDATE id=%s state=%s" % (node_id, ("OPEN", "ACKED", "SUPPRESSED")[rng.randrange(3)]))
    elif kind < 9:
        scale.append("FILTER minrisk=%d maxrisk=%d sort=%s order=%s" %
                     (rng.randint(0, 500), rng.randint(501, 1000),
                      ("id", "risk", "zone")[rng.randrange(3)], ("asc", "desc")[rng.randrange(2)]))
    else:
        scale.append("REPORT")
add_case("19_stress_scale", "stress", scale, "600 deterministic commands over 40 nodes.")

churn = []
active = []
for cycle in range(55):
    node_id = "ch%03d" % cycle
    churn.append(reg(node_id, "10.40.%d.%d" % (cycle // 250, cycle % 250 + 1),
                     "z%d" % (cycle % 4), ("DB", "CORE", "IOT")[cycle % 3], rng.randint(0, 1000)))
    active.append(node_id)
    if active:
        pick = active[rng.randrange(len(active))]
        churn.append("UPDATE id=%s risk=%d state=%s" % (pick, rng.randint(0, 1000),
                                                         ("OPEN", "ACKED")[rng.randrange(2)]))
        if len(active) > 6:
            victim = active.pop(0)
            churn.append("REMOVE id=%s" % victim)
    churn.append("FILTER sort=risk order=desc limit=4")
    if cycle % 7 == 0:
        churn.append("ROLLBACK rev=0")
        active = []
    elif cycle % 5 == 0:
        target = max(0, cycle * 2 - 3)
        churn.append("ROLLBACK rev=%d" % target)
    churn.append("REPORT")
add_case("20_stress_adversarial_churn", "stress", churn,
         "Interleaved create/update/remove/rollback/query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p114_security_monitor",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print("generated %d cases" % len(records))
