#!/usr/bin/env python3
"""Generate deterministic NoteGraph conformance cases and manifest."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TEST_ROOT = os.path.join(ROOT, "tests")
CASES = os.path.join(TEST_ROOT, "cases")
SEED = 7777


def add(lines, ident, label, color="blue", weight=50):
    lines.append("ADD id=%s label=%s color=%s weight=%d" % (ident, label, color, weight))


def main():
    rng = random.Random(SEED)
    os.makedirs(CASES, exist_ok=True)
    cases = []

    def emit(name, tag, lines, description):
        in_file = "cases/%s.in" % name
        out_file = "cases/%s.out" % name
        with open(os.path.join(TEST_ROOT, in_file), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        with open(os.path.join(TEST_ROOT, out_file), "w", encoding="utf-8") as handle:
            handle.write("")
        cases.append({
            "id": name, "tag": tag, "in_file": in_file, "out_file": out_file,
            "expected_exit_code": 0, "timeout_ms": 2000, "description": description,
        })

    basic = []
    add(basic, "root", "Root", "violet", 80)
    add(basic, "idea", "Idea", "amber", 40)
    basic += ["LINK src=root dst=idea label=sparks weight=35",
              "FILTER", "REPORT limit=2", "EXIT"]
    emit("01_smoke_basic", "smoke", basic, "Two nodes, one link, baseline query and report")

    workflow = []
    add(workflow, "plan", "Plan", "green", 60)
    add(workflow, "research", "Research", "red", 90)
    workflow += ["LINK src=plan dst=research label=requires weight=25",
                 "UPDATE id=plan weight=65",
                 "REPORT limit=2",
                 "FILTER sort=weight order=desc",
                 "ROLLBACK steps=1",
                 "REPORT limit=1", "EXIT"]
    emit("02_smoke_workflow", "smoke", workflow, "Create-link-update-report-rollback workflow")

    creates = []
    for ident, label, color, weight in [
            ("alpha", "Alpha", "blue", 10), ("beta", "Beta", "green", 20),
            ("gamma", "Gamma", "red", 30), ("delta", "Delta", "amber", 40),
            ("epsilon", "Epsilon", "violet", 50), ("zeta", "Zeta", "gray", 60)]:
        add(creates, ident, label, color, weight)
    creates += ["ADD id=alpha label=Again", "FILTER color=green",
                "FILTER min_weight=30 sort=weight order=desc limit=4", "EXIT"]
    emit("03_func_create_catalog", "functional", creates, "Node creation catalog and duplicate rejection")

    links = []
    for ident, weight in [("a", 50), ("b", 60), ("c", 70), ("d", 80)]:
        add(links, ident, "Node_" + ident.upper(), "blue", weight)
    links += ["LINK src=a dst=b label=feeds weight=10",
              "LINK src=b dst=c label=feeds weight=20",
              "LINK src=c dst=d label=feeds weight=30",
              "LINK src=d dst=a label=loops weight=40",
              "LINK src=a dst=b label=duplicate weight=99",
              "LINK src=a dst=a label=self weight=5",
              "LINK src=a dst=ghost label=missing weight=5",
              "FILTER sort=weight order=desc limit=4", "REPORT limit=4", "EXIT"]
    emit("04_func_links", "functional", links, "Directed link CRUD, duplicate/self/missing rejection")

    updates = []
    add(updates, "m", "Mutable", "blue", 75)
    add(updates, "n", "Neighbor", "gray", 25)
    updates += ["LINK src=m dst=n label=depends weight=45",
                "UPDATE id=m label=Mutable_2 color=red weight=90",
                "UPDATE id=m weight=5",
                "UPDATE id=m color=cyan",
                "UPDATE id=m",
                "UPDATE id=absent weight=20",
                "UPDATE id=n color=green",
                "FILTER sort=id", "REPORT limit=2",
                "ROLLBACK steps=2", "REPORT limit=2", "EXIT"]
    emit("05_func_update", "functional", updates, "Partial updates, validation, and rollback of updates")

    removes = []
    add(removes, "hub", "Hub", "violet", 95)
    add(removes, "left", "Left", "blue", 30)
    add(removes, "right", "Right", "green", 40)
    removes += ["LINK src=hub dst=left label=owns weight=20",
                "LINK src=hub dst=right label=owns weight=30",
                "LINK src=left dst=right label=peer weight=15",
                "REMOVE id=hub",
                "REMOVE id=hub",
                "FILTER", "REPORT limit=3",
                "ROLLBACK steps=1", "FILTER", "REPORT limit=3", "EXIT"]
    emit("06_func_remove_cascade", "functional", removes, "Removal cascade and restoration of incident links")

    rollbacks = []
    for ident, weight in [("r1", 11), ("r2", 22), ("r3", 33), ("r4", 44)]:
        add(rollbacks, ident, "R" + ident, "amber", weight)
    rollbacks += ["LINK src=r1 dst=r2 label=e12 weight=5",
                  "LINK src=r2 dst=r3 label=e23 weight=6",
                  "UPDATE id=r4 color=red weight=99",
                  "REMOVE id=r2",
                  "FILTER sort=id",
                  "ROLLBACK steps=1",
                  "FILTER sort=id",
                  "ROLLBACK steps=2",
                  "REPORT limit=4",
                  "ROLLBACK steps=99",
                  "ROLLBACK steps=1", "EXIT"]
    emit("07_func_rollback_chain", "functional", rollbacks, "Multi-step rollback chain and invalid history depth")

    sorts = []
    for ident, weight in [("k5", 40), ("k1", 70), ("k3", 40), ("k2", 70), ("k4", 10)]:
        add(sorts, ident, "Sort_" + ident, "gray", weight)
    sorts += ["FILTER sort=weight order=desc",
              "FILTER sort=weight order=asc",
              "FILTER sort=id order=desc limit=2",
              "FILTER sort=id order=asc limit=2",
              "FILTER color=blue",
              "FILTER color=gray min_weight=40 max_weight=40", "EXIT"]
    emit("08_func_filter_sort", "functional", sorts, "Weight/id sorting, tie-breaks, color and range filtering")

    bounds = []
    for index, weight in enumerate([0, 25, 50, 75, 100]):
        add(bounds, "b%d" % index, "Bound_%d" % index, "blue", weight)
    bounds += ["FILTER min_weight=25 max_weight=75 sort=weight",
              "FILTER min_weight=75 max_weight=25",
              "FILTER min_weight=0 max_weight=0",
              "FILTER min_weight=100 max_weight=100",
              "FILTER min_weight=-1",
              "FILTER max_weight=101",
              "FILTER limit=1 sort=weight order=desc", "EXIT"]
    emit("09_func_filter_bounds", "functional", bounds, "Inclusive range boundaries and invalid inverted ranges")

    report = []
    for ident, weight, color in [("x", 80, "red"), ("y", 80, "blue"), ("z", 30, "green"),
                                 ("w", 81, "amber"), ("v", 0, "gray")]:
        add(report, ident, "Rank_" + ident, color, weight)
    report += ["LINK src=x dst=y label=ties weight=10",
               "LINK src=y dst=x label=ties weight=10",
               "LINK src=w dst=z label=pushes weight=100",
               "REPORT", "REPORT limit=1", "REPORT limit=10",
               "REPORT limit=0", "REPORT limit=11", "EXIT"]
    emit("10_func_report_rank", "functional", report, "Influence ranking ties, top-K limits, and aggregate stats")

    empty = ["", "FILTER", "REPORT", "ROLLBACK steps=1", "REMOVE id=ghost",
             "UPDATE id=ghost weight=1", "   ", "FILTER limit=3", "REPORT limit=3", "EXIT"]
    emit("11_edge_empty", "boundary", empty, "Queries and mutations on an empty graph")

    thresholds = []
    for ident, weight in [("t0", 0), ("t80", 80), ("t81", 81), ("t100", 100)]:
        add(thresholds, ident, "Threshold_" + ident, "blue", weight)
    thresholds += ["FILTER min_weight=80 max_weight=80",
                   "FILTER min_weight=81 max_weight=81",
                   "FILTER min_weight=80 max_weight=81 sort=id",
                   "REPORT limit=4",
                   "UPDATE id=t80 weight=81",
                   "UPDATE id=t81 weight=80",
                   "REPORT limit=4", "EXIT"]
    emit("12_edge_thresholds", "boundary", thresholds, "Exact weight boundaries and outlier threshold sweeps")

    extremes = []
    add(extremes, "zero", "Zero", "gray", 0)
    add(extremes, "max", "Maximum", "red", 100)
    extremes += ["UPDATE id=zero weight=100", "UPDATE id=max weight=0",
                 "UPDATE id=zero weight=-1", "UPDATE id=zero weight=101",
                 "UPDATE id=max weight=+5", "UPDATE id=max weight=-0",
                 "FILTER limit=0", "FILTER limit=101", "FILTER min_weight=0 max_weight=100",
                 "REPORT limit=2", "ROLLBACK steps=1", "REPORT limit=2", "EXIT"]
    emit("13_edge_zero_neg_extremes", "boundary", extremes, "Zero, maximum, signed numerics, and limit extremes")

    ties = []
    add(ties, "only", "Only", "violet", 55)
    ties += ["FILTER", "REPORT", "FILTER sort=weight order=desc", "REPORT limit=1"]
    add(ties, "aa", "Tie_AA", "blue", 60)
    add(ties, "ab", "Tie_AB", "green", 60)
    ties += ["FILTER sort=weight order=desc", "REPORT limit=3", "FILTER sort=id order=desc", "EXIT"]
    emit("14_edge_single_and_ties", "boundary", ties, "Single-node graph and lexicographic tie-breaks")

    early = ["ADD id=e1 label=Early weight=10", "FILTER", "EXIT",
             "ADD id=ignored label=After", "REPORT", "QUIT"]
    emit("15_cf_early_exits", "control_flow", early, "EXIT short-circuits trailing input")

    flow = ["ADD id=c1 label=Cycle weight=10 color=blue",
            "FILTER min_weight=20", "FILTER min_weight=0",
            "LINK src=c1 dst=c1 label=bad", "ADD id=c2 label=Cycle2 weight=20",
            "LINK src=c1 dst=c2 label=ok weight=5", "UPDATE id=c2 color=nope",
            "UPDATE id=c2 color=red", "FILTER color=blue",
            "FILTER sort=weight order=asc limit=1", "REMOVE id=missing",
            "ROLLBACK steps=92", "FILTER", "REPORT limit=1",
            "UPDATE id=c1 label=Cycle_1", "UPDATE id=c2 weight=99",
            "FILTER min_weight=99", "REMOVE id=c2", "ROLLBACK steps=1",
            "REPORT limit=2", "EXIT"]
    emit("16_cf_loop_continue_break", "control_flow", flow, "Alternating guards, filtered rejection, recovery, and rollback")

    syntax = ["ADD", "ADD id", "ADD id=x label=Bad=Extra", "ADD id=x id=y label=Z",
              "ADD id=x label=Z unknown=1", "LINK src=x dst=x",
              "UPDATE id=x", "UPDATE id=x frobnicate=1", "REMOVE id=x extra=1",
              "ROLLBACK steps=x", "FILTER limit=two", "REPORT limit=two",
              "BOGUS", "add id=lower label=Case", "EXIT now",
              "ADD id=good label=Good weight=10", "FILTER", "REPORT limit=1", "EXIT"]
    emit("17_err_syntax_args", "error_handling", syntax, "Malformed keys, missing args, bad numerics, followed by recovery")

    domain_errors = ["ADD id=ok label=Okay weight=50 color=blue",
                     "ADD id=ok label=Duplicate color=red",
                     "ADD id=bad! label=Bad",
                     "ADD id=col label=Color color=cyan",
                     "ADD id=wt label=Weight weight=101",
                     "ADD id=neg label=Neg weight=-3",
                     "ADD id=nolabel label=",
                     "LINK src=ok dst=ghost label=edge",
                     "LINK src=ok dst=ok label=self",
                     "UPDATE id=ghost weight=10",
                     "REMOVE id=ghost",
                     "ROLLBACK steps=0",
                     "ROLLBACK steps=1",
                     "UPDATE id=ok color=green weight=88",
                     "FILTER color=green", "REPORT limit=3", "EXIT"]
    emit("18_err_domain_recovery", "error_handling", domain_errors, "Domain validation errors with valid recovery commands")

    colors = ["blue", "green", "red", "amber", "violet", "gray"]
    scale = []
    for index in range(120):
        add(scale, "n%03d" % index, "Node_%03d" % index, colors[index % 6], rng.randint(0, 100))
    for index in range(140):
        src = "n%03d" % (index % 120)
        dst = "n%03d" % ((index + 1 + index // 120) % 120)
        if src == dst:
            dst = "n%03d" % ((index + 2) % 120)
        scale.append("LINK src=%s dst=%s label=e%03d weight=%d" % (
            src, dst, index, rng.randint(0, 100)))
    for index in range(100):
        ident = "n%03d" % rng.randrange(120)
        scale.append("UPDATE id=%s weight=%d color=%s" % (
            ident, rng.randint(0, 100), colors[rng.randrange(6)]))
    for index in range(100):
        scale.append("FILTER color=%s sort=weight order=%s limit=%d" % (
            colors[index % 6], "desc" if index % 2 else "asc", rng.randint(1, 20)))
    for _ in range(100):
        scale.append("REPORT limit=%d" % rng.randint(1, 10))
    for _ in range(60):
        scale.append("ROLLBACK steps=%d" % rng.randint(1, 5))
    scale.append("EXIT")
    emit("19_stress_scale", "stress", scale, "Deterministic 620-command scale workload")

    churn = []
    pool = ["c%02d" % index for index in range(30)]
    for ident in pool[:10]:
        add(churn, ident, "Churn_" + ident, colors[rng.randrange(6)], rng.randint(0, 100))
    for step in range(590):
        action = rng.randrange(7)
        ident = pool[rng.randrange(30)]
        if action == 0:
            churn.append("ADD id=%s label=Churn_%s color=%s weight=%d" % (
                ident, ident, colors[rng.randrange(6)], rng.randint(0, 100)))
        elif action == 1:
            churn.append("UPDATE id=%s weight=%d color=%s" % (
                ident, rng.randint(0, 100), colors[rng.randrange(6)]))
        elif action == 2:
            other = pool[rng.randrange(30)]
            churn.append("LINK src=%s dst=%s label=touch weight=%d" % (
                ident, other, rng.randint(0, 100)))
        elif action == 3:
            churn.append("REMOVE id=%s" % ident)
        elif action == 4:
            churn.append("ROLLBACK steps=%d" % rng.randint(1, 4))
        elif action == 5:
            churn.append("FILTER color=%s sort=weight order=desc limit=%d" % (
                colors[rng.randrange(6)], rng.randint(1, 10)))
        else:
            churn.append("REPORT limit=%d" % rng.randint(1, 6))
    churn.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", churn, "600-command adversarial CRUD/query/rollback churn")

    manifest = {"schema_version": "2.0", "task_id": "p248_notegraph",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    with open(os.path.join(TEST_ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))
    print("stress sizes: %d, %d" % (len(scale), len(churn)))


if __name__ == "__main__":
    main()
