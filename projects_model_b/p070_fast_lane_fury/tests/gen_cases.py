#!/usr/bin/env python3
"""Deterministic Fast Lane Fury protocol case generator (seed 7777)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)


def register(ident, car="APEX", speed=160, grip=60):
    return f"REGISTER id={ident} car={car} speed={speed} grip={grip}"


def run(ident, laps=4, boost=10):
    return f"RUN id={ident} laps={laps} boost={boost}"


def build_cases():
    cases = []
    def add(name, tag, description, lines):
        cases.append((name, tag, description, "\n".join(lines) + "\n"))

    add("01_smoke_basic", "smoke", "Register, race, rank, and report one car.", [
        register("A1", "APEX", 180, 70), run("A1", 4, 10),
        "FILTER sort=points top=5", "REPORT", "EXIT"])

    add("02_smoke_workflow", "smoke", "Three-car workflow with filtered rollback.", [
        register("A1", "VORTEX", 170, 65), register("A2", "NOVA", 210, 80),
        register("A3", "PHANTOM", 150, 55), run("A1", 3, 12), run("A2", 5, 20),
        "FILTER car=NOVA top=3", "ROLLBACK steps=2", "REPORT",
        "RETIRE id=A3", "FILTER sort=points top=3", "EXIT"])

    add("03_func_register", "functional", "All car models, canonical ids, and duplicate rejection.", [
        register("apex1", "APEX", 160, 60), register("vtx2", "VORTEX", 200, 75),
        register("nova3", "NOVA", 240, 50), register("phm4", "PHANTOM", 280, 90),
        register("APEX1", "NOVA", 150, 40), "FILTER sort=id",
        "REPORT", "EXIT"])

    add("04_func_run", "functional", "Repeated races, boost sweeps, and status changes.", [
        register("R1", "APEX", 120, 20), run("R1", 1, 0), run("R1", 20, 40),
        run("R1", 60, 25), run("R1", 2, 1), "FILTER top=1",
        "REPORT", "EXIT"])

    add("05_func_retire", "functional", "Retire, query, and reject a missing retirement.", [
        register("R1", "NOVA", 180, 30), register("R2", "PHANTOM", 220, 55),
        run("R1", 5, 10), run("R2", 3, 30), "RETIRE id=R1",
        "FILTER sort=id", "RETIRE id=R1", "REPORT", "EXIT"])

    add("06_func_filter_sort", "functional", "Every ranking key with deterministic id ties.", [
        register("B2", "APEX", 150, 40), register("A1", "NOVA", 120, 20),
        register("C3", "VORTEX", 150, 10), register("D4", "PHANTOM", 200, 40),
        run("B2", 2, 0), run("A1", 1, 0), run("C3", 1, 0), run("D4", 1, 0),
        "FILTER sort=points", "FILTER sort=speed", "FILTER sort=grip",
        "FILTER sort=best", "FILTER sort=id", "EXIT"])

    add("07_func_filter_car_top", "functional", "Inclusive speed floor, exact car match, top-K.", [
        register("N1", "NOVA", 120, 30), register("N2", "NOVA", 260, 60),
        register("N3", "NOVA", 200, 45), register("V1", "VORTEX", 300, 80),
        "FILTER car=NOVA min_speed=200 top=2 sort=speed",
        "FILTER car=NOVA min_speed=260 top=1",
        "FILTER car=PHANTOM top=3", "EXIT"])

    add("08_func_report_stats", "functional", "Mean, lower median, p90, outlier, and leader rollup.", [
        register("P1", "APEX", 100, 0), register("P2", "APEX", 100, 0),
        register("P3", "APEX", 100, 0), register("P4", "APEX", 100, 0),
        run("P1", 20, 0), run("P2", 2, 0), run("P3", 2, 0), run("P4", 2, 0),
        "REPORT", "FILTER sort=points top=2", "EXIT"])

    add("09_func_rollback_chain", "functional", "Population and revision replay across chained undos.", [
        register("A", "APEX", 180, 50), run("A", 4, 10),
        register("B", "NOVA", 220, 70), run("B", 3, 20), "RETIRE id=A",
        "FILTER sort=id", "ROLLBACK steps=1", "FILTER sort=id",
        "ROLLBACK steps=2", "FILTER sort=id", "ROLLBACK steps=99",
        "ROLLBACK", "REPORT", "EXIT"])

    add("10_func_cross_state", "functional", "Create, update, remove, undo, and create again.", [
        register("A", "APEX", 200, 40), register("B", "VORTEX", 240, 60),
        register("C", "NOVA", 180, 80), run("A", 5, 10), run("B", 4, 30),
        run("C", 2, 0), "RETIRE id=B", "FILTER sort=points",
        "ROLLBACK steps=1", "RUN id=B laps=6 boost=20", "REGISTER id=D car=PHANTOM speed=320 grip=95",
        "FILTER sort=points top=4", "REPORT", "ROLLBACK steps=2",
        "FILTER sort=id", "REPORT", "EXIT"])

    add("11_edge_empty", "boundary", "Blank input, empty queries, and empty-state errors.", [
        "", "   ", "FILTER", "REPORT", "ROLLBACK",
        "RETIRE id=GHOST", "FILTER top=1", "", "EXIT", ""])

    add("12_edge_thresholds", "boundary", "Point, speed, grip, lap, boost, and filter thresholds.", [
        register("R1", "APEX", 111, 0), register("R2", "NOVA", 100, 0),
        register("R3", "VORTEX", 100, 0), register("R4", "PHANTOM", 400, 100),
        register("R5", "APEX", 80, 0),
        run("R1", 2, 0), run("R1", 2, 0), run("R1", 2, 0), run("R1", 2, 0),
        run("R1", 2, 0), run("R1", 2, 0), run("R1", 2, 0), run("R1", 2, 0),
        run("R1", 2, 0), "FILTER sort=id top=1", run("R1", 2, 0),
        run("R2", 4, 0), run("R2", 4, 0), run("R3", 20, 0),
        run("R4", 60, 40), run("R5", 1, 0),
        "FILTER min_speed=80 top=2 sort=points", "REPORT", "EXIT"])

    add("13_edge_zero_neg_extremes", "boundary", "Invalid zeros and negatives followed by extremes.", [
        "REGISTER id=Z1 car=APEX speed=0 grip=50",
        "REGISTER id=Z2 car=APEX speed=80 grip=-1",
        "REGISTER id=Z3 car=APEX speed=401 grip=50",
        "REGISTER id=Z4 car=APEX speed=80 grip=101",
        register("MIN", "APEX", 80, 0), register("MAX", "PHANTOM", 400, 100),
        "RUN id=MIN laps=0 boost=0", "RUN id=MIN laps=1 boost=-1",
        "RUN id=MIN laps=1 boost=41", "FILTER min_speed=401",
        "FILTER top=0", "ROLLBACK steps=0", "ROLLBACK steps=-1",
        run("MIN", 1, 0), run("MAX", 60, 40),
        "FILTER min_speed=80 top=1 sort=speed", "REPORT", "EXIT"])

    add("14_edge_single_and_ties", "boundary", "One-row queries and equal-point tie breaks.", [
        register("SOLO", "APEX", 180, 20), run("SOLO", 3, 5),
        "FILTER top=1", "REPORT", "FILTER sort=best top=1",
        register("A1", "NOVA", 100, 0), register("B2", "NOVA", 100, 0),
        register("C3", "VORTEX", 200, 0), run("A1", 4, 0), run("B2", 4, 0),
        run("C3", 2, 0), "FILTER sort=points", "FILTER sort=points top=2",
        "FILTER sort=best", "REPORT", "EXIT"])

    add("15_cf_early_exits", "control_flow", "Guarded EXIT rejection, QUIT stop, and ignored tail.", [
        register("A", "APEX", 170, 35), "EXIT ignored=1", "REPORT",
        run("A", 2, 8), "FILTER top=1", "QUIT trailing=value",
        "REPORT", "RUN id=A laps=5 boost=5", "EXIT"])

    add("16_cf_loop_continue_break", "control_flow", "Blank/unknown/error guards and alternating paths.", [
        "", "BOGUS", "REGISTER", "REGISTER id=A car=NOVA speed=200 grip=30",
        "RUN", run("A", 3, 0), "FILTER car=PHANTOM", "FILTER car=NOVA",
        "REPORT", "FILTER sort=bogus", "FILTER sort=id", "EXIT"])

    add("17_err_syntax_args", "error_handling", "Malformed pairs, missing keys, ranges, then recovery.", [
        "REGISTER id=A", "REGISTER id=A car=APEX speed=abc grip=50",
        "REGISTER id=A car=APEX speed=100 grip=50 extra=1",
        "REGISTER id=A id=B car=APEX speed=100 grip=50",
        "RUN =bad", "FILTER sort=fast", "NOPE id=A", "REPORT extra=1",
        "REGISTER id=A car=APEX speed=100 grip=50", "RUN id=A laps=0 boost=0",
        "RUN id=A laps=1 boost=41", "RETIRE id=MISSING", "REPORT", "EXIT"])

    add("18_err_domain_recovery", "error_handling", "Duplicates, missing racers, stale history, then recovery.", [
        "ROLLBACK steps=1", register("A", "VORTEX", 230, 70),
        register("A", "NOVA", 150, 10), run("GHOST", 2, 0),
        run("A", 1, 99), "RETIRE id=GHOST", "RETIRE id=A",
        "ROLLBACK steps=5", "FILTER", "ROLLBACK", "RUN id=A laps=4 boost=20",
        "FILTER sort=points top=2", "REPORT", "EXIT"])

    stress = [register(f"R{i:02d}", ("APEX", "VORTEX", "NOVA", "PHANTOM")[i % 4],
                       120 + (i * 13) % 281, (i * 17) % 101) for i in range(50)]
    for i in range(550):
        slot = i % 11
        target = f"R{(i * 7) % 50:02d}"
        if slot <= 5 or slot == 10:
            stress.append(run(target, RNG.randint(1, 60), RNG.randint(0, 40)))
        elif slot == 7:
            stress.append("FILTER top=3 sort=points")
        elif slot == 8:
            stress.append("REPORT")
        else:
            stress.append("ROLLBACK")
    stress.extend(f"RETIRE id=R{i:02d}" for i in range(30, 50))
    stress.extend(register(f"S{i:02d}", "PHANTOM", 300 + i, 80 + i) for i in range(25))
    stress.extend(run(f"S{i:02d}", 10, i) for i in range(25))
    stress.extend(run(f"S{i % 25:02d}", 2, i) for i in range(28))
    stress.append("REPORT")
    stress.append("EXIT")
    add("19_stress_scale", "stress", "700 deterministic commands across all operations.", stress)

    churn = [register(f"R{i:02d}", "VORTEX", 180 + i, 40 + i) for i in range(40)]
    for block in range(60):
        churn.append(run("R00", RNG.randint(1, 30), RNG.randint(0, 20)))
        churn.append(run("R01", RNG.randint(1, 30), RNG.randint(0, 20)))
        churn.append(f"RETIRE id=R{30 + block % 10:02d}")
        churn.append(f"REGISTER id=N{block:03d} car=NOVA speed={160 + block} grip={30 + block % 60}")
        churn.append("ROLLBACK")
        churn.append("FILTER top=2 sort=points")
        churn.append("REPORT")
        churn.append(run("R02", RNG.randint(1, 30), RNG.randint(0, 20)))
    churn.extend(run(f"R{i % 20:02d}", RNG.randint(1, 60), RNG.randint(0, 40)) for i in range(80))
    churn.append("REPORT")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "600 mixed create/update/remove/undo/query cycles.", churn)
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for name, tag, description, text in build_cases():
        in_file = CASES / f"{name}.in"
        in_file.write_text(text, encoding="utf-8")
        entries.append({
            "id": name,
            "tag": tag,
            "in_file": f"cases/{name}.in",
            "out_file": f"cases/{name}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p070_fast_lane_fury",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
