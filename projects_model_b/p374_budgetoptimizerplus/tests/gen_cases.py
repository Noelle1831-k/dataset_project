#!/usr/bin/env python3
"""Deterministic generation of the public protocol test corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
rng = random.Random(7777)
manifest = []


def add(case_id, tag, lines, description, timeout=2000):
    """Write one input case and append its manifest descriptor."""
    content = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(content, encoding="utf-8")
    manifest.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": timeout, "description": description,
    })


add("01_smoke_basic", "smoke", [
    "REGISTER id=u1 name=Basic income=100000 savings=500",
    "BUDGET id=u1 category=food limit=30000",
    "SPEND id=u1 category=FOOD amount=4500",
    "REPORT id=u1",
    "EXIT",
], "Register, budget, spend and report.")

add("02_smoke_workflow", "smoke", [
    "REGISTER id=ana name=Ana income=420000 savings=1200",
    "REGISTER id=ben name=Ben income=280000 savings=900",
    "BUDGET id=ana category=rent limit=160000",
    "BUDGET id=ana category=food limit=55000",
    "BUDGET id=ben category=rent limit=120000",
    "SPEND id=ana category=rent amount=160000",
    "SPEND id=ana category=food amount=12000",
    "FILTER category=rent min=0 max=200000 sort=spent order=desc",
    "TOP n=2",
    "EXIT",
], "Two-profile workflow with filter and ranking.")

add("03_func_register_budget", "functional", [
    "REGISTER id=alpha name=Alpha income=500000 savings=1200",
    "REGISTER id=beta name=Beta income=320000 savings=800",
    "BUDGET id=alpha category=rent limit=150000",
    "BUDGET id=alpha category=food limit=50000",
    "BUDGET id=beta category=rent limit=120000",
    "BUDGET id=beta category=food limit=30000",
    "SPEND id=alpha category=rent amount=150000",
    "SPEND id=beta category=rent amount=120000",
    "REPORT id=alpha",
    "REPORT id=beta",
    "EXIT",
], "Registration, envelope creation and per-profile reports.")

add("04_func_thresholds", "functional", [
    "REGISTER id=t name=Threshold income=200000 savings=0",
    "BUDGET id=t category=x limit=10000",
    "SPEND id=t category=x amount=8999",
    "SPEND id=t category=x amount=1",
    "SPEND id=t category=x amount=999",
    "SPEND id=t category=x amount=1",
    "SPEND id=t category=x amount=1",
    "REPORT id=t",
    "EXIT",
], "Exercise OK, WARN, exact-limit and OVER states.")

add("05_func_rollback", "functional", [
    "REGISTER id=r name=Roll income=300000 savings=500",
    "BUDGET id=r category=a limit=10000",
    "BUDGET id=r category=b limit=20000",
    "SPEND id=r category=a amount=3000",
    "SPEND id=r category=a amount=4000",
    "SPEND id=r category=b amount=5000",
    "ROLLBACK id=r steps=2",
    "REPORT id=r",
    "ROLLBACK id=r steps=1",
    "FILTER category=a sort=spent order=desc",
    "EXIT",
], "Journal replay across budget and spend mutations.")

add("06_func_filter_ties", "functional", [
    "REGISTER id=c name=Gamma income=100000 savings=0",
    "REGISTER id=a name=Alpha income=100000 savings=0",
    "REGISTER id=b name=Beta income=100000 savings=0",
    "BUDGET id=a category=food limit=9000",
    "BUDGET id=b category=food limit=9000",
    "BUDGET id=c category=food limit=9000",
    "SPEND id=a category=food amount=7000",
    "SPEND id=b category=food amount=7000",
    "SPEND id=c category=food amount=7000",
    "FILTER category=food sort=spent order=desc",
    "FILTER category=food sort=budget order=asc",
    "TOP n=2 category=food",
    "EXIT",
], "Multi-key sorting and ascending-id tie breaks.")

add("07_func_filter_ranges", "functional", [
    "REGISTER id=p name=P income=100000 savings=0",
    "REGISTER id=q name=Q income=100000 savings=0",
    "REGISTER id=r name=R income=100000 savings=0",
    "BUDGET id=p category=food limit=10000",
    "BUDGET id=q category=food limit=20000",
    "BUDGET id=r category=food limit=30000",
    "SPEND id=p category=food amount=1000",
    "SPEND id=q category=food amount=5000",
    "SPEND id=r category=food amount=9000",
    "FILTER category=food min=1000 max=5000 sort=name order=desc",
    "FILTER category=food min=5001 max=9000 sort=id order=asc",
    "EXIT",
], "Inclusive range predicates with name and id ordering.")

add("08_func_report_stats", "functional", [
    "REGISTER id=stat name=Stats income=1000000 savings=2500",
    "BUDGET id=stat category=a limit=10000",
    "BUDGET id=stat category=b limit=20000",
    "BUDGET id=stat category=c limit=30000",
    "BUDGET id=stat category=d limit=40000",
    "SPEND id=stat category=a amount=1000",
    "SPEND id=stat category=b amount=2000",
    "SPEND id=stat category=c amount=3000",
    "SPEND id=stat category=d amount=4000",
    "REPORT id=stat",
    "EXIT",
], "Floor mean, median and nearest-rank p95 rollups.")

add("09_func_top", "functional", [
    "REGISTER id=m1 name=M1 income=100000 savings=0",
    "REGISTER id=m2 name=M2 income=90000 savings=0",
    "REGISTER id=m3 name=M3 income=80000 savings=0",
    "BUDGET id=m1 category=fun limit=20000",
    "BUDGET id=m2 category=fun limit=20000",
    "BUDGET id=m3 category=fun limit=20000",
    "SPEND id=m1 category=fun amount=4000",
    "SPEND id=m2 category=fun amount=9000",
    "SPEND id=m3 category=fun amount=1000",
    "TOP n=2",
    "TOP n=2 category=fun",
    "TOP n=10",
    "EXIT",
], "Overall and category leaderboards with K truncation.")

add("10_func_budget_revision", "functional", [
    "REGISTER id=rev name=Rev income=250000 savings=700",
    "BUDGET id=rev category=food limit=40000",
    "SPEND id=rev category=food amount=35000",
    "BUDGET id=rev category=food limit=30000",
    "BUDGET id=rev category=housing limit=90000",
    "SPEND id=rev category=housing amount=90000",
    "REPORT id=rev",
    "ROLLBACK id=rev steps=1",
    "REPORT id=rev",
    "EXIT",
], "Envelope revisions, overspend and cross-command recovery.")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "EXIT",
], "Blank lines and clean termination with no output.")

add("12_edge_thresholds", "boundary", [
    "REGISTER id=e name=Edge income=100000 savings=0",
    "BUDGET id=e category=x limit=10000",
    "SPEND id=e category=x amount=8999",
    "SPEND id=e category=x amount=1",
    "SPEND id=e category=x amount=1000",
    "SPEND id=e category=x amount=1",
    "BUDGET id=e category=zero limit=0",
    "SPEND id=e category=zero amount=1",
    "FILTER category=x min=10001 max=10001 sort=spent",
    "REPORT id=e",
    "EXIT",
], "Exact comparison sweeps at zero, limit and 9000 bps.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=bad1 name=Bad income=0 savings=0",
    "REGISTER id=bad2 name=Bad income=-1 savings=0",
    "REGISTER id=bad3 name=Bad income=100 savings=10001",
    "REGISTER id=big name=Big income=1000000000 savings=10000",
    "BUDGET id=big category=free limit=0",
    "BUDGET id=big category=bad limit=-1",
    "SPEND id=big category=free amount=0",
    "SPEND id=big category=free amount=-5",
    "REPORT id=big",
    "TOP n=0",
    "EXIT",
], "Maximum income, zero limits and negative rejection.")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER id=one name=One income=12345 savings=3333",
    "REPORT id=one",
    "REGISTER id=x2 name=Two income=100000 savings=0",
    "REGISTER id=x1 name=OneTie income=100000 savings=0",
    "BUDGET id=x1 category=z limit=5000",
    "BUDGET id=x2 category=z limit=5000",
    "SPEND id=x1 category=z amount=5000",
    "SPEND id=x2 category=z amount=5000",
    "TOP n=1",
    "FILTER category=z sort=id order=desc",
    "EXIT",
], "Empty-profile report plus exact tie behavior.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER id=first name=First income=100000 savings=0",
    "",
    "quit",
    "REGISTER id=late name=Late income=100000 savings=0",
    "REPORT id=first",
    "EXIT",
], "Case-insensitive early termination stops all later commands.")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "REGISTER id=flow name=Flow income=100000 savings=0",
    "REGISTER id=flow name=Again income=1 savings=0",
    "FILTER category=none min=0 max=1",
    "BUDGET id=flow category=ok limit=1000",
    "SPEND id=flow category=ok amount=500",
    "re:port id=flow",
    "REPORT id=flow",
    "   ",
    "EXIT",
], "Blank-line continuation, rejection recovery and mixed command case.")

add("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "REGISTER id=u name=U income=abc savings=0",
    "REGISTER id=u name=U income=100 savings=20000",
    "REGISTER id=u name=U income=100",
    "REGISTER id=u name=U income=100 savings=0 extra=1",
    "BUDGET id=u category=food limit=10",
    "REGISTER id=u name=U income=100 savings=0",
    "BUDGET id=u category=food limit=10",
    "SPEND id=u category=rent amount=1",
    "ROLLBACK id=u steps=1",
    "ROLLBACK id=u steps=2",
    "FILTER category=food min=10 max=5",
    "FILTER category=food sort=bad",
    "TOP n=0",
    "EXIT extra",
], "Syntax, type, range, domain and command failures.")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER id=a name=A income=50000 savings=100",
    "REGISTER id=a name=Duplicate income=1 savings=0",
    "BUDGET id=missing category=food limit=1000",
    "BUDGET id=a category=food limit=1000",
    "SPEND id=a category=rent amount=10",
    "SPEND id=a category=food amount=999",
    "ROLLBACK id=a steps=99",
    "ROLLBACK id=a steps=1",
    "REPORT id=missing",
    "REPORT id=a",
    "FILTER category=food min=0 max=999 sort=spent",
    "EXIT",
], "Failures are isolated and each valid recovery is applied.")

# Deterministic scale workload: 35 profiles, 140 envelopes and 315 spends.
scale = []
users = ["s%02d" % i for i in range(1, 36)]
cats = ["C0", "C1", "C2", "C3"]
for i, uid in enumerate(users):
    scale.append("REGISTER id={} name=Scale{} income={} savings={}".format(
        uid, i, 500000 + i * 1000, i * 100 % 10000))
for i, uid in enumerate(users):
    for j, cat in enumerate(cats):
        scale.append("BUDGET id={} category={} limit={}".format(
            uid, cat, 30000 + i * 100 + j * 1000))
for round_no in range(9):
    for i, uid in enumerate(users):
        cat = cats[(round_no + i) % 4]
        amount = 1000 + (i * 37 + round_no * 11) % 4000
        scale.append("SPEND id={} category={} amount={}".format(uid, cat, amount))
for i in range(40):
    scale.append("REPORT id=" + users[i % len(users)])
for i in range(20):
    cat = cats[i % 4]
    scale.append("FILTER category={} min={} max=20000 sort={} order={}".format(
        cat, i * 100, ["spent", "budget", "id", "name"][i % 4],
        ["asc", "desc"][i % 2]))
for i in range(10):
    scale.append("TOP n={} category={}".format(1 + i % 10, cats[i % 4]))
for i in range(12):
    scale.append("ROLLBACK id={} steps={}".format(users[i], 1 + i % 2))
scale.append("EXIT")
assert 500 <= len(scale) <= 800, len(scale)
add("19_stress_scale", "stress", scale,
    "Deterministic 572-command mixed workload.", 4000)

# Adversarial churn keeps mutation depth bookkeeping so most commands succeed.
churn = []
cu = ["h%02d" % i for i in range(1, 25)]
depth = {uid: 0 for uid in cu}
for i, uid in enumerate(cu):
    churn.append("REGISTER id={} name=Churn{} income={} savings={}".format(
        uid, i, 200000 + i * 5000, i * 200 % 10000))
    for j, cat in enumerate(cats[:3]):
        churn.append("BUDGET id={} category={} limit={}".format(
            uid, cat, 20000 + i * 100 + j * 500))
        depth[uid] += 1
for round_no in range(60):
    uid = cu[rng.randrange(len(cu))]
    cat = cats[rng.randrange(3)]
    choice = rng.randrange(6)
    if choice == 0:
        churn.append("BUDGET id={} category={} limit={}".format(
            uid, cat, 15000 + rng.randrange(40000)))
        depth[uid] += 1
    elif choice == 1:
        churn.append("SPEND id={} category={} amount={}".format(
            uid, cat, 100 + rng.randrange(6000)))
        depth[uid] += 1
    elif choice == 2 and depth[uid] > 0:
        steps = 1 + rng.randrange(min(3, depth[uid]))
        churn.append("ROLLBACK id={} steps={}".format(uid, steps))
        depth[uid] -= steps
    elif choice == 3:
        churn.append("FILTER category={} min={} max=50000 sort=spent order=desc".format(
            cat, rng.randrange(5) * 1000))
    elif choice == 4:
        churn.append("TOP n={} category={}".format(1 + rng.randrange(8), cat))
    else:
        churn.append("REPORT id=" + uid)
for uid in cu:
    churn.append("REPORT id=" + uid)
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create, revise, spend, rollback and query churn.", 4000)

(ROOT / "manifest.json").write_text(json.dumps({
    "schema_version": "2.0", "task_id": "p374_budgetoptimizerplus",
    "default_timeout_ms": 2000, "float_tol": None, "cases": manifest,
}, indent=2) + "\n", encoding="utf-8")
print("generated", len(manifest), "cases")
