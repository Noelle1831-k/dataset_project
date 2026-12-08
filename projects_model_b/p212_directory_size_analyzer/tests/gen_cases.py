"""Deterministic case generator for the directory size analyzer cohort."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
os.makedirs(CASES, exist_ok=True)
rng = random.Random(7777)
CASES_META = []


def add(case_id, tag, lines, description):
    """Register one case and write its input file."""
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES_META.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def reg(ident, path, size, files, tier, depth=0, status="active"):
    return ("REGISTER id=%s path=%s bytes=%d files=%d tier=%s depth=%d status=%s"
            % (ident, path, size, files, tier, depth, status))


def upd(ident, size, files=None, depth=None, tier=None, status=None):
    parts = ["UPDATE id=" + ident, "bytes=" + str(size)]
    if files is not None:
        parts.append("files=" + str(files))
    if depth is not None:
        parts.append("depth=" + str(depth))
    if tier is not None:
        parts.append("tier=" + tier)
    if status is not None:
        parts.append("status=" + status)
    return " ".join(parts)


def stress_stream(total, invalid_rate):
    """Shared churn generator that mirrors rollback state locally."""
    lines = []
    live = []
    snaps = []
    counter = 0
    tiers = ["logs", "media", "cache", "docs", "code", "misc"]
    statuses = ["active", "active", "active", "archived"]
    for step in range(total):
        pick = rng.random()
        bad = rng.random() < invalid_rate
        if bad and step % 3 == 0:
            lines.append("UPDATE id=ghost%03d bytes=%d" % (counter, rng.randint(0, 5000)))
        elif bad and step % 3 == 1 and live:
            lines.append("INSPECT id=ghost" + rng.choice(live))
        elif bad:
            lines.append("FILTER min_bytes=%d max_bytes=%d" % (rng.randint(10, 99), rng.randint(0, 9)))
        elif len(live) < 120 and (step < 90 or pick < 0.30):
            counter += 1
            ident = "s%03d" % counter
            size = rng.choice([0, rng.randint(1, 999), rng.randint(1000, 999999),
                               rng.randint(1000000, 99999999)])
            tier = tiers[counter % len(tiers)]
            lines.append(reg(ident, "/data/%s/f%03d" % (tier, counter), size,
                             rng.randint(0, 500), tier, rng.randint(0, 6),
                             statuses[counter % len(statuses)]))
            snaps.append(list(live))
            live.append(ident)
        elif live and pick < 0.56:
            ident = rng.choice(live)
            lines.append(upd(ident, rng.randint(0, 50000000), rng.randint(0, 900)))
            snaps.append(list(live))
        elif live and pick < 0.66:
            ident = rng.choice(live)
            lines.append("REMOVE id=" + ident)
            snaps.append(list(live))
            live.remove(ident)
        elif snaps and pick < 0.72:
            steps = rng.randint(1, min(3, len(snaps)))
            lines.append("ROLLBACK steps=%d" % steps)
            live = list(snaps[-steps])
            del snaps[-steps:]
        elif pick < 0.86:
            tier = rng.choice(tiers)
            lines.append("FILTER tier=%s min_bytes=%d sort=%s order=%s limit=%d"
                         % (tier, rng.choice([0, 1000, 100000]),
                            rng.choice(["bytes", "files", "depth", "path", "id"]),
                            rng.choice(["asc", "desc"]), rng.choice([1, 3, 5, 12])))
        elif pick < 0.94:
            lines.append("REPORT")
        else:
            lines.append("INSPECT id=" + (rng.choice(live) if live else "s001"))
    lines.append("EXIT")
    return lines


# --- smoke ---------------------------------------------------------------
add("01_smoke_basic", "smoke", [
    reg("root", "/", 0, 0, "root"),
    reg("logs", "/var/log", 2048, 7, "logs", 2),
    reg("media", "/home/u/media", 900000, 120, "media", 3),
    "FILTER limit=2",
    "REPORT",
    "INSPECT id=logs",
    "EXIT",
], "register three directories then filter, report and inspect")

add("02_smoke_workflow", "smoke", [
    reg("a1", "/srv/a1", 1000, 10, "cache", 1),
    reg("a2", "/srv/a2", 3000, 30, "docs", 2, "archived"),
    "FILTER order=asc limit=5",
    upd("a1", 1500, 15),
    "REMOVE id=a2",
    "ROLLBACK steps=1",
    "REPORT",
    "EXIT",
], "full create-update-remove-rollback-report workflow")

# --- functional ----------------------------------------------------------
add("03_func_register_update", "functional", [
    reg("n1", "/data/n1", 10, 1, "logs"),
    reg("n2", "/data/n2", 20, 2, "media", 4, "archived"),
    reg("n3", "/data/n3", 30, 3, "cache", 64),
    upd("n2", 25, 5, 5, "docs", "active"),
    upd("n3", 0, 0, 0, "misc"),
    upd("n1", 99),
    "INSPECT id=n1",
    "INSPECT id=n2",
    "INSPECT id=n3",
    "EXIT",
], "register variants and successive updates on three entities")

add("04_func_remove_inspect", "functional", [
    reg("r1", "/x/r1", 400, 4, "logs", 1, "archived"),
    reg("r2", "/x/r2", 800, 8, "logs", 2),
    reg("r3", "/x/r3", 1200, 12, "media", 3, "archived"),
    "REMOVE id=r2",
    "INSPECT id=r1",
    "FILTER status=archived limit=5",
    "REMOVE id=r1",
    "INSPECT id=r3",
    "EXIT",
], "remove, inspect survivors and archived-only filtering")

add("05_func_rollback_chain", "functional", [
    reg("c1", "/c/1", 100, 1, "logs"),
    reg("c2", "/c/2", 200, 2, "logs"),
    reg("c3", "/c/3", 300, 3, "logs"),
    upd("c2", 250, 2),
    "REMOVE id=c3",
    "REPORT",
    "ROLLBACK steps=2",
    "INSPECT id=c2",
    "ROLLBACK steps=1",
    "REPORT",
    upd("c1", 50),
    "REMOVE id=c2",
    "ROLLBACK steps=2",
    "FILTER limit=5",
    "EXIT",
], "nested rollback chains restore earlier snapshots")

add("06_func_filter_predicates", "functional", [
    reg("f1", "/a/f1", 100, 1, "logs", 1),
    reg("f2", "/a/f2", 200, 2, "media", 2, "archived"),
    reg("f3", "/a/f3", 300, 3, "logs", 2),
    reg("f4", "/a/f4", 0, 0, "cache", 0),
    reg("f5", "/a/f5", 1000, 10, "media", 3),
    reg("f6", "/a/f6", 700, 7, "logs", 1, "archived"),
    "FILTER tier=logs min_bytes=150 limit=10",
    "FILTER min_bytes=100 max_bytes=300 order=asc limit=10",
    "FILTER status=archived sort=files limit=5",
    "FILTER depth=2 limit=50",
    "FILTER tier=media max_bytes=100 limit=5",
    "EXIT",
], "conjunction filters across tier, status, size and depth")

add("07_func_sort_tiebreak", "functional", [
    reg("b", "/p/b", 100, 3, "logs"),
    reg("a", "/p/a", 100, 1, "logs"),
    reg("c", "/p/c", 100, 2, "logs"),
    reg("d", "/p/d", 50, 9, "logs"),
    "FILTER sort=bytes order=asc limit=5",
    "FILTER sort=id order=desc limit=5",
    "FILTER sort=path order=asc limit=5",
    "FILTER sort=files order=desc limit=5",
    "EXIT",
], "equal byte counts must tie-break by ascending id")

add("08_func_report_stats", "functional", [
    reg("m1", "/m/1", 100, 1, "logs"),
    reg("m2", "/m/2", 200, 2, "logs"),
    reg("m3", "/m/3", 300, 3, "media"),
    reg("m4", "/m/4", 400, 4, "media"),
    reg("m5", "/m/5", 500, 5, "cache"),
    "REPORT",
    reg("m6", "/m/6", 1000, 6, "cache"),
    "REPORT",
    reg("m7", "/m/7", 600, 7, "docs"),
    "REPORT",
    "EXIT",
], "mean, median, p90 and strict outlier boundary at 2*mean")

add("09_func_leaderboard_topk", "functional", [
    reg("t1", "/t/1", 5000, 50, "media"),
    reg("t2", "/t/2", 5000, 20, "media"),
    reg("t3", "/t/3", 9000, 90, "media"),
    reg("t4", "/t/4", 9000, 10, "media"),
    reg("t5", "/t/5", 100, 1, "logs"),
    "FILTER tier=media limit=1",
    "FILTER tier=media limit=3",
    "FILTER tier=media limit=10",
    "FILTER sort=files order=asc limit=3",
    "EXIT",
], "top-K limits and deterministic tie-breaks on the leaderboard")

add("10_func_cross_state", "functional", [
    reg("x1", "/z/x1", 10000, 10, "media"),
    reg("x2", "/z/x2", 20000, 20, "media"),
    "FILTER sort=bytes order=desc limit=2",
    upd("x1", 10000, 10, 0, "media", "archived"),
    "FILTER status=archived limit=5",
    "REPORT",
    "REMOVE id=x2",
    "ROLLBACK steps=2",
    "INSPECT id=x1",
    "REPORT",
    "EXIT",
], "status transitions, removal and multi-step rollback interplay")

# --- boundary ------------------------------------------------------------
add("11_edge_empty", "boundary", [
    "",
    "# empty registry",
    "REPORT",
    "FILTER limit=5",
    "INSPECT id=none",
    "ROLLBACK",
    "ROLLBACK steps=0",
    "ROLLBACK steps=32",
    "EXIT",
], "empty registry report, filter, inspect and rollback probes")

add("12_edge_thresholds", "boundary", [
    reg("e1", "/e/1", 0, 0, "logs", 0),
    reg("e2", "/e/2", 2000000000000, 100000000, "logs", 64),
    reg("e3", "/e/3", 500, 5, "logs", 0),
    "FILTER min_bytes=500 max_bytes=500 limit=1",
    "FILTER min_bytes=501 limit=5",
    "FILTER max_bytes=499 limit=5",
    "FILTER min_bytes=600 max_bytes=500",
    "FILTER depth=0 limit=50",
    "FILTER depth=64 limit=50",
    "FILTER limit=50",
    reg("e4", "/e/4", 2000000000001, 1, "logs"),
    reg("e5", "/e/5", 1, 100000001, "logs"),
    reg("e6", "/e/6", 1, 1, "logs", 65),
    "EXIT",
], "inclusive size ranges, maximum bounds and depth edges")

add("13_edge_zero_neg_extremes", "boundary", [
    reg("z1", "/z/1", 0, 0, "cache"),
    reg("z2", "/z/2", 0, 0, "cache"),
    reg("z3", "/z/3", 7, 1, "cache"),
    "REPORT",
    "INSPECT id=z1",
    "FILTER min_bytes=0 max_bytes=0 limit=5",
    upd("z1", 0),
    reg("z4", "/z/4", -1, 1, "cache"),
    upd("z1", 5, -2),
    "INSPECT id=z4",
    "EXIT",
], "zero-byte directories, negative rejection and zero share")

add("14_edge_single_and_ties", "boundary", [
    reg("one", "/solo", 123456789, 42, "media", 5),
    "REPORT",
    "INSPECT id=one",
    reg("tie2", "/tie/2", 700, 7, "logs"),
    reg("tie1", "/tie/1", 700, 7, "logs"),
    "REPORT",
    "FILTER min_bytes=700 limit=2",
    "FILTER sort=bytes order=asc limit=2",
    "INSPECT id=tie1",
    "EXIT",
], "single-entity statistics and duplicate-byte tie ordering")

# --- control flow --------------------------------------------------------
add("15_cf_early_exits", "control_flow", [
    "# early exit stops the stream",
    reg("q1", "/q/1", 10, 1, "logs"),
    "EXIT",
    reg("q2", "/q/2", 20, 2, "logs"),
    "REPORT",
], "first EXIT halts processing and ignores trailing commands")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "# comment line",
    reg("k1", "/k/1", 10, 1, "logs"),
    "",
    "filter sort=id order=desc limit=2",
    "NOOP id=k1",
    "REGISTER id=k2 path=/k/2 bytes=20",
    "REGISTER id=k2 path=/k/2 bytes=20 files=2",
    "REPORT",
    "QUIT",
    "REMOVE id=k1",
], "blank/comment skips, mixed-case verb and QUIT termination")

# --- error handling ------------------------------------------------------
add("17_err_syntax_args", "error_handling", [
    "REGISTER id=bad path=/b bytes=10",
    "REGISTER id=bad path=relative bytes=10 files=1",
    "REGISTER id=bad path=/b bytes=ten files=1",
    "REGISTER id=bad path=/b bytes=10 files=1 files=2",
    "REGISTER id=bad path=/b bytes=10 files=1 color=red",
    "FILTER limit=0",
    "FILTER limit=51",
    "FILTER min_bytes=100 max_bytes=10",
    "INSPECT",
    "REGISTER id=ok path=/ok bytes=1 files=1",
    reg("ok2", "/ok2", 2, 2, "logs"),
    "EXIT",
], "syntax, duplicate key, missing key and range errors then recovery")

add("18_err_domain_recovery", "error_handling", [
    "INSPECT id=ghost",
    "REMOVE id=ghost",
    "UPDATE id=ghost bytes=1",
    "REGISTER id=d path=/d bytes=5 files=1",
    reg("d", "/d", 5, 1, "logs"),
    "UPDATE id=d",
    "UPDATE id=d depth=65",
    "FILTER depth=65",
    "INSPECT id=d",
    "ROLLBACK steps=5",
    "REPORT",
    "EXIT",
], "unknown ids and invariant breaches do not corrupt state")

# --- stress --------------------------------------------------------------
add("19_stress_scale", "stress", stress_stream(600, 0.0),
    "600 mixed mutations, queries and bounded rollbacks")

add("20_stress_adversarial_churn", "stress", stress_stream(500, 0.18),
    "500 churn commands interleaved with malformed probes")


def main():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p212_directory_size_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_META,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES_META), "cases")


if __name__ == "__main__":
    main()
