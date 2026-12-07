"""Deterministic Street Racers case generator (fixed seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777


def command_case(cid, tag, description, lines):
    body = "\n".join(lines) + "\n"
    (CASES / (cid + ".in")).write_text(body, encoding="utf-8")
    return {
        "id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    }


def base_cases():
    cases = []
    cases.append(command_case(
        "01_smoke_basic", "smoke", "INIT, one REGISTER, STATS, EXIT",
        ["INIT max=4",
         "REGISTER id=neo crew=vanta class=stock speed=60 handling=55 nitro=40",
         "STATS",
         "EXIT"]))
    cases.append(command_case(
        "02_smoke_workflow", "smoke", "Two-car garage, runs, leaderboard, undo",
        ["INIT max=6",
         "REGISTER id=apex crew=night class=tuner speed=78 handling=70 nitro=66",
         "REGISTER id=torque crew=iron class=muscle speed=92 handling=58 nitro=48",
         "RUN id=apex route=city traffic=2 heat=3",
         "RUN id=torque route=highway traffic=1 heat=5",
         "STANDINGS limit=3",
         "UNDO",
         "STATS class=all",
         "EXIT"]))
    cases.append(command_case(
        "03_func_register_tune", "functional", "Register and stat tuning with clamping",
        ["INIT max=8",
         "REGISTER id=r1 crew=neon class=stock speed=60 handling=44 nitro=55",
         "TUNE id=r1 stat=speed delta=20",
         "TUNE id=r1 stat=speed delta=-20",
         "TUNE id=r1 stat=handling delta=-20",
         "TUNE id=r1 stat=nitro delta=20",
         "TUNE id=r1 stat=nitro delta=20",
         "STANDINGS class=stock"]))
    cases.append(command_case(
        "04_func_run_routes", "functional", "Same car across all three route formulas",
        ["INIT max=4",
         "REGISTER id=route crew=map class=tuner speed=75 handling=68 nitro=60",
         "RUN id=route route=city traffic=0 heat=0",
         "RUN id=route route=highway traffic=2 heat=2",
         "RUN id=route route=alley traffic=4 heat=1",
         "STANDINGS sort=best"]))
    cases.append(command_case(
        "05_func_undo_chain", "functional", "Nested register, tune and run rollback chain",
        ["INIT max=5",
         "REGISTER id=a crew=x class=stock speed=50 handling=50 nitro=50",
         "TUNE id=a stat=speed delta=5",
         "RUN id=a route=city traffic=1 heat=1",
         "REGISTER id=b crew=y class=tuner speed=70 handling=70 nitro=70",
         "RUN id=b route=alley traffic=2 heat=2",
         "UNDO",
         "UNDO",
         "STANDINGS",
         "UNDO",
         "UNDO",
         "STATS"]))
    cases.append(command_case(
        "06_func_standings_sort", "functional", "Class filter, minimum, limit and id ties",
        ["INIT max=8",
         "REGISTER id=ba crew=a class=muscle speed=75 handling=60 nitro=50",
         "REGISTER id=ab crew=b class=muscle speed=75 handling=60 nitro=50",
         "REGISTER id=cc crew=c class=tuner speed=75 handling=60 nitro=50",
         "RUN id=ba route=highway traffic=0 heat=0",
         "RUN id=ab route=highway traffic=0 heat=0",
         "RUN id=cc route=city traffic=0 heat=0",
         "STANDINGS class=muscle sort=id limit=2",
         "STANDINGS sort=best limit=3",
         "STANDINGS sort=runs min=200 limit=5",
         "STANDINGS class=stock"]))
    cases.append(command_case(
        "07_func_stats_class", "functional", "Class-partitioned integer statistics",
        ["INIT max=8",
         "REGISTER id=s1 crew=a class=stock speed=50 handling=60 nitro=40",
         "REGISTER id=s2 crew=a class=stock speed=80 handling=55 nitro=70",
         "REGISTER id=m1 crew=b class=muscle speed=95 handling=50 nitro=60",
         "RUN id=s1 route=city traffic=0 heat=0",
         "RUN id=s2 route=highway traffic=1 heat=1",
         "RUN id=m1 route=highway traffic=0 heat=0",
         "RUN id=s1 route=alley traffic=3 heat=2",
         "STATS",
         "STATS class=stock",
         "STATS class=muscle",
         "STATS class=tuner"]))
    cases.append(command_case(
        "08_func_bust_policy", "functional", "Both enforcement branches and clean escapes",
        ["INIT max=8",
         "REGISTER id=low crew=x class=muscle speed=70 handling=59 nitro=70",
         "REGISTER id=edge crew=x class=muscle speed=70 handling=60 nitro=70",
         "REGISTER id=fast crew=y class=tuner speed=85 handling=70 nitro=50",
         "REGISTER id=near crew=y class=tuner speed=84 handling=70 nitro=50",
         "RUN id=low route=city traffic=0 heat=8",
         "RUN id=edge route=city traffic=0 heat=8",
         "RUN id=fast route=alley traffic=7 heat=0",
         "RUN id=near route=alley traffic=7 heat=0",
         "STANDINGS sort=total",
         "STATS"]))
    cases.append(command_case(
        "09_func_capacity_reset", "functional", "Capacity rejection and INIT world reset",
        ["INIT max=1",
         "REGISTER id=only crew=x class=stock speed=40 handling=40 nitro=40",
         "REGISTER id=extra crew=x class=stock speed=40 handling=40 nitro=40",
         "RUN id=only route=city traffic=0 heat=0",
         "STATS",
         "INIT max=3",
         "REGISTER id=fresh crew=z class=tuner speed=99 handling=88 nitro=77",
         "STANDINGS"]))
    cases.append(command_case(
        "10_func_cross_command", "functional", "Interleaved state, queries and rollback",
        ["INIT max=4",
         "REGISTER id=x crew=a class=tuner speed=82 handling=74 nitro=66",
         "RUN id=x route=highway traffic=2 heat=3",
         "TUNE id=x stat=nitro delta=8",
         "RUN id=x route=alley traffic=1 heat=2",
         "UNDO",
         "STANDINGS sort=total",
         "TUNE id=x stat=handling delta=6",
         "RUN id=x route=city traffic=4 heat=6",
         "STATS class=tuner",
         "UNDO",
         "STATS class=tuner"]))
    return cases


def boundary_cases():
    cases = []
    cases.append(command_case(
        "11_edge_empty", "boundary", "Blank input, empty garage queries and empty undo",
        ["", "INIT max=1", "", "STANDINGS", "STATS", "UNDO", "EXIT"]))
    cases.append(command_case(
        "12_edge_thresholds", "boundary", "Exact heat, handling, traffic and speed cutoffs",
        ["INIT max=8",
         "REGISTER id=h59 crew=t class=muscle speed=70 handling=59 nitro=70",
         "REGISTER id=h60 crew=t class=muscle speed=70 handling=60 nitro=70",
         "REGISTER id=a85 crew=t class=tuner speed=85 handling=70 nitro=50",
         "REGISTER id=a84 crew=t class=tuner speed=84 handling=70 nitro=50",
         "RUN id=h59 route=city traffic=0 heat=8",
         "RUN id=h60 route=city traffic=0 heat=8",
         "RUN id=a85 route=alley traffic=7 heat=0",
         "RUN id=a84 route=alley traffic=7 heat=0",
         "RUN id=h60 route=alley traffic=10 heat=10",
         "TUNE id=h60 stat=handling delta=-20",
         "RUN id=h60 route=city traffic=0 heat=8"]))
    cases.append(command_case(
        "13_edge_zero_neg_extremes", "boundary", "Zero stats, negative deltas and extreme inputs",
        ["INIT max=2",
         "REGISTER id=zero crew=z class=stock speed=0 handling=0 nitro=0",
         "TUNE id=zero stat=speed delta=-20",
         "TUNE id=zero stat=handling delta=0",
         "TUNE id=zero stat=nitro delta=20",
         "RUN id=zero route=city traffic=10 heat=10",
         "RUN id=zero route=alley traffic=10 heat=10",
         "REGISTER id=full crew=f class=muscle speed=100 handling=100 nitro=100",
         "RUN id=full route=highway traffic=0 heat=0",
         "STANDINGS min=10000",
         "STATS"]))
    cases.append(command_case(
        "14_edge_single_and_ties", "boundary", "Single-car leaders and exact multi-key ties",
        ["INIT max=5",
         "REGISTER id=aa crew=s class=stock speed=60 handling=60 nitro=60",
         "REGISTER id=bb crew=s class=stock speed=60 handling=60 nitro=60",
         "REGISTER id=cc crew=s class=stock speed=60 handling=60 nitro=60",
         "RUN id=aa route=city traffic=2 heat=2",
         "RUN id=bb route=city traffic=2 heat=2",
         "RUN id=cc route=city traffic=2 heat=2",
         "STANDINGS sort=total limit=1",
         "STANDINGS sort=best",
         "STANDINGS sort=runs"]))
    cases.append(command_case(
        "15_edge_capacity", "boundary", "Maximum garage size and boundary tuning values",
        ["INIT max=2",
         "REGISTER id=one crew=a class=tuner speed=98 handling=97 nitro=96",
         "TUNE id=one stat=speed delta=20",
         "TUNE id=one stat=handling delta=-20",
         "TUNE id=one stat=nitro delta=0",
         "REGISTER id=two crew=b class=stock speed=1 handling=1 nitro=1",
         "REGISTER id=three crew=c class=stock speed=1 handling=1 nitro=1",
         "STANDINGS limit=20"]))
    return cases


def control_cases():
    cases = []
    cases.append(command_case(
        "16_cf_early_exits", "control_flow", "EXIT short-circuits trailing commands",
        ["INIT max=3",
         "REGISTER id=r crew=c class=tuner speed=80 handling=70 nitro=60",
         "RUN id=r route=city traffic=1 heat=1",
         "STANDINGS limit=1",
         "EXIT",
         "THIS must not execute",
         "RUN id=missing route=city traffic=0 heat=0"]))
    cases.append(command_case(
        "17_cf_branch_switches", "control_flow", "Alternating guard branches, errors and QUIT",
        ["INIT max=3",
         "REGISTER id=r crew=c class=tuner speed=80 handling=70 nitro=60",
         "RUN id=r route=alley traffic=1 heat=1",
         "TUNE id=r stat=handling delta=5",
         "RUN id=r route=alley traffic=7 heat=1",
         "TUNE id=none stat=speed delta=1",
         "STANDINGS class=all limit=1",
         "RUN id=r route=city traffic=0 heat=8",
         "STATS class=tuner",
         "QUIT",
         "STATS class=all"]))
    return cases


def error_cases():
    cases = []
    cases.append(command_case(
        "18_err_syntax_args", "error_handling", "Bad tokens, types, keys and ranges recover",
        ["INIT max=8",
         "REGISTER id=r1 crew=c class=stock speed=1 handling=1",
         "REGISTER id=r1 crew=c class=stock speed=1 handling=1 nitro=1 extra=2",
         "REGISTER id=r1 crew=c class=sedan speed=1 handling=1 nitro=1",
         "TUNE id=r1 stat=torque delta=4",
         "RUN id=r1 route=lava traffic=1 heat=1",
         "RUN id=r1 route=city traffic=11 heat=1",
         "STANDINGS limit=0",
         "STATS class=truck",
         "INIT max=33",
         "UNKNOWN",
         "=bar",
         "INIT max=8",
         "REGISTER id=ok crew=c class=stock speed=10 handling=10 nitro=10",
         "RUN id=ok route=city traffic=0 heat=0",
         "EXIT"]))
    cases.append(command_case(
        "19_err_domain_recovery", "error_handling", "Duplicates, missing ids, capacity and undo floor",
        ["INIT max=2",
         "UNDO",
         "REGISTER id=a crew=x class=muscle speed=70 handling=60 nitro=50",
         "REGISTER id=a crew=y class=stock speed=30 handling=30 nitro=30",
         "REGISTER id=b crew=x class=tuner speed=60 handling=60 nitro=60",
         "REGISTER id=c crew=x class=stock speed=20 handling=20 nitro=20",
         "TUNE id=zzz stat=speed delta=5",
         "TUNE id=a stat=speed delta=99",
         "RUN id=zzz route=city traffic=0 heat=0",
         "RUN id=a route=alley traffic=11 heat=0",
         "TUNE id=a stat=handling delta=10",
         "RUN id=a route=city traffic=2 heat=2",
         "UNDO",
         "UNDO",
         "STANDINGS limit=2"]))
    return cases


def stress_cases(rng):
    cases = []
    routes = ["city", "highway", "alley"]
    classes = ["stock", "muscle", "tuner"]
    regs = []
    for idx in range(8):
        regs.append("REGISTER id=s%d crew=crew%d class=%s speed=%d handling=%d nitro=%d"
                    % (idx, idx, classes[idx % 3], 40 + idx * 7, 35 + idx * 6, 30 + idx * 8))
    scale = ["INIT max=8"] + regs
    for i in range(600):
        rid = "s%d" % (i % 8)
        route = routes[(i * 5) % 3]
        traffic = (i * 3) % 11
        heat = (i * 7) % 11
        scale.append("RUN id=%s route=%s traffic=%d heat=%d" % (rid, route, traffic, heat))
    scale.extend(["STANDINGS sort=total limit=8", "STATS", "STATS class=tuner"])
    cases.append(command_case(
        "20_stress_scale", "stress", "600 deterministic runs plus aggregate queries", scale))

    churn = ["INIT max=8"] + regs
    for i in range(500):
        rid = "s%d" % (i % 8)
        pick = i % 7
        if pick == 0:
            churn.append("TUNE id=%s stat=%s delta=%d"
                         % (rid, ["speed", "handling", "nitro"][i % 3], (i % 9) - 4))
        elif pick in (1, 2, 3):
            churn.append("RUN id=%s route=%s traffic=%d heat=%d"
                         % (rid, routes[(i * 7) % 3], (i * 2) % 11, (i * 5) % 11))
        elif pick == 4:
            churn.append("UNDO")
        elif pick == 5:
            churn.append("STANDINGS class=%s sort=%s limit=%d"
                         % (["all", "stock", "muscle", "tuner"][i % 4],
                            ["total", "best", "runs", "id"][i % 4], 1 + i % 5))
        else:
            churn.append("STATS class=%s" % ["all", "stock", "muscle", "tuner"][i % 4])
    churn.extend(["STATS", "EXIT"])
    cases.append(command_case(
        "21_stress_adversarial_churn", "stress",
        "500 interleaved tune/run/undo/query cycles", churn))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    rng = random.Random(SEED)
    cases = base_cases() + boundary_cases() + control_cases() + error_cases()
    cases += stress_cases(rng)
    manifest = {
        "schema_version": "2.0", "task_id": "p003_street_racers",
        "default_timeout_ms": 2000, "float_tol": None, "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
