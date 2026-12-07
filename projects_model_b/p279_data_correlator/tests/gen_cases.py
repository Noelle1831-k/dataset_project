"""Deterministic test-case generator for the Data Correlator model-B cohort."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)


def _write(case_id, tag, description, commands):
    """Write one input file and return its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    in_name = case_id + ".in"
    out_name = case_id + ".out"
    text = "\n".join(commands)
    if text:
        text += "\n"
    (CASES / in_name).write_text(text, encoding="utf-8")
    out_path = CASES / out_name
    if not out_path.exists():
        out_path.write_text("", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + in_name,
        "out_file": "cases/" + out_name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def _register(ident, name, group):
    return "REGISTER id=%s name=%s group=%s" % (ident, name, group)


def _appends(ident, values):
    return ["APPEND id=%s value=%d" % (ident, value) for value in values]


def build_cases():
    """Return the complete 20-case manifest body in fixed order."""
    cases = []

    cases.append(_write(
        "01_smoke_basic", "smoke",
        "Register two series, append samples, and produce a report.",
        [
            _register("temp", "Temperature", "X"),
            _register("demand", "Demand", "Y"),
            "APPEND id=temp value=14",
            "APPEND id=temp value=18",
            "APPEND id=temp value=22",
            "APPEND id=demand value=41",
            "APPEND id=demand value=55",
            "APPEND id=demand value=68",
            "REPORT id=temp",
            "REPORT id=demand",
            "EXIT",
        ]))

    cases.append(_write(
        "02_smoke_workflow", "smoke",
        "Exercise correlation, ranking, update, and rollback together.",
        [
            _register("rain", "Rainfall", "X"),
            _register("crop", "CropYield", "Y"),
            _register("wind", "WindSpeed", "Z"),
            *_appends("rain", [4, 7, 9, 12, 15]),
            *_appends("crop", [32, 39, 45, 52, 59]),
            *_appends("wind", [15, 12, 9, 8, 6]),
            "CORRELATE a=rain b=crop method=pearson",
            "CORRELATE a=rain b=wind method=spearman",
            "RANK anchor=rain method=pearson top=2",
            "UPDATE id=rain index=2 value=13",
            "ROLLBACK steps=2",
            "REPORT id=rain",
            "QUIT",
        ]))

    cases.append(_write(
        "03_func_register_append", "functional",
        "Registration policy, append sums, and duplicate rejection.",
        [
            _register("a", "Alpha", "X"),
            _register("b", "Beta", "Y"),
            "APPEND id=a value=-5",
            "APPEND id=a value=0",
            "APPEND id=a value=5",
            "APPEND id=b value=10",
            "APPEND id=b value=-10",
            "APPEND id=b value=20",
            "REGISTER id=a name=Again group=Z",
            "APPEND id=b value=3",
            "REPORT id=b",
            "REPORT id=a",
        ]))

    cases.append(_write(
        "04_func_update_remove", "functional",
        "Update indices, remove an entity, and query the deleted id.",
        [
            _register("m", "Measured", "X"),
            _register("n", "Noise", "Z"),
            *_appends("m", [1, 2, 3, 4]),
            *_appends("n", [8, 6, 4, 2]),
            "UPDATE id=m index=0 value=9",
            "UPDATE id=m index=3 value=-9",
            "REPORT id=m",
            "REMOVE id=n",
            "REPORT id=n",
            "APPEND id=n value=1",
            "REMOVE id=m",
            "REMOVE id=m",
            "REPORT id=m",
        ]))

    cases.append(_write(
        "05_func_pearson", "functional",
        "Pearson arithmetic across positive, negative, and weak signals.",
        [
            _register("p", "Positive", "X"),
            _register("q", "Negative", "Y"),
            _register("r", "Flatish", "Z"),
            *_appends("p", [-8, -4, 0, 4, 8]),
            *_appends("q", [9, 5, 1, -3, -7]),
            *_appends("r", [2, -2, 3, -1, 4]),
            "CORRELATE a=p b=q method=pearson",
            "CORRELATE a=p b=p method=pearson",
            "CORRELATE a=p b=r method=pearson",
            "ROLLBACK steps=1",
            "CORRELATE a=p b=q method=pearson",
        ]))

    cases.append(_write(
        "06_func_spearman", "functional",
        "Spearman midranks with tied observations and a reverse signal.",
        [
            _register("x", "RanksX", "X"),
            _register("y", "RanksY", "Y"),
            _register("z", "RanksZ", "Z"),
            *_appends("x", [1, 2, 2, 3, 5, 7]),
            *_appends("y", [7, 5, 5, 3, 2, 1]),
            *_appends("z", [2, 2, 4, 4, 6, 8]),
            "CORRELATE a=x b=y method=spearman",
            "CORRELATE a=x b=z method=spearman",
            "CORRELATE a=z b=y method=pearson",
            "RANK anchor=x method=spearman top=2",
        ]))

    cases.append(_write(
        "07_func_rank_sort", "functional",
        "Ranking tie-breaks, group filtering, and top-K truncation.",
        [
            _register("anchor", "Anchor", "X"),
            _register("t1", "TieOne", "X"),
            _register("t2", "TieTwo", "X"),
            _register("t3", "TieThree", "Y"),
            _register("t4", "TieFour", "Y"),
            *_appends("anchor", [1, 2, 3, 4, 5]),
            *_appends("t1", [10, 9, 8, 7, 6]),
            *_appends("t2", [6, 7, 8, 9, 10]),
            *_appends("t3", [2, 4, 6, 8, 10]),
            *_appends("t4", [9, 7, 5, 3, 1]),
            "RANK anchor=anchor method=pearson top=3",
            "RANK anchor=anchor method=pearson top=2 group=X",
            "RANK anchor=anchor method=spearman top=10 group=Y",
            "REPORT id=t1",
        ]))

    cases.append(_write(
        "08_func_rollback", "functional",
        "Multi-step rollback restores revision depth and deleted entities.",
        [
            _register("one", "One", "X"),
            _register("two", "Two", "Y"),
            *_appends("one", [1, 2, 3, 4]),
            *_appends("two", [4, 3, 2, 1]),
            "REMOVE id=two",
            "APPEND id=one value=99",
            "ROLLBACK steps=3",
            "REPORT id=two",
            "REPORT id=one",
            "ROLLBACK",
            "ROLLBACK steps=8",
            "REPORT id=one",
        ]))

    cases.append(_write(
        "09_func_report_metrics", "functional",
        "Integer statistics for odd, even, negative, and singleton vectors.",
        [
            _register("odd", "OddSet", "X"),
            _register("even", "EvenSet", "Y"),
            _register("neg", "NegativeSet", "Z"),
            _register("one", "Single", "X"),
            *_appends("odd", [3, 1, 9, 5, 7]),
            *_appends("even", [2, 4, 6, 8]),
            *_appends("neg", [-9, -3, -7, -1]),
            *_appends("one", [-1000]),
            "REPORT id=odd",
            "REPORT id=even",
            "REPORT id=neg",
            "REPORT id=one",
        ]))

    cases.append(_write(
        "10_func_cross_state", "functional",
        "Interleave mutation, correlation, ranking, and report commands.",
        [
            _register("base", "Base", "X"),
            _register("left", "Left", "Y"),
            _register("right", "Right", "Z"),
            *_appends("base", [1, 3, 5, 7, 9, 11]),
            *_appends("left", [2, 6, 10, 14, 18, 22]),
            *_appends("right", [11, 9, 7, 5, 3, 1]),
            "CORRELATE a=base b=left method=pearson",
            "UPDATE id=right index=0 value=1",
            "CORRELATE a=base b=right method=spearman",
            "REGISTER id=extra name=Extra group=Y",
            *_appends("extra", [0, 2, 4, 6, 8, 10]),
            "RANK anchor=base method=pearson top=2 group=Y",
            "ROLLBACK steps=1",
            "RANK anchor=base method=pearson top=2 group=Y",
            "REPORT id=extra",
        ]))

    cases.append(_write(
        "11_edge_empty", "boundary",
        "Empty vectors, missing operands, and zero-history recovery.",
        [
            _register("empty", "Empty", "X"),
            "REPORT id=empty",
            "CORRELATE a=empty b=missing method=pearson",
            "RANK anchor=empty method=pearson top=3",
            "ROLLBACK",
            "CORRELATE a=empty b=empty method=spearman",
            "REGISTER id=short name=Short group=Y",
            "APPEND id=short value=1",
            "APPEND id=short value=2",
            "CORRELATE a=empty b=short method=pearson",
            "REPORT id=short",
        ]))

    cases.append(_write(
        "12_edge_thresholds", "boundary",
        "Strength labels swept around weak, moderate, and strong boundaries.",
        [
            _register("lin", "Linear", "X"),
            _register("up", "Upward", "Y"),
            _register("down", "Downward", "Z"),
            _register("near3", "NearThree", "X"),
            _register("near7", "NearSeven", "Y"),
            *_appends("lin", [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]),
            *_appends("up", [2, 4, 6, 8, 10, 12, 14, 16, 18, 20]),
            *_appends("down", [20, 18, 16, 14, 12, 10, 8, 6, 4, 2]),
            *_appends("near3", [1, 10, 2, 9, 3, 8, 4, 7, 5, 6]),
            *_appends("near7", [1, 2, 9, 3, 8, 4, 7, 5, 6, 10]),
            "CORRELATE a=lin b=up method=pearson",
            "CORRELATE a=lin b=down method=pearson",
            "CORRELATE a=lin b=near3 method=pearson",
            "CORRELATE a=lin b=near7 method=spearman",
            "CORRELATE a=lin b=up method=spearman",
            "RANK anchor=lin method=pearson top=4",
        ]))

    cases.append(_write(
        "13_edge_zero_neg_extremes", "boundary",
        "Extreme samples, constant vectors, exact bounds, and bad indices.",
        [
            _register("flat", "Flat", "X"),
            _register("ext", "Extreme", "Y"),
            _register("rev", "Reverse", "Z"),
            *_appends("flat", [7, 7, 7, 7]),
            *_appends("ext", [-1000, 1000, -1000, 1000, -1000]),
            *_appends("rev", [1000, -1000, 1000, 1000, -1000]),
            "CORRELATE a=flat b=ext method=pearson",
            "CORRELATE a=flat b=ext method=spearman",
            "CORRELATE a=ext b=rev method=pearson",
            "REPORT id=ext",
            "APPEND id=flat value=1001",
            "APPEND id=flat value=-1001",
            "UPDATE id=rev index=4 value=-1000",
            "UPDATE id=rev index=5 value=0",
            "CORRELATE a=ext b=rev method=pearson",
        ]))

    cases.append(_write(
        "14_edge_single_and_ties", "boundary",
        "Singleton vectors, tied rank candidates, and self correlation.",
        [
            _register("solo", "Solo", "X"),
            _register("tieA", "TieA", "Y"),
            _register("tieB", "TieB", "Z"),
            "APPEND id=solo value=5",
            "APPEND id=solo value=5",
            "APPEND id=solo value=5",
            *_appends("tieA", [1, 2, 3, 4]),
            *_appends("tieB", [1, 2, 3, 4]),
            "REPORT id=solo",
            "CORRELATE a=solo b=solo method=pearson",
            "CORRELATE a=solo b=tieA method=pearson",
            "RANK anchor=solo method=pearson top=10",
            "RANK anchor=tieA method=spearman top=1",
            "REPORT id=tieA",
        ]))

    cases.append(_write(
        "15_cf_early_exits", "control_flow",
        "Guard clauses, early invalid commands, and EXIT short-circuiting.",
        [
            "APPEND id=ghost value=1",
            "CORRELATE a=ghost b=ghost method=pearson",
            _register("ok", "Okay", "X"),
            *_appends("ok", [3, 6, 9, 12]),
            "BADCOMMAND",
            "REPORT id=ghost",
            "REPORT id=ok",
            "EXIT",
            "REMOVE id=ok",
            "REPORT id=ok",
        ]))

    cases.append(_write(
        "16_cf_loop_continue_break", "control_flow",
        "Blank lines and alternating valid/error commands keep the loop alive.",
        [
            "",
            "APPEND id=a value=0",
            "REGISTER id=a name=Apple group=X",
            "APPEND id=a value=4",
            "",
            "APPEND id=a value=8",
            "APPEND id=a value=12",
            "",
            "UNKNOWN k=v",
            "APPEND id=a value=16",
            "APPEND id=a value=20",
            "APPEND id=a value=24",
            "CORRELATE a=a b=a method=pearson",
            "UPDATE id=a index=99 value=0",
            "APPEND id=a value=28",
            "REPORT id=a",
            "QUIT",
            "BROKEN",
        ]))

    cases.append(_write(
        "17_err_syntax_args", "error_handling",
        "Malformed tokens, duplicate keys, extras, and bad numeric syntax.",
        [
            "REGISTER id=x name",
            "REGISTER id=x name=NoValue group",
            "REGISTER id=x name=X id=y",
            "REGISTER id=x name=X extra=1",
            "APPEND id=x",
            "APPEND id=x value=1.5",
            "APPEND id=x value=+2",
            "APPEND id=x value=abc",
            "CORRELATE a=x b=x method=magic",
            "REGISTER id=good name=Good group=X",
            "APPEND id=good value=1",
            "APPEND id=good value=2",
            "APPEND id=good value=3",
            "REPORT id=good",
        ]))

    cases.append(_write(
        "18_err_domain_recovery", "error_handling",
        "Domain failures followed by successful recovery and rollback.",
        [
            _register("d", "Dom", "X"),
            "APPEND id=missing value=1",
            "UPDATE id=d index=0 value=2",
            "ROLLBACK",
            "REGISTER id=d name=Dupe group=Y",
            "APPEND id=d value=1",
            "APPEND id=d value=2",
            "APPEND id=d value=3",
            "CORRELATE a=d b=missing method=pearson",
            "REMOVE id=d",
            "ROLLBACK steps=2",
            "REPORT id=d",
            "CORRELATE a=d b=d method=pearson",
            "RANK anchor=d method=pearson top=2",
            "REPORT id=d",
        ]))

    stress = []
    for index in range(24):
        stress.append(_register("s%02d" % index, "S%02d" % index, "XYZ"[index % 3]))
    for index in range(24):
        values = [RNG.randint(-1000, 1000) for _ in range(18)]
        stress.extend(_appends("s%02d" % index, values))
    for step in range(10):
        stress.append("UPDATE id=s%02d index=%d value=%d" % (
            step % 24, step % 18, RNG.randint(-1000, 1000)))
        stress.append("CORRELATE a=s%02d b=s%02d method=pearson" % (
            step, (step + 5) % 24))
        stress.append("CORRELATE a=s%02d b=s%02d method=spearman" % (
            (step + 1) % 24, (step + 9) % 24))
        stress.append("RANK anchor=s%02d method=pearson top=4" % step)
        stress.append("REPORT id=s%02d" % ((step * 3) % 24))
    stress.extend(["ROLLBACK steps=3", "REPORT id=s00", "EXIT"])
    cases.append(_write(
        "19_stress_scale", "stress",
        "Deterministic 500-plus command scale on 24 series and 18 samples each.",
        stress))

    churn = []
    for index in range(8):
        churn.append(_register("c%d" % index, "C%d" % index, "XYZ"[index % 3]))
    for index in range(8):
        churn.extend(_appends("c%d" % index, [index * 3 + k for k in range(12)]))
    for cycle in range(45):
        ident = "c%d" % (cycle % 8)
        other = "c%d" % ((cycle + 3) % 8)
        if cycle % 5 == 0:
            churn.append("REGISTER id=k%d name=K%d group=X" % (cycle, cycle))
        elif cycle % 5 == 1:
            churn.append("UPDATE id=%s index=%d value=%d" % (
                ident, cycle % 12, (cycle * 17) % 2001 - 1000))
        elif cycle % 5 == 2:
            churn.append("REMOVE id=%s" % ident)
            churn.append("REGISTER id=%s name=R%d group=Y" % (ident, cycle))
        elif cycle % 5 == 3:
            churn.append("ROLLBACK steps=%d" % (1 + cycle % 3))
        else:
            churn.append("APPEND id=%s value=%d" % (other, cycle % 201 - 100))
        churn.append("CORRELATE a=%s b=%s method=%s" % (
            ident, other, "spearman" if cycle % 2 else "pearson"))
        churn.append("RANK anchor=%s method=pearson top=3" % ident)
        churn.append("REPORT id=%s" % ident)
        churn.append("APPEND id=%s value=%d" % (other, (cycle * 7) % 101 - 50))
        churn.append("UPDATE id=%s index=0 value=%d" % (other, cycle % 301 - 150))
        churn.append("ROLLBACK steps=1")
    churn.append("RANK anchor=c0 method=spearman top=5")
    churn.append("EXIT")
    cases.append(_write(
        "20_stress_adversarial_churn", "stress",
        "Interleaved create, update, remove, rollback, correlate, and report cycles.",
        churn))
    return cases


def main():
    """Generate all inputs, placeholder outputs, and the manifest."""
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p279_data_correlator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
