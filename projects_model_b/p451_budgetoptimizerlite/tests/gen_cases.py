"""Deterministic case generator for BudgetOptimizerLite (Model-B cohort)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 7777


def as_lines(*chunks):
    """Flatten literal chunks and generated line lists into one list."""
    out = []
    for chunk in chunks:
        if isinstance(chunk, str):
            out.append(chunk)
        else:
            out.extend(chunk)
    return out


def fill_basic():
    """Register a small envelope set with varied utilisation bands."""
    return [
        "REGISTER rent 120000", "REGISTER food 45000", "REGISTER fun 15000",
        "REGISTER transit 22000", "REGISTER health 30000", "REGISTER misc 8000",
        "SPEND rent 60000", "SPEND food 40500", "SPEND fun 1500",
        "SPEND transit 22000", "SPEND health 31000", "SPEND misc 100",
    ]


def build_functional(rng):
    """Return the eight functional cases (03..10)."""
    cases = []

    cases.append(("03_func_register_spend", "functional",
                  "Register several envelopes, detect duplicates and charge spending.",
                  as_lines(fill_basic(), [
                      "REGISTER rent 99999", "SPEND food 1000", "SPEND rent 60000",
                      "SPEND health 500", "SPEND ghost 100", "FILTER ALL", "REPORT",
                      "EXIT", "SPEND misc 1",
                  ])))

    cases.append(("04_func_adjust_limits", "functional",
                  "Adjust limits upward and downward with policy rejection branches.",
                  as_lines([
                      "REGISTER plan 40000", "SPEND plan 15000", "ADJUST plan 20000",
                      "ADJUST plan -10000", "ADJUST plan 0", "ADJUST plan -30000",
                      "SPEND plan 30000", "ADJUST plan -30000", "ADJUST plan 70000",
                      "FILTER ALL", "REPORT", "ROLLBACK 2", "REPORT", "EXIT",
                  ])))

    cases.append(("05_func_remove_recovery", "functional",
                  "Remove an envelope, re-register the id and roll the archive back.",
                  as_lines([
                      "REGISTER save 70000", "SPEND save 35000", "REMOVE save",
                      "SPEND save 100", "REGISTER save 90000", "SPEND save 10000",
                      "FILTER ALL", "ROLLBACK 1", "FILTER ALL", "ROLLBACK 1",
                      "FILTER ALL", "ROLLBACK 1", "REPORT", "EXIT",
                  ])))

    cases.append(("06_func_filter_modes", "functional",
                  "Filter across ALL, OK, NEAR and OVER bands.",
                  as_lines(fill_basic(), [
                      "FILTER OK", "FILTER NEAR", "FILTER OVER", "FILTER ALL",
                      "FILTER ALL 0 10000", "FILTER ALL 10000 20000", "FILTER ALL 20000 20000",
                      "EXIT",
                  ])))

    cases.append(("07_func_filter_ranges", "functional",
                  "Utilisation windows with exact endpoints and reversed bounds.",
                  as_lines([
                      "REGISTER a 10000", "REGISTER b 10000", "REGISTER c 10000",
                      "REGISTER d 10000", "SPEND a 1000", "SPEND b 5000",
                      "SPEND c 9000", "SPEND d 10000",
                      "FILTER ALL 0 1000", "FILTER ALL 1000 5000", "FILTER ALL 5000 9000",
                      "FILTER ALL 9000 10000", "FILTER ALL 10001 100000",
                      "FILTER ALL 5000 1000", "FILTER NEAR 9000 10000",
                      "FILTER ALL 0", "EXIT",
                  ])))

    cases.append(("08_func_rollback_chain", "functional",
                  "Nested rollback chains rewind register, spend and remove frames.",
                  as_lines([
                      "REGISTER alpha 50000", "SPEND alpha 10000", "ADJUST alpha 5000",
                      "REGISTER beta 20000", "SPEND beta 20000", "REMOVE beta",
                      "REPORT", "ROLLBACK 4", "REPORT", "ROLLBACK 2",
                      "ROLLBACK 1", "REPORT", "ROLLBACK 1", "REPORT", "EXIT",
                  ])))

    cases.append(("09_func_report_stats", "functional",
                  "Seven envelopes drive mean, odd median and nearest-rank p90.",
                  as_lines([
                      "REGISTER a 100000", "REGISTER b 50000", "REGISTER c 30000",
                      "REGISTER d 40000", "REGISTER e 20000", "REGISTER f 60000",
                      "REGISTER g 70000", "SPEND a 10000", "SPEND b 20000",
                      "SPEND c 5000", "SPEND d 40000", "SPEND e 2000",
                      "SPEND f 9000", "SPEND g 35000", "REPORT", "EXIT",
                  ])))

    cases.append(("10_func_threshold_alerts", "functional",
                  "Alert triggers fire only on the first over-limit crossing.",
                  as_lines([
                      "REGISTER one 10000", "REGISTER two 30000", "REGISTER three 5000",
                      "SPEND one 9999", "SPEND one 1", "SPEND one 500",
                      "SPEND one 500", "SPEND two 31000", "SPEND three 5000",
                      "SPEND three 1", "REPORT", "ROLLBACK 3", "REPORT", "EXIT",
                  ])))
    return cases


def build_boundary():
    """Return the four boundary cases (11..14)."""
    cases = []
    cases.append(("11_edge_empty", "boundary",
                  "Empty state reporting, blank lines and rollback with no history.",
                  as_lines([
                      "", "   ", "REPORT", "FILTER ALL", "FILTER OK",
                      "ROLLBACK 1", "ROLLBACK 1000", "REPORT", "EXIT", "",
                  ])))
    cases.append(("12_edge_thresholds", "boundary",
                  "Exact sweeps across 8999, 9000, 10000 and 10001 basis points.",
                  as_lines([
                      "REGISTER t1 10000", "SPEND t1 8999", "FILTER OK", "FILTER NEAR",
                      "SPEND t1 1", "FILTER OK", "FILTER NEAR", "SPEND t1 1000",
                      "FILTER NEAR", "SPEND t1 1", "FILTER NEAR", "FILTER OVER",
                      "REGISTER tiny 1", "SPEND tiny 1", "FILTER ALL", "REPORT",
                      "EXIT",
                  ])))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "Zero, negative and maximum-magnitude integers across fields.",
                  as_lines([
                      "REGISTER zero 0", "REGISTER neg -100", "REGISTER huge 100000001",
                      "REGISTER one 1", "SPEND one -5", "SPEND one 0",
                      "SPEND one 100000000", "ADJUST one 100000000",
                      "ADJUST one -100000000", "REGISTER one 1", "FILTER ALL",
                      "REPORT", "ROLLBACK 2", "REPORT", "EXIT",
                  ])))
    cases.append(("14_edge_single_and_ties", "boundary",
                  "Identical utilisation ties broken by ascending identifier.",
                  as_lines([
                      "REGISTER aa 10000", "REGISTER bb 20000", "REGISTER cc 30000",
                      "REGISTER dd 10000", "SPEND aa 9000", "SPEND bb 18000",
                      "SPEND cc 27000", "SPEND dd 9500", "REPORT", "FILTER NEAR",
                      "REMOVE dd", "REPORT", "FILTER NEAR", "ROLLBACK 1",
                      "REPORT", "EXIT",
                  ])))
    return cases


def build_control(rng):
    """Return the two control-flow cases (15..16)."""
    early = as_lines([
        "BOGUS first", "FILTER ALL", "", "REPORT", "SPEND missing 10",
        "EXIT", "REGISTER late 1000", "SPEND late 500", "REPORT",
    ])
    loop = []
    for i in range(12):
        loop.append("REGISTER item%02d %d" % (i, 8000 + i * 700))
        if i % 2 == 0:
            loop.append("SPEND item%02d %d" % (i, rng.randint(100, 6000)))
        else:
            loop.append("FILTER ALL")
        if i % 3 == 0:
            loop.append("NOPE noise%d" % i)
        if i % 4 == 0:
            loop.append("ROLLBACK 1")
        if i % 5 == 0:
            loop.append("REPORT")
    loop.extend(["FILTER OVER", "QUIT", "REGISTER after 5000", "REPORT"])
    return [
        ("15_cf_early_exits", "control_flow",
         "EXIT short-circuits trailing commands; guards absorb junk input.", early),
        ("16_cf_loop_continue_break", "control_flow",
         "Long alternating loop with interleaved noise and a QUIT break.", as_lines(loop)),
    ]


def build_errors():
    """Return the two error-handling cases (17..18)."""
    syntax = [
        "REGISTER", "REGISTER onlyid", "REGISTER a b c", "SPEND", "SPEND a",
        "ADJUST", "ADJUST a", "REMOVE", "REMOVE a b", "ROLLBACK",
        "ROLLBACK 1 2", "FILTER", "REPORT extra", "BOGUS thing",
        "spend a 5", "Register a 5", "REGISTER ok1 5000", "SPEND ok1 500",
        "FILTER ALL", "REPORT", "EXIT",
    ]
    domain = [
        "REGISTER FOO 1000", "REGISTER 9lives 1000", "REGISTER _lead 1000",
        "REGISTER thisidentifieriswaytoolong 1000", "REGISTER dup 1000",
        "REGISTER dup 1000", "SPEND dup abc", "SPEND ghost 100",
        "SPEND dup 800", "ADJUST dup -500", "ADJUST dup 999999999",
        "FILTER XX", "FILTER ALL 9000 100", "FILTER ALL -1",
        "ROLLBACK 0", "ROLLBACK 500", "REMOVE ghost", "SPEND 9lives 100",
        "REPORT", "REGISTER ok 2000", "SPEND ok 100", "ADJUST ok 300",
        "FILTER ALL", "REPORT", "EXIT",
    ]
    return [
        ("17_err_syntax_args", "error_handling",
         "Bad arity, bad verb and case variants followed by a valid recovery.",
         as_lines(syntax)),
        ("18_err_domain_recovery", "error_handling",
         "Domain and range failures interleaved with successful recovery ops.",
         as_lines(domain)),
    ]


def build_stress(rng):
    """Return the two stress cases (19..20)."""
    scale = []
    limits = {}
    for i in range(60):
        ident = "box%02d" % i
        limit = 10000 + i * 1375
        limits[ident] = limit
        scale.append("REGISTER %s %d" % (ident, limit))
    for i in range(280):
        ident = "box%02d" % rng.randrange(60)
        pick = rng.randrange(100)
        if pick < 70:
            limit = limits[ident]
            amount = rng.randint(1, max(1, limit // 2))
            scale.append("SPEND %s %d" % (ident, amount))
        elif pick < 86:
            delta = rng.randint(-limit // 3, limit // 3)
            scale.append("ADJUST %s %d" % (ident, delta))
        elif pick < 94:
            mode = ("ALL", "OK", "NEAR", "OVER")[i % 4]
            scale.append("FILTER %s" % mode)
        else:
            scale.append("REPORT")
    for i in range(120):
        ident = "box%02d" % rng.randrange(60)
        if i % 3 == 0:
            scale.append("ROLLBACK 1")
        elif i % 3 == 1:
            scale.append("SPEND %s %d" % (ident, rng.randint(1, 4000)))
        else:
            scale.append("REMOVE %s" % ident)
    for i in range(80):
        ident = "box%02d" % rng.randrange(60)
        limit = rng.randint(5000, 150000)
        scale.append("REGISTER %s %d" % (ident, limit))
        scale.append("FILTER ALL")
    scale.extend(["REPORT", "ROLLBACK 3", "REPORT", "EXIT"])

    churn = []
    for cycle in range(36):
        ident = "w%02d" % (cycle % 10)
        limit = 8000 + (cycle % 7) * 2500
        churn.append("REGISTER %s %d" % (ident, limit))
        churn.append("SPEND %s %d" % (ident, 1 + (cycle * 977) % limit))
        if cycle % 2 == 0:
            churn.append("ADJUST %s %d" % (ident, 500 + cycle * 25))
        else:
            churn.append("FILTER %s" % ("NEAR", "OVER", "OK", "ALL")[cycle % 4])
        if cycle % 3 == 0:
            churn.append("ROLLBACK 2")
        if cycle % 5 == 0:
            churn.append("REMOVE %s" % ident)
            churn.append("SPEND %s 50" % ident)
        if cycle % 4 == 1:
            churn.append("REPORT")
        churn.append("FILTER ALL 0 100000")
    churn.extend(["REPORT", "ROLLBACK 5", "REPORT", "ROLLBACK 1000", "EXIT"])

    return [
        ("19_stress_scale", "stress",
         "Roughly 600 deterministic register/spend/adjust/filter commands.", as_lines(scale)),
        ("20_stress_adversarial_churn", "stress",
         "Interleaved create/update/remove/rollback/query churn cycles.", as_lines(churn)),
    ]


def main():
    """Write every .in file and the manifest consumed by the runner."""
    rng = random.Random(SEED)
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    cases.extend([
        ("01_smoke_basic", "smoke",
         "Register, spend across bands and print a full report.",
         as_lines(fill_basic(), ["REPORT", "FILTER ALL", "EXIT"])),
        ("02_smoke_workflow", "smoke",
         "Full lifecycle: spend, adjust, filter, rollback and report.",
         as_lines(["REGISTER food 50000", "SPEND food 15000", "SPEND food 30000",
                   "ADJUST food 10000", "FILTER NEAR", "ROLLBACK 1", "REPORT",
                   "REMOVE food", "REPORT", "EXIT"])),
    ])
    cases.extend(build_functional(rng))
    cases.extend(build_boundary())
    cases.extend(build_control(rng))
    cases.extend(build_errors())
    cases.extend(build_stress(rng))

    manifest_cases = []
    for case_id, tag, description, lines in cases:
        in_name = case_id + ".in"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })

    manifest = {
        "schema_version": "2.0",
        "task_id": "p451_budgetoptimizerlite",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
