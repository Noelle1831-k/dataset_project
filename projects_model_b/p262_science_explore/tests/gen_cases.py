"""Deterministic case generator for the Science Explore protocol (seed 7777)."""
import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")

DOMAIN_INSTRUMENTS = {
    "physics": ("telescope", "calorimeter"),
    "chemistry": ("calorimeter", "reactor"),
    "biology": ("microscope", "sequencer"),
}


def reg(sid, domain, instrument, cal):
    return "REGISTER %s %s %s %d" % (sid, domain, instrument, cal)


def measure(sid, value):
    return "MEASURE %s %d" % (sid, value)


def amend(sid, index, value):
    return "AMEND %s %d %d" % (sid, index, value)


def build_cases():
    """Return the ordered (id, tag, description, lines) case tuple list."""
    rng = random.Random(SEED)
    cases = []

    cases.append(("01_smoke_basic", "smoke", "register, two trials, stats and rank", [
        "REGISTER A1 physics telescope 8500",
        "MEASURE A1 12",
        "MEASURE A1 18",
        "STATS",
        "RANK 2",
        "EXIT",
    ]))

    cases.append(("02_smoke_workflow", "smoke", "two domains, scan and leaderboard", [
        reg("B1", "biology", "microscope", 6000),
        reg("B2", "chemistry", "reactor", 7400),
        measure("B1", 5),
        measure("B1", -5),
        measure("B2", 40),
        "SCAN biology 0 10000",
        "SCAN chemistry 5000 10000",
        "STATS",
        "RANK 5",
        "EXIT",
    ]))

    cases.append(("03_func_register_policy", "functional",
                  "all legal pairings plus policy, duplicate and calibration guards", [
        reg("P1", "physics", "telescope", 8000),
        reg("P2", "physics", "calorimeter", 4000),
        reg("C1", "chemistry", "calorimeter", 7000),
        reg("C2", "chemistry", "reactor", 9500),
        reg("L1", "biology", "microscope", 3000),
        reg("L2", "biology", "sequencer", 5000),
        "REGISTER P3 physics microscope 6000",
        "REGISTER C3 chemistry telescope 6000",
        "REGISTER L3 biology reactor 6000",
        "REGISTER P1 physics telescope 1000",
        "REGISTER X9 astronomy telescope 5000",
        "REGISTER P4 physics telescope 10001",
        "REGISTER P5 physics telescope -1",
        "RANK 10",
        "STATS",
        "EXIT",
    ]))

    cases.append(("04_func_measure_median", "functional",
                  "lower median for even and odd counts with negative readings", [
        reg("M1", "biology", "sequencer", 9000),
        measure("M1", 10),
        measure("M1", 20),
        measure("M1", 30),
        measure("M1", 40),
        measure("M1", -1000),
        measure("M1", 1000),
        "AMEND M1 6 55",
        "AMEND M1 1 -40",
        "STATS",
        "RANK 3",
        "EXIT",
    ]))

    cases.append(("05_func_amend_effects", "functional",
                  "amend first, middle and last slots plus index bounds", [
        reg("E1", "physics", "calorimeter", 10000),
        measure("E1", 1),
        measure("E1", 2),
        measure("E1", 3),
        measure("E1", 4),
        "AMEND E1 1 500",
        "AMEND E1 2 -500",
        "AMEND E1 4 900",
        "AMEND E1 0 7",
        "AMEND E1 5 7",
        "AMEND E1 3 2000",
        "AMEND E1 2 0",
        "SCAN physics 0 10000",
        "EXIT",
    ]))

    cases.append(("06_func_discard_state", "functional",
                  "discard middle session then verify remaining aggregate", [
        reg("D1", "biology", "microscope", 7000),
        reg("D2", "biology", "microscope", 7000),
        reg("D3", "biology", "microscope", 7000),
        measure("D1", 3),
        measure("D2", 30),
        measure("D3", 300),
        "DISCARD D2",
        "DISCARD D2",
        measure("D2", 1),
        "STATS",
        "RANK 2",
        "SCAN biology 0 10000",
        "EXIT",
    ]))

    cases.append(("07_func_rollback_chain", "functional",
                  "two chained rollbacks unwind journal snapshots", [
        reg("R1", "chemistry", "reactor", 8800),
        measure("R1", 11),
        measure("R1", 22),
        measure("R1", 33),
        "ROLLBACK 2",
        "STATS",
        "MEASURE R1 44",
        "ROLLBACK 1",
        "STATS",
        "ROLLBACK 1",
        "STATS",
        "EXIT",
    ]))

    cases.append(("08_func_scan_window", "functional",
                  "inclusive score windows across three domains", [
        reg("W0", "physics", "telescope", 0),
        reg("W1", "chemistry", "reactor", 6000),
        reg("W2", "biology", "sequencer", 9000),
        reg("W3", "biology", "sequencer", 10000),
        "SCAN physics 0 10000",
        "SCAN biology 6333 6333",
        "SCAN biology 8000 10000",
        "SCAN chemistry 5001 6323",
        "SCAN chemistry 5001 6324",
        "SCAN physics 9999 10000",
        "EXIT",
    ]))

    cases.append(("09_func_rank_tiebreak", "functional",
                  "score ties resolved by calibration then identifier", [
        reg("T1", "biology", "microscope", 6000),
        reg("T2", "biology", "microscope", 6001),
        reg("T3", "biology", "microscope", 6002),
        reg("A1", "biology", "microscope", 6000),
        reg("Z9", "biology", "microscope", 6000),
        measure("T1", 1),
        measure("A1", 1),
        "RANK 2",
        "RANK 5",
        "SCAN biology 5333 5334",
        "EXIT",
    ]))

    cases.append(("10_func_stats_rollup", "functional",
                  "six sessions drive mean, median, p90 and outlier counts", [
        reg("S1", "physics", "telescope", 1000),
        reg("S2", "physics", "telescope", 5000),
        reg("S3", "physics", "telescope", 9000),
        reg("S4", "chemistry", "reactor", 10000),
        reg("S5", "chemistry", "reactor", 2500),
        reg("S6", "biology", "microscope", 7500),
        measure("S1", -900),
        measure("S1", 900),
        measure("S3", 5),
        measure("S3", 5),
        measure("S4", 7),
        measure("S4", 8),
        measure("S4", 900),
        measure("S4", 9),
        measure("S4", 10),
        "STATS",
        "SCAN physics 0 7000",
        "SCAN chemistry 0 9000",
        "EXIT",
    ]))

    cases.append(("11_edge_empty", "boundary",
                  "blank stream, empty registry queries and terminal verb", [
        "",
        "   ",
        "STATS",
        "RANK 1",
        "SCAN physics 0 10000",
        "SCAN biology 9000 9999",
        "ROLLBACK 1",
        "DISCARD NOBODY",
        "EXIT",
    ]))

    cases.append(("12_edge_thresholds", "boundary",
                  "exact calibration and capacity boundaries", [
        reg("K0", "biology", "microscope", 0),
        reg("K1", "biology", "microscope", 1),
        reg("K2", "chemistry", "reactor", 10000),
        reg("K3", "physics", "telescope", 9999),
        measure("K2", 0),
        measure("K2", 1),
        measure("K2", 2),
        measure("K2", 3),
        measure("K2", 4),
        measure("K2", 5),
        measure("K2", 6),
        measure("K2", 7),
        measure("K2", 8),
        measure("K2", 9),
        measure("K2", 10),
        measure("K2", 11),
        measure("K2", 11),
        measure("K2", 11),
        "SCAN chemistry 10000 10000",
        "SCAN physics 0 0",
        "ROLLBACK 300",
        "STATS",
        "EXIT",
    ]))

    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "value and index extremes, empty rollback and zero windows", [
        reg("X1", "physics", "telescope", 0),
        measure("X1", -1000),
        measure("X1", 1000),
        "AMEND X1 1 -1000",
        "AMEND X1 2 1000",
        "AMEND X1 0 0",
        "AMEND X1 3 0",
        "ROLLBACK 0",
        "ROLLBACK -5",
        "ROLLBACK 1",
        "SCAN physics 0 0",
        "SCAN physics 10000 0",
        "MEASURE X1 -1001",
        "MEASURE X1 1001",
        "STATS",
        "EXIT",
    ]))

    cases.append(("14_edge_single_and_ties", "boundary",
                  "single-trial sessions and identical score ordering", [
        reg("U1", "chemistry", "calorimeter", 5000),
        reg("U2", "chemistry", "calorimeter", 5000),
        reg("U3", "chemistry", "calorimeter", 5000),
        measure("U3", 7),
        measure("U2", 7),
        measure("U1", 7),
        "SCAN chemistry 0 10000",
        "RANK 3",
        "STATS",
        "EXIT",
    ]))

    cases.append(("15_cf_early_exits", "control_flow",
                  "EXIT short-circuits the stream and swallows later junk", [
        reg("Q1", "biology", "microscope", 8000),
        measure("Q1", 4),
        "RANK 1",
        "EXIT",
        reg("Q2", "biology", "microscope", 10000),
        "STATS",
        "NOT A COMMAND",
    ]))

    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "blank and invalid lines interleave with recovery commands", [
        "",
        reg("F1", "physics", "telescope", 7000),
        "MEASURE F1 1",
        "",
        "MEASURE",
        "MEASURE F2 1",
        measure("F1", -3),
        "GARBAGE 1 2",
        "AMEND F1 0 5",
        amend("F1", 2, 60),
        "",
        "STATS",
        "EXIT",
        "STATS",
    ]))

    cases.append(("17_err_syntax_args", "error_handling",
                  "arity, numeric decoding and identifier syntax failures", [
        "REGISTER",
        "REGISTER R1",
        reg("R1", "physics", "telescope", 4000).replace("4000", "abc"),
        "REGISTER R2 physics telescope 4000.5",
        "REGISTER 1R physics telescope 4000",
        "REGISTER R-3 physics telescope 4000",
        "REGISTER THISIDENTIFIERISFARTOOLONG physics telescope 4000",
        "MEASURE R1",
        "MEASURE R1 one",
        "MEASURE R1 1.5",
        "MEASURE R1 --5",
        "MEASURE R1 99999999999999999999",
        "AMEND R1 1",
        "DISCARD",
        "ROLLBACK",
        "ROLLBACK two",
        "SCAN physics 1",
        "SCAN physics -1 5",
        "RANK",
        "RANK 0",
        "RANK 21",
        "STATS extra",
        "EXIT",
    ]))

    cases.append(("18_err_domain_recovery", "error_handling",
                  "domain failures followed by a fully valid recovery path", [
        "REGISTER V1 astronomy telescope 5000",
        "REGISTER V2 physics microscope 5000",
        "REGISTER V3 chemistry telescope 5000",
        "REGISTER V1 physics telescope 11000",
        "MEASURE V9 5",
        "AMEND V9 1 5",
        "DISCARD V9",
        reg("V1", "physics", "telescope", 10000),
        measure("V1", 0),
        "AMEND V1 1 900",
        "AMEND V1 2 900",
        "REGISTER V1 physics telescope 10000",
        "DISCARD V1",
        "STATS",
        "ROLLBACK 2",
        "RANK 1",
        "EXIT",
    ]))

    scale = []
    cal_values = (0, 1000, 3333, 5000, 7000, 8500, 9999, 10000)
    for index in range(90):
        domain = ("physics", "chemistry", "biology")[index % 3]
        instrument = DOMAIN_INSTRUMENTS[domain][index % 2]
        cal = rng.choice(cal_values) if cal_values else 5000
        scale.append(reg("X%02d" % index, domain, instrument, cal))
    for step in range(420):
        pick = rng.randrange(0, 90)
        sid = "X%02d" % pick
        value = rng.randrange(-1000, 1001)
        scale.append(measure(sid, value))
        if step % 17 == 0:
            scale.append(amend(sid, rng.randrange(1, 3), rng.randrange(-200, 201)))
        if step % 23 == 0:
            domain = ("physics", "chemistry", "biology")[rng.randrange(0, 3)]
            scale.append("SCAN %s %d %d" % (domain, 0, rng.randrange(1000, 10001)))
        if step % 61 == 0:
            scale.append("RANK %d" % rng.randrange(1, 6))
    scale.append("STATS")
    scale.append("RANK 10")
    scale.append("EXIT")
    cases.append(("19_stress_scale", "stress",
                  "600+ mixed registrations, trials, scans and rankings", scale))

    churn = []
    churn_ids = ["H%02d" % index for index in range(24)]
    for index, sid in enumerate(churn_ids):
        domain = ("physics", "chemistry", "biology")[index % 3]
        churn.append(reg(sid, domain, DOMAIN_INSTRUMENTS[domain][0], 4000 + index * 250))
        churn.append(measure(sid, index - 12))
    for cycle in range(30):
        pick = churn_ids[rng.randrange(0, len(churn_ids))]
        action = rng.randrange(0, 8)
        if action == 0:
            churn.append(measure(pick, rng.randrange(-50, 51)))
        elif action == 1:
            churn.append(amend(pick, 1, rng.randrange(-50, 51)))
        elif action == 2:
            churn.append("DISCARD " + pick)
        elif action == 3:
            churn.append("ROLLBACK %d" % rng.randrange(1, 4))
        elif action == 4:
            churn.append("SCAN chemistry 0 9000")
        elif action == 5:
            churn.append("RANK 4")
        elif action == 6:
            churn.append(measure(pick, 1001))
        else:
            churn.append(reg(pick, "biology", "sequencer", 6500))
    churn.append("STATS")
    churn.append("SCAN biology 0 10000")
    churn.append("RANK 6")
    cases.append(("20_stress_adversarial_churn", "stress",
                  "interleaved create/update/remove/rollback/query cycles", churn))

    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    records = []
    for case_id, tag, description, lines in build_cases():
        rel_in = "cases/%s.in" % case_id
        path = os.path.join(HERE, rel_in)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        records.append({
            "id": case_id,
            "tag": tag,
            "in_file": rel_in,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p262_science_explore",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(records))


if __name__ == "__main__":
    main()
