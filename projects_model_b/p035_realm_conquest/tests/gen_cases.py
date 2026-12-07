#!/usr/bin/env python3
"""Generate deterministic Realm Conquest cases and manifest entries."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    with open(os.path.join(CASE_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


def basic_lines():
    return [
        "INIT realm=north gold=120 food=90 troops=40 terrain=plain",
        "RECRUIT realm=north army=a1 troops=30 terrain=forest",
        "INIT realm=south gold=70 food=50 troops=25 terrain=hills",
        "FILTER",
        "REPORT",
        "",
        "REPORT top=8",
        "EXIT",
    ]


def workflow_lines():
    return [
        "INIT realm=red gold=500 food=400 troops=80 terrain=plain",
        "RECRUIT realm=red army=r1 troops=100 terrain=forest",
        "INIT realm=blue gold=200 food=150 troops=50 terrain=marsh",
        "MARCH army=r1 target=blue",
        "FILTER sort=troops",
        "REPORT top=2",
        "ROLLBACK step=2",
        "REPORT",
        "QUIT",
    ]


def functional_init_lines():
    return [
        "INIT realm=a0 gold=0 food=0 troops=0 terrain=plain",
        "INIT realm=b_1 gold=1000000 food=1000000 troops=1000000 terrain=forest",
        "INIT realm=9x gold=1 food=2 troops=3 terrain=hills",
        "INIT realm=a0 gold=5 food=5 troops=5 terrain=plain",
        "INIT realm=bad gold=-1 food=0 troops=0 terrain=plain",
        "INIT realm=east gold=10 food=10 troops=10 terrain=marsh",
        "REPORT",
    ]


def functional_march_win_lines():
    return [
        "INIT realm=attacker gold=1000 food=800 troops=20 terrain=plain",
        "INIT realm=target gold=400 food=240 troops=30 terrain=forest",
        "RECRUIT realm=attacker army=sword troops=300 terrain=plain",
        "MARCH army=sword target=target",
        "MARCH army=sword target=target",
        "REPORT top=8",
        "FILTER army=sword",
        "EXIT",
    ]


def functional_march_loss_lines():
    return [
        "INIT realm=ra gold=500 food=500 troops=1000 terrain=hills",
        "INIT realm=rb gold=50 food=50 troops=1000 terrain=marsh",
        "RECRUIT realm=ra army=a troops=20 terrain=plain",
        "RECRUIT realm=ra army=b troops=300 terrain=marsh",
        "MARCH army=a target=rb",
        "MARCH army=b target=rb",
        "MARCH army=b target=rb",
        "FILTER sort=id",
        "REPORT top=2",
    ]


def functional_rollback_lines():
    return [
        "INIT realm=x gold=300 food=300 troops=10 terrain=plain",
        "RECRUIT realm=x army=x1 troops=50 terrain=hills",
        "INIT realm=y gold=20 food=20 troops=90 terrain=forest",
        "RECRUIT realm=x army=x2 troops=80 terrain=marsh",
        "ROLLBACK step=2",
        "FILTER",
        "ROLLBACK step=4",
        "REPORT",
        "ROLLBACK step=1",
        "FILTER",
        "ROLLBACK step=0",
        "REPORT",
        "QUIT",
    ]


def functional_filter_lines():
    return [
        "INIT realm=one gold=900 food=900 troops=100 terrain=plain",
        "RECRUIT realm=one army=a1 troops=10 terrain=plain",
        "RECRUIT realm=one army=a2 troops=200 terrain=forest",
        "INIT realm=two gold=900 food=900 troops=100 terrain=hills",
        "RECRUIT realm=two army=b1 troops=150 terrain=forest",
        "RECRUIT realm=two army=b2 troops=5 terrain=marsh",
        "FILTER realm=one",
        "FILTER terrain=forest min_troops=100",
        "FILTER status=home sort=realm limit=2",
        "FILTER army=b2",
    ]


def functional_sort_lines():
    return [
        "INIT realm=z gold=500 food=500 troops=100 terrain=plain",
        "RECRUIT realm=z army=d troops=30 terrain=plain",
        "RECRUIT realm=z army=a troops=30 terrain=marsh",
        "RECRUIT realm=z army=c troops=50 terrain=hills",
        "RECRUIT realm=z army=b troops=90 terrain=plain",
        "FILTER sort=id",
        "FILTER sort=troops",
        "FILTER sort=terrain limit=3",
        "FILTER sort=realm limit=2",
    ]


def functional_report_lines():
    return [
        "INIT realm=aa gold=1000 food=1000 troops=100 terrain=plain",
        "RECRUIT realm=aa army=aa1 troops=100 terrain=plain",
        "INIT realm=bb gold=1000 food=1000 troops=10 terrain=forest",
        "INIT realm=cc gold=900 food=900 troops=0 terrain=hills",
        "RECRUIT realm=bb army=bb1 troops=500 terrain=hills",
        "MARCH army=bb1 target=cc",
        "REPORT top=1",
        "REPORT top=3",
    ]


def functional_cross_lines():
    return [
        "INIT realm=alpha gold=800 food=700 troops=50 terrain=plain",
        "RECRUIT realm=alpha army=a1 troops=100 terrain=forest",
        "INIT realm=beta gold=600 food=500 troops=10 terrain=hills",
        "RECRUIT realm=beta army=b1 troops=50 terrain=marsh",
        "MARCH army=a1 target=beta",
        "MARCH army=b1 target=alpha",
        "RECRUIT realm=alpha army=a2 troops=20 terrain=hills",
        "FILTER sort=troops limit=100",
        "REPORT",
        "ROLLBACK step=4",
        "FILTER sort=id",
        "REPORT top=8",
    ]


def edge_empty_lines():
    return ["", "FILTER", "REPORT", "ROLLBACK step=0", "FILTER limit=1", "REPORT top=1", "EXIT"]


def edge_threshold_lines():
    return [
        "INIT realm=t1 gold=0 food=0 troops=0 terrain=plain",
        "INIT realm=t2 gold=1 food=1 troops=1 terrain=forest",
        "INIT realm=t3 gold=9 food=19 troops=9 terrain=hills",
        "INIT realm=t4 gold=10 food=20 troops=10 terrain=marsh",
        "RECRUIT realm=t2 army=e1 troops=1 terrain=plain",
        "RECRUIT realm=t2 army=e2 troops=19999 terrain=plain",
        "RECRUIT realm=t3 army=e3 troops=20000 terrain=plain",
        "RECRUIT realm=t3 army=e4 troops=20001 terrain=plain",
        "FILTER min_troops=1 limit=1",
        "FILTER min_troops=20000",
        "FILTER sort=troops limit=100",
        "REPORT top=8",
    ]


def edge_extremes_lines():
    return [
        "INIT realm=zero gold=0 food=0 troops=0 terrain=plain",
        "INIT realm=big gold=1000000 food=1000000 troops=1000000 terrain=hills",
        "RECRUIT realm=big army=max troops=20000 terrain=marsh",
        "RECRUIT realm=zero army=min troops=1 terrain=plain",
        "FILTER limit=100 sort=troops",
        "REPORT top=8",
        "ROLLBACK step=2",
        "REPORT",
        "ROLLBACK step=999999",
    ]


def edge_ties_lines():
    return [
        "INIT realm=same gold=50 food=50 troops=50 terrain=plain",
        "RECRUIT realm=same army=aa troops=10 terrain=forest",
        "RECRUIT realm=same army=ab troops=10 terrain=forest",
        "RECRUIT realm=same army=ba troops=10 terrain=hills",
        "INIT realm=same2 gold=50 food=50 troops=50 terrain=marsh",
        "RECRUIT realm=same2 army=ac troops=10 terrain=forest",
        "FILTER sort=troops",
        "FILTER sort=terrain limit=2",
        "REPORT",
    ]


def control_exit_lines():
    return [
        "FILTER bad=x",
        "REPORT top=0",
        "EXIT trailing=1",
        "REPORT",
        "MARCH army=none target=none",
        "QUIT",
        "REPORT",
    ]


def control_loop_lines():
    return [
        "INIT realm=loop gold=100 food=100 troops=100 terrain=plain",
        "RECRUIT realm=loop army=l1 troops=5 terrain=plain",
        "RECRUIT realm=loop army=l2 troops=25 terrain=forest",
        "RECRUIT realm=loop army=l3 troops=125 terrain=hills",
        "FILTER min_troops=5 sort=id",
        "FILTER min_troops=25 sort=id",
        "FILTER min_troops=125 sort=id",
        "FILTER min_troops=126",
        "REPORT top=2",
        "ROLLBACK step=1",
        "FILTER",
    ]


def error_syntax_lines():
    return [
        "BOGUS",
        "INIT",
        "INIT realm=x gold=1",
        "INIT realm=x gold=a food=1 troops=1 terrain=plain",
        "INIT realm=x gold=1 food=1 troops=1 terrain=plains",
        "RECRUIT realm=x army=a troops=0 terrain=plain",
        "FILTER limit=0",
        "REPORT top=9",
        "EXIT junk",
        "FILTER sort=nope",
        "ROLLBACK step=x",
        "QUIT",
    ]


def error_domain_lines():
    return [
        "INIT realm=a gold=1 food=1 troops=1 terrain=plain",
        "INIT realm=a gold=2 food=2 troops=2 terrain=forest",
        "RECRUIT realm=missing army=q1 troops=1 terrain=plain",
        "RECRUIT realm=a army=q1 troops=100 terrain=plain",
        "INIT realm=b gold=20 food=20 troops=20 terrain=marsh",
        "RECRUIT realm=b army=q1 troops=10 terrain=marsh",
        "MARCH army=missing target=b",
        "MARCH army=q1 target=a",
        "MARCH army=q1 target=b",
        "RECRUIT realm=b army=q2 troops=5 terrain=plain",
        "RECRUIT realm=ghost army=q3 troops=5 terrain=plain",
        "FILTER",
        "REPORT",
    ]


def stress_scale_lines():
    lines = []
    for i in range(8):
        lines.append("INIT realm=r%d gold=1000000 food=1000000 troops=5000 terrain=%s" %
                     (i, ["plain", "forest", "hills", "marsh"][i % 4]))
    for i in range(8):
        for j in range(8):
            lines.append("RECRUIT realm=r%d army=a%d_%d troops=%d terrain=%s" %
                         (i, i, j, 100 + RNG.randrange(1901),
                          ["plain", "forest", "hills", "marsh"][(i + j) % 4]))
    for k in range(220):
        lines.append("FILTER sort=%s limit=%d" %
                     (["id", "troops", "terrain", "realm"][k % 4], (k % 11) + 1))
    for k in range(120):
        lines.append("REPORT top=%d" % ((k % 8) + 1))
    for k in range(80):
        lines.append("MARCH army=a%d_%d target=r%d" % (k % 8, k % 8, (k + 3) % 8))
    lines.extend(["REPORT top=8", "FILTER limit=100 sort=troops", "EXIT"])
    return lines


def stress_churn_lines():
    lines = []
    for i in range(4):
        lines.append("INIT realm=c%d gold=1000000 food=1000000 troops=5000 terrain=plain" % i)
    for i in range(4):
        for j in range(5):
            lines.append("RECRUIT realm=c%d army=k%d_%d troops=%d terrain=%s" %
                         (i, i, j, 50 + RNG.randrange(500), ["plain", "forest", "hills", "marsh"][j % 4]))
    step = 24
    for k in range(560):
        mode = k % 10
        if mode < 3:
            army = "k%d_%d" % (k % 4, k % 5)
            target = "c%d" % ((k + 1) % 4)
            lines.append("MARCH army=%s target=%s" % (army, target))
            step += 1
        elif mode < 5:
            lines.append("FILTER sort=%s limit=%d" % (["id", "troops", "terrain", "realm"][k % 4], (k % 9) + 1))
        elif mode < 7:
            lines.append("REPORT top=%d" % ((k % 8) + 1))
        elif mode == 7:
            lines.append("ROLLBACK step=%d" % (step - 2 if step > 2 else 0))
            step = max(0, step - 2)
        elif mode == 8:
            lines.append("FILTER realm=c%d status=home min_troops=%d" % (k % 4, k % 300))
        else:
            lines.append("ROLLBACK step=0")
            step = 0
    lines.extend(["REPORT", "FILTER limit=100", "QUIT"])
    return lines


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    add("01_smoke_basic", "smoke", "Basic init, recruit, filter, and report.", basic_lines())
    add("02_smoke_workflow", "smoke", "Full recruit, march, query, rollback workflow.", workflow_lines())
    add("03_func_init_recruit", "functional", "Initialization bounds and duplicate realm handling.", functional_init_lines())
    add("04_func_march_victory", "functional", "Terrain attack, conquest, loot, and conquered guard.", functional_march_win_lines())
    add("05_func_march_defeat", "functional", "Defeat casualties, survivor attrition, and destroyed army.", functional_march_loss_lines())
    add("06_func_rollback_chain", "functional", "Revision restore, truncation, and empty rollback.", functional_rollback_lines())
    add("07_func_filter_predicates", "functional", "Combined predicate filtering and limits.", functional_filter_lines())
    add("08_func_filter_sort_ties", "functional", "All sort keys and identifier tie breaks.", functional_sort_lines())
    add("09_func_report_leaderboard", "functional", "Score ordering, statistics, and top-K report.", functional_report_lines())
    add("10_func_cross_command_state", "functional", "Combined mutations, queries, and rollback.", functional_cross_lines())
    add("11_edge_empty", "boundary", "Empty registry queries and zero rollback.", edge_empty_lines())
    add("12_edge_threshold_limits", "boundary", "Exact recruit, filter, and report thresholds.", edge_threshold_lines())
    add("13_edge_zero_neg_extremes", "boundary", "Zero counters, maximum values, and step bounds.", edge_extremes_lines())
    add("14_edge_single_and_ties", "boundary", "Single-unit values and deterministic tie ordering.", edge_ties_lines())
    add("15_cf_early_exits", "control_flow", "Guard clauses and EXIT argument rejection.", control_exit_lines())
    add("16_cf_loop_continue_break", "control_flow", "Scan filters, limit breaks, and state reset.", control_loop_lines())
    add("17_err_syntax_args", "error_handling", "Malformed tokens and argument recovery.", error_syntax_lines())
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid commands.", error_domain_lines())
    add("19_stress_scale", "stress", "Large deterministic multi-realm workload.", stress_scale_lines())
    add("20_stress_adversarial_churn", "stress", "Interleaved mutate, query, and rollback cycles.", stress_churn_lines())

    manifest = {
        "schema_version": "2.0",
        "task_id": "p035_realm_conquest",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
