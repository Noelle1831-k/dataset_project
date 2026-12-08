"""Generate deterministic Model-B test inputs and manifest for p449."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)


def rule(ident, category, source, target, factor, offset=0):
    """Format one validated DEFINE command."""
    return "DEFINE id=%s category=%s from=%s to=%s factor=%s offset=%s" % (
        ident, category, source, target, factor, offset)


def build_cases():
    """Construct all 20 cases covering the six required tags."""
    cases = []

    def add(cid, tag, lines, description):
        cases.append((cid, tag, lines, description))

    add("01_smoke_basic", "smoke", [
        rule("m2ft", "length", "m", "ft", 3280840),
        rule("ft2m", "length", "ft", "m", 304800),
        "CONVERT id=m2ft value=1000000",
        "CONVERT id=ft2m value=3280840",
        "FILTER category=length",
        "LEADERBOARD category=length k=2",
        "EXIT",
    ], "Basic registrations, conversions, filter and ranking.")

    add("02_smoke_workflow", "smoke", [
        rule("c2f", "temperature", "c", "f", 1800000, 32000),
        rule("f2c", "temperature", "f", "c", 555556, -17778),
        "CONVERT id=c2f value=1000000",
        "CONVERT id=f2c value=32000000",
        "UPDATE id=c2f offset=32001",
        "CONVERT id=c2f value=0",
        "REMOVE id=f2c",
        "ROLLBACK steps=3",
        "FILTER category=temperature",
        "LEADERBOARD category=temperature k=3",
        "EXIT",
    ], "Stateful workflow ending in a three-step rollback.")

    add("03_func_define_convert", "functional", [
        rule("km2mi", "length", "km", "mi", 621371, 0),
        rule("kg2lb", "mass", "kg", "lb", 2204623, 0),
        rule("l2gal", "volume", "l", "gal", 264172, 0),
        "CONVERT id=km2mi value=5000000",
        "CONVERT id=kg2lb value=2500000",
        "CONVERT id=l2gal value=1000000",
        "FILTER category=length",
        "CONVERT id=kg2lb value=-2500000",
        "LEADERBOARD category=mass",
        "EXIT",
    ], "Every core command exercised across three categories.")

    add("04_func_update_rule", "functional", [
        rule("inch2cm", "length", "inch", "cm", 2540000),
        "CONVERT id=inch2cm value=12000",
        "UPDATE id=inch2cm factor=2540001",
        "CONVERT id=inch2cm value=12000",
        "UPDATE id=inch2cm offset=1 factor=2540000",
        "CONVERT id=inch2cm value=12000",
        "FILTER category=length",
        "EXIT",
    ], "Updates alter successive conversion results.")

    add("05_func_remove_missing", "functional", [
        rule("tmp", "time", "min", "s", 60000000),
        "REMOVE id=tmp",
        "CONVERT id=tmp value=5",
        "FILTER category=time",
        rule("tmp2", "time", "h", "min", 60000000),
        "CONVERT id=tmp2 value=2",
        "LEADERBOARD category=time k=2",
        "EXIT",
    ], "Removal, missing lookup recovery and identifier reuse behavior.")

    add("06_func_filter_source", "functional", [
        rule("z_km", "length", "km", "m", 1000000),
        rule("a_m", "length", "m", "cm", 100000),
        rule("b_mi", "length", "mi", "km", 1609344),
        rule("c_kg", "mass", "kg", "g", 1000),
        "CONVERT id=z_km value=2",
        "CONVERT id=a_m value=3",
        "FILTER category=length from=m",
        "FILTER category=length",
        "FILTER category=time",
        "EXIT",
    ], "Predicate source filtering with lexical ordering.")

    add("07_func_leaderboard_ties", "functional", [
        rule("a_rule", "length", "a", "b", 2),
        rule("b_rule", "length", "a", "b", 2),
        rule("c_rule", "length", "a", "b", 2),
        rule("d_rule", "length", "a", "b", 2),
        "CONVERT id=b_rule value=1",
        "CONVERT id=a_rule value=1",
        "CONVERT id=c_rule value=1",
        "CONVERT id=a_rule value=2",
        "CONVERT id=b_rule value=2",
        "CONVERT id=d_rule value=3",
        "LEADERBOARD category=length k=3",
        "LEADERBOARD category=length k=1",
        "EXIT",
    ], "Equal-use ranking resolves by ascending identifier.")

    add("08_func_rollback_single", "functional", [
        rule("r1", "length", "x", "y", 1234567),
        "UPDATE id=r1 factor=7654321",
        "ROLLBACK steps=1",
        "FILTER category=length",
        "CONVERT id=r1 value=9999999",
        "LEADERBOARD category=length",
        "EXIT",
    ], "A single rollback restores the exact pre-update rule.")

    add("09_func_rollback_chain", "functional", [
        rule("one", "mass", "kg", "g", 1000),
        rule("two", "mass", "g", "mg", 1000),
        rule("three", "mass", "t", "kg", 1000),
        "CONVERT id=one value=7",
        "CONVERT id=two value=9",
        "REMOVE id=three",
        "ROLLBACK steps=2",
        "FILTER category=mass",
        "LEADERBOARD category=mass k=5",
        "EXIT",
    ], "Multi-step rollback removes conversion and removal effects.")

    add("10_func_cross_state", "functional", [
        rule("mps2kph", "speed", "mps", "kph", 3600000),
        rule("kph2mph", "speed", "kph", "mph", 621371),
        rule("sec2min", "time", "s", "min", 16667),
        "CONVERT id=mps2kph value=1000000",
        "CONVERT id=kph2mph value=1000000",
        "CONVERT id=sec2min value=3600000",
        "UPDATE id=sec2min factor=16666",
        "REMOVE id=kph2mph",
        "ROLLBACK steps=3",
        "FILTER category=speed",
        "LEADERBOARD category=time",
        "ROLLBACK steps=4",
        "FILTER category=speed",
        "EXIT",
    ], "Interleaved counters and chained rollback across categories.")

    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "FILTER category=length",
        "LEADERBOARD category=length k=100",
        "ROLLBACK steps=1",
        "FILTER category=unknown",
        "EXIT",
    ], "Empty state and blank-line handling produce safe aggregates.")

    add("12_edge_thresholds", "boundary", [
        rule("lo", "length", "a", "b", 1, -1000000000),
        rule("hi", "length", "b", "a", 1000000000, 1000000000),
        rule("bad_zero", "length", "a", "b", 0),
        rule("bad_over", "length", "a", "b", 1000000001),
        "UPDATE id=hi factor=0",
        "UPDATE id=hi factor=1000000001",
        "UPDATE id=hi offset=-1000000000",
        "UPDATE id=hi offset=1000000001",
        "LEADERBOARD category=length k=0",
        "LEADERBOARD category=length k=101",
        "LEADERBOARD category=length k=100",
        "CONVERT id=lo value=0",
        "CONVERT id=hi value=0",
        "FILTER category=length",
        "ROLLBACK steps=1",
        "EXIT",
    ], "Inclusive factor, offset and k boundaries plus just-over values.")

    add("13_edge_zero_neg_extremes", "boundary", [
        rule("trunc", "scale", "n", "n", 1, -7),
        rule("neg_off", "scale", "n", "n", 1000000, -1000000000),
        "CONVERT id=trunc value=-999999",
        "CONVERT id=trunc value=-1000000",
        "CONVERT id=trunc value=-1000001",
        "CONVERT id=trunc value=999999",
        "CONVERT id=neg_off value=-5000000",
        "CONVERT id=neg_off value=5000000",
        "FILTER category=scale",
        "LEADERBOARD category=scale",
        "EXIT",
    ], "Negative conversion division truncates consistently toward zero.")

    add("14_edge_single_and_ties", "boundary", [
        rule("solo", "length", "m", "mm", 1000),
        "CONVERT id=solo value=-1",
        "CONVERT id=solo value=1",
        "CONVERT id=solo value=1",
        "CONVERT id=solo value=1",
        "CONVERT id=solo value=1",
        "CONVERT id=solo value=1",
        "FILTER category=length",
        "LEADERBOARD category=length k=1",
        "ROLLBACK steps=5",
        "FILTER category=length",
        "LEADERBOARD category=length k=1",
        "EXIT",
    ], "Single-record counts and partial rollback of repeated uses.")

    add("15_cf_early_exits", "control_flow", [
        rule("early", "length", "m", "cm", 100),
        "EXIT trailing",
        "CONVERT id=early value=1",
        "EXIT",
        "DEFINE id=dead category=length from=m to=cm factor=1 offset=0",
    ], "Malformed exit is rejected, then EXIT terminates before dead commands.")

    add("16_cf_loop_continue_break", "control_flow", [
        "DEFINE id=x category=length from=a to=b factor=2 offset=0",
        "bad token",
        "CONVERT id=missing value=4",
        "UPDATE id=x factor=0",
        "FILTER category=length",
        rule("y", "length", "b", "a", 3),
        "ROLLBACK steps=9",
        "CONVERT id=x value=-5",
        "UPDATE id=x offset=-2",
        "LEADERBOARD category=length k=1",
        "",
        "REMOVE id=y",
        "ROLLBACK steps=1",
        "FILTER category=length",
        "QUIT",
    ], "Alternating failures and valid recoveries before an early QUIT.")

    add("17_err_syntax_args", "error_handling", [
        "NOPE one=two",
        "DEFINE id=bad category=length from=a to=b factor=1",
        "DEFINE id=bad category=length from=a to=b factor=1 offset=0 extra=9",
        "DEFINE id=bad category=length from=a to=b factor=x offset=0",
        rule("ok", "length", "a", "b", 10),
        "DEFINE id=ok category=length from=a to=b factor=10 offset=0",
        " UPDATE id=ok factor=11 extra",
        "REMOVE id=ok",
        "REMOVE id=ok",
        "FILTER",
        "FILTER category=length unwanted=1",
        "LEADERBOARD category=length k=abc",
        "EXIT",
    ], "Syntax, arity and type errors followed by controlled recovery.")

    add("18_err_domain_recovery", "error_handling", [
        "ROLLBACK steps=1",
        "CONVERT id=none value=10",
        "UPDATE id=none factor=5",
        "REMOVE id=none",
        rule("ok", "length", "m", "ft", 3280840),
        "ROLLBACK steps=2",
        "CONVERT id=ok value=1000000",
        "ROLLBACK steps=1",
        "UPDATE id=ok offset=-1",
        "FILTER category=length",
        "LEADERBOARD category=length k=3",
        "ROLLBACK steps=1",
        "FILTER category=length",
        "EXIT",
    ], "Domain failures leave state intact and later rollback recovers it.")

    initial = []
    for index in range(12):
        category = ("length", "mass", "time", "volume")[index % 4]
        initial.append(rule("r%02d" % index, category, "u%d" % index,
                           "v%d" % index, 1000 + index * 97, index - 6))

    stress = list(initial)
    for step in range(588):
        pick = RNG.randrange(12)
        ident = "r%02d" % pick
        category = ("length", "mass", "time", "volume")[pick % 4]
        mode = RNG.randrange(10)
        if mode < 5:
            stress.append("CONVERT id=%s value=%d" % (ident, RNG.randint(-100000, 100000)))
        elif mode == 5:
            stress.append("UPDATE id=%s factor=%d" % (ident, RNG.randint(1, 5000000)))
        elif mode == 6:
            stress.append("FILTER category=%s" % category)
        elif mode == 7:
            stress.append("LEADERBOARD category=%s k=%d" % (category, RNG.randint(1, 12)))
        elif mode == 8:
            stress.append("ROLLBACK steps=%d" % RNG.randint(1, 5))
        else:
            stress.append("CONVERT id=missing value=%d" % RNG.randint(0, 1000))
    stress.append("EXIT")
    add("19_stress_scale", "stress", stress,
        "588 deterministic mixed operations over twelve records.")

    churn = [
        rule("c0", "length", "m", "cm", 100),
        rule("c1", "length", "cm", "mm", 10),
        rule("c2", "mass", "kg", "g", 1000),
        rule("c3", "mass", "g", "mg", 1000),
    ]
    for cycle in range(72):
        ident = "c%d" % (cycle % 4)
        if cycle % 7 == 0:
            churn.append("REMOVE id=" + ident)
        elif cycle % 7 == 1:
            category = "length" if cycle % 4 < 2 else "mass"
            churn.append(rule(ident, category, "x", "y", 100 + cycle))
        elif cycle % 7 == 2:
            churn.append("UPDATE id=%s offset=%d" % (ident, cycle - 30))
        elif cycle % 7 == 3:
            churn.append("ROLLBACK steps=%d" % (1 + cycle % 4))
        elif cycle % 7 == 4:
            churn.append("LEADERBOARD category=%s k=%d" %
                         ("length" if cycle % 2 else "mass", 1 + cycle % 5))
        elif cycle % 7 == 5:
            churn.append("FILTER category=%s" % ("length" if cycle % 2 else "mass"))
        else:
            churn.append("CONVERT id=%s value=%d" % (ident, RNG.randint(-50000, 50000)))
    churn.extend(["FILTER category=length", "LEADERBOARD category=length k=10", "EXIT"])
    add("20_stress_adversarial_churn", "stress", churn,
        "Deterministic create/update/remove/rollback/query churn cycles.")

    return cases


def main():
    """Write inputs and a schema-compliant manifest atomically."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p449_unit_converter",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, lines, description in cases:
        path = CASES / (cid + ".in")
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
