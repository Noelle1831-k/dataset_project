"""Generate the fixed Model-B protocol corpus and manifest."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)


def register(cid, dur, q, m, t):
    return f"REGISTER id={cid} dur={dur} quality={q} motion={m} tilt={t}"


def update(cid, q, m, t):
    return f"UPDATE id={cid} quality={q} motion={m} tilt={t}"


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                  "\n".join(["REPORT", register("c1", 90000, 82, 42, 48),
                             "REPORT", "EXIT"]),
                  "Empty report followed by one registration and summary."))
    cases.append(("02_smoke_workflow", "smoke",
                  "\n".join([register("a", 120000, 74, 51, 44),
                             register("b", 240000, 38, 62, 55),
                             "UPDATE id=a quality=91 motion=70",
                             "REMOVE id=b", "ROLLBACK n=1",
                             "FILTER sort=score k=2", "LEADERBOARD k=2", "REPORT", "QUIT"]),
                  "Cross-command CRUD, rollback and query workflow."))
    actions = [("trim1", 180001, 80, 40, 50), ("color1", 60000, 44, 30, 50),
               ("stab1", 70000, 70, 78, 30), ("frame1", 80000, 80, 50, 68),
               ("keep1", 90000, 90, 40, 50), ("bal1", 50000, 40, 90, 72)]
    cases.append(("03_func_actions", "functional", "\n".join(
        [register(*item) for item in actions] + ["FILTER sort=id", "REPORT", "EXIT"]),
        "Every edit-action priority branch is exercised."))
    cases.append(("04_func_update", "functional", "\n".join([
        register("u1", 70000, 91, 44, 50), "UPDATE id=u1 quality=30",
        "UPDATE id=u1 motion=90", "UPDATE id=u1 tilt=80", "UPDATE id=u1 quality=88 motion=40 tilt=50",
        "UPDATE id=u1", "REPORT", "EXIT"]), "Repeated recomputation and an empty update."))
    cases.append(("05_func_rollback_chain", "functional", "\n".join([
        register("r1", 100000, 60, 50, 50), register("r2", 110000, 61, 51, 49),
        "REMOVE id=r1", register("r3", 120000, 62, 52, 48), "UPDATE id=r2 quality=90",
        "ROLLBACK n=2", "FILTER sort=id", "ROLLBACK n=1", "ROLLBACK n=2", "REPORT", "EXIT"]),
        "Nested rollback chain restores prior snapshots."))
    cases.append(("06_func_filter", "functional", "\n".join([
        register("f1", 45000, 20, 10, 20), register("f2", 90000, 55, 60, 70),
        register("f3", 190000, 95, 30, 40), register("f4", 70000, 40, 85, 10),
        "FILTER qmin=40 qmax=95", "FILTER dmax=80000 action=STABILIZE",
        "FILTER action=trim", "FILTER qmin=96", "REPORT", "EXIT"]),
        "Quality, duration, action and empty predicate filters."))
    cases.append(("07_func_sort_ties", "functional", "\n".join([
        register("b", 90000, 70, 45, 50), register("a", 90000, 70, 45, 50),
        register("d", 60000, 70, 45, 50), register("c", 90000, 70, 45, 50),
        "FILTER sort=score order=desc", "FILTER sort=duration order=asc",
        "FILTER sort=id order=desc k=2", "FILTER sort=score order=asc", "EXIT"]),
        "Stable id tie-breaks across every sort mode."))
    cases.append(("08_func_leaderboard", "functional", "\n".join([
        register("l1", 200000, 64, 20, 90), register("l2", 50000, 96, 80, 40),
        register("l3", 120000, 75, 60, 60), register("l4", 80000, 75, 60, 60),
        "LEADERBOARD k=4 metric=score", "LEADERBOARD k=3 metric=duration order=asc",
        "LEADERBOARD k=2 metric=quality order=asc", "LEADERBOARD k=9", "EXIT"]),
        "Metric ranking, ascending order and oversized K."))
    cases.append(("09_func_journal", "functional", "\n".join([
        *[register(f"j{i}", 50000 + i * 1000, 50 + i, 40 + i, 45) for i in range(8)],
        "REMOVE id=j3", "UPDATE id=j5 quality=99", "REMOVE id=j1",
        "ROLLBACK n=3", "LEADERBOARD k=3", "UPDATE id=j0 quality=100",
        "ROLLBACK n=4", "REPORT", "EXIT"]), "Journal depth and branch truncation."))
    cases.append(("10_func_report", "functional", "\n".join([
        register("m1", 30000, 10, 90, 20), register("m2", 60000, 20, 80, 30),
        register("m3", 90000, 30, 70, 40), register("m4", 120000, 80, 40, 50),
        register("m5", 150000, 90, 30, 60), "FILTER sort=score order=asc",
        "REPORT", "UPDATE id=m3 quality=95", "REPORT", "EXIT"]),
        "Mean, even median, p90 and modal-action rollups."))
    cases.append(("11_edge_empty", "boundary", "\n\n".join([
        "", "   ", "FILTER", "LEADERBOARD k=1", "REPORT", ""]),
        "Blank input, empty filter and empty report."))
    cases.append(("12_edge_thresholds", "boundary", "\n".join([
        register("d0", 180000, 80, 40, 50), register("d1", 180001, 44, 40, 50),
        register("q0", 60000, 45, 46, 50), register("m0", 70000, 50, 77, 50),
        register("m1", 70000, 50, 78, 50), register("t0", 80000, 50, 45, 67),
        register("t1", 80000, 50, 45, 68), register("s0", 80000, 80, 60, 80),
        "FILTER qmin=45 qmax=45", "FILTER k=0", "REPORT", "EXIT"]),
        "Exact <, <=, >= and priority threshold sweeps."))
    cases.append(("13_edge_extremes", "boundary", "\n".join([
        "REGISTER id=neg dur=-1 quality=50 motion=50 tilt=50",
        "REGISTER id=big dur=600001 quality=50 motion=50 tilt=50",
        register("lo", 1000, 0, 0, 0), register("hi", 600000, 100, 100, 100),
        "UPDATE id=lo quality=101", "UPDATE id=lo motion=-1", "UPDATE id=lo quality=0",
        "FILTER qmin=100 qmax=0", "LEADERBOARD k=50 metric=score", "REPORT", "EXIT"]),
        "Zero, maximum, negative and inverted-bound inputs."))
    cases.append(("14_edge_single_ties", "boundary", "\n".join([
        register("only", 90000, 70, 45, 50), "FILTER k=1", "FILTER k=0",
        "LEADERBOARD k=50", "UPDATE id=only quality=70", "REPORT",
        "ROLLBACK n=1", "FILTER sort=id", "EXIT"]), "One clip, K edges and no-value update."))
    cases.append(("15_cf_early_exits", "control_flow", "\n".join([
        register("e1", 50000, 30, 80, 70), "REPORT", "EXIT",
        register("after", 60000, 90, 20, 20), "REPORT"]),
        "EXIT short-circuits remaining stdin lines."))
    cases.append(("16_cf_recovery_loop", "control_flow", "\n".join([
        "", "BOGUS x=1", register("ok1", 40000, 80, 40, 50),
        "UPDATE id=missing quality=30", "FILTER action=KEEP k=0",
        register("ok2", 190000, 90, 30, 40), "FILTER k=1 order=asc",
        "LEADERBOARD k=1 order=asc", "REMOVE id=ok1", "REPORT", "QUIT"]),
        "Guard clauses and loop continuation after errors."))
    cases.append(("17_err_syntax", "error_handling", "\n".join([
        "NOPE", "REGISTER id=x dur", "REGISTER id=x dur=1 dur=2",
        "REGISTER id=x dur=abc quality=1 motion=1 tilt=1",
        "FILTER sort=bogus", "FILTER order=sideways", "LEADERBOARD k=0",
        "REPORT extra=1", register("good", 50000, 70, 40, 50), "REPORT", "EXIT"]),
        "Unknown commands, malformed pairs and bad enums followed by recovery."))
    cases.append(("18_err_domain", "error_handling", "\n".join([
        "ROLLBACK n=1", register("x", 50000, 50, 50, 50),
        register("x", 60000, 70, 40, 50), "UPDATE id=none quality=90",
        "REMOVE id=none", "ROLLBACK n=99", "UPDATE id=x quality=50 motion=50 tilt=50",
        "REMOVE id=x", "ROLLBACK n=2", "ROLLBACK n=1", "REPORT", "EXIT"]),
        "Domain errors, duplicate ids and unavailable rollback recovery."))
    return cases


def stress_scale():
    lines, ids = [], []
    for i in range(220):
        cid = f"s{i:03d}"
        ids.append(cid)
        lines.append(register(cid, RNG.randint(1000, 600000), RNG.randint(0, 100),
                              RNG.randint(0, 100), RNG.randint(0, 100)))
    for _ in range(150):
        cid = ids[RNG.randrange(len(ids))]
        lines.append(update(cid, RNG.randint(0, 100), RNG.randint(0, 100),
                            RNG.randint(0, 100)))
    for i in range(80):
        lines.append(f"FILTER sort={('score','id','duration')[i % 3]} "
                     f"order={('asc','desc')[(i // 3) % 2]} k=5")
    for i in range(20):
        lines.append(f"LEADERBOARD k={1 + i % 12} "
                     f"metric={('score','quality','duration')[i % 3]}")
    for _ in range(10):
        lines.append("REPORT")
    for _ in range(20):
        lines.append(f"ROLLBACK n={1 + RNG.randrange(5)}")
    for _ in range(40):
        lines.append(f"REMOVE id={ids[RNG.randrange(len(ids))]}")
    lines.extend(["REPORT", "FILTER sort=score k=10", "EXIT"])
    return lines


def stress_churn():
    lines, live = [], []
    for i in range(75):
        cid = f"ch{i:02d}"
        lines.append(register(cid, RNG.randint(1000, 600000), RNG.randint(0, 100),
                              RNG.randint(0, 100), RNG.randint(0, 100)))
        live.append(cid)
        lines.append(update(cid, RNG.randint(0, 100), RNG.randint(0, 100),
                            RNG.randint(0, 100)))
        victim = live[RNG.randrange(len(live))]
        lines.append(f"REMOVE id={victim}")
        lines.append(f"ROLLBACK n={1 + RNG.randrange(3)}")
        lines.append(f"FILTER action={('KEEP','TRIM','BALANCE')[i % 3]} k=3")
        lines.append(f"LEADERBOARD k=4 metric={('score','duration')[i % 2]}")
        if i % 10 == 0:
            lines.append("REPORT")
        lines.append(f"UPDATE id={cid} quality={RNG.randint(0, 100)}")
    lines.extend(["REPORT", "ROLLBACK n=1", "FILTER k=2", "EXIT"])
    return lines


def write_corpus():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    cases.append(("19_stress_scale", "stress", "\n".join(stress_scale()),
                  "More than 500 deterministic mixed mutations and queries."))
    cases.append(("20_stress_churn", "stress", "\n".join(stress_churn()),
                  "Interleaved create, update, remove and rollback churn."))
    manifest = {"schema_version": "2.0", "task_id": "p213_video_editing_assistant",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for cid, tag, text, description in cases:
        in_file = f"cases/{cid}.in"
        path = os.path.join(BASE, in_file)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text.rstrip("\n") + "\n")
        item = {"id": cid, "tag": tag, "in_file": in_file,
                "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
                "timeout_ms": 2000, "description": description}
        manifest["cases"].append(item)
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    return len(cases)


if __name__ == "__main__":
    print(f"generated {write_corpus()} cases")
