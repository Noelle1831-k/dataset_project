"""Deterministic case generator for p436_calculator (fixed seed 7777)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 7777
KINDS = ("ALL", "RAW", "SCI", "CONV", "PCT")
STATUSES = ("ALL", "ACTIVE", "ARCHIVED")
OPS = ("EQ", "NE", "LT", "LE", "GT", "GE")
UNITS = ("M", "CM", "MM", "KM", "IN", "FT")


def build_cases(rng):
    """Return (cases, lines) pairs covering every required tag."""
    cases = []

    def add(cid, tag, lines, description):
        cases.append({"id": cid, "tag": tag, "lines": lines, "description": description})

    add("01_smoke_basic", "smoke", [
        "REGISTER alpha RAW 1000",
        "REGISTER beta RAW -2500",
        "INSPECT 1",
        "INSPECT 2",
        "REPORT",
        "EXIT",
    ], "Two raw slots, inspection and an aggregate report.")

    add("02_smoke_workflow", "smoke", [
        "REGISTER total_raw RAW 125000",
        "REGISTER ratio PCT 1250",
        "REGISTER scale SCI 33:-1",
        "REGISTER span CONV 12 unit=CM",
        "UPDATE 1 value 250000",
        "FILTER ALL ACTIVE GE 100000",
        "LEADERBOARD 2 ALL",
        "INSPECT 2",
        "ROLLBACK 2",
        "REPORT ALL",
        "EXIT",
    ], "End-to-end register/update/query/rollback workflow.")

    add("03_func_raw_register", "functional", [
        "REGISTER atom RAW 0",
        "REGISTER ion RAW -4096",
        "REGISTER mesh RAW 999999",
        "REGISTER atom RAW 1",
        "REGISTER atom2 RAW 1",
        "REGISTER _tmp RAW -1",
        "INSPECT 1",
        "INSPECT 3",
        "INSPECT 5",
        "REPORT RAW",
        "EXIT",
    ], "Raw registration, duplicate rejection and underscore names.")

    add("04_func_sci_policy", "functional", [
        "REGISTER nano SCI 15:-9",
        "REGISTER micro SCI -15:-9",
        "REGISTER kilo SCI 7:3",
        "REGISTER zero SCI 0:-5",
        "REGISTER big SCI 1000000000:0",
        "REGISTER huge SCI 1000000001:0",
        "REGISTER far SCI 5:10",
        "REGISTER frac SCI 5:-1",
        "UPDATE 1 value 12:-3",
        "UPDATE 2 value -12:-3",
        "FILTER SCI ALL LT 0",
        "REPORT SCI",
        "EXIT",
    ], "Scientific mantissa/exponent encoding with truncation toward zero.")

    add("05_func_pct_conv", "functional", [
        "REGISTER p_zero PCT 0",
        "REGISTER p_half PCT 5000",
        "REGISTER p_full PCT 10000",
        "REGISTER p_over PCT 10001",
        "REGISTER m1 CONV 3 unit=M",
        "REGISTER m2 CONV -3 unit=M",
        "REGISTER cm CONV 7 unit=CM",
        "REGISTER inch CONV 2 unit=IN",
        "REGISTER foot CONV 1 unit=FT",
        "REGISTER bad CONV 4 unit=YD",
        "FILTER CONV ALL LT 0",
        "LEADERBOARD 3 CONV",
        "REPORT CONV",
        "EXIT",
    ], "Basis-point percentages and integer unit conversion factors.")

    add("06_func_update_fields", "functional", [
        "REGISTER first RAW 10",
        "REGISTER second RAW 20",
        "UPDATE 1 name renamed",
        "UPDATE 1 value -333",
        "UPDATE 1 kind SCI",
        "UPDATE 2 status ARCHIVED",
        "UPDATE 2 value 77",
        "UPDATE 2 status ACTIVE",
        "UPDATE 2 value 88",
        "UPDATE 1 name second",
        "INSPECT 1",
        "INSPECT 2",
        "FILTER ALL ALL GE 0",
        "EXIT",
    ], "Field-by-field mutation including rename collision and archive guard.")

    add("07_func_remove_archive", "functional", [
        "REGISTER one RAW 100",
        "REGISTER two RAW 200",
        "REMOVE 1",
        "REMOVE 1",
        "INSPECT 1",
        "REMOVE 9",
        "ROLLBACK 2",
        "INSPECT 1",
        "REMOVE 2",
        "ROLLBACK 1",
        "LEADERBOARD 3 ALL",
        "REPORT ALL",
        "EXIT",
    ], "Archive semantics, double removal and rollback restoration.")

    add("08_func_filter_ops", "functional", [
        "REGISTER neg RAW -5000",
        "REGISTER zero RAW 0",
        "REGISTER pos RAW 5000",
        "REGISTER sci SCI 5:3",
        "FILTER ALL ALL EQ 0",
        "FILTER ALL ALL NE 0",
        "FILTER ALL ALL LT 5000",
        "FILTER ALL ALL LE 5000",
        "FILTER ALL ALL GT 0",
        "FILTER ALL ALL GE 0",
        "FILTER SCI ACTIVE GE 0",
        "FILTER PCT ALL EQ 0",
        "EXIT",
    ], "All six comparison operators across kind and status scopes.")

    add("09_func_leaderboard_ties", "functional", [
        "REGISTER t1 RAW 500",
        "REGISTER t2 RAW 500",
        "REGISTER t3 RAW 500",
        "REGISTER low RAW 100",
        "REGISTER high RAW 900",
        "LEADERBOARD 0 ALL",
        "LEADERBOARD 2 ALL",
        "LEADERBOARD 5 ALL",
        "LEADERBOARD 25 ALL",
        "LEADERBOARD 3 RAW",
        "LEADERBOARD 2 SCI",
        "REMOVE 5",
        "LEADERBOARD 4 ALL",
        "EXIT",
    ], "Descending value with ascending id tie-break and K clamping.")

    add("10_func_rollback_chain", "functional", [
        "REGISTER a RAW 1",
        "REGISTER b RAW 2",
        "UPDATE 1 value 111",
        "UPDATE 1 name renamed",
        "UPDATE 2 status ARCHIVED",
        "ROLLBACK 3",
        "INSPECT 1",
        "INSPECT 2",
        "ROLLBACK 2",
        "INSPECT 1",
        "REGISTER c RAW 3",
        "ROLLBACK 1",
        "REPORT ALL",
        "EXIT",
    ], "Chained rollbacks across rename, status and creation entries.")

    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "REPORT",
        "LEADERBOARD 5 ALL",
        "FILTER ALL ALL GE 0",
        "REPORT SCI",
        "EXIT",
    ], "Empty registry queries and whitespace-only lines.")

    add("12_edge_thresholds", "boundary", [
        "REGISTER p0 PCT 0",
        "REGISTER p10 PCT 10000",
        "REGISTER p11 PCT 10001",
        "REGISTER s1 SCI 1:-9",
        "REGISTER s2 SCI 1:9",
        "REGISTER s3 SCI 1:10",
        "REGISTER s4 SCI 1:-10",
        "REGISTER s5 SCI 1000000000:0",
        "REGISTER s6 SCI 1000000001:0",
        "LEADERBOARD 0 ALL",
        "LEADERBOARD 20 ALL",
        "LEADERBOARD 21 ALL",
        "FILTER ALL ALL GE 0",
        "EXIT",
    ], "Exact inclusive/exclusive policy boundaries for PCT, SCI and K.")

    add("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER top RAW 1000000000000000",
        "REGISTER bot RAW -1000000000000000",
        "REGISTER over RAW 1000000000000001",
        "REGISTER under RAW -1000000000000001",
        "REGISTER nz RAW -0",
        "REGISTER z RAW 0",
        "UPDATE 2 value -999999",
        "REPORT RAW",
        "FILTER RAW ALL LT 0",
        "INSPECT 5",
        "EXIT",
    ], "Signed value limits, negative zero literal and negative means.")

    add("14_edge_single_and_ties", "boundary", [
        "REGISTER solo RAW 42",
        "REPORT ALL",
        "LEADERBOARD 1 ALL",
        "LEADERBOARD 3 ALL",
        "FILTER RAW ALL EQ 42",
        "FILTER RAW ALL EQ 41",
        "UPDATE 1 value 42",
        "ROLLBACK 1",
        "INSPECT 1",
        "EXIT",
    ], "Single-record statistics and a no-op tie-breaking query.")

    add("15_cf_early_exits", "control_flow", [
        "REPORT ALL",
        "EXIT",
        "REGISTER never RAW 5",
        "REPORT",
    ], "EXIT terminates immediately, trailing commands are ignored.")

    add("16_cf_loop_continue_break", "control_flow", [
        "REGISTER a RAW 10",
        "BOGUS command",
        "REGISTER a RAW 11",
        "UPDATE 99 value 1",
        "UPDATE 1 value 20",
        "UPDATE 1 value notanumber",
        "UPDATE 1 value -20",
        "FILTER ALL ALL GT 0",
        "FILTER ALL ALL GE 0",
        "REMOVE 1",
        "REMOVE 1",
        "REPORT ALL",
        "QUIT",
        "INSPECT 1",
    ], "Guard clauses keep the loop alive after every rejected line.")

    add("17_err_syntax_args", "error_handling", [
        "REGISTER",
        "REGISTER a RAW",
        "REGISTER a RAW 1 extra",
        "UPDATE 1 value",
        "UPDATE one value 5",
        "REMOVE",
        "REMOVE one",
        "ROLLBACK",
        "ROLLBACK 0",
        "FILTER ALL ALL",
        "FILTER ALL ALL XX 1",
        "FILTER BADKIND ALL EQ 1",
        "LEADERBOARD",
        "LEADERBOARD -1 ALL",
        "REPORT ALL EXTRA",
        "INSPECT",
        "INSPECT 0",
        "EXIT",
    ], "Arity, numeric and operator syntax violations with exit code 0.")

    add("18_err_domain_recovery", "error_handling", [
        "REGISTER alpha RAW 5",
        "REGISTER alpha RAW 6",
        "REGISTER beta PCT 12000",
        "REGISTER gamma CONV 2 unit=YD",
        "REGISTER delta SCI 5:99",
        "UPDATE 42 value 7",
        "REMOVE 42",
        "ROLLBACK 1",
        "REMOVE 1",
        "UPDATE 1 value 8",
        "REGISTER beta RAW 9",
        "UPDATE 2 value 31337",
        "INSPECT 2",
        "REPORT ALL",
        "EXIT",
    ], "Domain rejections followed by fully valid recovery commands.")

    lines = ["REGISTER seed RAW 1"]
    for index in range(40):
        name = "slot_%02d" % index
        kind = rng.choice(("RAW", "RAW", "SCI", "CONV", "PCT"))
        if kind == "RAW":
            arg = str(rng.randint(-500, 500) * 1000)
        elif kind == "SCI":
            arg = "%d:%d" % (rng.randint(-900, 900), rng.randint(-3, 3))
        elif kind == "CONV":
            arg = "%d unit=%s" % (rng.randint(0, 50), rng.choice(UNITS))
        else:
            arg = str(rng.randint(0, 10000))
        lines.append("REGISTER %s %s %s" % (name, kind, arg))
    ids = [str(i) for i in range(1, 43)]
    for _ in range(538):
        pick = rng.randint(0, 9)
        rid = rng.choice(ids)
        if pick < 3:
            lines.append("UPDATE %s value %d" % (rid, rng.randint(-1000000, 1000000)))
        elif pick == 3:
            lines.append("UPDATE %s status %s" % (rid, rng.choice(("ACTIVE", "ARCHIVED"))))
        elif pick == 4:
            lines.append("REMOVE %s" % rid)
        elif pick == 5:
            lines.append("FILTER %s %s %s %d" % (rng.choice(KINDS), rng.choice(STATUSES),
                                                 rng.choice(OPS), rng.randint(-5000, 5000)))
        elif pick == 6:
            lines.append("LEADERBOARD %d %s" % (rng.randint(0, 25), rng.choice(KINDS)))
        elif pick == 7:
            lines.append("REPORT %s" % rng.choice(KINDS))
        elif pick == 8:
            lines.append("INSPECT %s" % rng.choice(ids + ["99", "abc"]))
        else:
            lines.append("ROLLBACK %d" % rng.randint(1, 5))
    lines.extend(["REPORT ALL", "LEADERBOARD 5 ALL", "EXIT"])
    add("19_stress_scale", "stress", lines, "580 deterministic mixed commands over a 41-slot registry.")

    churn = []
    for cycle in range(26):
        name = "churn_%02d" % cycle
        kind = rng.choice(("RAW", "SCI", "PCT", "CONV"))
        arg = rng.choice(("7", "-7", "12:-2", "2500", "4 unit=FT", "13 unit=MM"))
        churn.append("REGISTER %s %s %s" % (name, kind, arg))
        churn.append("UPDATE %d value %d" % (rng.randint(1, 8), rng.randint(-900, 900)))
        churn.append("FILTER ALL ALL %s %d" % (rng.choice(OPS), rng.randint(-100, 100)))
        churn.append("REMOVE %d" % rng.randint(1, 8))
        churn.append("ROLLBACK %d" % rng.randint(1, 3))
        churn.append("INSPECT %d" % rng.randint(1, 40))
        if cycle % 3 == 0:
            churn.append("REPORT ALL")
        if cycle % 5 == 0:
            churn.append("LEADERBOARD %d ALL" % rng.randint(1, 6))
    churn.extend(["REPORT ALL", "EXIT"])
    add("20_stress_adversarial_churn", "stress", churn,
        "156 interleaved create/update/remove/rollback/query cycles.")

    return cases


def main():
    """Write every .in file plus the manifest."""
    rng = random.Random(SEED)
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases(rng)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p436_calculator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        in_name = case["id"] + ".in"
        path = os.path.join(CASES_DIR, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
