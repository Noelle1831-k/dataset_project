#!/usr/bin/env python3
"""Generate deterministic Model-B case inputs for Drift Rivals."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def case_01():
    return [
        "REGISTER id=AE86 car=AE86 power=220 control=80",
        "REGISTER id=S15 car=S15 power=300 control=70",
        "RUN id=AE86 points=500 combo=100 clean=1",
        "RUN id=S15 points=420 combo=80 clean=0",
        "LEADERBOARD",
        "STATS",
        "EXIT",
    ]


def case_02():
    return [
        "REGISTER id=NightOwl car=GT86 power=260 control=88",
        "RUN id=NightOwl points=640 combo=120 clean=1",
        "UPDATE id=NightOwl field=control value=94",
        "RUN id=NightOwl points=510 combo=60 clean=0",
        "LEADERBOARD top=2 car=GT86",
        "STATS",
        "REMOVE id=NightOwl",
        "ROLLBACK n=1",
        "STATS",
        "QUIT",
    ]


def case_03():
    return [
        "REGISTER id=ghost car=S15 power=250 control=80",
        "REGISTER id=ghost car=NOPE power=250 control=80",
        "REGISTER id=ghost car=S15 power=0 control=50",
        "REGISTER id=Wind car=S15 power=600 control=100",
        "REGISTER id=Wind car=S15 power=250 control=80",
        "REGISTER id=Mid car=RX7 power=1 control=1",
        "STATS",
    ]


def case_04():
    return [
        "RUN id=none points=100 combo=10 clean=1",
        "REGISTER id=Comet car=AE86 power=180 control=64",
        "RUN id=Comet points=100 combo=10 clean=2",
        "RUN id=Comet points=10000 combo=200 clean=1",
        "RUN id=Comet points=0 combo=0 clean=0",
        "RUN id=Comet points=333 combo=47 clean=1",
        "LEADERBOARD",
    ]


def case_05():
    return [
        "UPDATE id=none field=power value=200",
        "UPDATE id=none field=grip value=20",
        "REGISTER id=Raven car=SUPRA power=400 control=65",
        "UPDATE id=Raven field=power value=600",
        "UPDATE id=Raven field=control value=1",
        "RUN id=Raven points=777 combo=33 clean=1",
        "REMOVE id=missing",
        "REMOVE id=Raven",
        "LEADERBOARD",
        "STATS",
    ]


def case_06():
    return [
        "REGISTER id=Alpha car=AE86 power=250 control=80",
        "REGISTER id=Beta car=S15 power=300 control=75",
        "RUN id=Alpha points=600 combo=100 clean=1",
        "ROLLBACK n=1",
        "RUN id=Alpha points=600 combo=100 clean=1",
        "ROLLBACK n=2",
        "LEADERBOARD",
        "REGISTER id=Gamma car=RX7 power=200 control=60",
        "ROLLBACK n=4",
        "STATS",
    ]


def case_07():
    return [
        "REGISTER id=A car=AE86 power=200 control=50",
        "REGISTER id=B car=AE86 power=200 control=50",
        "REGISTER id=C car=AE86 power=200 control=50",
        "REGISTER id=D car=S15 power=500 control=90",
        "RUN id=A points=400 combo=50 clean=0",
        "RUN id=B points=400 combo=50 clean=0",
        "RUN id=C points=400 combo=50 clean=0",
        "RUN id=D points=400 combo=50 clean=0",
        "LEADERBOARD top=2",
        "LEADERBOARD top=100",
    ]


def case_08():
    return [
        "REGISTER id=LowA car=AE86 power=100 control=30",
        "REGISTER id=HighA car=AE86 power=500 control=90",
        "REGISTER id=LowB car=S15 power=120 control=40",
        "REGISTER id=HighB car=S15 power=550 control=95",
        "RUN id=LowA points=100 combo=10 clean=0",
        "RUN id=HighA points=900 combo=150 clean=1",
        "RUN id=LowB points=150 combo=20 clean=0",
        "RUN id=HighB points=1000 combo=180 clean=1",
        "LEADERBOARD car=AE86 min=200",
        "LEADERBOARD car=S15 min=200 top=1",
        "LEADERBOARD min=200 top=100",
    ]


def case_09():
    return [
        "STATS",
        "LEADERBOARD",
        "REGISTER id=P1 car=AE86 power=100 control=50",
        "REGISTER id=P2 car=AE86 power=200 control=50",
        "REGISTER id=P3 car=AE86 power=300 control=50",
        "REGISTER id=P4 car=AE86 power=400 control=50",
        "RUN id=P1 points=100 combo=0 clean=0",
        "RUN id=P2 points=200 combo=0 clean=0",
        "RUN id=P3 points=300 combo=0 clean=0",
        "RUN id=P4 points=500 combo=0 clean=1",
        "LEADERBOARD top=2",
        "STATS",
    ]


def case_10():
    return [
        "REGISTER id=One car=GT86 power=150 control=55",
        "REGISTER id=Two car=GT86 power=250 control=65",
        "REGISTER id=Three car=SUPRA power=350 control=75",
        "RUN id=One points=120 combo=30 clean=1",
        "RUN id=Two points=220 combo=40 clean=0",
        "RUN id=Three points=320 combo=50 clean=1",
        "UPDATE id=Two field=control value=99",
        "RUN id=Two points=500 combo=100 clean=1",
        "REMOVE id=One",
        "LEADERBOARD top=2",
        "ROLLBACK n=2",
        "STATS",
        "LEADERBOARD car=GT86",
        "EXIT",
    ]


def case_11():
    return ["", "   ", "STATS", "", "LEADERBOARD top=3", "EXIT", "REGISTER id=X car=AE86 power=1 control=1"]


def case_12():
    return [
        "REGISTER id=Min car=AE86 power=1 control=1",
        "REGISTER id=Max car=SUPRA power=600 control=100",
        "UPDATE id=Min field=power value=600",
        "UPDATE id=Max field=control value=1",
        "UPDATE id=Min field=power value=601",
        "UPDATE id=Max field=control value=0",
        "RUN id=Min points=0 combo=0 clean=0",
        "RUN id=Max points=10000 combo=200 clean=1",
        "LEADERBOARD top=1",
        "LEADERBOARD top=100 min=0",
        "LEADERBOARD top=0",
        "LEADERBOARD top=101",
    ]


def case_13():
    return [
        "REGISTER id=Neg car=AE86 power=-1 control=50",
        "REGISTER id=Neg car=AE86 power=1 control=-2",
        "UPDATE id=Neg field=power value=-9",
        "RUN id=Neg points=-1 combo=5 clean=0",
        "REGISTER id=Zero car=S15 power=1 control=10",
        "RUN id=Zero points=0 combo=200 clean=1",
        "UPDATE id=Zero field=power value=600",
        "RUN id=Zero points=9999 combo=0 clean=0",
        "LEADERBOARD min=-10",
        "STATS",
    ]


def case_14():
    return [
        "REGISTER id=T1 car=AE86 power=300 control=100",
        "REGISTER id=T2 car=AE86 power=300 control=100",
        "REGISTER id=T3 car=AE86 power=300 control=100",
        "REGISTER id=T4 car=AE86 power=300 control=100",
        "RUN id=T4 points=250 combo=100 clean=1",
        "RUN id=T1 points=250 combo=100 clean=1",
        "RUN id=T2 points=250 combo=100 clean=1",
        "RUN id=T3 points=250 combo=100 clean=1",
        "LEADERBOARD top=3",
        "LEADERBOARD car=SUPRA",
        "STATS",
    ]


def case_15():
    return [
        "REGISTER id=Early car=AE86 power=100 control=20",
        "RUN id=Early points=50 combo=0 clean=0",
        "EXIT",
        "REGISTER id=Ignored car=S15 power=500 control=90",
    ]


def case_16():
    lines = []
    for i in range(24):
        lines.extend(["", "   "])
        lines.append("REGISTER id=L{0} car=GT86 power={1} control={2}".format(i, 100 + i, 20 + i))
        lines.append("RUN id=L{0} points={1} combo={2} clean={3}".format(i, 40 + i, i % 50, i % 2))
        if i % 3 == 0:
            lines.append("ROLLBACK n=1")
        if i % 4 == 0:
            lines.append("REMOVE id=L{0}".format(i))
        if i % 5 == 0:
            lines.append("LEADERBOARD top=2")
    lines.append("STATS")
    return lines


def case_17():
    return [
        "BOGUS x=1",
        "REGISTER",
        "REGISTER id=Z car=S15 power=abc control=90",
        "REGISTER id=Z car=S15 power=90 control=90 extra=1",
        "REGISTER id=Z= car=S15 power=90 control=90",
        "RUN id=Z points=1 combo=1 clean=",
        "LEADERBOARD top=1 extra=2",
        "STATS junk=3",
        "REGISTER id=Z car=S15 power=90 control=90",
        "RUN id=Z points=1 combo=1 clean=",
        "REGISTER id=Y car=RX7 power=10 control=10",
        "LEADERBOARD",
        "STATS",
    ]


def case_18():
    return [
        "RUN id=missing points=10 combo=1 clean=0",
        "ROLLBACK n=1",
        "ROLLBACK n=0",
        "REGISTER id=Dup car=AE86 power=10 control=10",
        "REGISTER id=Dup car=AE86 power=10 control=10",
        "REGISTER id=BadCar car=boat power=10 control=10",
        "REGISTER id=BadPower car=AE86 power=0 control=10",
        "UPDATE id=missing field=power value=10",
        "UPDATE id=Dup field=car value=10",
        "REGISTER id=Good car=SUPRA power=600 control=100",
        "RUN id=Good points=250 combo=100 clean=1",
        "STATS",
        "ROLLBACK n=3",
        "LEADERBOARD",
        "STATS",
    ]


def case_19():
    lines = []
    for i in range(30):
        lines.append("REGISTER id=r{0} car={1} power={2} control={3}".format(
            i, ("AE86", "S15", "RX7", "GT86", "SUPRA")[i % 5], 60 + i * 10, 20 + i * 2))
    serial = 0
    for _ in range(600):
        pick = RNG.randrange(100)
        target = "r" + str(RNG.randrange(30))
        if pick < 45:
            lines.append("RUN id={0} points={1} combo={2} clean={3}".format(
                target, RNG.randrange(0, 10001), RNG.randrange(0, 201), RNG.randrange(0, 2)))
        elif pick < 65:
            field = "power" if RNG.randrange(2) == 0 else "control"
            value = RNG.randrange(1, 601) if field == "power" else RNG.randrange(1, 101)
            lines.append("UPDATE id={0} field={1} value={2}".format(target, field, value))
        elif pick < 75:
            lines.append("LEADERBOARD top={0}".format(RNG.randrange(1, 16)))
        elif pick < 80:
            lines.append("STATS")
        elif pick < 90:
            lines.append("ROLLBACK n={0}".format(RNG.randrange(1, 4)))
        elif pick < 96:
            lines.append("REMOVE id={0}".format(target))
        else:
            serial += 1
            lines.append("REGISTER id=s{0} car=S15 power={1} control={2}".format(
                serial, RNG.randrange(1, 601), RNG.randrange(1, 101)))
    lines.append("STATS")
    return lines


def case_20():
    lines = []
    for i in range(20):
        lines.append("REGISTER id=c{0} car={1} power={2} control={3}".format(
            i, ("AE86", "S15", "RX7", "GT86", "SUPRA")[i % 5], 100 + i * 7, 30 + i * 3))
    for tick in range(700):
        target = "c" + str(RNG.randrange(20))
        phase = tick % 7
        if phase == 0:
            lines.append("RUN id={0} points={1} combo={2} clean={3}".format(
                target, RNG.randrange(0, 10001), RNG.randrange(0, 201), RNG.randrange(0, 2)))
        elif phase == 1:
            lines.append("UPDATE id={0} field=control value={1}".format(target, RNG.randrange(1, 101)))
        elif phase == 2:
            lines.append("LEADERBOARD top={0} min={1}".format(RNG.randrange(1, 9), RNG.randrange(0, 1000)))
        elif phase == 3:
            lines.append("RUN id={0} points={1} combo=200 clean=1".format(target, RNG.randrange(0, 10001)))
        elif phase == 4:
            lines.append("ROLLBACK n={0}".format(RNG.randrange(1, 3)))
        elif phase == 5:
            lines.append("STATS")
        else:
            lines.append("REMOVE id={0}".format(target))
            lines.append("REGISTER id=b{0} car=GT86 power={1} control={2}".format(
                tick, 100 + tick % 400, 20 + tick % 70))
    lines.append("EXIT")
    return lines


SPECS = [
    ("01_smoke_basic", "smoke", "Two rivals, one run each, leaderboard and stats.", case_01),
    ("02_smoke_workflow", "smoke", "Register-run-update-remove-rollback workflow.", case_02),
    ("03_func_register", "functional", "REGISTER validation, duplicate rejection, and recovery.", case_03),
    ("04_func_run", "functional", "RUN scoring branches, missing id, and clean flags.", case_04),
    ("05_func_update_remove", "functional", "UPDATE fields, range checks, and removal.", case_05),
    ("06_func_rollback_chain", "functional", "Consecutive rollback snapshots and empty history.", case_06),
    ("07_func_leaderboard_sort", "functional", "Tie-breaking by best then identifier.", case_07),
    ("08_func_filter_range", "functional", "Car and minimum-total leaderboard filters.", case_08),
    ("09_func_stats", "functional", "Empty and even-sized metric distributions.", case_09),
    ("10_func_multi_state", "functional", "Cross-command state with update, remove, and rollback.", case_10),
    ("11_edge_empty", "boundary", "Blank lines, empty menus, and early EXIT.", case_11),
    ("12_edge_thresholds", "boundary", "Exact minimum/maximum boundaries and invalid top values.", case_12),
    ("13_edge_zero_neg_extremes", "boundary", "Zero scores and rejected negatives.", case_13),
    ("14_edge_single_ties", "boundary", "Identical totals, total ordering, and empty filter.", case_14),
    ("15_cf_early_exits", "control_flow", "EXIT short-circuits later commands.", case_15),
    ("16_cf_loop_continue_break", "control_flow", "Blank continue paths and repeated guarded cycles.", case_16),
    ("17_err_syntax_args", "error_handling", "Syntax, missing, duplicate, and unknown-option errors recover.", case_17),
    ("18_err_domain_recovery", "error_handling", "Domain and rollback failures followed by valid recovery.", case_18),
    ("19_stress_scale", "stress", "Thirty rivals with 600 deterministic mixed commands.", case_19),
    ("20_stress_adversarial_churn", "stress", "Seven hundred interleaved churn and rollback commands.", case_20),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p072_drift_rivals",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, builder in SPECS:
        lines = builder()
        path = CASES / (case_id + ".in")
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {0} cases".format(len(SPECS)))


if __name__ == "__main__":
    main()
