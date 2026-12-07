#!/usr/bin/env python3
"""Generate the deterministic 20-case Physics Simulations protocol corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def body(ident, mass, x, v, q):
    return f"REGISTER id={ident} mass={mass} x={x} v={v} q={q}"


def write_case(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def basic_cases():
    return [
        write_case("01_smoke_basic", "smoke", "register two bodies, step, report and list", [
            body("alpha", 1200, 0, 20, 1),
            body("beta", 800, 100, -30, -2),
            "STEP ticks=5 g=2",
            "REPORT",
            "FILTER sort=id",
            "EXIT",
        ]),
        write_case("02_smoke_workflow", "smoke", "mutating workflow with update, remove and rollback", [
            "", body("probe", 300, -40, 12, 0), body("drone", 900, 25, -8, 3),
            "UPDATE id=probe mass=350 v=18", "FILTER sort=ke desc=1",
            "REMOVE id=drone", "ROLLBACK n=1", "REPORT id=probe", "EXIT",
        ]),
    ]


def functional_cases():
    return [
        write_case("03_func_register_update", "functional", "register and every update field", [
            body("a", 100, 0, 0, 0), "UPDATE id=a mass=101", "UPDATE id=a x=-7",
            "UPDATE id=a v=42", "UPDATE id=a q=-3", "REPORT id=a",
            "UPDATE id=a mass=999 x=12 v=-5 q=2", "FILTER sort=mass",
            "EXIT",
        ]),
        write_case("04_func_remove_reregister", "functional", "remove then reuse identifiers", [
            body("z1", 10, 1, 1, 0), body("z2", 20, 2, 2, 1), "REMOVE id=z1",
            "FILTER", "ROLLBACK n=1", body("z1", 30, 3, -3, -1),
            "FILTER sort=id desc=1", "EXIT",
        ]),
        write_case("05_func_step_kinematics", "functional", "positive and negative gravity over several ticks", [
            body("high", 500, 0, 100, 0), body("low", 700, -20, -50, 0),
            "STEP ticks=3 g=-4", "REPORT", "STEP ticks=10 g=7",
            "FILTER sort=x desc=1", "STEP ticks=1", "REPORT id=high", "EXIT",
        ]),
        write_case("06_func_rollback_chain", "functional", "nested rollback chain restores clock and bodies", [
            body("r1", 10, 0, 0, 0), body("r2", 20, 1, 1, 0),
            "UPDATE id=r1 v=9", "STEP ticks=7 g=1", "REMOVE id=r2",
            "ROLLBACK n=1", "ROLLBACK n=2", "ROLLBACK n=1",
            "FILTER sort=id", "REPORT", "EXIT",
        ]),
        write_case("07_func_filter_ranges", "functional", "inclusive mass, position, velocity and charge ranges", [
            body("b1", 100, -50, -10, -2), body("b2", 200, 0, 0, 0),
            body("b3", 300, 50, 10, 2), body("b4", 400, 100, 20, 1),
            "FILTER mass_min=200 mass_max=300", "FILTER x_min=-50 x_max=50 v_max=0",
            "FILTER q_min=-2 q_max=0", "FILTER v_min=10 v_max=20 sort=mass desc=1",
            "EXIT",
        ]),
        write_case("08_func_filter_sort_ties", "functional", "multi-key ordering and identifier tie breaks", [
            body("c", 50, 0, 10, 0), body("a", 50, 0, -10, 0), body("b", 50, 0, 10, 0),
            body("d", 100, 0, 5, 0), body("e", 25, 0, 20, 0),
            "FILTER sort=mass", "FILTER sort=mass desc=1", "FILTER sort=ke",
            "FILTER sort=ke desc=1 limit=3", "FILTER sort=v desc=1 limit=4", "EXIT",
        ]),
        write_case("09_func_report_stats", "functional", "odd and even median, p90 and outlier policies", [
            body("m1", 1, 0, 0, 0), body("m2", 1, 0, 30, 0), body("m3", 1, 0, 40, 0),
            body("m4", 1, 0, 50, 0), "REPORT", "FILTER sort=ke desc=1",
            body("m5", 1, 0, 60, 0), "REPORT", "REPORT id=m5", "EXIT",
        ]),
        write_case("10_func_cross_state", "functional", "filter after steps, update and rollback", [
            body("x1", 600, 10, 20, 1), body("x2", 800, -10, -40, -1),
            "STEP ticks=8 g=-2", "FILTER x_min=0 sort=ke", "UPDATE id=x1 q=5",
            "REMOVE id=x2", "ROLLBACK n=1", "STEP ticks=2 g=3",
            "FILTER v_max=0 sort=id", "REPORT", "EXIT",
        ]),
    ]


def boundary_cases():
    return [
        write_case("11_edge_empty", "boundary", "empty-state report, filter, step and rollback", [
            "", "REPORT", "FILTER", "FILTER sort=ke desc=1 limit=0",
            "STEP ticks=10 g=-5", "ROLLBACK n=1", "REPORT", "EXIT",
        ]),
        write_case("12_edge_thresholds", "boundary", "exact limits and inclusive filter comparisons", [
            body("min", 1, -1000000, -100000, -1000),
            body("max", 10000, 1000000, 100000, 1000),
            "FILTER mass_min=1 mass_max=1", "FILTER x_max=-1000000",
            "FILTER v_min=100000", "FILTER q_min=1000 q_max=1000",
            "FILTER limit=0", "FILTER limit=256", "EXIT",
        ]),
        write_case("13_edge_zero_neg_extremes", "boundary", "zero, negative, maximum legal step and signs", [
            body("z", 1, 0, 0, 0), "STEP ticks=1000 g=1000",
            "FILTER v_min=1000000", "REPORT", "UPDATE id=z v=-100000",
            "STEP ticks=1 g=-1000", "REPORT id=z", "EXIT",
        ]),
        write_case("14_edge_single_and_ties", "boundary", "single record and equal-key tie sorting", [
            body("only", 500, 0, 0, 0), "FILTER", "FILTER limit=0",
            "FILTER sort=mass", "FILTER sort=mass desc=1", "STEP ticks=1",
            "FILTER sort=ke", "REPORT id=only", "EXIT",
        ]),
    ]


def control_cases():
    return [
        write_case("15_cf_early_exits", "control_flow", "blank lines ignored and EXIT/QUIT short-circuit", [
            "", "  ", body("q1", 10, 0, 1, 0), "EXIT",
            "THIS MUST NOT RUN", "REMOVE id=q1",
        ]),
        write_case("16_cf_loop_continue_break", "control_flow", "invalid branches continue safely until final exit", [
            body("k", 20, 0, 10, 0), "BROKEN", "UPDATE id=k v=11",
            "STEP ticks=2 g=0", "FILTER", "UPDATE id=k x=0 v=-3",
            "REPORT", "STEP ticks=3 g=1", body("k2", 30, 2, 2, 0),
            "FILTER sort=id", "QUIT", "REPORT",
        ]),
    ]


def error_cases():
    return [
        write_case("17_err_syntax_args", "error_handling", "malformed assignments, duplicates and bounds recovery", [
            "REGISTER id=a mass=1", "REGISTER id=x mass=10 x=0 v=0 q=0 q=1",
            "REGISTER id=x mass=0 x=0 v=0 q=0", "REGISTER id=x mass=10001 x=0 v=0 q=0",
            "REGISTER id=x mass=5 x=0 v=0 q=0 extra=1", "STEP ticks=0",
            "STEP ticks=abc g=1", "FILTER min=1", "FILTER mass_min=9 mass_max=2",
            body("good", 5, 0, 0, 0), "FILTER", "REPORT", "EXIT",
        ]),
        write_case("18_err_domain_recovery", "error_handling", "duplicate/missing/empty journal errors then recovery", [
            body("d", 1, 0, 0, 0), body("d", 2, 0, 0, 0), "UPDATE id=nope v=1",
            "REMOVE id=nope", "ROLLBACK n=1", "ROLLBACK n=64",
            "UPDATE id=d v=7", "FILTER", "STE P ticks=1", body("e", 9, 3, -2, 1),
            "ROLLBACK n=1", "FILTER sort=id", "EXIT",
        ]),
    ]


def stress_case():
    lines = []
    ids = []
    for i in range(40):
        ident = "s%03d" % i
        ids.append(ident)
        lines.append(body(ident, RNG.randint(1, 10000), RNG.randint(-500, 500),
                          RNG.randint(-50, 50), RNG.randint(-10, 10)))
    next_id = 40
    for _ in range(560):
        op = RNG.randrange(100)
        if op < 35:
            ident = RNG.choice(ids)
            mass = RNG.randint(1, 10000)
            x = RNG.randint(-100000, 100000)
            v = RNG.randint(-100, 100)
            q = RNG.randint(-100, 100)
            lines.append(f"UPDATE id={ident} mass={mass} x={x} v={v} q={q}")
        elif op < 52:
            lines.append(f"STEP ticks={RNG.randint(1, 4)} g={RNG.randint(-2, 2)}")
        elif op < 70:
            low = RNG.randint(0, 9000)
            high = low + RNG.randint(0, 1000)
            order = RNG.choice(("id", "mass", "x", "v", "ke"))
            lines.append(f"FILTER mass_min={low} mass_max={high} sort={order} desc={RNG.randint(0, 1)} limit={RNG.randint(0, 30)}")
        elif op < 82:
            lines.append("REPORT")
        elif op < 94:
            ident = "s%03d" % next_id
            next_id += 1
            lines.append(body(ident, RNG.randint(1, 10000), RNG.randint(-1000, 1000),
                              RNG.randint(-50, 50), RNG.randint(-100, 100)))
            ids.append(ident)
        else:
            lines.append("REPORT id=" + RNG.choice(ids))
    lines.append("EXIT")
    return write_case("19_stress_scale", "stress", "600-line deterministic scale and query mix", lines)


def churn_case():
    lines = []
    pool = []
    next_id = 0
    for index in range(240):
        op = RNG.randrange(100)
        if op < 20 or not pool:
            ident = "c%03d" % next_id
            next_id += 1
            lines.append(body(ident, RNG.randint(1, 5000), RNG.randint(-100, 100),
                              RNG.randint(-40, 40), RNG.randint(-5, 5)))
            pool.append(ident)
        elif op < 48:
            ident = RNG.choice(pool)
            lines.append(f"UPDATE id={ident} mass={RNG.randint(1, 5000)} v={RNG.randint(-100, 100)}")
        elif op < 65:
            ident = RNG.choice(pool)
            lines.append("REMOVE id=" + ident)
            if ident in pool:
                pool.remove(ident)
        elif op < 78:
            lines.append(f"ROLLBACK n={RNG.randint(1, 6)}")
        elif op < 91:
            low = RNG.randint(0, 4000)
            lines.append(f"FILTER mass_min={low} sort={RNG.choice(('id', 'mass', 'v', 'ke'))} desc={RNG.randint(0, 1)} limit={RNG.randint(0, 20)}")
        elif op < 97:
            lines.append("STEP ticks=" + str(RNG.randint(1, 5)) + " g=" + str(RNG.randint(-2, 2)))
        else:
            lines.append("REPORT")
    lines.append("REPORT")
    lines.append("EXIT")
    return write_case("20_stress_adversarial_churn", "stress", "interleaved create/update/remove/rollback/query churn", lines)


def main():
    cases = []
    cases.extend(basic_cases())
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(stress_case())
    cases.append(churn_case())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p284_physics_simulations",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
