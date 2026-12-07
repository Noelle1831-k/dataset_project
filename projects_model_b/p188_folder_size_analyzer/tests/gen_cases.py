"""Deterministic generator for the Model-B test corpus (seed 7777)."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)
MANIFEST = []


def emit(cid, tag, desc, lines):
    """Write one .in file and register its manifest entry."""
    body = "\n".join(lines).rstrip("\n") + "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    MANIFEST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def reg(fid, size, files, parent=None):
    text = "REGISTER id=%s size=%d files=%d" % (fid, size, files)
    return text + ("" if parent is None else " parent=" + parent)


def smoke_cases():
    emit("01_smoke_basic", "smoke", "register three folders and show a report", [
        reg("photos", 4096, 12), reg("photos/raw", 2048, 3, "photos"),
        reg("notes", 128, 1), "FILTER", "REPORT", "EXIT",
    ])
    emit("02_smoke_workflow", "smoke", "update, remove, rollback and quit lifecycle", [
        reg("work", 900, 9), "UPDATE id=work size=1200 files=10",
        "REMOVE id=work", "ROLLBACK n=2", "LEADERBOARD k=2", "INSPECT id=work",
        "REPORT", "QUIT",
    ])


def functional_cases():
    emit("03_func_register_inspect", "functional", "register a tree then inspect and filter it", [
        reg("alpha", 1000, 4), reg("alpha/cache", 250, 2, "alpha"),
        reg("alpha/cache/blob", 50, 1, "alpha/cache"),
        "INSPECT id=alpha", "INSPECT id=alpha/cache", "FILTER parent=alpha",
    ])
    emit("04_func_update_state", "functional", "updates feed aggregate and ranking views", [
        reg("a", 1200, 8), reg("b", 400, 2), reg("c", 90, 1),
        "UPDATE id=a size=800 files=5", "REPORT", "UPDATE id=b size=0 files=0",
        "FILTER min=0 max=200", "LEADERBOARD k=3", "INSPECT id=b",
    ])
    emit("05_func_remove_children", "functional", "remove leaves orphans intact and rollback restores them", [
        reg("p", 700, 7), reg("p/x", 300, 3, "p"), reg("p/y", 200, 2, "p"),
        reg("q", 50, 1), "REMOVE id=p/x", "FILTER parent=p", "INSPECT id=p",
        "LEADERBOARD", "ROLLBACK n=2", "FILTER parent=p", "INSPECT id=p",
    ])
    emit("06_func_rollback_chain", "functional", "stacked rollback replays exact inverse operations", [
        reg("r1", 100, 1), reg("r2", 200, 2), reg("r3", 300, 3), reg("r4", 400, 4),
        "UPDATE id=r2 size=250 files=5", "UPDATE id=r3 size=350 files=6",
        "REMOVE id=r4", "REPORT", "ROLLBACK n=3", "REPORT", "ROLLBACK n=2",
        "ROLLBACK n=1", "REPORT", "LEADERBOARD k=2",
    ])
    emit("07_func_filter_ranges", "functional", "inclusive range filter across parent scopes", [
        reg("z0", 0, 0), reg("z1", 1, 1), reg("n99", 99, 2),
        reg("n100", 100, 3), reg("n101", 101, 4), reg("n1m", 1000000, 9),
        reg("z0/child", 55, 1, "z0"),
        "FILTER min=100 max=100", "FILTER min=0 max=99",
        "FILTER parent=ROOT", "FILTER parent=z0", "FILTER parent=ghost",
        "FILTER min=101 max=100", "FILTER min=1000000",
    ])
    emit("08_func_leaderboard_ties", "functional", "leaderboard ties break by files then id", [
        reg("tie_b", 500, 5), reg("tie_a", 500, 5), reg("tie_c", 500, 7),
        reg("lower", 499, 9), "LEADERBOARD k=4", "LEADERBOARD k=1",
        "UPDATE id=lower size=500 files=5", "LEADERBOARD", "FILTER min=499",
    ])
    emit("09_func_report_median", "functional", "odd and even medians plus floor means", [
        reg("m1", 10, 1), reg("m2", 30, 1), reg("m3", 20, 1), "REPORT",
        reg("m4", 100, 1), "REPORT", "REMOVE id=m4", "REPORT",
        reg("m0", 0, 0), "REPORT",
    ])
    emit("10_func_journal_trim_rollback", "functional", "long mutation stream rolled back partially", sum([
        [reg("j00", 100, 1)],
        [reg("j%02d" % i, 100 + i * 7, i + 1, "j00" if i else None) for i in range(1, 9)],
        ["UPDATE id=j03 size=777 files=9", "UPDATE id=j04 size=888 files=8",
         "UPDATE id=j05 size=999 files=7", "REMOVE id=j08", "REPORT",
         "ROLLBACK n=4", "FILTER parent=j00", "LEADERBOARD k=5", "REPORT",
         "ROLLBACK n=1", "REPORT"],
    ], []))


def boundary_cases():
    emit("11_edge_empty", "boundary", "empty registry projections and invalid rollback", [
        "REPORT", "LEADERBOARD", "LEADERBOARD k=256", "FILTER",
        "FILTER parent=ROOT", "INSPECT id=none", "ROLLBACK n=1", "REPORT",
    ])
    emit("12_edge_thresholds", "boundary", "exact big-folder, range and k boundaries", [
        reg("under", 1048575, 10), reg("exact", 1048576, 11),
        reg("over", 1048577, 12), "FILTER min=1048576 max=1048576",
        "FILTER min=1048576", "FILTER max=1048575", "LEADERBOARD k=1",
        "LEADERBOARD k=2", "REPORT", "ROLLBACK n=1",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "zero, maximum and rejected extremes", [
        reg("zero", 0, 0), reg("max", 1000000000000, 1000000000),
        reg("pad", 10, 1), "UPDATE id=zero size=000000 files=000",
        "REGISTER id=neg size=-1 files=1", "REGISTER id=big size=1000000000001 files=1",
        "REGISTER id=fbig size=1 files=1000000001", "LEADERBOARD k=300",
        "FILTER min=-3", "REPORT", "INSPECT id=max",
    ])
    emit("14_edge_single_and_ties", "boundary", "single entry and duplicate metric ties", [
        reg("only", 7, 3), "REPORT", "LEADERBOARD", "INSPECT id=only",
        reg("dup_a", 7, 3), reg("dup_b", 7, 3), "LEADERBOARD k=3",
        "REPORT", "FILTER max=7",
    ])


def control_cases():
    emit("15_cf_early_exits", "control_flow", "blank lines and early EXIT suppress later garbage", [
        "", "   ", reg("kept", 64, 2), "", "REPORT", "EXIT",
        "REGISTER id=ignored size=1 files=1", "REPORT", "BOGUS",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "invalid lines are skipped while state persists", [
        reg("loop", 10, 1), "REGISTER id=loop size=11 files=1", "REPORT",
        "BADTOKEN", "UPDATE id=loop size=20 files=2", "FILTER min=x",
        reg("loop2", 5, 1), "UPDATE id=missing size=1 files=1", "REPORT",
        "REMOVE id=loop2", "REPORT", "EXIT", "REPORT",
    ])


def error_cases():
    emit("17_err_syntax_args", "error_handling", "malformed tokens and argument surfaces", [
        "REGISTER id=", "REGISTER size=1 files=1", "REGISTER id=x size=1 files=1 extra=2",
        "REGISTER id=x size=1 size=2 files=1", "register id=x size=1 files=1",
        "FILTER min=abc", "LEADERBOARD k=", "ROLLBACK n=0",
        "ROLLBACK n=-2", "UPDATE id=x", "REMOVE", "INSPECT id=x junk=1",
        "REPORT extra=1", "EXIT",
    ])
    emit("18_err_domain_recovery", "error_handling", "domain failures followed by valid recovery", [
        "UPDATE id=ghost size=1 files=1", "REMOVE id=ghost", "INSPECT id=ghost",
        "REGISTER id=self size=1 files=1 parent=self",
        "REGISTER id=orphan size=1 files=1 parent=ghost",
        reg("base", 100, 2), reg("base", 100, 2),
        reg("child", 50, 1, "base"), "UPDATE id=child size=60 files=2",
        "REMOVE id=ghost", "REPORT", "ROLLBACK n=1", "INSPECT id=base",
    ])


def stress_cases():
    lines = []
    for i in range(200):
        parent = None if i < 15 else "dir_%03d" % RNG.randrange(20)
        lines.append(reg("dir_%03d" % i, RNG.randrange(0, 5000000), RNG.randrange(0, 500), parent))
        if i % 7 == 0:
            lines.append("UPDATE id=dir_%03d size=%d files=%d"
                         % (i, RNG.randrange(0, 5000000), RNG.randrange(0, 500)))
        if i % 11 == 0:
            lines.append("FILTER min=%d max=%d" % (RNG.randrange(0, 1000000),
                                                  RNG.randrange(1000000, 5000000)))
        if i >= 20 and i % 13 == 0:
            lines.append("REMOVE id=dir_%03d" % RNG.randrange(i))
    for _ in range(300):
        op = RNG.randrange(6)
        target = "dir_%03d" % RNG.randrange(200)
        if op == 0:
            lines.append("UPDATE id=%s size=%d files=%d"
                         % (target, RNG.randrange(0, 5000000), RNG.randrange(0, 500)))
        elif op == 1:
            lines.append("LEADERBOARD k=%d" % RNG.randrange(1, 30))
        elif op == 2:
            lines.append("FILTER min=%d" % RNG.randrange(0, 3000000))
        elif op == 3:
            lines.append("REPORT")
        elif op == 4:
            lines.append("INSPECT id=%s" % target)
        else:
            lines.append("ROLLBACK n=%d" % RNG.randrange(1, 4))
    lines.append("EXIT")
    emit("19_stress_scale", "stress", "deterministic high-volume mixed workload", lines)

    churn = []
    live = []
    journal = 0
    for tick in range(70):
        fid = "churn_%02d" % tick
        churn.append(reg(fid, RNG.randrange(0, 900000), RNG.randrange(0, 90)))
        live.append(fid)
        journal += 1
        for _ in range(2):
            action = RNG.randrange(5)
            if action == 0:
                churn.append("UPDATE id=%s size=%d files=%d"
                             % (RNG.choice(live), RNG.randrange(0, 900000), RNG.randrange(0, 90)))
                journal += 1
            elif action == 1:
                victim = RNG.choice(live)
                churn.append("REMOVE id=%s" % victim)
                live.remove(victim)
                journal += 1
            elif action == 2:
                churn.append("FILTER min=%d max=%d" % (RNG.randrange(0, 500000),
                                                      RNG.randrange(500000, 900000)))
            elif action == 3:
                churn.append("LEADERBOARD k=%d" % RNG.randrange(1, 8))
            else:
                churn.append("ROLLBACK n=1")
                journal = max(0, journal - 1)
        if tick % 5 == 0:
            churn.append("REPORT")
        if tick == 40:
            churn.append("ROLLBACK n=5")
            journal = max(0, journal - 5)
    churn.append("REPORT")
    churn.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", "interleaved create/update/remove/rollback cycles", churn)

    capacity = [reg("cap_%03d" % i, i * 3, i % 9) for i in range(256)]
    capacity += ["REGISTER id=cap_256 size=1 files=1", "REPORT",
                 "ROLLBACK n=2", reg("cap_new", 4, 2), "REPORT", "LEADERBOARD k=3"]
    emit("21_func_capacity_edge", "functional", "capacity refusal then rollback frees room", capacity)

    counters = [
        reg("c1", 10, 1), reg("c2", 20, 2), reg("c3", 30, 3),
        "UPDATE id=c1 size=99 files=9", "REMOVE id=c2", "ROLLBACK n=3",
        "REPORT", "FILTER parent=ROOT", "LEADERBOARD k=2",
        "ROLLBACK n=2", "REPORT", "INSPECT id=c2",
    ]
    emit("22_func_counters_after_rollback", "functional", "aggregate counters survive mixed rollback", counters)


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    payload = {
        "schema_version": "2.0",
        "task_id": "p188_folder_size_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(payload, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(MANIFEST))


if __name__ == "__main__":
    main()
