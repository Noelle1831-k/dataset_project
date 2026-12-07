"""Generate deterministic Model-B cases and manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
ITEMS = []


def emit(case_id, tag, commands, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(commands) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    ITEMS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(ident, cyc, nest, dup, loc):
    return "REGISTER id=%s cyclomatic=%d nesting=%d duplication=%d loc=%d" % (
        ident, cyc, nest, dup, loc)


emit("01_smoke_basic", "smoke", [
    register("alpha", 10, 4, 2000, 100),
    "INSPECT id=alpha",
    "REPORT",
    "EXIT",
], "register, inspect and report basics")

emit("02_smoke_workflow", "smoke", [
    register("parse", 7, 2, 500, 40),
    "UPDATE id=parse nesting=6",
    "LEADERBOARD top=1",
    "REMOVE id=parse",
    "ROLLBACK",
    "INSPECT id=parse",
    "QUIT",
], "small stateful workflow")

emit("03_func_register_inspect", "functional", [
    register("branchy", 18, 4, 1500, 180),
    register("nested", 12, 7, 800, 120),
    register("duplicate", 8, 2, 3000, 90),
    register("long", 9, 3, 600, 320),
    "INSPECT id=branchy", "INSPECT id=nested",
    "INSPECT id=duplicate", "INSPECT id=long",
    "EXIT",
], "all suggestion branches and inspection")

emit("04_func_update_rollback", "functional", [
    register("worker", 6, 2, 400, 60),
    "UPDATE id=worker cyclomatic=20 nesting=8 duplication=4000 loc=300",
    "INSPECT id=worker",
    "ROLLBACK",
    "INSPECT id=worker",
    "UPDATE id=worker loc=200",
    "ROLLBACK steps=2",
    "REPORT",
], "batch update, one rollback and two-step replay")

emit("05_func_remove_restore", "functional", [
    register("a", 4, 1, 100, 20),
    register("b", 15, 5, 2500, 210),
    "REMOVE id=a",
    "INSPECT id=a",
    "ROLLBACK",
    "INSPECT id=a",
    "REMOVE id=b",
    "ROLLBACK steps=2",
    "LEADERBOARD top=2",
], "removal, not-found and restoration")

emit("06_func_leaderboard_ties", "functional", [
    register("zeta", 10, 2, 500, 50),
    register("alpha", 10, 2, 500, 50),
    register("mid", 16, 3, 1000, 80),
    register("omega", 2, 0, 0, 5),
    "LEADERBOARD top=4",
    "LEADERBOARD top=2 min=1400",
    "LEADERBOARD top=3 risk=MEDIUM",
], "score ties resolve by identifier ascending")

emit("07_func_filters", "functional", [
    register("small", 3, 1, 0, 10),
    register("medium", 12, 3, 900, 80),
    register("large", 25, 5, 1800, 220),
    register("huge", 40, 9, 6000, 500),
    "LEADERBOARD risk=LOW top=10",
    "LEADERBOARD risk=HIGH min=2500 max=3999",
    "LEADERBOARD min=5000 max=100000 top=1",
    "LEADERBOARD risk=CRITICAL",
], "exact risk and inclusive score filters")

emit("08_func_report_stats", "functional", [
    register("m1", 5, 1, 300, 30),
    register("m2", 9, 3, 900, 95),
    register("m3", 14, 4, 1400, 140),
    register("m4", 22, 6, 2200, 260),
    register("m5", 35, 9, 5500, 700),
    "REPORT", "LEADERBOARD top=5", "REPORT",
], "mean, median, percentile and risk counts")

emit("09_func_rollback_chain", "functional", [
    register("chain", 5, 1, 250, 25),
    "UPDATE id=chain nesting=4",
    "UPDATE id=chain duplication=1250",
    "UPDATE id=chain loc=150",
    "REPORT",
    "ROLLBACK steps=3",
    "INSPECT id=chain",
    "ROLLBACK",
    "INSPECT id=chain",
], "reverse replay across three updates")

emit("10_func_multi_command_state", "functional", [
    register("one", 11, 2, 600, 70),
    register("two", 20, 4, 1500, 160),
    "UPDATE id=two nesting=7",
    "REMOVE id=one",
    register("three", 30, 5, 5000, 400),
    "LEADERBOARD top=3",
    "ROLLBACK steps=1",
    "LEADERBOARD top=3",
    "REPORT",
], "cross-command state with remove and rollback")

emit("11_edge_empty", "boundary", [
    "", "   ", "REPORT", "LEADERBOARD top=3", "ROLLBACK",
    "INSPECT id=ghost", "EXIT",
], "empty registry paths and blank-line skipping")

emit("12_edge_thresholds", "boundary", [
    register("t1199", 9, 1, 725, 1),
    register("t1200", 10, 0, 0, 1),
    register("t2499", 20, 1, 225, 1),
    register("t2500", 20, 1, 250, 1),
    register("t3999", 30, 4, 975, 1),
    register("t4000", 30, 4, 1000, 1),
    "INSPECT id=t1199", "INSPECT id=t1200",
    "INSPECT id=t2499", "INSPECT id=t2500",
    "INSPECT id=t3999", "INSPECT id=t4000",
    "REPORT",
], "exact score threshold sweeps")

emit("13_edge_zero_neg_extremes", "boundary", [
    register("zero", 0, 0, 0, 0),
    "REGISTER id=neg cyclomatic=-1 nesting=0 duplication=0 loc=1",
    "REGISTER id=huge cyclomatic=1001 nesting=0 duplication=0 loc=1",
    register("max", 1000, 50, 10000, 100000),
    "INSPECT id=max",
    "UPDATE id=max nesting=51",
    "UPDATE id=max duplication=10000 loc=100000",
    "REPORT",
], "zero, negatives, maxima and out-of-range recovery")

emit("14_edge_single_and_ties", "boundary", [
    register("single", 15, 5, 2000, 200),
    "INSPECT id=single",
    "LEADERBOARD top=100",
    "REPORT",
    register("aa", 12, 2, 1000, 100),
    register("ab", 12, 2, 1000, 100),
    register("ac", 12, 2, 1000, 100),
    "LEADERBOARD top=3",
], "single sample and a three-way tie")

emit("15_cf_early_exits", "control_flow", [
    register("early", 3, 1, 0, 10),
    "INSPECT id=early",
    "EXIT",
    "REPORT",
    "REMOVE id=early",
], "EXIT stops the input loop immediately")

emit("16_cf_loop_continue_break", "control_flow", [
    register("keep", 6, 2, 400, 50),
    "UPDATE id=missing nesting=3",
    register("keep", 1, 1, 1, 1),
    "BADCOMMAND x=2",
    "INSPECT id=keep",
    "LEADERBOARD top=4",
    "ROLLBACK",
    "REPORT",
    "QUIT",
], "errors continue processing before clean termination")

emit("17_err_syntax_args", "error_handling", [
    "BOGUS x=1",
    "REGISTER id=a cyclomatic=10 nesting=2 duplication=0 loc",
    "REGISTER id=a id=b",
    "REGISTER id=ok cyclomatic=10",
    "REGISTER id=ok cyclomatic=10 nesting=2 duplication=0 loc=1 extra=9",
    "EXIT now=1",
    register("recover", 5, 1, 100, 20),
    "INSPECT id=recover",
], "syntax, duplicate-key, missing and extra arguments")

emit("18_err_domain_recovery", "error_handling", [
    register("good", 7, 2, 300, 50),
    "UPDATE id=missing nesting=3",
    "REMOVE id=missing",
    register("good", 7, 2, 300, 50),
    "UPDATE id=good cyclomatic=-4",
    "UPDATE id=good cyclomatic=1001",
    "LEADERBOARD risk=UNKNOWN",
    "ROLLBACK steps=2",
    "INSPECT id=good",
    "UPDATE id=good nesting=3",
    "LEADERBOARD top=1",
], "domain failures followed by valid recovery")

scale = []
for seq in range(250):
    ident = "unit%03d" % seq
    scale.append(register(ident, RNG.randint(1, 1000), RNG.randint(0, 50),
                          RNG.randint(0, 10000), RNG.randint(1, 100000)))
for _ in range(180):
    key = RNG.choice(("cyclomatic", "nesting", "duplication", "loc"))
    ranges = {
        "cyclomatic": (1, 1000), "nesting": (0, 50),
        "duplication": (0, 10000), "loc": (1, 100000),
    }
    low, high = ranges[key]
    scale.append("UPDATE id=unit%03d %s=%d" % (
        RNG.randrange(250), key, RNG.randint(low, high)))
for _ in range(80):
    scale.append("LEADERBOARD top=%d risk=%s" % (
        RNG.randint(1, 20),
        RNG.choice(("LOW", "MEDIUM", "HIGH", "CRITICAL"))))
for _ in range(60):
    scale.append("REPORT")
for _ in range(30):
    scale.append("INSPECT id=unit%03d" % RNG.randrange(250))
scale.append("EXIT")
emit("19_stress_scale", "stress", scale,
     "601 deterministic commands over 250 code units")

churn = []
for cycle in range(60):
    ident = "churn%02d" % cycle
    churn.append(register(ident, 4 + cycle, cycle % 8, 200 + cycle * 17, 30 + cycle))
    churn.append("UPDATE id=%s nesting=%d" % (ident, (cycle + 2) % 9))
    churn.append("UPDATE id=%s duplication=%d" % (ident, 1000 + cycle * 50))
    churn.append("LEADERBOARD top=4")
    churn.append("REMOVE id=" + ident)
    churn.append("ROLLBACK")
    churn.append("INSPECT id=" + ident)
    churn.append("ROLLBACK")
    churn.append("REPORT")
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress", churn,
     "540-cycle create, mutate, remove, replay and query churn")

manifest = {
    "schema_version": "2.0",
    "task_id": "p116_code_complexity_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ITEMS,
}
(BASE / "manifest.json").write_text(
    json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8")
print("generated_cases=%d" % len(ITEMS))
