#!/usr/bin/env python3
"""Deterministically generate the 20-case City Planner conformance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def case(ident, tag, description, lines):
    return {
        "id": ident,
        "tag": tag,
        "description": description,
        "text": "\n".join(lines).strip() + "\n",
    }


def functional_cases():
    return [
        case("03_func_build_upgrade", "functional",
             "Construction, repeated upgrades, and kind-filtered search.",
             ["INIT budget=1400",
              "BUILD id=H1 kind=res district=old",
              "BUILD id=C1 kind=com district=old",
              "BUILD id=I1 kind=ind district=port",
              "UPGRADE id=C1", "UPGRADE id=C1", "STEP n=2",
              "QUERY mode=list kind=com sort=level order=desc",
              "QUERY mode=list district=old sort=id",
              "QUERY mode=rank sort=tax order=asc limit=5"]),
        case("04_func_demolish_refund", "functional",
             "Demolition credits integer-floor refunds and shrinks groups.",
             ["INIT budget=1000",
              "BUILD id=A kind=res district=north",
              "BUILD id=B kind=ind district=south",
              "UPGRADE id=B", "DEMOLISH id=A", "DEMOLISH id=B",
              "QUERY mode=list", "QUERY mode=rank"]),
        case("05_func_step_demographics", "functional",
             "One-tick and long-run population and happiness convergence.",
             ["INIT budget=800",
              "BUILD id=H1 kind=res district=north",
              "BUILD id=H2 kind=res district=south",
              "BUILD id=C1 kind=com district=north",
              "BUILD id=I1 kind=ind district=south",
              "STEP n=1", "QUERY", "STEP n=8", "QUERY",
              "STEP n=20", "QUERY mode=list sort=capacity order=desc"]),
        case("06_func_query_filters", "functional",
             "Kind and district predicates compose with ascending sorts.",
             ["INIT budget=2400",
              "BUILD id=R1 kind=res district=alpha",
              "BUILD id=R2 kind=res district=beta",
              "BUILD id=C1 kind=com district=alpha",
              "BUILD id=C2 kind=com district=beta",
              "BUILD id=I1 kind=ind district=alpha",
              "UPGRADE id=R1", "UPGRADE id=C2",
              "QUERY mode=list kind=res",
              "QUERY mode=list district=alpha sort=capacity order=desc",
              "QUERY mode=list kind=com sort=id order=desc limit=1"]),
        case("07_func_query_rank", "functional",
             "District rollups, score arithmetic, and rank ordering.",
             ["INIT budget=3000",
              "BUILD id=A1 kind=res district=core",
              "BUILD id=A2 kind=com district=core",
              "BUILD id=B1 kind=ind district=works",
              "BUILD id=B2 kind=res district=works",
              "BUILD id=C1 kind=com district=harbor",
              "UPGRADE id=B1", "STEP n=4",
              "QUERY mode=rank",
              "QUERY mode=rank sort=capacity order=desc limit=2",
              "QUERY mode=rank sort=tax order=asc limit=50"]),
        case("08_func_rollback_chain", "functional",
             "Nested rollback restores successive pre-command snapshots.",
             ["INIT budget=1500",
              "BUILD id=R1 kind=res district=north",
              "BUILD id=C1 kind=com district=north",
              "UPGRADE id=C1", "STEP n=3",
              "ROLLBACK n=2", "QUERY",
              "ROLLBACK n=1", "QUERY mode=rank",
              "ROLLBACK n=10"]),
        case("09_func_cross_command", "functional",
             "INIT resets journal and state between related workflows.",
             ["INIT budget=900",
              "BUILD id=A kind=res district=one", "QUERY",
              "INIT budget=400",
              "QUERY", "BUILD id=B kind=com district=two",
              "STEP n=2", "INIT budget=250",
              "BUILD id=C kind=ind district=three",
              "UPGRADE id=C", "STEP n=2", "QUERY"]),
        case("10_func_sort_ties", "functional",
             "Stable identifier tie-breaks under every list sort mode.",
             ["INIT budget=4000",
              "BUILD id=DD kind=res district=zeta",
              "BUILD id=AA kind=res district=alpha",
              "BUILD id=CC kind=com district=zeta",
              "BUILD id=BB kind=ind district=alpha",
              "BUILD id=EE kind=com district=mid",
              "UPGRADE id=DD", "UPGRADE id=BB",
              "QUERY mode=list sort=district order=desc",
              "QUERY mode=list kind=res sort=capacity order=asc limit=2",
              "QUERY mode=list sort=level order=desc limit=50"]),
    ]


def boundary_cases():
    threshold = [
        "INIT budget=350",
        "BUILD id=R1 kind=res district=tight",
        "BUILD id=C1 kind=com district=tight",
        "BUILD id=I1 kind=ind district=tight",
        "UPGRADE id=R1",
        "BUILD id=R2 kind=res district=tight",
        "QUERY mode=list sort=id",
        "ROLLBACK n=3",
        "STEP n=20",
        "QUERY",
        "ROLLBACK n=10",
        "STEP n=21",
        "STEP n=0",
        "QUERY mode=list limit=50",
    ]
    return [
        case("11_edge_empty", "boundary",
             "Empty-city reports, empty pages, and rollback of a bare tick.",
             ["INIT budget=0", "", "QUERY", "QUERY mode=list",
              "QUERY mode=rank", "STEP n=20", "QUERY", "ROLLBACK", "EXIT"]),
        case("12_edge_thresholds", "boundary",
             "Exact funds, bounded rollback, and STEP 0/20/21 sweeps.",
             threshold),
        case("13_edge_zero_neg_extremes", "boundary",
             "Zero budget, negative counts, and invalid magnitude recovery.",
             ["INIT budget=0", "QUERY mode=list limit=1",
              "BUILD id=Z1 kind=res district=zero",
              "STEP n=0", "STEP n=-3", "ROLLBACK n=2",
              "INIT budget=1", "BUILD id=Z1 kind=res district=zero",
              "UPGRADE id=Z1", "DEMOLISH id=Z1", "STEP n=20",
              "QUERY", "EXIT"]),
        case("14_edge_single_and_ties", "boundary",
             "Single-lot median, equal tax scores, and identifier ties.",
             ["INIT budget=3200",
              "BUILD id=R1 kind=res district=north",
              "BUILD id=R2 kind=res district=north",
              "BUILD id=C1 kind=com district=north",
              "BUILD id=C2 kind=com district=south",
              "BUILD id=I1 kind=ind district=south",
              "UPGRADE id=R1", "UPGRADE id=R2",
              "QUERY mode=list sort=level order=desc",
              "QUERY mode=rank sort=capacity order=desc",
              "QUERY mode=list sort=district order=desc",
              "ROLLBACK n=2", "QUERY"]),
    ]


def control_and_error_cases():
    return [
        case("15_cf_early_exits", "control_flow",
             "QUIT ends the stream immediately; trailing records are ignored.",
             ["", "INIT budget=700",
              "BUILD id=E1 kind=res district=edge",
              "QUIT", "BUILD id=E2 kind=ind district=edge",
              "STEP n=20", "QUERY"]),
        case("16_cf_loop_continue_break", "control_flow",
             "Guard clauses, duplicate rejection, STEP loop, and rollback.",
             ["BUILD id=G1 kind=res district=guard",
              "INIT budget=1200", "UPGRADE id=ghost",
              "BUILD id=A kind=res district=loop",
              "BUILD id=A kind=com district=loop",
              "UPGRADE id=A", "STEP n=7",
              "BUILD id=B kind=com district=loop",
              "QUERY", "ROLLBACK n=2", "QUERY mode=list", "QUIT"]),
        case("17_err_syntax_args", "error_handling",
             "Malformed fields and numbers followed by successful recovery.",
             ["INIT budget=500", "BUILD id= kind=res district=x",
              "BUILD id=R1 kind=res", "BUILD id=R1 kind=res district=north extra=x",
              "BUILD id=R1 id=R2 kind=res district=north",
              "INIT budget=+500", "INIT budget=abc", "NOTACOMMAND",
              "STEP n=9999999999999",
              "BUILD id=R1 kind=res district=north",
              "UPGRADE id=R1", "STEP n=2", "QUERY"]),
        case("18_err_domain_recovery", "error_handling",
             "Domain failures leave state intact before valid upgrades.",
             ["INIT budget=2000",
              "BUILD id=P1 kind=park district=green",
              "BUILD id=A kind=res district=west",
              "BUILD id=A kind=res district=west",
              "UPGRADE id=missing", "DEMOLISH id=missing",
              "QUERY mode=wat", "QUERY mode=list sort=unknown",
              "UPGRADE id=A", "UPGRADE id=A", "UPGRADE id=A",
              "UPGRADE id=A", "UPGRADE id=A",
              "STEP n=3", "DEMOLISH id=A", "QUERY mode=rank"]),
    ]


def stress_scale():
    lines = ["INIT budget=1000000"]
    districts = ["north", "south", "east", "west", "port", "core"]
    kinds = ["res", "com", "ind"]
    for index in range(120):
        lines.append("BUILD id=S{:03d} kind={} district={}".format(
            index, RNG.choice(kinds), RNG.choice(districts)))
    for index in range(120):
        lines.append("UPGRADE id=S{:03d}".format(index))
    for index in range(60):
        lines.append("DEMOLISH id=S{:03d}".format(index * 2))
    for index in range(60):
        lines.append("BUILD id=T{:03d} kind={} district={}".format(
            index, RNG.choice(kinds), RNG.choice(districts)))
    for _ in range(100):
        lines.append("STEP n={}".format(RNG.randint(1, 5)))
    list_sorts = ["id", "level", "tax", "capacity", "jobs", "district"]
    rank_sorts = ["score", "capacity", "jobs", "tax"]
    for index in range(100):
        if index % 3 == 0:
            lines.append("QUERY")
        elif index % 3 == 1:
            lines.append("QUERY mode=list sort={} order={} limit={}".format(
                RNG.choice(list_sorts), RNG.choice(["asc", "desc"]),
                RNG.randint(1, 25)))
        else:
            lines.append("QUERY mode=rank sort={} order={} limit={}".format(
                RNG.choice(rank_sorts), RNG.choice(["asc", "desc"]),
                RNG.randint(3, 12)))
    lines.append("EXIT")
    return case("19_stress_scale", "stress",
                "Deterministic 560+ command build/upgrade/churn/query run.",
                lines)


def stress_churn():
    lines = ["INIT budget=5000"]
    for index in range(8):
        lines.append("BUILD id=C{:03d} kind=res district=hub".format(index))
    for cycle in range(24):
        lines.append("UPGRADE id=C{:03d}".format(cycle % 8))
        lines.append("STEP n={}".format(1 + cycle % 3))
        lines.append("QUERY mode=list sort=level order=desc limit=5")
        if cycle % 2 == 0:
            lines.append("DEMOLISH id=C{:03d}".format(cycle % 8))
            lines.append("BUILD id=N{:03d} kind=com district=hub".format(cycle))
            lines.append("BUILD id=N{:03d} kind=com district=hub".format(cycle))
        else:
            lines.append("QUERY mode=list kind=res sort=tax order=asc limit=3")
            lines.append("ROLLBACK n=1")
        lines.append("QUERY mode=rank sort=score limit=4")
        lines.append("ROLLBACK n=1")
    lines.append("QUERY")
    lines.append("EXIT")
    return case("20_stress_adversarial_churn", "stress",
                "Interleaved create/update/remove/rollback/query cycles.",
                lines)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    cases.append(case("01_smoke_basic", "smoke",
                      "Build two lots, advance ticks, and inspect the city.",
                      ["INIT budget=1200",
                       "BUILD id=H1 kind=res district=central",
                       "BUILD id=M1 kind=com district=central",
                       "STEP n=2", "QUERY", "EXIT"]))
    cases.append(case("02_smoke_workflow", "smoke",
                      "End-to-end build, upgrade, search, rank, and rollback.",
                      ["INIT budget=2000",
                       "BUILD id=H1 kind=res district=west",
                       "BUILD id=H2 kind=res district=east",
                       "BUILD id=C1 kind=com district=west",
                       "UPGRADE id=C1", "STEP n=4",
                       "QUERY mode=list sort=capacity order=desc limit=5",
                       "QUERY mode=rank sort=score", "ROLLBACK n=1",
                       "QUERY", "QUIT"]))
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_and_error_cases())
    cases.append(stress_scale())
    cases.append(stress_churn())
    manifest = {"schema_version": "2.0", "task_id": "p029_city_planner",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for entry in cases:
        name = entry["id"] + ".in"
        (CASES / name).write_text(entry["text"], encoding="utf-8")
        manifest["cases"].append({
            "id": entry["id"], "tag": entry["tag"],
            "in_file": "cases/" + name, "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": entry["description"]})
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
