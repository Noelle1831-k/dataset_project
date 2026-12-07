#!/usr/bin/env python3
"""Generate the deterministic Racing Dash conformance corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"
RNG = random.Random(7777)
CASES = []


def add_case(case_id, tag, lines, description):
    """Register one input case and its manifest entry."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "lines": lines,
    })


add_case("01_smoke_basic", "smoke", [
    "INIT track=downtown laps=2",
    "REGISTER car=C1 name=Blaze power=80 grip=60",
    "REGISTER car=C2 name=Viper power=70 grip=75",
    "GRID car=C1 lane=2",
    "GRID car=C2 lane=3",
    "STEP n=5",
    "REPORT view=state",
    "EXIT",
], "Minimal setup, simulation, and state query.")

add_case("02_smoke_workflow", "smoke", [
    "INIT track=harbor laps=3",
    "REGISTER car=C1 name=Comet power=90 grip=55",
    "REGISTER car=C2 name=Raven power=65 grip=85",
    "REGISTER car=C3 name=Ghost power=75 grip=70",
    "GRID car=C1 lane=1",
    "GRID car=C2 lane=2",
    "GRID car=C3 lane=4",
    "STEP n=8",
    "REPORT view=standings sort=total top=3",
    "REPORT view=stats",
    "UNDO n=1",
    "REPORT view=state",
    "QUIT",
], "Complete workflow including undo and two report views.")

add_case("03_func_setup", "functional", [
    "INIT track=riverside laps=4",
    "REGISTER car=R1 name=Torque power=74 grip=61",
    "REGISTER car=R2 name=Nitro power=88 grip=47",
    "REGISTER car=R3 name=Apex power=62 grip=82",
    "GRID car=R1 lane=1",
    "GRID car=R2 lane=2",
    "GRID car=R3 lane=3",
    "REPORT view=state",
    "REPORT view=standings sort=name top=20",
    "EXIT",
], "Registration, grid assignment, and pre-race sorting.")

add_case("04_func_step_physics", "functional", [
    "INIT track=metro laps=2",
    "REGISTER car=A1 name=Arrow power=79 grip=66",
    "REGISTER car=A2 name=Bolt power=93 grip=42",
    "GRID car=A1 lane=4",
    "GRID car=A2 lane=1",
    "STEP n=6",
    "REPORT view=standings sort=total top=2",
    "REPORT view=standings sort=energy top=2",
    "REPORT view=stats",
    "EXIT",
], "Traffic, lane, and energy-aware tick physics.")

add_case("05_func_finish_order", "functional", [
    "INIT track=neon laps=1",
    "REGISTER car=C1 name=Blaze power=100 grip=90",
    "REGISTER car=C2 name=Comet power=96 grip=88",
    "REGISTER car=C3 name=Dash power=99 grip=85",
    "GRID car=C1 lane=1",
    "GRID car=C2 lane=2",
    "GRID car=C3 lane=3",
    "STEP n=50",
    "REPORT view=standings sort=total top=3",
    "REPORT view=stats",
    "STEP n=1",
    "REPORT view=state",
    "EXIT",
], "Multiple finishers, ordered finish sequence, and post-race gate.")

add_case("06_func_attack", "functional", [
    "INIT track=alley laps=2",
    "REGISTER car=C1 name=Blaze power=80 grip=60",
    "REGISTER car=C2 name=Viper power=70 grip=75",
    "REGISTER car=C3 name=Ghost power=60 grip=80",
    "GRID car=C1 lane=2",
    "GRID car=C2 lane=3",
    "GRID car=C3 lane=4",
    "STEP n=4",
    "ATTACK car=C2 target=C1",
    "REPORT view=standings sort=total top=3",
    "REPORT view=state",
    "EXIT",
], "Valid overtake changes both cars and spends energy.")

add_case("07_func_undo_chain", "functional", [
    "INIT track=canal laps=2",
    "REGISTER car=C1 name=Blaze power=80 grip=60",
    "REGISTER car=C2 name=Viper power=70 grip=75",
    "GRID car=C1 lane=2",
    "GRID car=C2 lane=3",
    "STEP n=3",
    "ATTACK car=C2 target=C1",
    "UNDO n=2",
    "REPORT view=state",
    "STEP n=2",
    "REPORT view=standings top=2",
    "EXIT",
], "Two-step rollback removes an attack and a simulation batch.")

add_case("08_func_sort_energy", "functional", [
    "INIT track=summit laps=2",
    "REGISTER car=E1 name=Heavy power=100 grip=90",
    "REGISTER car=E2 name=Light power=40 grip=20",
    "REGISTER car=E3 name=Mid power=70 grip=55",
    "GRID car=E1 lane=1",
    "GRID car=E2 lane=2",
    "GRID car=E3 lane=3",
    "STEP n=5",
    "REPORT view=standings sort=energy top=3",
    "REPORT view=standings sort=laps top=3",
    "EXIT",
], "Energy and lap sorting policies with exact integer totals.")

add_case("09_func_filter", "functional", [
    "INIT track=bridge laps=3",
    "REGISTER car=F1 name=Alpha power=95 grip=80",
    "REGISTER car=F2 name=Beta power=50 grip=30",
    "REGISTER car=F3 name=Gamma power=75 grip=65",
    "REGISTER car=F4 name=Delta power=65 grip=75",
    "GRID car=F1 lane=1",
    "GRID car=F2 lane=2",
    "GRID car=F3 lane=3",
    "GRID car=F4 lane=4",
    "STEP n=3",
    "REPORT view=standings status=active min_energy=97 sort=energy top=2",
    "REPORT view=standings status=finished top=20",
    "EXIT",
], "Status and inclusive energy-threshold predicates with top-K.")

add_case("10_func_name_order", "functional", [
    "INIT track=garden laps=1",
    "REGISTER car=N3 name=Zeta power=60 grip=40",
    "REGISTER car=N1 name=Alpha power=60 grip=40",
    "REGISTER car=N2 name=Mid power=60 grip=40",
    "GRID car=N1 lane=1",
    "GRID car=N2 lane=2",
    "GRID car=N3 lane=3",
    "STEP n=1",
    "REPORT view=standings sort=name top=20",
    "REPORT view=standings sort=total top=20",
    "EXIT",
], "Lexicographic name sort and id tie-break fallback.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "REPORT view=state",
    "STEP n=1",
    "REPORT view=stats",
    "EXIT",
], "Blank lines and reports before INIT are handled gracefully.")

add_case("12_edge_thresholds", "boundary", [
    "INIT track=edge laps=2",
    "REGISTER car=T1 name=Max power=100 grip=90",
    "REGISTER car=T2 name=Min power=40 grip=20",
    "GRID car=T1 lane=1",
    "GRID car=T2 lane=4",
    "STEP n=1",
    "REPORT view=standings min_energy=97 top=20",
    "REPORT view=standings min_energy=98 top=20",
    "REPORT view=standings top=1",
    "EXIT",
], "Exact min_energy equality is inclusive; top=1 truncates.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "INIT track=zero laps=1",
    "REGISTER car=Z1 name=Bad power=39 grip=20",
    "REGISTER car=Z2 name=Bad2 power=101 grip=20",
    "REGISTER car=Z3 name=Bad3 power=40 grip=19",
    "GRID car=Z1 lane=0",
    "STEP n=0",
    "UNDO n=0",
    "REGISTER car=Z4 name=Valid power=40 grip=20",
    "GRID car=Z4 lane=4",
    "STEP n=1",
    "ATTACK car=Z4 target=Z4",
    "REPORT view=state",
    "EXIT",
], "Zero, negative-side, and maximum-boundary values followed by recovery.")

add_case("14_edge_single_and_ties", "boundary", [
    "INIT track=solo laps=1",
    "REGISTER car=X1 name=Alpha power=60 grip=50",
    "GRID car=X1 lane=1",
    "STEP n=1",
    "REPORT view=standings top=20",
    "REPORT view=stats",
    "REGISTER car=X2 name=Zeta power=60 grip=50",
    "GRID car=X2 lane=1",
    "STEP n=1",
    "REPORT view=standings sort=total top=20",
    "REPORT view=standings sort=name top=20",
    "EXIT",
], "Single-car statistics and exact equal-distance tie-breaking.")

add_case("15_cf_early_exits", "control_flow", [
    "INIT track=exit laps=2",
    "REGISTER car=Q1 name=Quick power=80 grip=60",
    "GRID car=Q1 lane=1",
    "STEP n=1",
    "REPORT view=state",
    "EXIT",
    "REPORT view=stats",
    "STEP n=4",
], "EXIT short-circuits the input loop and ignores trailing lines.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "INIT track=loop laps=2",
    "REGISTER car=L1 name=Churn power=76 grip=64",
    "REGISTER car=L2 name=Turn power=64 grip=76",
    "GRID car=L1 lane=1",
    "GRID car=L2 lane=2",
    "STEP n=1",
    "REPORT view=standings top=1",
    "STEP n=1",
    "REPORT view=state",
    "ATTACK car=L2 target=L1",
    "UNDO n=1",
    "STEP n=2",
    "REPORT view=stats",
    "EXIT",
], "Alternating guards, loop batching, and a rollback branch.")

add_case("17_err_syntax_args", "error_handling", [
    "BOGUS x",
    "INIT track city",
    "INIT track=city laps=2 extra=1",
    "INIT track=city track=other laps=2",
    "INIT track=city laps=2",
    "REGISTER car=C1 name=Blaze power=80",
    "STEP n=abc",
    "REPORT view=unknown",
    "REGISTER car=C1 name=Blaze power=80 grip=60",
    "GRID car=C1 lane=1",
    "STEP n=2",
    "REPORT view=state",
    "EXIT",
], "Syntax, duplicate-key, unknown-view, and recovery coverage.")

add_case("18_err_domain_recovery", "error_handling", [
    "INIT track=recover laps=2",
    "STEP n=1",
    "REGISTER car=C1 name=Blaze power=80 grip=60",
    "REGISTER car=C2 name=Viper power=70 grip=75",
    "REGISTER car=C1 name=Copy power=60 grip=60",
    "GRID car=C1 lane=1",
    "GRID car=C1 lane=2",
    "STEP n=1",
    "GRID car=C2 lane=2",
    "ATTACK car=C1 target=C2",
    "STEP n=1",
    "ATTACK car=C2 target=C1",
    "ATTACK car=C9 target=C1",
    "UNDO n=99",
    "REPORT view=state",
    "EXIT",
], "Domain errors do not corrupt state and valid commands recover.")

stress = [
    "INIT track=grandprix laps=9",
]
for index in range(1, 9):
    stress.append("REGISTER car=S%d name=Team%d power=%d grip=%d" % (
        index, index, 55 + RNG.randint(0, 45), 35 + RNG.randint(0, 55)))
for index in range(1, 9):
    stress.append("GRID car=S%d lane=%d" % (index, 1 + (index % 4)))
for index in range(590):
    if index % 97 == 96:
        stress.append("REPORT view=standings sort=total top=3")
    else:
        stress.append("STEP n=1")
stress.append("REPORT view=stats")
stress.append("EXIT")
add_case("19_stress_scale", "stress", stress,
         "Six hundred protocol lines over eight cars and nine laps.")

churn = [
    "INIT track=churn laps=2",
]
for index in range(1, 7):
    churn.append("REGISTER car=H%d name=Hot%d power=%d grip=%d" % (
        index, index, 50 + index * 7, 40 + index * 6))
    churn.append("GRID car=H%d lane=%d" % (index, 1 + (index % 4)))
for cycle in range(40):
    churn.append("STEP n=1")
    churn.append("REPORT view=standings sort=total top=2")
    if cycle % 5 == 4:
        churn.append("ATTACK car=H6 target=H1")
    if cycle % 7 == 6:
        churn.append("UNDO n=1")
    if cycle % 11 == 10:
        churn.append("REPORT view=state")
churn.append("REPORT view=stats")
churn.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", churn,
         "Interleaved stepping, attacks, rollbacks, and standings queries.")

CASES_DIR.mkdir(parents=True, exist_ok=True)
for case in CASES:
    path = HERE / case["in_file"]
    path.write_text("\n".join(case.pop("lines")) + "\n", encoding="utf-8")

manifest = {
    "schema_version": "2.0",
    "task_id": "p001_racing_dash",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(HERE / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES))
