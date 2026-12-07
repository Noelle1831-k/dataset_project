"""Deterministic City Sprint case generator (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)
CASES_LIST = []


def add(case_id, tag, description, lines):
    """Record one case, normalizing input to a single trailing newline."""
    while lines and not lines[-1].strip():
        lines.pop()
    text = "\n".join(lines) + "\n"
    CASES_LIST.append({
        "id": case_id, "tag": tag, "description": description,
        "in_file": f"cases/{case_id}.in", "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0, "timeout_ms": 2000, "text": text,
    })


add("01_smoke_basic", "smoke", "Register two cars, sprint, inspect and report.", [
    "REGISTER id=alpha car=VIPER pace=90 grip=80",
    "REGISTER id=bravo car=PHANTOM pace=75 grip=95",
    "SPRINT id=alpha laps=2 traffic=20 weather=WET",
    "SPRINT id=bravo laps=3 traffic=45",
    "INSPECT id=alpha",
    "LEADERBOARD",
    "REPORT",
    "FILTER",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Penalty, rollback and report workflow.", [
    "REGISTER id=comet car=COMET pace=100 grip=100",
    "SPRINT id=comet laps=1 traffic=0 weather=DRY",
    "PENALTY id=comet points=20",
    "FILTER status=PENALTY",
    "LEADERBOARD metric=net k=2",
    "UNDO",
    "REPORT",
    "EXIT",
])
add("03_func_register_inspect", "functional", "Registration entity variants and inspection.", [
    "REGISTER id=viper1 car=VIPER pace=88 grip=61",
    "REGISTER id=phantom1 car=PHANTOM pace=70 grip=99",
    "REGISTER id=comet1 car=COMET pace=55 grip=72",
    "REGISTER id=titan1 car=TITAN pace=93 grip=44",
    "INSPECT id=viper1",
    "INSPECT id=phantom1",
    "INSPECT id=comet1",
    "INSPECT id=titan1",
    "FILTER car=COMET",
    "EXIT",
])
add("04_func_sprint_conditions", "functional", "Dry and wet sprint comparisons across laps.", [
    "REGISTER id=dry car=VIPER pace=80 grip=60",
    "REGISTER id=wet car=VIPER pace=80 grip=60",
    "SPRINT id=dry laps=3 traffic=40 weather=DRY",
    "SPRINT id=wet laps=3 traffic=40 weather=WET",
    "SPRINT id=dry laps=1 traffic=100 weather=WET",
    "SPRINT id=wet laps=8 traffic=0 weather=DRY",
    "INSPECT id=dry",
    "INSPECT id=wet",
    "REPORT",
    "EXIT",
])
add("05_func_penalty_ban", "functional", "Penalty accumulation, ban gate and counter recovery.", [
    "REGISTER id=rebel car=TITAN pace=85 grip=70",
    "REGISTER id=clean car=PHANTOM pace=70 grip=80",
    "SPRINT id=rebel laps=2 traffic=30",
    "PENALTY id=rebel points=50",
    "PENALTY id=rebel points=50",
    "SPRINT id=rebel laps=2 traffic=30",
    "INSPECT id=rebel",
    "PENALTY id=clean points=10",
    "SPRINT id=clean laps=1 traffic=5",
    "FILTER status=BANNED",
    "REPORT",
    "EXIT",
])
add("06_func_undo_chain", "functional", "Three-level rollback chain restores prior state.", [
    "REGISTER id=chain car=COMET pace=66 grip=77",
    "SPRINT id=chain laps=4 traffic=25 weather=WET",
    "PENALTY id=chain points=15",
    "UNDO",
    "INSPECT id=chain",
    "UNDO",
    "INSPECT id=chain",
    "UNDO",
    "INSPECT id=chain",
    "FILTER status=READY",
    "REPORT",
    "EXIT",
])
add("07_func_filter_predicates", "functional", "Combined status, car and net predicates.", [
    "REGISTER id=a1 car=VIPER pace=100 grip=100",
    "REGISTER id=b1 car=VIPER pace=60 grip=50",
    "REGISTER id=c1 car=COMET pace=80 grip=80",
    "REGISTER id=d1 car=TITAN pace=40 grip=40",
    "SPRINT id=a1 laps=1 traffic=0",
    "SPRINT id=b1 laps=4 traffic=70 weather=WET",
    "SPRINT id=c1 laps=2 traffic=20",
    "PENALTY id=b1 points=40",
    "FILTER status=RACED car=VIPER",
    "FILTER min_net=0",
    "FILTER min_net=500 car=VIPER",
    "FILTER car=COMET status=RACED",
    "REPORT",
    "EXIT",
])
add("08_func_leaderboard_metrics", "functional", "Net, best and runs leaderboards with limits.", [
    "REGISTER id=fast car=VIPER pace=95 grip=90",
    "REGISTER id=steady car=PHANTOM pace=80 grip=99",
    "REGISTER id=grinder car=COMET pace=70 grip=75",
    "SPRINT id=fast laps=1 traffic=10",
    "SPRINT id=steady laps=2 traffic=20 weather=WET",
    "SPRINT id=grinder laps=3 traffic=30",
    "SPRINT id=grinder laps=1 traffic=80 weather=WET",
    "PENALTY id=fast points=35",
    "LEADERBOARD metric=net k=3",
    "LEADERBOARD metric=best k=2",
    "LEADERBOARD metric=runs k=20",
    "EXIT",
])
add("09_func_ties_sorting", "functional", "Stable ID tie-breaks in listing and ranking.", [
    "REGISTER id=zeta car=COMET pace=50 grip=50",
    "REGISTER id=beta car=COMET pace=50 grip=50",
    "REGISTER id=alpha car=COMET pace=50 grip=50",
    "REGISTER id=gamma car=COMET pace=50 grip=50",
    "SPRINT id=gamma laps=1 traffic=10",
    "SPRINT id=beta laps=1 traffic=10",
    "SPRINT id=zeta laps=1 traffic=10",
    "SPRINT id=alpha laps=1 traffic=10",
    "FILTER car=COMET",
    "LEADERBOARD metric=net k=4",
    "LEADERBOARD metric=best k=4",
    "LEADERBOARD metric=runs k=4",
    "EXIT",
])
add("10_func_cross_state", "functional", "Cross-command state after penalties and rollback.", [
    "REGISTER id=solo car=TITAN pace=0 grip=0",
    "SPRINT id=solo laps=8 traffic=100 weather=WET",
    "PENALTY id=solo points=45",
    "SPRINT id=solo laps=1 traffic=0",
    "UNDO",
    "PENALTY id=solo points=5",
    "FILTER",
    "LEADERBOARD metric=net k=5",
    "UNDO",
    "INSPECT id=solo",
    "REPORT",
    "EXIT",
])
add("11_edge_empty", "boundary", "Empty registry queries and empty journal.", [
    "",
    "FILTER",
    "FILTER status=READY",
    "LEADERBOARD metric=net k=1",
    "LEADERBOARD metric=best k=20",
    "REPORT",
    "UNDO",
    "INSPECT id=ghost",
    "EXIT",
])
add("12_edge_thresholds", "boundary", "Exact pace, wet, penalty and ban thresholds.", [
    "REGISTER id=zero car=TITAN pace=0 grip=0",
    "REGISTER id=max car=VIPER pace=100 grip=100",
    "REGISTER id=mid car=PHANTOM pace=50 grip=50",
    "SPRINT id=zero laps=8 traffic=100 weather=WET",
    "SPRINT id=max laps=1 traffic=0 weather=DRY",
    "SPRINT id=max laps=8 traffic=100 weather=WET",
    "PENALTY id=max points=50",
    "PENALTY id=max points=49",
    "INSPECT id=max",
    "PENALTY id=max points=1",
    "SPRINT id=max laps=1 traffic=0",
    "FILTER status=BANNED",
    "LEADERBOARD metric=best k=20",
    "REPORT",
    "EXIT",
])
add("13_edge_zero_neg_extremes", "boundary", "Zero values, negative net and extreme min_net.", [
    "REGISTER id=comet car=COMET pace=0 grip=0",
    "REGISTER id=titan car=TITAN pace=0 grip=0",
    "SPRINT id=comet laps=8 traffic=100 weather=WET",
    "PENALTY id=comet points=50",
    "PENALTY id=comet points=50",
    "SPRINT id=titan laps=8 traffic=100 weather=WET",
    "SPRINT id=titan laps=1 traffic=0",
    "FILTER min_net=-1000000000",
    "FILTER min_net=999",
    "LEADERBOARD metric=net k=2",
    "LEADERBOARD metric=runs k=1",
    "REPORT",
    "EXIT",
])
add("14_edge_single_and_ties", "boundary", "Single-racer leaderboard plus four-way ties.", [
    "REGISTER id=single car=PHANTOM pace=100 grip=100",
    "LEADERBOARD metric=net k=1",
    "LEADERBOARD metric=best k=1",
    "SPRINT id=single laps=1 traffic=0",
    "REGISTER id=tie4 car=VIPER pace=90 grip=90",
    "REGISTER id=tie1 car=VIPER pace=90 grip=90",
    "REGISTER id=tie3 car=VIPER pace=90 grip=90",
    "REGISTER id=tie2 car=VIPER pace=90 grip=90",
    "SPRINT id=tie3 laps=1 traffic=20",
    "SPRINT id=tie1 laps=1 traffic=20",
    "SPRINT id=tie4 laps=1 traffic=20",
    "SPRINT id=tie2 laps=1 traffic=20",
    "LEADERBOARD metric=best k=5",
    "FILTER car=VIPER",
    "EXIT",
])
add("15_cf_early_exits", "control_flow", "QUIT stops the loop before trailing commands.", [
    "REGISTER id=lastcar car=COMET pace=90 grip=90",
    "SPRINT id=lastcar laps=2 traffic=10",
    "QUIT",
    "REGISTER id=ghost car=VIPER pace=100 grip=100",
    "REPORT",
])
add("16_cf_loop_continue_break", "control_flow", "Blank lines, guarded bad EXIT and later work.", [
    "",
    "REGISTER id=guard car=PHANTOM pace=88 grip=88",
    "",
    "EXIT bogus=1",
    "SPRINT id=guard laps=2 traffic=44 weather=WET",
    "FILTER status=RACED",
    "LEADERBOARD metric=best k=1",
    "",
    "REGISTER id=after car=TITAN pace=10 grip=10",
    "REPORT",
    "EXIT",
    "",
])
add("17_err_syntax_args", "error_handling", "Syntax, type and argument validation then recovery.", [
    "REGISTER id= car=VIPER pace=10 grip=10",
    "REGISTER id=x car=VIPER pace=10 grip=10 extra",
    "REGISTER id=x id=y car=VIPER pace=10 grip=10",
    "REGISTER id=x car=JET pace=10 grip=10",
    "REGISTER id=UPPER car=VIPER pace=10 grip=10",
    "REGISTER id=x car=VIPER pace=ten grip=10",
    "REGISTER id=x car=VIPER pace=101 grip=10",
    "REGISTER car=VIPER pace=10 grip=10",
    "REGISTER id=x car=VIPER pace=10 grip=10 junk=2",
    "WARP",
    "REGISTER id=good car=VIPER pace=10 grip=10",
    "INSPECT id=good",
    "EXIT",
])
add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.", [
    "REGISTER id=alpha car=COMET pace=70 grip=70",
    "SPRINT id=ghost laps=1 traffic=1",
    "REGISTER id=alpha car=VIPER pace=50 grip=50",
    "PENALTY id=alpha points=50",
    "PENALTY id=alpha points=50",
    "SPRINT id=alpha laps=1 traffic=0",
    "INSPECT id=alpha",
    "REGISTER id=bravo car=VIPER pace=80 grip=80",
    "SPRINT id=bravo laps=2 traffic=20",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "INSPECT id=alpha",
    "REPORT",
    "EXIT",
])

ids = [f"car{i:02d}" for i in range(20)]
regs = []
for index, racer_id in enumerate(ids):
    car = ["VIPER", "PHANTOM", "COMET", "TITAN"][index % 4]
    regs.append(f"REGISTER id={racer_id} car={car} pace={RNG.randint(0, 100)} grip={RNG.randint(0, 100)}")
scale = regs[:]
for index in range(520):
    racer_id = RNG.choice(ids)
    if index % 20 == 0:
        scale.append(f"PENALTY id={racer_id} points={RNG.randint(1, 5)}")
    elif index % 11 == 0:
        metric = RNG.choice(["net", "best", "runs"])
        scale.append(f"FILTER status={RNG.choice(['READY', 'RACED', 'PENALTY', 'BANNED'])}")
        scale.append(f"LEADERBOARD metric={metric} k={RNG.randint(1, 10)}")
    else:
        scale.append(f"SPRINT id={racer_id} laps={RNG.randint(1, 8)} "
                     f"traffic={RNG.randint(0, 100)} weather={RNG.choice(['DRY', 'WET'])}")
    if index % 100 == 0:
        scale.append("REPORT")
        scale.append(f"INSPECT id={RNG.choice(ids)}")
scale.extend(["UNDO", "UNDO", "REPORT", "LEADERBOARD metric=net k=20", "EXIT"])
add("19_stress_scale", "stress", "Six hundred deterministic commands across twenty racers.", scale)

churn_ids = [f"r{i:03d}" for i in range(24)]
churn = [f"REGISTER id={racer_id} car={['VIPER','PHANTOM','COMET','TITAN'][i % 4]} "
         f"pace={RNG.randint(0,100)} grip={RNG.randint(0,100)}" for i, racer_id in enumerate(churn_ids[:12])]
for index in range(420):
    choice = RNG.randint(0, 99)
    racer_id = RNG.choice(churn_ids[:20])
    if choice < 35:
        churn.append(f"SPRINT id={racer_id} laps={RNG.randint(1,8)} traffic={RNG.randint(0,100)} "
                     f"weather={RNG.choice(['DRY','WET'])}")
    elif choice < 55:
        churn.append(f"PENALTY id={racer_id} points={RNG.randint(1,50)}")
    elif choice < 70:
        churn.append(f"FILTER status={RNG.choice(['READY','RACED','PENALTY','BANNED'])}")
    elif choice < 80:
        churn.append(f"LEADERBOARD metric={RNG.choice(['net','best','runs'])} k={RNG.randint(1,20)}")
    elif choice < 88:
        churn.append(f"INSPECT id={RNG.choice(churn_ids[:20])}")
    elif choice < 96:
        churn.append("REPORT")
    else:
        churn.append("UNDO")
    if index % 60 == 59:
        churn.append(f"REGISTER id={RNG.choice(churn_ids[12:])} car={RNG.choice(['VIPER','PHANTOM','COMET','TITAN'])} "
                     f"pace={RNG.randint(0,100)} grip={RNG.randint(0,100)}")
churn.extend(["FILTER", "LEADERBOARD metric=best k=20", "REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress", "Interleaved create, update, penalty, rollback and query cycles.", churn)


def write_all():
    """Write every input plus the manifest consumed by the runner."""
    os.makedirs(CASES, exist_ok=True)
    manifest_cases = []
    for case in CASES_LIST:
        path = os.path.join(CASES, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest_cases.append({key: case[key] for key in (
            "id", "tag", "in_file", "out_file", "expected_exit_code", "timeout_ms", "description")})
    manifest = {"schema_version": "2.0", "task_id": "p002_city_sprint",
                "default_timeout_ms": 2000, "float_tol": None,
                "cases": manifest_cases}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print(f"generated {len(CASES_LIST)} cases")


if __name__ == "__main__":
    write_all()
