"""Deterministic case generator for the Model-B code efficiency analyzer."""

import json
import os
import random

RNG = random.Random(7777)
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
LANGS = ["PY", "JS", "CPP", "C"]

CASES = []


def register(rid, lang, time, space, loops, depth):
    return "REGISTER id=%d lang=%s time=%d space=%d loops=%d depth=%d" % (
        rid, lang, time, space, loops, depth)


def add(cid, tag, description, lines):
    CASES.append({"id": cid, "tag": tag, "description": description,
                  "lines": lines})


def standard_pool():
    """Nine records spanning every complexity class and verdict band."""
    return [
        register(1, "PY", 1, 0, 0, 0),
        register(2, "C", 1024, 64, 1, 1),
        register(3, "JS", 1025, 512, 2, 3),
        register(4, "CPP", 32768, 2048, 3, 4),
        register(5, "PY", 32769, 4096, 4, 6),
        register(6, "JS", 262144, 16384, 6, 8),
        register(7, "C", 262145, 65536, 8, 12),
        register(8, "CPP", 2097152, 131072, 10, 16),
        register(9, "PY", 2000000000, 1000000000, 12, 32),
    ]


def build_smoke():
    add("01_smoke_basic", "smoke", "Three registrations, a report and a dashboard read.",
        standard_pool()[:3] + ["REPORT id=2", "INSPECT", "EXIT"])
    add("02_smoke_workflow", "smoke", "Register, mutate, filter, rank, roll back.",
        standard_pool()[:4] + [
            "UPDATE id=2 field=time value=2048",
            "FILTER sort=eff order=desc",
            "LEADERBOARD top=3 metric=eff",
            "ROLLBACK n=1",
            "INSPECT", "EXIT"])


def build_functional():
    add("03_func_register_bounds", "functional", "Extreme legal field values and all languages.",
        [register(1, "PY", 1, 0, 0, 0),
         register(2, "JS", 2000000000, 1000000000, 12, 32),
         register(3, "CPP", 1024, 1, 1, 1),
         register(4, "C", 1025, 999999999, 11, 31),
         "REPORT id=2", "REPORT id=4", "INSPECT", "EXIT"])
    add("04_func_update_paths", "functional", "Every mutable field plus derived recomputation.",
        standard_pool()[:5] + [
            "UPDATE id=1 field=time value=4194304",
            "UPDATE id=1 field=space value=1000000",
            "UPDATE id=1 field=loops value=7",
            "UPDATE id=1 field=depth value=20",
            "UPDATE id=1 field=time value=1",
            "REPORT id=1",
            "UPDATE id=9 field=time value=3000000",
            "FILTER sort=time order=asc", "EXIT"])
    add("05_func_remove_and_missing", "functional", "Removal, reinsertion and absent lookups.",
        standard_pool()[:4] + [
            "REMOVE id=2", "REMOVE id=3",
            "REPORT id=2", "REPORT id=3",
            register(2, "C", 4096, 128, 2, 2),
            "REPORT id=2", "INSPECT", "REMOVE id=99", "EXIT"])
    add("06_func_filter_sorting", "functional", "Four sort keys in both directions.",
        standard_pool() + [
            "FILTER sort=id order=asc", "FILTER sort=id order=desc",
            "FILTER sort=eff order=asc", "FILTER sort=eff order=desc",
            "FILTER sort=time order=desc", "FILTER sort=space order=asc",
            "FILTER sort=space order=desc", "EXIT"])
    add("07_func_filter_predicates", "functional", "Composed lang, class and score predicates.",
        standard_pool() + [
            "FILTER lang=PY", "FILTER lang=C sort=time order=desc",
            "FILTER class=LINEAR", "FILTER class=EXPONENTIAL",
            "FILTER min_eff=6000", "FILTER max_eff=6500",
            "FILTER min_eff=2000 max_eff=8000 sort=eff order=desc",
            "FILTER lang=JS class=QUADRATIC", "FILTER lang=JS min_eff=1 max_eff=9999", "EXIT"])
    add("08_func_leaderboard_ties", "functional", "Ranking with multi-key tie resolution.",
        [register(5, "PY", 1024, 64, 1, 1),
         register(2, "C", 1024, 64, 1, 1),
         register(9, "JS", 1024, 64, 1, 1),
         register(1, "CPP", 1024, 64, 1, 1),
         register(7, "PY", 2048, 128, 2, 2),
         "LEADERBOARD top=5", "LEADERBOARD top=2 metric=time",
         "LEADERBOARD top=3 metric=space", "LEADERBOARD top=10",
         "LEADERBOARD top=1 metric=eff", "EXIT"])
    add("09_func_report_verdicts", "functional", "Verdict bands from optimal to poor.",
        [register(1, "PY", 1, 0, 0, 0),
         register(2, "JS", 6000, 100, 1, 1),
         register(3, "C", 900000, 9000000, 5, 8),
         register(4, "CPP", 2000000000, 1000000000, 12, 32),
         "REPORT id=1", "REPORT id=2", "REPORT id=3", "REPORT id=4",
         "REPORT id=5", "EXIT"])
    add("10_func_rollback_chain", "functional", "Deep rollback chains across all mutation kinds.",
        standard_pool()[:4] + [
            "UPDATE id=1 field=time value=100000",
            "REMOVE id=2",
            "UPDATE id=3 field=loops value=9",
            "REMOVE id=4",
            "ROLLBACK n=1", "INSPECT",
            "ROLLBACK n=2", "REPORT id=3",
            "ROLLBACK n=9", "FILTER sort=id",
            "ROLLBACK n=1", "EXIT"])
    add("21_func_class_sweep", "functional", "Class edges swept via FILTER class.",
        [register(1, "PY", 1024, 10, 1, 1),
         register(2, "PY", 1025, 10, 1, 1),
         register(3, "PY", 32768, 10, 1, 1),
         register(4, "PY", 32769, 10, 1, 1),
         register(5, "PY", 262144, 10, 1, 1),
         register(6, "PY", 262145, 10, 1, 1),
         register(7, "PY", 2097152, 10, 1, 1),
         register(8, "PY", 2097153, 10, 1, 1),
         "FILTER class=LINEAR", "FILTER class=LOGLINEAR",
         "FILTER class=QUADRATIC", "FILTER class=CUBIC",
         "FILTER class=EXPONENTIAL", "INSPECT", "EXIT"])


def build_boundary():
    add("11_edge_empty", "boundary", "Blank stream and empty-registry aggregates.",
        ["", "   ", "\t", "INSPECT", "FILTER", "LEADERBOARD top=3", "", "EXIT"])
    add("12_edge_thresholds", "boundary", "min_eff / max_eff / class edge sweeps.",
        [register(1, "PY", 1, 0, 0, 0),
         register(2, "PY", 1024, 100, 0, 0),
         register(3, "PY", 16384, 5000, 3, 3),
         register(4, "PY", 300000, 200000, 6, 10),
         register(5, "PY", 2000000000, 1000000000, 12, 32)] + [
            "FILTER min_eff=0", "FILTER min_eff=3999", "FILTER min_eff=4000",
            "FILTER min_eff=6499", "FILTER min_eff=6500", "FILTER min_eff=8499",
            "FILTER min_eff=8500", "FILTER min_eff=10000",
            "FILTER max_eff=3999", "FILTER max_eff=4000",
            "FILTER max_eff=8499", "FILTER max_eff=8500", "FILTER max_eff=10000",
            "FILTER min_eff=4000 max_eff=4000", "EXIT"])
    add("13_edge_zero_neg_extremes", "boundary", "Zeroes, negatives and out-of-range extremes.",
        [register(1, "PY", 1, 0, 0, 0),
         register(2, "JS", 2000000000, 1000000000, 12, 32),
         "UPDATE id=1 field=space value=0",
         "UPDATE id=1 field=loops value=0",
         "UPDATE id=1 field=depth value=0",
         "UPDATE id=2 field=time value=-5", "UPDATE id=2 field=time value=0",
         "UPDATE id=2 field=space value=-1", "UPDATE id=2 field=space value=1000000001",
         "UPDATE id=2 field=loops value=13", "UPDATE id=2 field=depth value=-1",
         "UPDATE id=2 field=depth value=33",
         "REGISTER id=3 lang=C time=0 space=0 loops=0 depth=0",
         "REGISTER id=4 lang=C time=2000000001 space=0 loops=0 depth=0",
         "REGISTER id=5 lang=C time=-1 space=0 loops=0 depth=0",
         "REGISTER id=0 lang=C time=1 space=0 loops=0 depth=0",
         "REGISTER id=100000 lang=C time=1 space=0 loops=0 depth=0",
         "FILTER sort=id", "EXIT"])
    add("14_edge_single_and_ties", "boundary", "One record, then identical metrics with distinct ids.",
        [register(4, "PY", 5000, 256, 2, 2), "INSPECT", "LEADERBOARD top=1",
         register(1, "PY", 5000, 256, 2, 2),
         register(9, "PY", 5000, 256, 2, 2),
         register(3, "PY", 5000, 256, 2, 2),
         "LEADERBOARD top=4", "LEADERBOARD top=2", "FILTER sort=eff order=desc",
         "INSPECT", "EXIT"])


def build_control_flow():
    add("15_cf_early_exits", "control_flow", "EXIT / QUIT short-circuit and ignored trailing lines.",
        standard_pool()[:2] + ["EXIT", "REGISTER id=99 lang=PY time=1 space=1 loops=0 depth=0",
                               "REPORT id=1"])
    add("16_cf_loop_continue_break", "control_flow", "Junk lines interleaved with valid recovery.",
        ["REGISTER id=1 lang=PY time=1 space=1 loops=0 depth=0",
         "# not-a-comment", "REGISTER id=2", "REGISTER id=2 lang=XX time=1 space=1 loops=0 depth=0",
         "REGISTER id=2 lang=JS time=1024 space=64 loops=1 depth=1",
         "FILTER lang=ZZ", "FILTER class=LINEAR", "LEADERBOARD top=0",
         "INSPECT", "REMOVE id=2", "ROLLBACK n=0", "FILTER", "QUIT",
         "INSPECT"])
    add("22_err_unknown_verbs", "control_flow", "Unknown verbs keep the stream alive.",
        ["ANALYZE id=1", "OPTIMIZE", "REGISTER id=1 lang=PY time=256 space=32 loops=0 depth=0",
         "RANK", "lower id=1", "EXPORT", "INSPECT", "EXIT"])


def build_errors():
    add("17_err_syntax_args", "error_handling", "Malformed tokens, duplicated keys, missing args.",
        ["REGISTER",
         "REGISTER id",
         "=5",
         "REGISTER id=1 id=2 lang=PY time=1 space=1 loops=0 depth=0",
         "REGISTER id=abc00 lang=PY time=1 space=1 loops=0 depth=0",
         "REGISTER id=1 lang=PY time=1 space=1 loops=0",
         "UPDATE id=1 field=time",
         "UPDATE field=time value=5",
         "REPORT",
         "LEADERBOARD",
         "LEADERBOARD top=abc",
         "FILTER min_eff=abc",
         "FILTER min_eff=500 max_eff=100",
         "ROLLBACK",
         "ROLLBACK n=abc",
         "REGISTER id=2 lang=PY time=1 space=1 loops=0 depth=0 extra=9",
         "INSPECT now",
         "EXIT"])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.",
        ["ROLLBACK n=1",
         "UPDATE id=7 field=time value=5",
         "REMOVE id=7",
         "REPORT id=7",
         "REGISTER id=1 lang=PY time=1 space=1 loops=0 depth=0",
         "REGISTER id=1 lang=C time=2 space=2 loops=1 depth=1",
         "UPDATE id=1 field=lang value=JS",
         "UPDATE id=1 field=fieldname value=3",
         "UPDATE id=1 field=time value=500",
         "REPORT id=1",
         "REMOVE id=1",
         "ROLLBACK n=1",
         "ROLLBACK n=1",
         "REPORT id=1",
         "INSPECT", "EXIT"])


def build_stress():
    lines = []
    for i in range(1, 201):
        lines.append(register(i, LANGS[i % 4], RNG.randint(1, 2000000),
                              RNG.randint(0, 900000), RNG.randint(0, 12),
                              RNG.randint(0, 32)))
    for _ in range(140):
        rid = RNG.randint(1, 200)
        field = RNG.choice(["time", "space", "loops", "depth"])
        cap = {"time": 2000000, "space": 900000, "loops": 12, "depth": 32}[field]
        lines.append("UPDATE id=%d field=%s value=%d" % (rid, field, RNG.randint(0, cap)))
    for _ in range(30):
        lines.append("FILTER min_eff=%d sort=%s order=%s" % (
            RNG.randint(0, 9000), RNG.choice(["id", "eff", "time", "space"]),
            RNG.choice(["asc", "desc"])))
    for _ in range(15):
        lines.append("LEADERBOARD top=%d metric=%s" % (
            RNG.randint(1, 20), RNG.choice(["eff", "time", "space"])))
    for _ in range(50):
        lines.append("REPORT id=%d" % RNG.randint(1, 220))
    lines += ["INSPECT", "ROLLBACK n=25", "INSPECT", "EXIT"]
    add("19_stress_scale", "stress", "~440 deterministic commands over 200 records.", lines)

    churn = []
    live = []
    for i in range(1, 61):
        churn.append(register(i, LANGS[i % 4], RNG.randint(1, 50000),
                              RNG.randint(0, 50000), RNG.randint(0, 8),
                              RNG.randint(0, 24)))
        live.append(i)
    for step in range(150):
        mode = step % 6
        if mode == 0 and live:
            rid = RNG.choice(live)
            churn.append("UPDATE id=%d field=time value=%d" % (rid, RNG.randint(1, 900000)))
        elif mode == 1 and live:
            rid = live.pop(RNG.randrange(len(live)))
            churn.append("REMOVE id=%d" % rid)
        elif mode == 2:
            churn.append("ROLLBACK n=%d" % RNG.randint(1, 4))
        elif mode == 3:
            churn.append("FILTER min_eff=%d sort=%s order=desc" % (
                RNG.randint(0, 8000), RNG.choice(["eff", "time"])))
        elif mode == 4:
            churn.append("LEADERBOARD top=%d" % RNG.randint(1, 6))
        else:
            churn.append("REPORT id=%d" % RNG.randint(1, 70))
    churn += ["INSPECT", "ROLLBACK n=50", "INSPECT", "FILTER sort=id", "EXIT"]
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.", churn)


def emit():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {"schema_version": "2.0",
                "task_id": "p101_code_efficiency_analyzer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        name = case["id"] + ".in"
        path = os.path.join(CASES_DIR, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest["cases"].append({
            "id": case["id"], "tag": case["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": case["description"]})
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest["cases"])


if __name__ == "__main__":
    total = emit()
    print("generated cases: %d" % total)
