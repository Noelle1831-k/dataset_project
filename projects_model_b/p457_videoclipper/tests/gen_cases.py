"""Generate deterministic VideoClipper protocol cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def reg(ident, source, start, end, priority, score):
    return "REGISTER {} {} {} {} {} {}".format(
        ident, source, start, end, priority, score
    )


def upd(ident, start, end, priority, score):
    return "UPDATE {} {} {} {} {}".format(ident, start, end, priority, score)


def fil(source, minimum, maximum, key, order, limit):
    return "FILTER {} {} {} {} {} {}".format(
        source, minimum, maximum, key, order, limit
    )


def joined(lines):
    return "\n".join(lines).rstrip() + "\n"


def smoke_basic():
    return joined([
        "",
        "REGISTER intro camera-a 0 2500 1 7000",
        "INSPECT intro",
        "REPORT",
        fil("camera-a", 0, 99999, "len", "asc", 10),
        "EXIT",
    ])


def smoke_workflow():
    return joined([
        reg("a", "camA", 0, 1500, 2, 7000),
        reg("b", "camA", 2000, 6000, 5, 8500),
        upd("b", 1000, 8000, 4, 9000),
        fil("camA", 0, 100000, "len", "desc", 5),
        "REPORT",
        "REMOVE a",
        "INSPECT b",
        "QUIT",
    ])


def functional_register_update():
    return joined([
        reg("alpha", "camA", 0, 1000, 1, 5000),
        reg("beta", "camB", 100, 900, 3, 6500),
        "INSPECT beta",
        upd("beta", 0, 2400, 7, 8100),
        "INSPECT beta",
        upd("beta", -1, 5, 7, 8100),
        upd("missing", 0, 10, 1, 1),
        reg("alpha", "camC", 0, 5, 0, 0),
        "REPORT",
    ])


def functional_remove():
    return joined([
        reg("one", "s1", 0, 1300, 1, 4000),
        reg("two", "s2", 50, 5000, 2, 6000),
        reg("three", "s1", 2000, 2200, 3, 8000),
        "REMOVE two",
        "INSPECT two",
        fil("*", 0, 999999, "id", "asc", 10),
        "REPORT",
        reg("two", "s3", 10, 20, 0, 10),
        "REPORT",
    ])


def functional_filter_sort():
    return joined([
        reg("r1", "alpha", 0, 900, 2, 3000),
        reg("r2", "beta", 200, 3400, 5, 9000),
        reg("r3", "alpha", 500, 1000, 1, 2000),
        reg("r4", "gamma", 0, 1600, 4, 7500),
        reg("r5", "beta", 700, 6000, 0, 1000),
        fil("alpha", 0, 999999, "start", "asc", 10),
        fil("*", 0, 999999, "len", "desc", 3),
        fil("*", 0, 999999, "len", "asc", 3),
        fil("*", 0, 999999, "priority", "desc", 10),
        fil("*", 0, 999999, "score", "asc", 2),
        fil("*", 0, 999999, "end", "desc", 4),
        fil("beta", 1000, 4000, "id", "asc", 10),
    ])


def functional_ties():
    return joined([
        reg("zz", "cam", 0, 1000, 3, 5000),
        reg("aa", "cam", 100, 1100, 3, 7000),
        reg("mm", "cam", 300, 1300, 3, 5000),
        reg("bb", "cam", 0, 1000, 1, 7000),
        fil("*", 0, 999999, "len", "desc", 2),
        fil("*", 0, 999999, "score", "asc", 10),
        fil("*", 0, 999999, "start", "desc", 10),
        fil("*", 0, 999999, "priority", "asc", 3),
    ])


def functional_report():
    return joined([
        reg("tiny", "a", 0, 1, 0, 0),
        reg("short", "a", 0, 2, 1, 2500),
        reg("mid", "b", 10, 13, 5, 10000),
        reg("longish", "b", 0, 4, 9, 5000),
        reg("odd", "c", 5, 10, 2, 7000),
        "REPORT",
        "REMOVE short",
        "REPORT",
    ])


def functional_inspect():
    return joined([
        reg("i1", "source.one", 10, 1010, 2, 4500),
        reg("i2", "source-two", 0, 250000, 8, 9999),
        "INSPECT i1",
        "INSPECT i2",
        upd("i1", 500, 900, 9, 10000),
        "INSPECT i1",
        "INSPECT i2",
    ])


def functional_rollback():
    return joined([
        reg("a", "cam", 0, 1000, 1, 1000),
        reg("b", "cam", 0, 2000, 2, 2000),
        upd("a", 100, 800, 3, 3000),
        "REMOVE b",
        "ROLLBACK 2",
        "INSPECT b",
        "INSPECT a",
        "ROLLBACK 4",
        "ROLLBACK 1",
        "REPORT",
        reg("c", "cam", 50, 150, 4, 4000),
        "ROLLBACK 0",
        "FILTER * 0 999999 id asc 10",
    ])


def functional_state_chain():
    return joined([
        reg("x", "reel", 0, 1200, 1, 3000),
        reg("y", "reel", 0, 4800, 4, 8200),
        fil("reel", 0, 999999, "len", "desc", 10),
        upd("x", 0, 1300, 2, 6100),
        "ROLLBACK 2",
        "INSPECT x",
        reg("z", "other", 0, 700, 5, 9900),
        "REMOVE x",
        "REPORT",
        fil("*", 0, 999999, "score", "desc", 10),
        "ROLLBACK 1",
        "REPORT",
    ])


def boundary_empty():
    return joined([
        "",
        "REPORT",
        fil("*", 0, 100000, "len", "asc", 10),
        "ROLLBACK 0",
        fil("*", 0, 0, "id", "desc", 5),
        "INSPECT ghost",
        "EXIT",
    ])


def boundary_thresholds():
    return joined([
        reg("tiny", "src", 0, 1, 0, 0),
        reg("edge", "src", 0, 299999, 9, 10000),
        reg("exact", "src", 0, 300000, 9, 10000),
        reg("over", "src", 0, 300001, 9, 10000),
        reg("maxdur", "src", 0, 3600000, 9, 10000),
        reg("overmax", "src", 0, 3600001, 9, 10000),
        reg("badpos", "src", 86399999, 86400001, 9, 10000),
        reg("pri10", "src", 0, 5, 10, 1),
        reg("scoreover", "src", 0, 5, 1, 10001),
        fil("src", 299999, 300001, "len", "asc", 10),
        fil("src", 300001, 300001, "len", "asc", 10),
        fil("*", 0, 1, "len", "desc", 10),
        "REPORT",
    ])


def boundary_zero_negative():
    return joined([
        reg("zero", "src", 0, 0, 1, 1),
        reg("negstart", "src", -5, 10, 1, 1),
        reg("negend", "src", 0, -1, 1, 1),
        reg("pri_neg", "src", 0, 5, -1, 0),
        reg("score_neg", "src", 0, 5, 1, -1),
        reg("pri_hi", "src", 0, 5, 10, 0),
        reg("score_hi", "src", 0, 5, 1, 10001),
        reg("ok0", "src", 0, 5, 0, 0),
        reg("big", "src", 0, 86400000, 1, 1),
        reg("huge", "src", 0, 999999999, 1, 1),
        fil("src", -1, 10, "len", "asc", 5),
        fil("src", 10, -1, "len", "asc", 5),
        fil("src", 10, 5, "len", "asc", 5),
        fil("src", 0, 10, "bogus", "asc", 5),
        fil("src", 0, 10, "len", "up", 5),
        fil("src", 0, 10, "len", "asc", 0),
        "ROLLBACK -1",
        "ROLLBACK 99",
        "REPORT",
    ])


def boundary_single_ties():
    return joined([
        reg("solo", "cam", 0, 1000, 4, 5000),
        fil("*", 0, 999999, "len", "asc", 1),
        reg("t1", "cam", 0, 2000, 2, 6000),
        reg("t2", "cam", 100, 2100, 2, 6000),
        reg("t3", "cam", 0, 2000, 9, 6000),
        reg("t4", "cam", 500, 2500, 2, 1000),
        fil("*", 2000, 2000, "priority", "desc", 3),
        fil("*", 0, 999999, "score", "desc", 1),
        fil("cam", 0, 999999, "id", "desc", 10),
    ])


def control_early_exit():
    return joined([
        reg("a", "cam", 0, 1000, 1, 1000),
        "REPORT",
        "EXIT",
        reg("ignored", "cam", 0, 10, 1, 1),
        "THIS_MUST_NOT_RUN",
        "REPORT",
    ])


def control_loops():
    lines = ["", ""]
    for index in range(8):
        lines.append(reg("loop{}".format(index), "cam", index * 10,
                         index * 10 + 100 + index, index % 5,
                         index * 1000))
        lines.append("")
    for index in range(8):
        lines.append(upd("loop{}".format(index), 0, 2000 + index,
                         (index + 2) % 5, 9000 - index))
    lines.extend([
        "REMOVE loop3",
        "REMOVE ghost",
        fil("*", 0, 999999, "len", "asc", 4),
        "REPORT",
        "NOPE",
        "REPORT",
        "ROLLBACK 2",
        fil("*", 0, 999999, "priority", "desc", 10),
    ])
    return joined(lines)


def error_syntax_args():
    return joined([
        "REGISTER",
        "REGISTER onlyfive src 0 1 1",
        "UPDATE a 0 1 1",
        "REMOVE",
        "ROLLBACK",
        "FILTER * 0 1 len asc",
        "INSPECT",
        "REPORT extra",
        "REGISTER !bad src 0 1 1 1",
        "REGISTER a !bad 0 1 1 1",
        "REGISTER a src 0 1 one 1",
        "UPDATE a zero 1 1 1",
        "FILTER * zero 1 len asc 3",
        "FILTER * 0 1 bogus asc 3",
        "FILTER * 0 1 len bad 3",
        "FILTER * 0 1 len asc zero",
        "NOPE",
        reg("recover", "src", 0, 4000, 2, 5000),
        upd("recover", 100, 500, 3, 7000),
        fil("*", 0, 999999, "score", "desc", 3),
        "REPORT",
    ])


def error_domain_recovery():
    return joined([
        reg("a", "src", 0, 1000, 1, 1000),
        reg("a", "src", 0, 1000, 1, 1000),
        upd("ghost", 0, 10, 1, 1),
        "REMOVE ghost",
        "INSPECT ghost",
        reg("bad", "src", -1, 10, 1, 1),
        upd("a", 10, 5, 1, 1),
        fil("*", 10, 5, "len", "asc", 3),
        "ROLLBACK 9",
        "ROLLBACK -1",
        upd("a", 0, 3000, 2, 6500),
        fil("*", 0, 999999, "len", "desc", 5),
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
    ])


def stress_scale():
    lines = []
    next_id = 0
    for _ in range(20):
        lines.append(reg("v{}".format(next_id), "cam{}".format(next_id % 4),
                         0, 1000 + next_id * 7, next_id % 10,
                         next_id * 37 % 10001))
        next_id += 1
    for step in range(560):
        choice = RNG.randrange(10)
        if choice < 3:
            start = RNG.randrange(0, 200000)
            end = start + RNG.randrange(1, 900000)
            lines.append(reg("v{}".format(next_id),
                             "cam{}".format(RNG.randrange(4)),
                             start, end, RNG.randrange(0, 10),
                             RNG.randrange(0, 10001)))
            next_id += 1
        elif choice < 5:
            lines.append(upd("v{}".format(RNG.randrange(next_id)),
                             RNG.randrange(0, 200000),
                             RNG.randrange(200001, 900000),
                             RNG.randrange(0, 10),
                             RNG.randrange(0, 10001)))
        elif choice == 5:
            lines.append("REMOVE v{}".format(RNG.randrange(next_id)))
        elif choice == 6:
            lines.append(fil("cam{}".format(RNG.randrange(4)),
                             RNG.randrange(0, 50000),
                             RNG.randrange(50000, 900000),
                             "len", "desc", RNG.randrange(1, 20)))
        elif choice == 7:
            lines.append("REPORT")
        elif choice == 8:
            lines.append("INSPECT v{}".format(RNG.randrange(next_id)))
        else:
            lines.append("ROLLBACK {}".format(RNG.randrange(0, 25)))
    lines.append(fil("*", 0, 999999, "score", "desc", 50))
    lines.append("REPORT")
    return joined(lines)


def stress_churn():
    lines = []
    revision = 0
    for round_index in range(36):
        for member in range(4):
            lines.append(reg(
                "r{}_{}".format(round_index, member), "reel",
                round_index * 10, round_index * 10 + 500 + member,
                member % 10, (round_index * 4 + member) * 100
            ))
            revision += 1
        lines.append(upd("r{}_0".format(round_index), 0, 900,
                         round_index % 10, 7000))
        revision += 1
        lines.append(fil("reel", 0, 999999, "score", "desc", 8))
        lines.append("REMOVE r{}_1".format(round_index))
        revision += 1
        target = max(0, revision - 5)
        lines.append("ROLLBACK {}".format(target))
        revision = target
        lines.append("INSPECT r{}_0".format(round_index))
        lines.append("REPORT")
    lines.extend([
        fil("*", 0, 999999, "len", "desc", 25),
        "REPORT",
    ])
    return joined(lines)


SPECS = [
    ("01_smoke_basic", "smoke", smoke_basic,
     "Minimal register, inspect, filter, report, and EXIT."),
    ("02_smoke_workflow", "smoke", smoke_workflow,
     "End-to-end clip update and filtered workflow."),
    ("03_func_register_update", "functional", functional_register_update,
     "Register/update success paths plus duplicate and missing recovery."),
    ("04_func_remove", "functional", functional_remove,
     "Removal, inspection of absent clips, and re-registration."),
    ("05_func_filter_sort", "functional", functional_filter_sort,
     "Every sort key, source predicate, range, and limit branch."),
    ("06_func_filter_ties", "functional", functional_ties,
     "Equal-key ordering must break by id ascending."),
    ("07_func_report_metrics", "functional", functional_report,
     "Even/odd median, p90, mean, extrema, and score rollups."),
    ("08_func_inspect", "functional", functional_inspect,
     "Inspection before and after state-changing updates."),
    ("09_func_rollback", "functional", functional_rollback,
     "Snapshot restore, history truncation, and stale revision errors."),
    ("10_func_state_chain", "functional", functional_state_chain,
     "Cross-command state after chained update and rollback."),
    ("11_edge_empty", "boundary", boundary_empty,
     "Empty registry reports, filters, and revision zero."),
    ("12_edge_thresholds", "boundary", boundary_thresholds,
     "Inclusive boundaries for durations, priority, score, and filtering."),
    ("13_edge_zero_neg_extremes", "boundary", boundary_zero_negative,
     "Zero, negative, oversized values and recovery after rejection."),
    ("14_edge_single_and_ties", "boundary", boundary_single_ties,
     "Single-row limits and stable tie ordering."),
    ("15_cf_early_exits", "control_flow", control_early_exit,
     "EXIT short-circuits all trailing input."),
    ("16_cf_loop_continue_break", "control_flow", control_loops,
     "Repeated updates, skips, failures, and full loop continuation."),
    ("17_err_syntax_args", "error_handling", error_syntax_args,
     "Token-count and scalar errors followed by valid recovery."),
    ("18_err_domain_recovery", "error_handling", error_domain_recovery,
     "Duplicate, missing, range, and revision failures with recovery."),
    ("19_stress_scale", "stress", stress_scale,
     "Five hundred eighty deterministic operations at scale."),
    ("20_stress_adversarial_churn", "stress", stress_churn,
     "Interleaved create, update, remove, rollback, and query churn."),
]


def write_specs(specs):
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, builder, description in specs:
        payload = builder()
        in_name = "cases/" + case_id + ".in"
        (CASES / (case_id + ".in")).write_text(payload, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p457_videoclipper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    write_specs(SPECS)
    print("generated {} cases".format(len(SPECS)))
