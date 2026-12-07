"""Deterministic generator for the Model-B backup scheduler test corpus."""

import json
import os
import random

SEED = 7777
TASK_ID = "p157_backup_scheduler"
HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
FREQS = ("daily", "weekly", "monthly")
DESTS = ("nas", "cloud", "usb", "offsite")
SOURCES = ("/etc", "/home", "/srv/db", "/var/log", "/opt/app")

CASES = []


def emit(case_id, tag, lines, description, timeout_ms=2000):
    """Register one case and materialise its .in file."""
    body = "\n".join(lines)
    if body and not body.endswith("\n"):
        body += "\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


def register(job_id, src, dest, freq, size, priority):
    return "REGISTER id=%s src=%s dest=%s freq=%s size=%d priority=%d" % (
        job_id, src, dest, freq, size, priority)


def build_seed_jobs(count):
    """Small deterministic fleet shared by several functional cases."""
    rng = random.Random(SEED + count)
    lines = []
    for index in range(count):
        lines.append(register("j%02d" % index, SOURCES[index % len(SOURCES)],
                              DESTS[index % len(DESTS)], FREQS[index % 3],
                              rng.randrange(1, 500), rng.randrange(0, 101)))
    return lines


def case_smoke():
    emit("01_smoke_basic", "smoke", [
        register("alpha", "/home/u", "nas", "daily", 120, 60),
        register("beta", "/srv/db", "cloud", "weekly", 800, 90),
        "INSPECT id=alpha",
        "REPORT",
        "EXIT",
    ], "Two registrations, one inspect and a full report.")
    emit("02_smoke_workflow", "smoke", [
        register("job1", "/var/log", "usb", "monthly", 40, 10),
        "RUN id=job1 result=ok bytes=44",
        "FILTER freq=monthly",
        "LEADERBOARD top=3",
        "ROLLBACK steps=1",
        "REPORT",
        "EXIT",
    ], "Register-run-filter-rank-rollback-report round trip.")


def case_functional():
    emit("03_func_register_update", "functional", [
        register("a1", "/home/a", "nas", "daily", 100, 20),
        register("a2", "/home/b", "cloud", "weekly", 300, 70),
        "UPDATE id=a1 field=priority value=95",
        "UPDATE id=a1 field=size value=250",
        "UPDATE id=a2 field=freq value=daily",
        "UPDATE id=a2 field=dest value=usb",
        "INSPECT id=a1",
        "INSPECT id=a2",
        "FILTER freq=daily",
        "EXIT",
    ], "Every mutable field is rewritten and re-projected.", 2000)

    emit("04_func_remove_readd", "functional", [
        register("k1", "/etc", "nas", "daily", 10, 5),
        register("k2", "/etc/x", "nas", "daily", 20, 6),
        "REMOVE id=k1",
        "FILTER dest=nas",
        register("k1", "/etc", "offsite", "weekly", 30, 7),
        "FILTER dest=nas",
        "LEADERBOARD top=5",
        "REPORT",
        "EXIT",
    ], "Removal, id reuse and destination filtering.", 2000)

    emit("05_func_run_success_bytes", "functional", [
        register("r1", "/srv/db", "cloud", "daily", 500, 80),
        "RUN id=r1 result=ok bytes=100",
        "RUN id=r1 result=ok bytes=250",
        "RUN id=r1 result=ok bytes=50",
        "INSPECT id=r1",
        "RUN id=r1 result=fail bytes=999",
        "RUN id=r1 result=ok bytes=7",
        "INSPECT id=r1",
        "EXIT",
    ], "Byte accumulation is independent of the failed payload.", 2000)

    emit("06_func_failure_escalation", "functional", [
        register("f1", "/opt/app", "usb", "weekly", 64, 33),
        "RUN id=f1 result=fail bytes=1",
        "INSPECT id=f1",
        "RUN id=f1 result=fail bytes=2",
        "RUN id=f1 result=fail bytes=3",
        "INSPECT id=f1",
        "RUN id=f1 result=ok bytes=9",
        "INSPECT id=f1",
        "REPORT",
        "EXIT",
    ], "Degraded to suspended escalation then a healing success.", 2000)

    emit("07_func_rollback_chain", "functional", [
        register("c1", "/home", "nas", "daily", 11, 11),
        register("c2", "/home/z", "nas", "weekly", 22, 22),
        "UPDATE id=c1 field=priority value=99",
        "REMOVE id=c2",
        "ROLLBACK steps=1",
        "INSPECT id=c2",
        "ROLLBACK steps=2",
        "FILTER freq=daily",
        "REPORT",
        "ROLLBACK steps=4",
        "EXIT",
    ], "Nested rollbacks unwind register, remove and update entries.", 2000)

    emit("08_func_filter_matrix", "functional", [
        register("m1", "/a", "nas", "daily", 10, 10),
        register("m2", "/b", "cloud", "weekly", 200, 20),
        register("m3", "/c", "nas", "monthly", 500, 30),
        register("m4", "/d", "usb", "daily", 900, 40),
        "FILTER dest=nas",
        "FILTER freq=daily min_size=50",
        "FILTER min_size=100 max_size=600",
        "FILTER status=READY max_size=100",
        "FILTER",
        "FILTER dest=cloud status=DEGRADED",
        "EXIT",
    ], "Predicate combinations including the empty bound set.", 2000)

    emit("09_func_leaderboard_ties", "functional", [
        register("t1", "/a", "nas", "daily", 100, 50),
        register("t2", "/b", "nas", "weekly", 150, 50),
        register("t3", "/c", "nas", "monthly", 300, 50),
        register("t4", "/d", "nas", "daily", 100, 90),
        "LEADERBOARD top=10",
        "UPDATE id=t3 field=priority value=90",
        "LEADERBOARD top=2",
        "LEADERBOARD top=1",
        "EXIT",
    ], "Equal scores fall back to priority then identifier.", 2000)

    emit("10_func_report_metrics", "functional", [
        register("s1", "/a", "nas", "daily", 10, 1),
        register("s2", "/b", "nas", "daily", 20, 2),
        register("s3", "/c", "nas", "daily", 1000, 3),
        register("s4", "/d", "nas", "daily", 30, 4),
        "REPORT",
        "RUN id=s2 result=ok bytes=5",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "EXIT",
    ], "Even median, p95 tail and outlier counting.", 2000)


def case_boundary():
    emit("11_edge_empty", "boundary", [
        "",
        "   ",
        "FILTER",
        "REPORT",
        "LEADERBOARD top=5",
        "ROLLBACK steps=1",
        "",
        "EXIT",
    ], "Empty registry queries and a history-less rollback.", 2000)

    emit("12_edge_thresholds", "boundary", [
        register("e0", "/a", "nas", "daily", 0, 0),
        register("e100", "/b", "nas", "daily", 1000000, 100),
        "RUN id=e0 result=fail bytes=0",
        "RUN id=e0 result=fail bytes=0",
        "RUN id=e0 result=fail bytes=0",
        "RUN id=e0 result=ok bytes=0",
        "FILTER min_size=0 max_size=0",
        "FILTER min_size=1000000 max_size=1000000",
        "FILTER min_size=10 max_size=5",
        "LEADERBOARD top=50",
        "LEADERBOARD top=51",
        "EXIT",
    ], "Exact boundary sweeps for size, priority and failure streak.", 2000)

    emit("13_edge_zero_neg_extremes", "boundary", [
        register("z1", "/a", "nas", "daily", -1, 5),
        register("z2", "/b", "nas", "daily", 5, -1),
        register("z3", "/c", "nas", "daily", 1000001, 5),
        register("z4", "/d", "nas", "daily", 5, 101),
        register("z5", "/e", "nas", "daily", 0, 0),
        "UPDATE id=z5 field=size value=-5",
        "RUN id=z5 result=ok bytes=9999999999",
        "RUN id=z5 result=ok bytes=0",
        "ROLLBACK steps=0",
        "ROLLBACK steps=-3",
        "REPORT",
        "EXIT",
    ], "Negative, oversize and zero extremes stay in ERR form.", 2000)

    emit("14_edge_single_and_ties", "boundary", [
        register("one", "/only", "nas", "monthly", 7, 7),
        "LEADERBOARD top=1",
        "FILTER",
        "REPORT",
        "RUN id=one result=ok bytes=0",
        "INSPECT id=one",
        register("two", "/only2", "nas", "monthly", 7, 7),
        "LEADERBOARD top=4",
        "EXIT",
    ], "Single-element aggregates and identical score ties.", 2000)


def case_control_flow():
    emit("15_cf_early_exits", "control_flow", [
        register("x1", "/a", "nas", "daily", 5, 5),
        "",
        "  ",
        "EXIT",
        register("x2", "/b", "nas", "daily", 5, 5),
        "REPORT",
        "QUIT",
        register("x3", "/c", "nas", "daily", 5, 5),
    ], "Blank lines are skipped and EXIT/QUIT stop the stream.", 2000)

    emit("16_cf_loop_continue_break", "control_flow", [
        register("g1", "/a", "nas", "daily", 12, 30),
        "RUN id=g1 result=fail bytes=1",
        "FILTER freq=daily min_size=0",
        "RUN id=g1 result=fail bytes=1",
        "FILTER freq=weekly",
        "RUN id=g1 result=fail bytes=1",
        "INSPECT id=g1",
        "UPDATE id=g1 field=priority value=100",
        "LEADERBOARD top=3",
        "REPORT",
        "EXIT",
    ], "Alternating valid and empty-result branches across a loop.", 2000)


def case_errors():
    emit("17_err_syntax_args", "error_handling", [
        "NOPE",
        "REGISTER id=a1 src=/a",
        "REGISTER id=a1 src=/a dest=nas freq=daily size=ten priority=5",
        "REGISTER id=a1 src=/a dest=nas freq=daily size=5 priority=5 extra=1",
        "REGISTER id==a1 src=/a dest=nas freq=daily size=5 priority=5",
        "RUN id=a1 result=ok",
        "FILTER freq=hourly",
        "FILTER status=BROKEN",
        "ROLLBACK steps=abc",
        "UPDATE id=a1 field=bogus value=1",
        "INSPECT id=ghost",
        "LEADERBOARD top=0",
        register("a1", "/a", "nas", "daily", 5, 5),
        "REPORT",
        "EXIT",
    ], "Syntax and argument faults followed by a clean recovery.", 2000)

    emit("18_err_domain_recovery", "error_handling", [
        register("d1", "/a", "nas", "daily", 5, 5),
        register("d1", "/b", "nas", "daily", 6, 6),
        "RUN id=d1 result=maybe bytes=0",
        "UPDATE id=d1 field=dest value=",
        "UPDATE id=zz field=priority value=3",
        "RUN id=d1 result=ok bytes=100",
        "RUN id=d1 result=fail bytes=0",
        "RUN id=d1 result=fail bytes=0",
        "INSPECT id=d1",
        "ROLLBACK steps=2",
        "INSPECT id=d1",
        "REPORT",
        "EXIT",
    ], "Domain rejections then valid state transitions and rollback.", 2000)


def case_stress():
    rng = random.Random(SEED)
    lines = []
    ids = []
    for index in range(120):
        job_id = "s%03d" % index
        ids.append(job_id)
        lines.append(register(job_id, SOURCES[index % len(SOURCES)],
                              DESTS[index % len(DESTS)], FREQS[index % 3],
                              rng.randrange(0, 2000), rng.randrange(0, 101)))
    for _ in range(400):
        job_id = rng.choice(ids)
        mode = rng.randrange(0, 5)
        if mode == 0:
            lines.append("RUN id=%s result=ok bytes=%d" % (job_id, rng.randrange(0, 5000)))
        elif mode == 1:
            lines.append("RUN id=%s result=fail bytes=0" % job_id)
        elif mode == 2:
            lines.append("UPDATE id=%s field=priority value=%d"
                         % (job_id, rng.randrange(0, 101)))
        elif mode == 3:
            lines.append("FILTER freq=%s min_size=%d"
                         % (rng.choice(FREQS), rng.randrange(0, 1000)))
        else:
            lines.append("LEADERBOARD top=%d" % rng.randrange(1, 11))
    lines.append("REPORT")
    lines.append("EXIT")
    emit("19_stress_scale", "stress", lines, "522 deterministic commands over 120 jobs.", 4000)

    rng = random.Random(SEED + 1)
    churn = []
    pool = ["c%02d" % n for n in range(12)]
    for step in range(300):
        mode = step % 6
        job_id = rng.choice(pool)
        if mode == 0:
            churn.append(register(job_id, "/churn", rng.choice(DESTS), rng.choice(FREQS),
                                  rng.randrange(0, 900), rng.randrange(0, 101)))
        elif mode == 1:
            churn.append("UPDATE id=%s field=size value=%d" % (job_id, rng.randrange(0, 900)))
        elif mode == 2:
            churn.append("REMOVE id=%s" % job_id)
        elif mode == 3:
            churn.append("ROLLBACK steps=%d" % rng.randrange(1, 4))
        elif mode == 4:
            churn.append("RUN id=%s result=%s bytes=%d"
                         % (job_id, rng.choice(("ok", "fail")), rng.randrange(0, 999)))
        else:
            churn.append("FILTER dest=%s status=%s"
                         % (rng.choice(DESTS), rng.choice(("READY", "DEGRADED", "SUSPENDED")))
                         if rng.randrange(0, 4) == 0 else "LEADERBOARD top=%d" % rng.randrange(1, 6))
    churn.append("REPORT")
    churn.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", churn,
         "300 interleaved create/update/remove/rollback/query cycles.", 4000)


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    case_smoke()
    case_functional()
    case_boundary()
    case_control_flow()
    case_errors()
    case_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
