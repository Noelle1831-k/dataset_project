"""Deterministic test-case generator for the System Backup Manager CLI.

Produces tests/cases/*.in and tests/manifest.json. All randomness comes
from a single fixed seed so every language sees identical workloads.
"""

import json
import pathlib
import random

ROOT = pathlib.Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(exist_ok=True)

rng = random.Random(7777)
ENTRIES = []
TAGS = {}


def add(cid, tag, description, lines):
    """Write one input file and enqueue its manifest entry."""
    body = "\n".join(lines) + "\n"
    CASES.joinpath(cid + ".in").write_text(body)
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    TAGS[tag] = TAGS.get(tag, 0) + 1


add("01_smoke_basic", "smoke", "Register two archives, list and report", [
    "REGISTER id=full1 target=/var/log mode=FULL size=120",
    "REGISTER id=inc1 target=/home/user mode=INCR size=60 ratio=2500",
    "FILTER",
    "REPORT",
    "RESTORE id=full1",
    "EXIT",
])

add("02_smoke_workflow", "smoke", "Full mutate/restore/rollback workflow", [
    "REGISTER id=db1 target=/srv/db mode=FULL size=500",
    "REGISTER id=web1 target=/srv/www mode=INCR size=200 ratio=6000",
    "UPDATE id=db1 size=640",
    "RESTORE id=db1 budget=900",
    "REMOVE id=web1",
    "ROLLBACK steps=2",
    "REPORT",
])

add("03_func_register_update", "functional", "Mode switch resets ratio; field updates", [
    "REGISTER id=alpha target=/data/a mode=INCR size=300",
    "REGISTER id=beta target=/data/b mode=FULL size=0",
    "UPDATE id=alpha mode=FULL",
    "UPDATE id=beta ratio=1234",
    "UPDATE id=beta target=/mnt/b",
    "UPDATE id=beta size=77",
    "FILTER sort=id",
    "REPORT",
])

add("04_func_remove_restore", "functional", "Restore budget sweep and restore after remove", [
    "REGISTER id=r1 target=/opt/one mode=FULL size=100",
    "REGISTER id=r2 target=/opt/two mode=INCR size=40",
    "RESTORE id=r1 budget=142",
    "RESTORE id=r1 budget=141",
    "RESTORE id=r1 budget=0",
    "REMOVE id=r1",
    "RESTORE id=r1",
    "RESTORE id=r2 budget=25",
    "RESTORE id=r2 budget=24",
    "ROLLBACK steps=2",
    "FILTER sort=size dir=desc",
])

add("05_func_rollback_chain", "functional", "Stacked rollbacks and history exhaustion", [
    "REGISTER id=a1 target=/a mode=FULL size=10",
    "REGISTER id=b1 target=/b mode=INCR size=20",
    "REGISTER id=c1 target=/c mode=FULL size=30",
    "UPDATE id=a1 size=11",
    "REMOVE id=b1",
    "ROLLBACK steps=1",
    "REPORT",
    "ROLLBACK steps=2",
    "REPORT",
    "ROLLBACK steps=3",
    "FILTER",
    "ROLLBACK steps=1",
    "FILTER",
])

add("06_func_filter_modes", "functional", "Mode predicates plus inclusive size windows", [
    "REGISTER id=f10 target=/vol/full10 mode=FULL size=10",
    "REGISTER id=f20 target=/vol/full20 mode=FULL size=20",
    "REGISTER id=i10 target=/vol/inc10 mode=INCR size=10 ratio=4000",
    "REGISTER id=i30 target=/vol/inc30 mode=INCR size=30 ratio=8000",
    "FILTER mode=FULL",
    "FILTER mode=incr min=15",
    "FILTER mode=ALL min=10 max=20 target=vol",
    "FILTER target=inc sort=size dir=asc",
    "FILTER mode=FULL min=21",
])

add("07_func_filter_sort_ties", "functional", "Stable tie-break on equal size and ratio", [
    "REGISTER id=t4 target=/t4 mode=INCR size=64 ratio=5000",
    "REGISTER id=t2 target=/t2 mode=FULL size=64 ratio=9000",
    "REGISTER id=t3 target=/t3 mode=INCR size=64 ratio=7000",
    "REGISTER id=t1 target=/t1 mode=FULL size=64 ratio=5000",
    "FILTER sort=size",
    "FILTER sort=size dir=desc",
    "FILTER sort=ratio dir=asc",
    "FILTER sort=ratio dir=desc topk=2",
])

add("08_func_filter_topk", "functional", "Top-K caps including zero and oversized K", [
    "REGISTER id=k1 target=/k1 mode=FULL size=5",
    "REGISTER id=k2 target=/k2 mode=FULL size=15",
    "REGISTER id=k3 target=/k3 mode=INCR size=25 ratio=2000",
    "REGISTER id=k4 target=/k4 mode=FULL size=35",
    "FILTER sort=size dir=desc topk=2",
    "FILTER sort=size dir=asc topk=1",
    "FILTER topk=0",
    "FILTER topk=9",
    "FILTER mode=INCR topk=5",
])

add("09_func_report_stats", "functional", "Median, p90, outliers and compressed units", [
    "REGISTER id=s10 target=/s10 mode=FULL size=10",
    "REGISTER id=s20 target=/s20 mode=FULL size=20",
    "REGISTER id=s30 target=/s30 mode=INCR size=30 ratio=5000",
    "REGISTER id=s40 target=/s40 mode=FULL size=40",
    "REGISTER id=s1000 target=/s1000 mode=INCR size=1000 ratio=10000",
    "REPORT",
    "REMOVE id=s1000",
    "REPORT",
    "ROLLBACK steps=1",
    "REPORT",
])

add("10_func_cross_command", "functional", "State flows across filter, update and rollback", [
    "REGISTER id=cx1 target=/cross/one mode=INCR size=90 ratio=5000",
    "REGISTER id=cx2 target=/cross/two mode=FULL size=90",
    "FILTER sort=id",
    "UPDATE id=cx1 mode=FULL size=200",
    "FILTER sort=size dir=desc",
    "RESTORE id=cx1 budget=200",
    "ROLLBACK steps=1",
    "FILTER sort=size dir=desc",
    "UPDATE id=cx2 ratio=10000",
    "REPORT",
])

add("11_edge_empty", "boundary", "Empty registry queries and failures", [
    "",
    "REPORT",
    "FILTER",
    "FILTER topk=0",
    "ROLLBACK steps=1",
    "REMOVE id=ghost",
    "REGISTER id=one target=/one mode=FULL size=1",
    "REPORT",
    "FILTER min=0 max=0",
])

add("12_edge_thresholds", "boundary", "Exact inclusive limits and budget boundaries", [
    "REGISTER id=z0 target=/zero mode=INCR size=0 ratio=0",
    "REGISTER id=big target=/big mode=FULL size=1000000 ratio=10000",
    "REGISTER id=mid target=/mid mode=INCR size=999999 ratio=9999",
    "FILTER min=0 max=0",
    "FILTER min=1000000 max=1000000",
    "FILTER min=1 max=999999",
    "RESTORE id=big budget=1500007",
    "RESTORE id=big budget=1500006",
    "RESTORE id=big budget=0",
    "RESTORE id=mid budget=1499855",
    "RESTORE id=mid budget=1499854",
])

add("13_edge_zero_neg_extremes", "boundary", "Negative, oversized and inverted values", [
    "REGISTER id=neg target=/neg mode=FULL size=-1",
    "REGISTER id=neg target=/neg mode=FULL size=10 ratio=-5",
    "REGISTER id=neg target=/neg mode=FULL size=10 ratio=10001",
    "REGISTER id=neg target=/neg mode=FULL size=1000001",
    "REGISTER id=neg target=/neg mode=FULL size=1234567890",
    "FILTER min=-1",
    "FILTER max=1000001",
    "FILTER min=50 max=10",
    "REGISTER id=zero target=/zero mode=FULL size=0 ratio=0",
    "FILTER min=0 max=0",
    "RESTORE id=zero",
])

add("14_edge_single_and_ties", "boundary", "Singleton and equal-key ordering", [
    "REGISTER id=only target=/solo mode=INCR size=7 ratio=1",
    "FILTER",
    "REPORT",
    "RESTORE id=only budget=7",
    "RESTORE id=only budget=6",
    "REGISTER id=dup2 target=/dup2 mode=FULL size=7",
    "REGISTER id=dup1 target=/dup1 mode=FULL size=7",
    "FILTER sort=size dir=desc",
    "FILTER sort=ratio dir=desc",
])

add("15_cf_early_exits", "control_flow", "Blank lines, lowercase verbs and QUIT short-circuit", [
    "",
    "   ",
    "register id=early target=/early mode=FULL size=12",
    "",
    "filter",
    "quit",
    "REGISTER id=after target=/after mode=FULL size=99",
    "REPORT",
])

add("16_cf_loop_continue_break", "control_flow", "Guard clauses resume after each failure", [
    "REGISTER id=g1 target=/g1 mode=FULL size=10",
    "BOGUS id=g1",
    "FILTER mode=ALL min=0 max=10 target=g",
    "REGISTER id=g2 target=/g2 mode=FULL size=30",
    "FILTER mode=FULL min=20 max=40",
    "UPDATE id=g1 size=notanint",
    "UPDATE id=g1 size=20",
    "FILTER mode=FULL min=20 max=30 target=g",
    "REPORT extra=1",
    "REPORT",
    "REMOVE id=g2",
    "ROLLBACK steps=1",
    "FILTER",
    "EXIT",
])

add("17_err_syntax_args", "error_handling", "Malformed pairs, duplicate/unknown/missing args", [
    "REGISTER id=a target",
    "REGISTER id= target=/x mode=FULL size=1",
    "REGISTER id=a id=b target=/x mode=FULL size=1",
    "REGISTER id=a target=/x mode=FULL size=1 bogus=2",
    "REGISTER target=/x mode=FULL size=1",
    "REGISTER id=a target=/x mode=FULL size=abc",
    "REGISTER id=a target=/x mode=FULL size=1 ratio=",
    "FILTER sort=id extra",
    "REGISTER id=ok target=/x mode=FULL size=5",
    "FILTER",
    "REPORT",
])

add("18_err_domain_recovery", "error_handling", "Domain validation failures followed by valid work", [
    "REGISTER id=bad! target=/x mode=FULL size=1",
    "REGISTER id=ok target=/bad*target mode=FULL size=1",
    "REGISTER id=ok target=/x mode=DIFF size=1",
    "REGISTER id=ok target=/x mode=FULL size=1000001",
    "REGISTER id=ok target=/x mode=FULL size=10",
    "REGISTER id=ok target=/y mode=FULL size=10",
    "UPDATE id=ok",
    "UPDATE id=ghost size=5",
    "FILTER sort=bogus",
    "FILTER dir=sideways",
    "FILTER mode=PARTIAL",
    "ROLLBACK steps=0",
    "ROLLBACK steps=5",
    "FILTER",
    "REPORT",
])

# 19: large deterministic mixed corpus.
pool = ["bk%02d" % n for n in range(1, 41)]
targets = ["/srv/vol01", "/srv/vol02", "/home/u1", "/home/u2", "/var/log",
           "/opt/app", "/data/raw", "/data/curated"]
sizes = [0, 1, 5, 10, 25, 40, 64, 100, 250, 600, 1000, 4096, 50000, 1000000]
scenario = []
for step in range(650):
    pick = rng.randrange(100)
    ident = pool[rng.randrange(len(pool))]
    if pick < 42:
        mode = rng.choice(["FULL", "INCR"])
        target = targets[rng.randrange(len(targets))]
        scenario.append("REGISTER id=%s target=%s mode=%s size=%d ratio=%d" % (
            ident, target, mode, sizes[rng.randrange(len(sizes))],
            rng.choice([0, 1000, 2500, 5000, 9000, 10000])))
    elif pick < 60:
        scenario.append("UPDATE id=%s size=%d ratio=%d" % (
            ident, sizes[rng.randrange(len(sizes))], rng.randrange(10001)))
    elif pick < 70:
        scenario.append("REMOVE id=%s" % ident)
    elif pick < 82:
        scenario.append("FILTER mode=%s min=%d max=%d sort=%s dir=%s topk=%d" % (
            rng.choice(["ALL", "FULL", "INCR"]),
            sizes[rng.randrange(4)], sizes[rng.randrange(8, len(sizes))],
            rng.choice(["id", "size", "ratio"]),
            rng.choice(["asc", "desc"]), rng.randrange(0, 8)))
    elif pick < 88:
        scenario.append("FILTER target=%s sort=size dir=%s" % (
            rng.choice(["vol", "home", "data", "app"]), rng.choice(["asc", "desc"])))
    elif pick < 95:
        scenario.append("RESTORE id=%s budget=%d" % (ident, rng.randrange(0, 5000)))
    else:
        scenario.append("REPORT")
scenario.append("REPORT")
scenario.append("FILTER sort=size dir=desc topk=5")
scenario.append("EXIT")
assert 500 <= len(scenario) <= 800, len(scenario)
add("19_stress_scale", "stress", "650-command deterministic mixed workload", scenario)

# 20: adversarial churn with rollback/query cycles.
churn = []
for cycle in range(60):
    ident = "cy%03d" % cycle
    churn.append("REGISTER id=%s target=/churn/%d mode=%s size=%d ratio=%d" % (
        ident, cycle % 7, "FULL" if cycle % 2 == 0 else "INCR",
        10 + cycle * 3, (cycle * 137) % 10001))
    churn.append("UPDATE id=%s size=%d" % (ident, 5 + cycle * 2))
    if cycle % 3 == 0:
        churn.append("REMOVE id=%s" % ("cy%03d" % (cycle - 1 if cycle else 0)))
    if cycle % 4 == 0:
        churn.append("ROLLBACK steps=%d" % (1 + cycle % 3))
    if cycle % 5 == 0:
        churn.append("FILTER mode=ALL min=0 max=500 sort=size dir=desc topk=3")
    if cycle % 7 == 0:
        churn.append("RESTORE id=%s budget=%d" % (ident, cycle * 11))
    if cycle % 6 == 0:
        churn.append("REPORT")
churn.extend(["FILTER", "REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress", "Interleaved churn, rollback and queries", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p007_system_backup_manager",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
ROOT.joinpath("manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print("cases=%d tags=%s" % (len(ENTRIES), json.dumps(TAGS, sort_keys=True)))
