"""Generate deterministic Model-B performance tracker conformance cases."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def render(lines):
    """Normalize a command stream to one trailing newline."""
    return "\n".join(lines) + "\n"


def add(cases, cid, tag, lines, description):
    """Register one case payload in stable order."""
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_body": render(lines),
    })


cases = []
add(cases, "01_smoke_basic", "smoke", [
    "REGISTER name=ana sport=track",
    "UPDATE player=ana metric=speed value=75",
    "REPORT player=ana",
    "EXIT",
], "Register, update and report one athlete.")

add(cases, "02_smoke_workflow", "smoke", [
    "REGISTER name=leo sport=swim",
    "REGISTER name=mia sport=track",
    "UPDATE player=leo metric=agility value=64",
    "UPDATE player=mia metric=speed value=91",
    "FILTER metric=speed min=50 limit=4",
    "LEADERBOARD metric=speed top=2",
    "ROLLBACK player=mia steps=1",
    "REPORT player=mia",
    "REMOVE player=leo",
    "LEADERBOARD metric=agility top=3",
    "EXIT",
], "Full lifecycle across two sports and a rollback.")

add(cases, "03_func_register_update", "functional", [
    "REGISTER name=avi sport=sprint",
    "REGISTER name=bea_2 sport=field",
    "REGISTER name=cal-x sport=court",
    "UPDATE player=avi metric=speed value=84",
    "UPDATE player=avi metric=agility value=77",
    "UPDATE player=avi metric=accuracy value=69",
    "UPDATE player=bea_2 metric=accuracy value=95",
    "UPDATE player=cal-x metric=agility value=58",
    "REPORT player=avi",
    "REPORT player=bea_2",
    "FILTER metric=accuracy min=60 limit=5",
    "EXIT",
], "Valid identifiers and every metric update path.")

add(cases, "04_func_remove", "functional", [
    "REGISTER name=dot sport=track",
    "REGISTER name=eve sport=swim",
    "REGISTER name=finn sport=track",
    "UPDATE player=eve metric=speed value=70",
    "REMOVE player=dot",
    "REMOVE player=eve",
    "FILTER metric=speed min=0 limit=10",
    "LEADERBOARD metric=speed top=5",
    "REMOVE player=finn",
    "REPORT player=finn",
    "EXIT",
], "Remove changes indices, filters and later lookups.")

add(cases, "05_func_rollback_chain", "functional", [
    "REGISTER name=gus sport=rowing",
    "UPDATE player=gus metric=speed value=30",
    "UPDATE player=gus metric=agility value=50",
    "UPDATE player=gus metric=accuracy value=70",
    "UPDATE player=gus metric=speed value=90",
    "REPORT player=gus",
    "ROLLBACK player=gus steps=2",
    "REPORT player=gus",
    "ROLLBACK player=gus steps=9",
    "REPORT player=gus",
    "EXIT",
], "Chained rollback uses before-images and clamps at origin.")

add(cases, "06_func_filter", "functional", [
    "REGISTER name=hal sport=track",
    "REGISTER name=iris sport=track",
    "REGISTER name=jo sport=swim",
    "UPDATE player=hal metric=speed value=88",
    "UPDATE player=iris metric=speed value=74",
    "UPDATE player=jo metric=speed value=88",
    "FILTER metric=speed min=80 limit=1",
    "FILTER metric=speed min=80 limit=9 sport=track",
    "FILTER metric=speed min=60 limit=9 sport=swim",
    "FILTER metric=speed min=100 limit=5",
    "EXIT",
], "Filter combines threshold, sport and limit predicates.")

add(cases, "07_func_leaderboard", "functional", [
    "REGISTER name=zoe sport=court",
    "REGISTER name=amy sport=court",
    "REGISTER name=bob sport=track",
    "REGISTER name=kai sport=track",
    "UPDATE player=zoe metric=agility value=91",
    "UPDATE player=amy metric=agility value=91",
    "UPDATE player=bob metric=agility value=70",
    "UPDATE player=kai metric=agility value=91",
    "LEADERBOARD metric=agility top=2",
    "LEADERBOARD metric=agility top=4",
    "LEADERBOARD metric=speed top=3",
    "EXIT",
], "Leaderboard tie-breaks by name and truncates by top.")

add(cases, "08_func_report", "functional", [
    "REGISTER name=luz sport=field",
    "UPDATE player=luz metric=speed value=82",
    "UPDATE player=luz metric=agility value=64",
    "UPDATE player=luz metric=accuracy value=96",
    "REPORT player=luz",
    "UPDATE player=luz metric=speed value=40",
    "REPORT player=luz",
    "UPDATE player=luz metric=accuracy value=0",
    "REPORT player=luz",
    "EXIT",
], "Report totals, floor means, medians, spreads and bands.")

add(cases, "09_func_ties_sort", "functional", [
    "REGISTER name=zed sport=track",
    "REGISTER name=ann sport=track",
    "REGISTER name=ben sport=track",
    "REGISTER name=cat sport=track",
    "UPDATE player=zed metric=accuracy value=60",
    "UPDATE player=ann metric=accuracy value=60",
    "UPDATE player=ben metric=accuracy value=60",
    "UPDATE player=cat metric=accuracy value=61",
    "LEADERBOARD metric=accuracy top=4",
    "FILTER metric=accuracy min=60 limit=4",
    "EXIT",
], "Stable descending scores with ascending name ties.")

add(cases, "10_func_cross_state", "functional", [
    "REGISTER name=moe sport=court",
    "REGISTER name=nina sport=track",
    "UPDATE player=moe metric=accuracy value=85",
    "UPDATE player=nina metric=speed value=92",
    "UPDATE player=moe metric=speed value=61",
    "ROLLBACK player=moe steps=1",
    "FILTER metric=speed min=60 limit=3",
    "REMOVE player=nina",
    "LEADERBOARD metric=speed top=2",
    "REPORT player=moe",
    "ROLLBACK player=moe steps=1",
    "REPORT player=moe",
    "EXIT",
], "Mutations, rollback, removal and queries share state.")

add(cases, "11_edge_empty", "boundary", [
    "",
    "FILTER metric=speed",
    "FILTER metric=agility limit=1 sport=track",
    "LEADERBOARD metric=accuracy top=1",
    "REMOVE player=none",
    "ROLLBACK player=none steps=2",
    "REPORT player=none",
    "   ",
    "EXIT",
], "Empty registry query and lookup behavior.")

add(cases, "12_edge_thresholds", "boundary", [
    "REGISTER name=zero sport=track",
    "REGISTER name=edge sport=track",
    "REGISTER name=below sport=track",
    "REGISTER name=elite sport=track",
    "UPDATE player=edge metric=speed value=100",
    "UPDATE player=edge metric=agility value=80",
    "UPDATE player=below metric=speed value=59",
    "UPDATE player=elite metric=speed value=80",
    "UPDATE player=elite metric=agility value=80",
    "UPDATE player=elite metric=accuracy value=80",
    "FILTER metric=speed min=0 limit=5",
    "FILTER metric=speed min=80 limit=5",
    "FILTER metric=speed min=100 limit=5",
    "REPORT player=edge",
    "REPORT player=elite",
    "REPORT player=zero",
    "EXIT",
], "Exact lower, upper and band cutoff sweeps.")

add(cases, "13_edge_zero_neg_extremes", "boundary", [
    "REGISTER name=zero sport=track",
    "UPDATE player=zero metric=speed value=-1",
    "UPDATE player=zero metric=speed value=101",
    "UPDATE player=zero metric=speed value=999999999999",
    "ROLLBACK player=zero steps=0",
    "ROLLBACK player=zero steps=1000",
    "FILTER metric=speed min=-1",
    "FILTER metric=speed limit=0",
    "UPDATE player=zero metric=speed value=0",
    "UPDATE player=zero metric=agility value=100",
    "REPORT player=zero",
    "ROLLBACK player=zero steps=100",
    "REPORT player=zero",
    "EXIT",
], "Zero and out-of-range integer boundaries recover cleanly.")

add(cases, "14_edge_single_and_ties", "boundary", [
    "REGISTER name=solo sport=field",
    "UPDATE player=solo metric=speed value=50",
    "UPDATE player=solo metric=agility value=50",
    "UPDATE player=solo metric=accuracy value=50",
    "REPORT player=solo",
    "FILTER metric=speed min=50 limit=1",
    "FILTER metric=speed min=51 limit=1",
    "LEADERBOARD metric=speed top=1",
    "LEADERBOARD metric=speed top=20",
    "UPDATE player=solo metric=speed value=50",
    "REPORT player=solo",
    "EXIT",
], "Single athlete, equal metrics and repeated updates.")

add(cases, "15_cf_early_exits", "control_flow", [
    "\t",
    "REGISTER name=quit sport=court",
    "UPDATE player=quit metric=speed value=44",
    "REPORT player=quit",
    "EXIT",
    "REMOVE player=quit",
    "BOGUS command",
    "REPORT player=quit",
], "Explicit exit short-circuits all later commands.")

add(cases, "16_cf_loop_continue_break", "control_flow", [
    "REGISTER name=loop sport=track",
    "",
    "UPDATE player=loop metric=speed value=33",
    "UPDATE player=loop metric=power value=12",
    "UPDATE player=loop metric=agility value=67",
    "  ",
    "FILTER metric=agility min=60 limit=2",
    "LEADERBOARD metric=agility top=1",
    "ROLLBACK player=loop steps=1",
    "REPORT player=loop",
    "QUIT",
    "UPDATE player=loop metric=speed value=99",
], "Blank-line skipping, error continuation and quit break.")

add(cases, "17_err_syntax_args", "error_handling", [
    "BOGUS",
    "REGISTER name=",
    "REGISTER name=a sport=",
    "REGISTER name=a name=b sport=track",
    "REGISTER name=a sport=track extra=1",
    "UPDATE player=a metric=speed",
    "UPDATE player=a metric=speed value=ten",
    "UPDATE player=a metric=speed value=1.5",
    "UPDATE player=a metric=speed value=+5",
    "UPDATE player=a metric=power value=20",
    "REGISTER name=a sport=track",
    "UPDATE player=a metric=speed value=20",
    "UPDATE player=a metric=agility value=30",
    "REPORT player=a",
    "EXIT",
], "Syntax, key, type and range errors followed by recovery.")

add(cases, "18_err_domain_recovery", "error_handling", [
    "REGISTER name=sam sport=rowing",
    "UPDATE player=ghost metric=speed value=10",
    "REMOVE player=ghost",
    "ROLLBACK player=ghost steps=1",
    "REPORT player=ghost",
    "ROLLBACK player=sam steps=1",
    "UPDATE player=sam metric=speed value=55",
    "REGISTER name=sam sport=track",
    "REMOVE player=sam",
    "UPDATE player=sam metric=speed value=60",
    "REGISTER name=sam sport=track",
    "UPDATE player=sam metric=accuracy value=88",
    "ROLLBACK player=sam steps=5",
    "REPORT player=sam",
    "EXIT",
], "Domain-level errors do not poison subsequent valid state.")

scale = []
for i in range(40):
    scale.append(f"REGISTER name=p{i:02d} sport=s{i % 3}")
for i in range(560):
    target = f"p{RNG.randrange(40):02d}"
    metric = ("speed", "agility", "accuracy")[i % 3]
    value = RNG.randrange(0, 101)
    scale.append(f"UPDATE player={target} metric={metric} value={value}")
for i in range(45):
    if i % 3 == 0:
        scale.append(f"FILTER metric=agility min={RNG.randrange(0, 60)} limit=7")
    elif i % 3 == 1:
        scale.append("LEADERBOARD metric=speed top=8")
    else:
        scale.append(f"REPORT player=p{RNG.randrange(40):02d}")
scale.append("EXIT")
add(cases, "19_stress_scale", "stress", scale, "646-command seeded scale run.")

churn = []
live = [f"c{i:02d}" for i in range(20)]
for name in live:
    churn.append(f"REGISTER name={name} sport=arena")
for tick in range(590):
    slot = tick % 10
    if slot == 0:
        name = f"n{tick:03d}"
        churn.append(f"REGISTER name={name} sport=arena")
        live.append(name)
    elif slot in (1, 2, 3, 4):
        target = RNG.choice(live)
        metric = ("speed", "agility", "accuracy")[(tick + slot) % 3]
        churn.append(f"UPDATE player={target} metric={metric} value={RNG.randrange(0, 101)}")
    elif slot == 5:
        target = RNG.choice(live)
        if len(live) > 6:
            churn.append(f"REMOVE player={target}")
            live.remove(target)
        else:
            churn.append("REMOVE player=nobody")
    elif slot == 6:
        churn.append(f"ROLLBACK player={RNG.choice(live)} steps={1 + tick % 4}")
    elif slot == 7:
        churn.append(f"FILTER metric=speed min={tick % 70} limit=6")
    elif slot == 8:
        churn.append(f"LEADERBOARD metric=accuracy top={1 + tick % 9}")
    else:
        churn.append(f"REPORT player={RNG.choice(live)}")
churn.append("EXIT")
add(cases, "20_stress_adversarial_churn", "stress", churn, "611-command create/update/remove/rollback churn.")

CASES.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for case in cases:
    body = case.pop("_body")
    (CASES / f"{case['id']}.in").write_text(body, encoding="utf-8")
    manifest_cases.append(case)
manifest = {
    "schema_version": "2.0",
    "task_id": "p398_performance_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(cases)} cases")
