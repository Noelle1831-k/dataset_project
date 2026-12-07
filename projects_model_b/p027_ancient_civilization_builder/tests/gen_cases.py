"""Deterministic test-case generator for the ancient civilization CLI."""

import json
import os
import random

SEED = 7777
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")


def lines_of(text):
    """Normalize a literal block into newline-terminated case input."""
    body = [ln.strip() for ln in text.strip("\n").split("\n") if ln.strip()]
    return "\n".join(body) + "\n"


def stress_scale(rng):
    """600 mixed commands exercising repositories, ticks and query pages."""
    out = ["INIT era=1 food=9000 wood=9000 stone=9000 gold=9000"]
    live = []
    for i in range(600):
        roll = rng.random()
        if roll < 0.42 and len(live) < 40:
            sid = "s%03d" % len(live)
            out.append("BUILD id=%s type=%s" % (sid, ["housing", "temple", "marketplace"][rng.randrange(3)]))
            live.append(sid)
        elif roll < 0.64 and live:
            out.append("UPGRADE id=%s" % rng.choice(live))
        elif roll < 0.84:
            out.append("TICK n=%d" % rng.randint(1, 3))
        elif roll < 0.94:
            out.append("QUERY sort=%s order=%s k=%d" % (
                ["id", "level", "score", "output"][rng.randrange(4)],
                ["asc", "desc"][rng.randrange(2)],
                rng.randint(1, 5),
            ))
        else:
            out.append("QUERY mode=report")
    out.extend(["QUERY sort=score order=desc k=6", "ROLLBACK n=3", "QUERY mode=report", "EXIT"])
    return "\n".join(out) + "\n"


def stress_churn(rng):
    """Interleaved create/upgrade/demolish/tick/rollback churn."""
    out = ["INIT era=2 food=5000 wood=5000 stone=5000 gold=5000"]
    live = []
    serial = 0
    for _ in range(500):
        roll = rng.random()
        if roll < 0.30 and len(live) < 20:
            sid = "c%04d" % serial
            serial += 1
            out.append("BUILD id=%s type=%s" % (sid, ["housing", "temple", "marketplace"][rng.randrange(3)]))
            live.append(sid)
        elif roll < 0.48 and live:
            out.append("UPGRADE id=%s" % rng.choice(live))
        elif roll < 0.60 and live:
            sid = live.pop(rng.randrange(len(live)))
            out.append("DEMOLISH id=%s" % sid)
        elif roll < 0.78:
            out.append("TICK n=%d" % rng.randint(1, 2))
        elif roll < 0.92:
            out.append("ROLLBACK n=%d" % rng.randint(1, 2))
        else:
            out.append("QUERY sort=output order=desc k=4")
    out.extend(["QUERY mode=report", "BUILD id=final type=temple", "QUERY", "EXIT"])
    return "\n".join(out) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", "Init, build, tick and report on defaults.", """
INIT era=1 food=120 wood=80 stone=60 gold=40
QUERY
BUILD id=h1 type=housing
QUERY
TICK n=1
QUERY mode=report
EXIT
"""),
    ("02_smoke_workflow", "smoke", "Bronze era build/upgrade/tick/rollback flow.", """
INIT era=2 food=400 wood=300 stone=200 gold=100
BUILD id=h1 type=housing
BUILD id=m1 type=marketplace
BUILD id=t1 type=temple
UPGRADE id=h1
UPGRADE id=m1
QUERY sort=score order=desc
TICK n=3
QUERY mode=report
ROLLBACK n=1
QUERY
EXIT
"""),
    ("03_func_build_demolish", "functional", "Construction costs, refunds and listing.", """
INIT era=1 food=200 wood=200 stone=200 gold=100
BUILD id=h1 type=housing
BUILD id=m1 type=marketplace
DEMOLISH id=m1
BUILD id=h2 type=housing
DEMOLISH id=h1
QUERY
QUERY sort=score order=asc
EXIT
"""),
    ("04_func_upgrade_costs", "functional", "Escalating upgrade costs and level ordering.", """
INIT era=1 food=300 wood=400 stone=200 gold=100
BUILD id=t1 type=temple
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
QUERY sort=level order=desc
QUERY sort=score order=desc k=1
BUILD id=h1 type=housing
UPGRADE id=h1
QUERY
EXIT
"""),
    ("05_func_tick_production", "functional", "Iron-era scaled output and food consumption.", """
INIT era=3 food=100 wood=100 stone=100 gold=100
BUILD id=h1 type=housing
BUILD id=t1 type=temple
BUILD id=m1 type=marketplace
TICK n=4
QUERY sort=output order=desc
QUERY mode=report
EXIT
"""),
    ("06_func_era_progression", "functional", "Two era gates crossed on consecutive turns.", """
INIT era=1 food=0 wood=500 stone=3000 gold=1500
BUILD id=t1 type=temple
BUILD id=t2 type=temple
BUILD id=t3 type=temple
BUILD id=t4 type=temple
BUILD id=t5 type=temple
BUILD id=t6 type=temple
BUILD id=t7 type=temple
BUILD id=t8 type=temple
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t2
UPGRADE id=t2
UPGRADE id=t2
UPGRADE id=t3
UPGRADE id=t3
UPGRADE id=t3
UPGRADE id=t4
UPGRADE id=t4
UPGRADE id=t4
UPGRADE id=t5
UPGRADE id=t5
UPGRADE id=t5
UPGRADE id=t6
UPGRADE id=t6
UPGRADE id=t6
UPGRADE id=t7
UPGRADE id=t7
UPGRADE id=t7
UPGRADE id=t8
UPGRADE id=t8
UPGRADE id=t8
QUERY mode=report
TICK n=2
QUERY mode=report
EXIT
"""),
    ("07_func_rollback_chain", "functional", "Multi-step rollback then replay of history.", """
INIT era=1 food=500 wood=500 stone=500 gold=300
BUILD id=a type=housing
BUILD id=b type=temple
UPGRADE id=a
TICK n=2
ROLLBACK n=3
QUERY
BUILD id=c type=marketplace
ROLLBACK n=2
QUERY
ROLLBACK n=1
EXIT
"""),
    ("08_func_query_filters", "functional", "Predicate filters, min level and top-k paging.", """
INIT era=1 food=300 wood=400 stone=300 gold=200
BUILD id=h1 type=housing
BUILD id=h2 type=housing
BUILD id=t1 type=temple
BUILD id=m1 type=marketplace
UPGRADE id=h2
UPGRADE id=m1
QUERY type=housing
QUERY type=housing min_level=2
QUERY type=temple sort=level order=desc k=1
QUERY sort=output order=desc k=2
EXIT
"""),
    ("09_func_sort_ties", "functional", "Tie-breaking across identical structure scores.", """
INIT era=1 food=200 wood=300 stone=100 gold=100
BUILD id=z1 type=housing
BUILD id=a1 type=housing
BUILD id=m1 type=housing
QUERY sort=score order=desc
QUERY sort=output order=desc k=2
QUERY sort=id order=desc
EXIT
"""),
    ("10_func_report_metrics", "functional", "Median, percentile and empty-sample rollups.", """
INIT era=1 food=200 wood=200 stone=100 gold=100
BUILD id=h1 type=housing
BUILD id=t1 type=temple
BUILD id=m1 type=marketplace
BUILD id=m2 type=marketplace
QUERY mode=report
INIT era=1 food=0 wood=0 stone=0 gold=0
QUERY mode=report
EXIT
"""),
    ("11_edge_empty", "boundary", "Commands before INIT and empty world reports.", """
QUERY
ROLLBACK n=2
TICK n=1
QUERY
INIT era=1 food=0 wood=0 stone=0 gold=0
QUERY
QUERY mode=report
EXIT
"""),
    ("12_edge_thresholds", "boundary", "Exact affordability and max-level boundaries.", """
INIT era=1 food=10 wood=20 stone=5 gold=0
BUILD id=h1 type=housing
BUILD id=h2 type=housing
UPGRADE id=h1
QUERY min_level=1
QUERY min_level=2
TICK n=3
BUILD id=h2 type=housing
INIT era=1 food=0 wood=1000 stone=2000 gold=1000
BUILD id=t1 type=temple
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
UPGRADE id=t1
QUERY sort=level order=desc
EXIT
"""),
    ("13_edge_zero_neg_extremes", "boundary", "Zero treasuries, negatives, caps and long ticks.", """
INIT era=3 food=0 wood=0 stone=0 gold=0
QUERY mode=report
BUILD id=h1 type=housing
TICK n=200
QUERY
INIT era=0
INIT era=4
INIT food=-1
INIT food=+5
INIT food=99999999999999
INIT wood=000
INIT era=1 food=1000000000 wood=1000000000 stone=1000000000 gold=1000000000
BUILD id=h1 type=housing
TICK n=1
QUERY mode=report
EXIT
"""),
    ("14_edge_single_and_ties", "boundary", "Single-entity metrics and duplicate sort keys.", """
INIT era=1 food=60 wood=100 stone=30 gold=10
BUILD id=solo type=housing
QUERY
UPGRADE id=solo
QUERY sort=level order=desc
TICK n=1
QUERY mode=report
EXIT
"""),
    ("15_cf_early_exits", "control_flow", "Invalid verb then EXIT stops the session early.", """
FOO
INIT era=1 food=100 wood=100 stone=100 gold=100
BUILD id=h1 type=housing
QUERY
EXIT
BUILD id=h2 type=temple
QUERY
"""),
    ("16_cf_loop_continue_break", "control_flow", "Long tick loop, filtered skips and recovery.", """
INIT era=1 food=1000 wood=1000 stone=1000 gold=1000
BUILD id=a type=temple
BUILD id=b type=housing
QUERY type=temple
QUERY type=temple min_level=5
TICK n=200
QUERY min_level=1 sort=output
ROLLBACK n=1
BUILD id=a type=temple
BUILD id=c type=marketplace
TICK n=5
ROLLBACK n=2
QUERY mode=report
QUIT
"""),
    ("17_err_syntax_args", "error_handling", "Syntax, identifier, type and range rejections.", """
INIT era=1
BUILD id=h1 type=castle
BUILD id=H1 type=housing
BUILD id=1h type=housing
BUILD id=h1
BUILD id=h1 type=housing extra=1
BUILD id=h1 id=h2
BUILD id=h1 type=housing
BUILD id=h1 type=temple
UPGRADE id=zz
UPGRADE id=h1 extra=2
TICK n=0
TICK n=201
TICK n=2.5
TICK n=-1
QUERY sort=weight
QUERY type=castle
QUERY min_level=99
QUERY k=0
QUERY mode=x
HELP
ROLLBACK n=absurd
QUERY
EXIT
"""),
    ("18_err_domain_recovery", "error_handling", "Failed mutations leave no checkpoint behind.", """
INIT era=1 food=5 wood=0 stone=0 gold=0
BUILD id=t1 type=temple
BUILD id=h1 type=housing
ROLLBACK n=1
TICK n=2
BUILD id=h1 type=housing
QUERY
INIT era=1 food=100 wood=100 stone=100 gold=100
BUILD id=h1 type=housing
UPGRADE id=h1
ROLLBACK n=1
QUERY
UPGRADE id=missing
QUERY mode=report
EXIT
"""),
    ("19_stress_scale", "stress", "600 deterministic mixed commands at scale.", None),
    ("20_stress_adversarial_churn", "stress", "500 churn cycles with rollback replay.", None),
]


def build_cases():
    """Materialize inputs and the manifest for all 20 cases."""
    os.makedirs(CASES_DIR, exist_ok=True)
    rng = random.Random(SEED)
    generated = []
    for cid, tag, desc, text in CASES:
        if text is None:
            text = stress_scale(rng) if cid.startswith("19") else stress_churn(rng)
        generated.append({"id": cid, "tag": tag, "description": desc, "input": lines_of(text)})
    entries = []
    for case in generated:
        in_name = "cases/%s.in" % case["id"]
        with open(os.path.join(ROOT, "tests", in_name), "w", encoding="utf-8") as handle:
            handle.write(case["input"])
        entries.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_name,
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p027_ancient_civilization_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


if __name__ == "__main__":
    total = build_cases()
    print("generated %d cases" % total)
