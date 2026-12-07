"""Deterministic generator for the City Traffic Manager semantic suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)

manifest_cases = []


def road(rid, src, dst, cap, dem, cost):
    return "ADD %s %s %s %d %d %d" % (rid, src, dst, cap, dem, cost)


def emit(case_id, tag, lines, description):
    text = "\n".join(lines)
    if len(text) > 0:
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    manifest_cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    return text


def build_fixed():
    emit("01_smoke_basic", "smoke", [
        "INIT 500",
        road("a1", "N1", "N2", 60, 20, 100),
        "QUERY a1",
        "STATS",
        "QUIT",
    ], "initialise, build one road, inspect it, close the session")

    emit("02_smoke_workflow", "smoke", [
        "INIT 900",
        road("w1", "X", "Y", 80, 25, 150),
        road("w2", "Y", "Z", 40, 20, 200),
        "SIGNAL X 3 6",
        "SIGNAL Y 2 7",
        "STEP 6",
        "RANK 3",
        "STATS",
        "QUIT",
    ], "two-road network with two signals stepped for six ticks")

    emit("03_func_crud", "functional", [
        "INIT 5000",
        road("c1", "A", "B", 60, 20, 100),
        road("c2", "B", "C", 45, 15, 250),
        road("c3", "C", "A", 30, 10, 150),
        "ADD c4 D D 30 10 0",
        "QUERY c1",
        "QUERY c2",
        "QUERY ghost",
        "DROP c2",
        "QUERY c2",
        road("c2", "B", "C", 45, 15, 250),
        "DROP c1",
        "STATS",
        "QUIT",
    ], "create/read/delete cycle with a rejected self-loop and a rebuild")

    emit("04_func_budget", "functional", [
        "INIT 100",
        road("b1", "X", "Y", 50, 10, 40),
        road("b2", "Y", "Z", 50, 10, 60),
        "QUERY b1",
        road("b3", "Z", "W", 50, 10, 1),
        "DROP b1",
        road("b4", "Z", "W", 50, 10, 20),
        "STATS",
        "DROP b4",
        "STATS",
        "QUIT",
    ], "exact-budget spend, refusal when short, half-cost refund on demolition")

    emit("05_func_signal_cycle", "functional", [
        "INIT 1000",
        road("s1", "P", "Q", 10, 5, 100),
        "SIGNAL P 1 3",
        "STEP 9",
        "QUERY s1",
        "SIGNAL P 2 4",
        "STEP 4",
        "QUERY s1",
        "UNDO",
        "SIGNAL P 3 3",
        "STEP 1",
        "QUERY s1",
        "QUIT",
    ], "signal timing rewrites, alternating green phases and timing undo")

    emit("06_func_step_flow", "functional", [
        "INIT 500",
        road("f1", "A", "B", 40, 30, 100),
        road("f2", "B", "C", 20, 35, 100),
        road("f3", "C", "A", 100, 0, 100),
        "STEP 4",
        "QUERY f1",
        "QUERY f2",
        "QUERY f3",
        "RANK 3",
        "STATS",
        "STEP 2",
        "STATS",
        "QUIT",
    ], "capacity larger than demand drains, capacity smaller builds a queue")

    emit("07_func_undo_add", "functional", [
        "INIT 300",
        road("u1", "A", "B", 10, 5, 120),
        road("u2", "B", "C", 10, 5, 80),
        "STATS",
        "UNDO",
        "QUERY u2",
        "UNDO",
        "QUERY u1",
        "STATS",
        "UNDO",
        road("u3", "A", "B", 10, 5, 300),
        "QUIT",
    ], "two ADD rollbacks restore budget, third undo is refused")

    emit("08_func_undo_step", "functional", [
        "INIT 400",
        road("t1", "A", "B", 5, 8, 50),
        "SIGNAL A 1 2",
        "STEP 6",
        "STATS",
        "UNDO",
        "STATS",
        "STEP 3",
        "QUERY t1",
        "STATS",
        "UNDO",
        "UNDO",
        "QUIT",
    ], "STEP snapshots restore tick, queues, moved, delay and peak")

    emit("09_func_rank_ties", "functional", [
        "INIT 1000",
        road("b2", "hub", "q1", 6, 10, 0),
        road("a10", "hub", "q2", 6, 10, 0),
        road("a2", "other", "q3", 6, 10, 0),
        road("B1", "hub", "q4", 6, 10, 0),
        road("z_9", "zed", "q5", 6, 10, 0),
        road("m-1", "mix", "q6", 6, 10, 0),
        "STEP 3",
        "RANK 6",
        "RANK 2",
        "RANK 3 hub",
        "RANK 4 zed",
        "QUIT",
    ], "six identical queues ordered by ASCII id, plus node-filtered ranks")

    emit("10_func_stats_median", "functional", [
        "INIT 1000",
        road("m1", "A", "B", 10, 5, 0),
        road("m2", "A", "C", 10, 15, 0),
        road("m3", "A", "D", 10, 25, 0),
        road("m4", "A", "E", 10, 35, 0),
        "STEP 1",
        "STATS",
        "STEP 1",
        "STATS",
        "DROP m1",
        "STATS",
        "QUIT",
    ], "even median pairs, mean flooring and an odd median after a drop")

    emit("11_edge_empty", "boundary", ["", "   ", "\t", ""],
         "empty and whitespace-only stdin terminates silently at EOF")

    emit("12_edge_thresholds", "boundary", [
        "INIT 250",
        road("e1", "E1", "E2", 1, 1, 250),
        "SIGNAL E1 19 20",
        road("z0", "E3", "E4", 5, 0, 0),
        "STEP 20",
        "STATS",
        "RANK 1",
        "QUERY e1",
        "STEP 1",
        "STATS",
        "QUIT",
    ], "cost == budget, cap == demand, green 19/20 gives exactly 9500 bp")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "INIT 0",
        road("g1", "A", "B", 100000, 0, 0),
        road("g2", "A", "C", 100000, 0, 1),
        "ADD g3 A A 5 5 0",
        "ADD g4 A B -1 5 0",
        "ADD g5 A B +5 5 0",
        "ADD g6 A B 5 5 1.5",
        "ADD g7 A B 5 5 999999999999999999",
        "SIGNAL A 0 5",
        "SIGNAL A 6 5",
        "STEP -1",
        "STEP 0",
        "RANK 0",
        "RANK 1001",
        "UNDO",
        "QUERY g1",
        "STATS",
        "STEP 1",
        "STATS",
        "QUIT",
    ], "zero budget, zero demand, negatives, plus signs, floats and overflow")

    emit("14_edge_single_and_ties", "boundary", [
        "INIT 100",
        road("only", "N", "N2", 3, 7, 100),
        "RANK 1",
        "RANK 5",
        "STEP 2",
        "RANK 3",
        "QUERY only",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ], "single road, rank larger than the fleet, oversaturated capacity")

    emit("15_cf_early_exits", "control_flow", [
        "ADD x A B 1 1 0",
        "INIT 50",
        "QUERY x",
        "STEP 10",
        "QUIT",
        road("y", "A", "B", 1, 1, 0),
        "STEP 5",
        "STATS",
    ], "command before INIT, then QUIT halts the stream mid-script")

    emit("16_cf_loop_continue_break", "control_flow", [
        "INIT 600",
        road("l1", "N1", "N2", 4, 6, 100),
        "SIGNAL N1 1 2",
        "STEP 1",
        "QUERY l1",
        "STEP 1",
        "QUERY l1",
        "STEP 1",
        "QUERY l1",
        "STEP 1",
        "QUERY l1",
        "STEP 1",
        "QUERY l1",
        "STEP 1",
        "QUERY l1",
        "RANK 2",
        "RANK 1 N1",
        "RANK 2 N9",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ], "one-tick loops across alternating phases, empty filter, stacked undo")

    emit("17_err_syntax_args", "error_handling", [
        "STATS",
        "INIT",
        "INIT 5 6",
        "INIT -3",
        "ADD",
        "ADD a1 A B 5",
        road("a1", "A", "B", 5, 5, 0) + " 9",
        "FOO 1",
        "INIT 200",
        "step 5",
        road("ok", "A", "B", 10, 2, 10),
        "QUERY ok extra",
        "QUERY",
        "SIGNAL A 2",
        "SIGNAL A x 5",
        "UNDO",
        "QUERY ok",
        "RANK",
        "RANK 2 extra extra",
        "STATS",
        "EOF",
        "ADD zz A B 1 1 0",
    ], "syntax, arity and numeric faults followed by valid recovery, then EOF")

    emit("18_err_domain_recovery", "error_handling", [
        "INIT 60",
        road("a1", "A", "B", 10, 5, 30),
        "ADD a1 A C 10 5 30",
        road("a2", "A", "B", 10, 5, 40),
        "UNDO",
        "QUERY a1",
        "DROP a1",
        road("b1", "A", "B", 10, 5, 60),
        road("b2", "B", "C", 10, 5, 0),
        "STEP 2",
        "DROP b1",
        "UNDO",
        "DROP b2",
        "UNDO",
        road("c1", "C", "D", 5, 1, 0),
        "STATS",
        "INIT 1",
        "QUIT",
    ], "duplicate, budget, missing-id and empty-undo faults with recovery")

    build_stress()
    build_churn()


def build_stress():
    lines = ["INIT 1000000000"]
    ids = []
    for index in range(40):
        rid = "r%d" % index
        ids.append(rid)
        cap = RNG.randint(40, 120)
        dem = RNG.randint(0, 20)
        lines.append(road(rid, "n%d" % index, "n%d" % (index + 1), cap, dem,
                          RNG.randint(0, 50)))
    for index in range(0, 12):
        green = RNG.randint(1, 6)
        cycle = RNG.randint(green, 8)
        lines.append("SIGNAL n%d %d %d" % (index, green, cycle))
    spare = 40
    steps = 0
    while len(lines) < 600:
        choice = RNG.randint(0, 99)
        if choice < 45:
            lines.append("STEP %d" % RNG.randint(1, 30))
            steps += 1
        elif choice < 58:
            lines.append("QUERY %s" % ids[RNG.randint(0, len(ids) - 1)])
        elif choice < 70:
            lines.append("RANK %d" % RNG.randint(1, 12))
        elif choice < 78:
            lines.append("STATS")
        elif choice < 86:
            node = "n%d" % RNG.randint(0, 20)
            green = RNG.randint(1, 5)
            cycle = RNG.randint(green, 9)
            lines.append("SIGNAL %s %d %d" % (node, green, cycle))
        elif choice < 94 and spare < 90:
            rid = "x%d" % spare
            lines.append(road(rid, "n%d" % RNG.randint(0, 20),
                              "n%d" % RNG.randint(21, 40),
                              RNG.randint(40, 100), RNG.randint(0, 15),
                              RNG.randint(0, 40)))
            ids.append(rid)
            spare += 1
        elif len(ids) > 5:
            victim = ids.pop(RNG.randint(0, len(ids) - 1))
            lines.append("DROP %s" % victim)
        else:
            lines.append("UNDO")
        if len(lines) % 37 == 0:
            lines.append("STATS")
    while len(lines) < 640:
        lines.append("STEP %d" % RNG.randint(1, 20))
        steps += 1
    lines.append("STATS")
    lines.append("RANK 10")
    lines.append("QUIT")
    if len(lines) < 520 or len(lines) > 800:
        raise RuntimeError("stress scale outside 520..800: %d" % len(lines))
    emit("19_stress_scale", "stress", lines,
         "%d deterministic commands over a 40-road grid" % len(lines))


def build_churn():
    lines = ["INIT 2000000"]
    lines.append(road("k0", "s0", "s1", 30, 12, 10))
    lines.append(road("k1", "s1", "s2", 25, 18, 20))
    lines.append("SIGNAL s0 2 5")
    live = ["k0", "k1"]
    serial = 2
    for round_index in range(24):
        lines.append("STEP %d" % (round_index % 6 + 1))
        lines.append("QUERY %s" % live[round_index % len(live)])
        lines.append(road("k%d" % serial, "s%d" % (round_index % 7),
                          "s%d" % ((round_index + 2) % 9), 15, 20, 25))
        live.append("k%d" % serial)
        serial += 1
        lines.append("RANK 3")
        lines.append("UNDO")
        lines.append("UNDO")
        if round_index % 3 == 0 and len(live) > 1:
            victim = live.pop(1)
            lines.append("DROP %s" % victim)
            lines.append("QUERY %s" % victim)
        if round_index % 4 == 0:
            lines.append("UNDO")
            lines.append("UNDO")
            lines.append("UNDO")
        lines.append("STATS")
        if round_index % 5 == 0:
            lines.append("SIGNAL s%d %d %d" % (round_index % 7,
                                              round_index % 3 + 1, 4))
    lines.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", lines,
         "interleaved add/step/rank/undo/drop churn over %d commands" % len(lines))


def main():
    os.makedirs(CASES, exist_ok=True)
    build_fixed()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p024_city_traffic_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as out:
        json.dump(manifest, out, indent=2)
        out.write("\n")
    print("cases=%d tags=%s" % (
        len(manifest_cases),
        sorted({case["tag"] for case in manifest_cases})))


if __name__ == "__main__":
    main()
