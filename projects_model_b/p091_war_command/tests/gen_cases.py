"""Deterministic test-corpus generator for the War Command engine."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
TYPES = ("infantry", "cavalry", "artillery")
STATUSES = ("garrison", "marching", "fortified", "engaged")
ENTRIES = []


def add_case(cid, tag, description, lines):
    """Write one .in file and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    name = cid + ".in"
    (CASES / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def deploy(uid, kind, power, upkeep, sector):
    return f"DEPLOY id={uid} type={kind} power={power} upkeep={upkeep} sector={sector}"


def build_churn(count, capacity, supply):
    """Generate a bounded mix of valid mutations and occasional stale queries."""
    lines = [f"INIT supply={supply} capacity={capacity}"]
    active = []
    next_id = 1
    for step in range(count):
        roll = RNG.randint(0, 99)
        if roll < 34 and len(active) < capacity:
            uid = f"s{next_id:03d}"
            kind = TYPES[(next_id + step) % len(TYPES)]
            power = 5 + ((next_id * 17 + step * 3) % 95)
            upkeep = 1 + ((next_id + step) % 9)
            sector = "s" + str((step + next_id) % 7)
            lines.append(deploy(uid, kind, power, upkeep, sector))
            active.append(uid)
            next_id += 1
        elif roll < 63 and active:
            uid = active[RNG.randrange(len(active))]
            lines.append(f"ORDER id={uid} action={RNG.choice(('march', 'fortify', 'rally'))}"
                         + (f" sector=s{RNG.randrange(7)}" if RNG.random() < 0.5 else ""))
        elif roll < 73 and active:
            uid = active.pop(RNG.randrange(len(active)))
            lines.append(f"ORDER id={uid} action=disband")
        elif roll < 82:
            lines.append(f"ROLLBACK steps={RNG.randint(1, 9)}")
        elif roll < 94:
            filters = []
            if RNG.random() < 0.45:
                filters.append("type=" + RNG.choice(TYPES))
            if RNG.random() < 0.35:
                filters.append("status=" + RNG.choice(STATUSES))
            filters.append("sort=" + RNG.choice(("id", "power", "upkeep")))
            filters.append("order=" + RNG.choice(("asc", "desc")))
            filters.append(f"limit={RNG.randint(1, 10)}")
            lines.append("FRONT " + " ".join(filters))
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


add_case("01_smoke_basic", "smoke", "Initialize, deploy two units, and inspect state.", [
    "INIT supply=120 capacity=6",
    deploy("a1", "infantry", 30, 4, "north"),
    deploy("a2", "cavalry", 40, 8, "east"),
    "REPORT",
    "FRONT sort=power order=desc",
    "EXIT",
])

add_case("02_smoke_workflow", "smoke", "Short campaign with movement, fortification, and rally.", [
    "INIT supply=200 capacity=5",
    deploy("w1", "infantry", 20, 5, "north"),
    deploy("w2", "artillery", 35, 9, "east"),
    "ORDER id=w1 action=march sector=center",
    "ORDER id=w2 action=fortify",
    "ORDER id=w1 action=rally",
    "ORDER id=w2 action=disband",
    "REPORT",
    "EXIT",
])

add_case("03_func_init_deploy", "functional", "Reinitialization, duplicate ids, and capacity pressure.", [
    "INIT supply=50 capacity=2",
    deploy("b1", "infantry", 10, 2, "north"),
    "FRONT sort=id",
    "INIT supply=80 capacity=3",
    deploy("b2", "cavalry", 22, 4, "east"),
    deploy("b2", "cavalry", 23, 5, "west"),
    deploy("b3", "artillery", 30, 6, "south"),
    deploy("b4", "infantry", 12, 1, "center"),
    "REPORT",
    "EXIT",
])

add_case("04_func_orders", "functional", "Every ORDER branch and resulting status transitions.", [
    "INIT supply=150 capacity=8",
    deploy("o1", "infantry", 18, 3, "north"),
    deploy("o2", "cavalry", 28, 5, "east"),
    deploy("o3", "artillery", 40, 7, "south"),
    deploy("o4", "infantry", 15, 2, "west"),
    "ORDER id=o1 action=march sector=center",
    "ORDER id=o2 action=fortify",
    "ORDER id=o3 action=rally",
    "ORDER id=o4 action=disband",
    "ORDER id=o3 action=march sector=north",
    "ORDER id=o2 action=rally",
    "REPORT",
    "FRONT sort=id order=asc",
    "EXIT",
])

add_case("05_func_front_filters", "functional", "Filter combinations, sorting directions, and limits.", [
    "INIT supply=300 capacity=10",
    deploy("f1", "infantry", 50, 4, "north"),
    deploy("f2", "infantry", 20, 2, "north"),
    deploy("f3", "cavalry", 50, 6, "east"),
    deploy("f4", "artillery", 10, 8, "south"),
    deploy("f5", "cavalry", 35, 3, "north"),
    "ORDER id=f1 action=fortify",
    "ORDER id=f3 action=march sector=north",
    "FRONT type=infantry sort=power order=desc",
    "FRONT status=fortified",
    "FRONT sector=north min_power=30 sort=power order=asc limit=2",
    "FRONT type=artillery min_power=11",
    "FRONT sort=upkeep order=asc limit=3",
    "FRONT sort=id order=desc limit=2",
    "EXIT",
])

add_case("06_func_battle", "functional", "Assaults with defender bonus, fortification, and attrition.", [
    "INIT supply=220 capacity=8",
    deploy("c1", "infantry", 30, 3, "north"),
    deploy("c2", "cavalry", 30, 4, "east"),
    "ORDER id=c1 action=assault target=c2",
    "REPORT",
    deploy("c3", "artillery", 40, 5, "south"),
    deploy("c4", "infantry", 20, 3, "west"),
    "ORDER id=c4 action=fortify",
    "ORDER id=c3 action=assault target=c4",
    deploy("c5", "infantry", 20, 2, "center"),
    deploy("c6", "cavalry", 20, 4, "center"),
    "ORDER id=c6 action=fortify",
    "ORDER id=c5 action=assault target=c6",
    "FRONT sort=id",
    "REPORT",
    "EXIT",
])

add_case("07_func_rollback", "functional", "Snapshot chain, repeated rollback, and post-rollback mutation.", [
    "INIT supply=180 capacity=8",
    deploy("r1", "infantry", 20, 3, "north"),
    deploy("r2", "cavalry", 30, 5, "east"),
    deploy("r3", "artillery", 40, 7, "south"),
    "ORDER id=r1 action=march sector=center",
    "ORDER id=r2 action=fortify",
    "ORDER id=r3 action=disband",
    "ROLLBACK steps=1",
    "REPORT",
    "ROLLBACK steps=2",
    "FRONT sort=id",
    "ROLLBACK steps=1",
    "ORDER id=r1 action=rally",
    "REPORT",
    "EXIT",
])

add_case("08_func_report_metrics", "functional", "Mean, median, p90, max, and status counts.", [
    "INIT supply=260 capacity=8",
    deploy("m1", "infantry", 10, 1, "north"),
    deploy("m2", "cavalry", 20, 2, "east"),
    deploy("m3", "artillery", 30, 3, "south"),
    deploy("m4", "infantry", 40, 4, "west"),
    "REPORT",
    "ORDER id=m2 action=fortify",
    "ORDER id=m3 action=march sector=north",
    "ORDER id=m4 action=rally",
    "REPORT",
    "EXIT",
])

add_case("09_func_sort_ties", "functional", "Stable secondary ordering by id across equal keys.", [
    "INIT supply=240 capacity=9",
    deploy("t09", "infantry", 25, 3, "north"),
    deploy("t02", "cavalry", 25, 3, "north"),
    deploy("t07", "artillery", 25, 3, "north"),
    deploy("t01", "infantry", 40, 3, "north"),
    "FRONT sort=power order=desc",
    "FRONT sort=power order=asc",
    "FRONT sort=upkeep order=desc",
    "FRONT sort=id order=asc",
    "FRONT sort=id order=desc limit=2",
    "EXIT",
])

churn_lines = ["INIT supply=500 capacity=10"]
for n in range(1, 11):
    churn_lines.append(deploy(f"k{n:02d}", TYPES[n % 3], 10 + n * 3, 1 + n % 4, f"s{n % 4}"))
for step in range(18):
    uid = f"k{(step % 6) + 1:02d}"
    action = ("march", "fortify", "rally", "assault")[step % 4]
    if action == "march":
        churn_lines.append(f"ORDER id={uid} action=march sector=s{step % 3}")
    elif action == "assault":
        churn_lines.append(f"ORDER id={uid} action=assault target=k{((step + 2) % 6) + 1:02d}")
    else:
        churn_lines.append(f"ORDER id={uid} action={action}")
    if step % 5 == 0:
        churn_lines.append("FRONT sort=power order=desc limit=3")
    if step % 7 == 0:
        churn_lines.append("ROLLBACK steps=1")
churn_lines.extend(["REPORT", "FRONT sort=id", "EXIT"])
add_case("10_func_cross_state", "functional", "Cross-command state changes with battle and rollback interleaving.", churn_lines)

add_case("11_edge_empty", "boundary", "Zero units, blank input lines, and empty filters.", [
    "",
    "INIT supply=0 capacity=1",
    "REPORT",
    "FRONT",
    "FRONT min_power=0",
    "",
    "REPORT",
    "EXIT",
])

add_case("12_edge_thresholds", "boundary", "Exact capacity, supply, min_power, and limit boundaries.", [
    "INIT supply=10 capacity=2",
    deploy("e1", "infantry", 5, 5, "north"),
    "FRONT min_power=5",
    "FRONT min_power=6",
    "FRONT limit=1",
    deploy("e2", "cavalry", 5, 1, "east"),
    deploy("e3", "artillery", 5, 0, "south"),
    "FRONT min_power=5 sort=power limit=2",
    "ORDER id=e1 action=rally",
    "REPORT",
    "EXIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero upkeep, minimum power, negative inputs, and maximum power.", [
    "INIT supply=0 capacity=3",
    deploy("z1", "infantry", 1, 0, "a"),
    "FRONT min_power=0 limit=1000",
    deploy("z2", "cavalry", -1, 0, "a"),
    deploy("z3", "artillery", 9999, -1, "a"),
    "INIT supply=1000000 capacity=1000",
    deploy("z4", "artillery", 9999, 0, "zone_9"),
    "ORDER id=z4 action=rally",
    "FRONT min_power=9999",
    "REPORT",
    "EXIT",
])

add_case("14_edge_single_and_ties", "boundary", "One-unit reporting and self-target rejection.", [
    "INIT supply=9 capacity=1",
    deploy("solo", "infantry", 12, 9, "north"),
    "REPORT",
    "FRONT sort=power order=desc",
    "ORDER id=solo action=fortify",
    "ORDER id=solo action=assault target=solo",
    "ROLLBACK steps=1",
    "REPORT",
    "ROLLBACK steps=99",
    "EXIT",
])

add_case("15_cf_early_exits", "control_flow", "Guards before INIT and an early EXIT that stops the loop.", [
    "",
    "FRONT",
    "REPORT",
    deploy("x1", "infantry", 10, 1, "north"),
    "ORDER id=x1 action=march sector=east",
    "ROLLBACK steps=1",
    "INIT supply=20 capacity=2",
    deploy("x2", "cavalry", 10, 1, "east"),
    "EXIT",
    deploy("x3", "infantry", 99, 0, "ignored"),
    "REPORT",
])

add_case("16_cf_loop_continue_break", "control_flow", "Blank-line continuation, alternating errors, and QUIT.", [
    "",
    "INIT supply=90 capacity=4",
    "",
    deploy("l1", "infantry", 20, 2, "north"),
    "BOGUS",
    "ORDER id=l1 action=march sector=east",
    "ORDER",
    "ORDER id=l1 action=fortify",
    "FRONT sort=bogus",
    "REPORT",
    "FRONT status=fortified",
    "QUIT",
    "FRONT",
])

add_case("17_err_syntax_args", "error_handling", "Malformed verbs, tokens, duplicate keys, and unknown types.", [
    "INIT supply=10 capacity=2",
    "MOVE id=a",
    "DEPLOY id",
    "DEPLOY id=a type=infantry power=10 upkeep=1 sector=north extra=1",
    "INIT supply=10 capacity=2 supply=3",
    "ORDER id=a action=",
    "FRONT sort=bogus",
    "REPORT extra=1",
    deploy("a", "wizard", 10, 1, "north"),
    "ORDER id=a action=teleport",
    "FRONT type=wizard",
    "EXIT",
])

add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery and rollback.", [
    "INIT supply=6 capacity=2",
    deploy("g1", "infantry", 10, 4, "north"),
    deploy("g1", "infantry", 11, 1, "north"),
    deploy("g2", "cavalry", 10, 3, "east"),
    deploy("g3", "artillery", 10, 0, "south"),
    "ORDER id=ghost action=march sector=east",
    "ORDER id=g1 action=assault target=ghost",
    "ORDER id=g1 action=assault target=g1",
    "ROLLBACK steps=99",
    "FRONT",
    "ORDER id=g1 action=disband",
    "ROLLBACK steps=1",
    deploy("g2", "cavalry", 15, 2, "west"),
    "REPORT",
    "EXIT",
])

stress_lines = ["INIT supply=60000 capacity=30"]
active = []
next_id = 1
for step in range(600):
    roll = RNG.randint(0, 99)
    if roll < 36 and len(active) < 8:
        uid = f"p{next_id:03d}"
        kind = TYPES[(next_id + step) % 3]
        power = 1 + ((next_id * 29 + step * 7) % 400)
        upkeep = (next_id + step) % 6
        stress_lines.append(deploy(uid, kind, power, upkeep, f"r{(step + next_id) % 5}"))
        active.append(uid)
        next_id += 1
    elif roll < 60 and active:
        uid = active[RNG.randrange(len(active))]
        stress_lines.append(f"ORDER id={uid} action={RNG.choice(('march', 'fortify', 'rally'))}"
                            + (f" sector=r{RNG.randrange(5)}" if RNG.random() < 0.6 else ""))
    elif roll < 68 and active:
        uid = active.pop(RNG.randrange(len(active)))
        stress_lines.append(f"ORDER id={uid} action=disband")
    elif roll < 76:
        stress_lines.append(f"ROLLBACK steps={RNG.randint(1, 12)}")
    elif roll < 98:
        stress_lines.append(f"FRONT sort={RNG.choice(('power', 'id', 'upkeep'))} "
                            f"order={RNG.choice(('asc', 'desc'))} limit={RNG.randint(1, 8)}")
    else:
        stress_lines.append("REPORT")
stress_lines.append("EXIT")
add_case("19_stress_scale", "stress", "Six hundred deterministic mixed operations at scale.", stress_lines)

add_case("20_stress_adversarial_churn", "stress", "Interleaved create, update, remove, rollback, and query cycles.",
         build_churn(520, 12, 9000))

manifest = {
    "schema_version": "2.0",
    "task_id": "p091_war_command",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(ENTRIES)} cases")
