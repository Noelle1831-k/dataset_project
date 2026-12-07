"""Deterministic corpus generator for the Model-B sales tracker."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
ENTRIES = []
REGIONS = ("WEST", "EAST", "NORTH", "SOUTH")
REPS = ("ALICE", "BOB", "CAROL", "DAVE", "ERIN")


def add(cid, tag, description, lines):
    """Register one generated input case."""
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (cid + ".in")).write_text("\n".join(lines).strip() + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", "Register, inspect and report a small pipeline", [
    "REGISTER S1 alice west 1500", "REGISTER S2 bob east 900",
    "REPORT alice", "FILTER region=WEST", "EXIT"])
add("02_smoke_workflow", "smoke", "Close, rank and undo across commands", [
    "REGISTER W1 alice west 1200", "REGISTER W2 bob east 700",
    "REGISTER W3 alice north 800", "CLOSE W1", "GOAL alice 1800",
    "CLOSE W3", "REPORT alice", "LEADERBOARD 4", "ROLLBACK 1",
    "REPORT alice", "QUIT"])

add("03_func_register_update", "functional", "Create, reject duplicate, update and filter", [
    "REGISTER A1 alice west 100", "REGISTER A1 bob east 200",
    "UPDATE A1 450", "GOAL alice 900", "FILTER region=WEST",
    "REPORT alice", "EXIT"])
add("04_func_close_remove", "functional", "Lifecycle transitions and deletion", [
    "REGISTER B1 bob east 300", "REGISTER B2 bob east 500", "CLOSE B1",
    "REMOVE B2", "FILTER status=ANY", "REPORT bob",
    "LEADERBOARD 2", "EXIT"])
lines = ["REGISTER C1 alice west 100", "REGISTER C2 alice west 300",
         "REGISTER C3 alice east 200", "REGISTER C4 alice east 500",
         "CLOSE C1", "CLOSE C2", "CLOSE C3", "REPORT alice", "EXIT"]
add("05_func_report_metrics", "functional", "Even-sample median and floor average", lines)
lines = ["REGISTER L1 alice west 500", "REGISTER L2 bob east 500",
         "REGISTER L3 carol north 700", "REGISTER L4 dave south 200",
         "CLOSE L1", "CLOSE L2", "CLOSE L3", "CLOSE L4",
         "LEADERBOARD 2", "LEADERBOARD 10", "EXIT"]
add("06_func_leaderboard_ties", "functional", "Revenue ties broken by representative name", lines)
lines = ["REGISTER F1 alice west 0", "REGISTER F2 bob east 100",
         "REGISTER F3 carol north 199", "REGISTER F4 dave south 200",
         "REGISTER F5 erin west 201", "CLOSE F4", "FILTER min=100 max=200",
         "FILTER region=WEST min=1", "FILTER status=OPEN max=200", "EXIT"]
add("07_func_filter_range", "functional", "Inclusive ranges plus region and status predicates", lines)
lines = ["GOAL alice 10000", "REGISTER G1 alice west 9999",
         "REGISTER G2 bob east 10000", "REGISTER G3 carol north 10001",
         "CLOSE G1", "CLOSE G2", "CLOSE G3", "REPORT alice", "REPORT bob",
         "REPORT carol", "LEADERBOARD 3", "EXIT"]
add("08_func_goal_thresholds", "functional", "Below, equal and above target attainment", lines)
lines = ["REGISTER R1 alice west 10", "REGISTER R2 alice east 20",
         "REGISTER R3 bob west 30", "CLOSE R1", "CLOSE R2", "ROLLBACK 1",
         "REPORT alice", "ROLLBACK 1", "REPORT alice", "ROLLBACK 2",
         "FILTER", "EXIT"]
add("09_func_rollback_chain", "functional", "Nested one-step and two-step rollback", lines)
lines = ["REGISTER X1 alice west 400", "REGISTER X2 bob east 600",
         "CLOSE X2", "GOAL bob 500", "REPORT bob", "FILTER status=CLOSED",
         "REMOVE X2", "LEADERBOARD 2", "ROLLBACK 3", "REPORT bob",
         "LEADERBOARD 2", "FILTER status=CLOSED", "EXIT"]
add("10_func_cross_command", "functional", "State survives interleaved report and mutation flow", lines)

add("11_edge_empty", "boundary", "Blank input, empty collections and unknown report", [
    "", "FILTER", "LEADERBOARD 1", "REPORT nobody", "FILTER status=OPEN",
    "ROLLBACK 1", "EXIT"])
lines = ["GOAL low 10000", "GOAL exact 10000", "GOAL high 10000",
         "REGISTER T1 low west 9999", "REGISTER T2 exact east 10000",
         "REGISTER T3 high north 10001", "CLOSE T1", "CLOSE T2", "CLOSE T3",
         "REPORT low", "REPORT exact", "REPORT high", "FILTER min=9999 max=10000",
         "EXIT"]
add("12_edge_thresholds", "boundary", "Attainment around 9999/10000/10001 basis points", lines)
lines = ["REGISTER Z1 alice west 0", "REGISTER Z2 bob east 1000000000",
         "CLOSE Z1", "CLOSE Z2", "GOAL bob 1", "REPORT alice", "REPORT bob",
         "UPDATE Z1 0", "FILTER min=0 max=0", "FILTER min=1000000001", "EXIT"]
add("13_edge_zero_neg_extremes", "boundary", "Zero, maximum and out-of-envelope values", lines)
lines = ["REGISTER U1 alice west 250", "CLOSE U1", "GOAL alice 250",
         "REPORT alice", "LEADERBOARD 100", "FILTER status=CLOSED",
         "GOAL alice 1", "REPORT alice", "ROLLBACK 1", "REPORT alice", "EXIT"]
add("14_edge_single_and_ties", "boundary", "Single record, equal goals and boundary ranking", lines)

add("15_cf_early_exits", "control_flow", "EXIT stops immediately; tail is ignored", [
    "REGISTER E1 alice west 10", "REPORT alice", "EXIT",
    "REGISTER E2 bob east 20", "LEADERBOARD 1"])
lines = ["", "REGISTER K1 alice west 10", "", "FILTER status=OPEN",
         "REGISTER K2 bob east 20", "", "CLOSE K1", "FILTER status=CLOSED",
         "FILTER region=NORTH", "", "REPORT alice", "", "LEADERBOARD 2", "", "QUIT"]
add("16_cf_loop_continue", "control_flow", "Blank-line continues and alternating branch paths", lines)

add("17_err_syntax_args", "error_handling", "Bad arity, types and options then clean recovery", [
    "REGISTER", "REGISTER A alice west nope", "UPDATE A", "FILTER min=10 max=1",
    "FILTER color=RED", "BOGUS x", "REGISTER A alice west 50", "REPORT alice",
    "UPDATE A 75", "FILTER min=50 max=75", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Missing ids, double close and excess rollback recovered", [
    "CLOSE ghost", "REMOVE ghost", "REGISTER Q1 alice west 10",
    "CLOSE Q1", "CLOSE Q1", "ROLLBACK 9", "UPDATE Q1 20", "REPORT alice",
    "GOAL alice 0", "GOAL alice 10", "REPORT alice", "EXIT"])


def stress_scale():
    """Build a broad deterministic workload with all query families."""
    lines = []
    active = []
    for index in range(1, 61):
        ident = "P{0:04d}".format(index)
        rep = REPS[index % len(REPS)]
        region = REGIONS[index % len(REGIONS)]
        amount = RNG.randrange(0, 5001)
        lines.append("REGISTER {0} {1} {2} {3}".format(ident, rep, region, amount))
        active.append(ident)
    for index in range(560):
        kind = RNG.randrange(6)
        ident = active[RNG.randrange(len(active))]
        if kind == 0:
            lines.append("UPDATE {0} {1}".format(ident, RNG.randrange(0, 6000)))
        elif kind == 1:
            lines.append("CLOSE {0}".format(ident))
        elif kind == 2:
            lines.append("GOAL {0} {1}".format(RNG.choice(REPS), RNG.randrange(1000, 20000)))
        elif kind == 3:
            lines.append("REPORT {0}".format(RNG.choice(REPS)))
        elif kind == 4:
            lines.append("FILTER region={0} min={1}".format(
                RNG.choice(REGIONS), RNG.randrange(0, 2000)))
        else:
            lines.append("LEADERBOARD {0}".format(RNG.randrange(1, 11)))
        if index % 70 == 69:
            lines.append("ROLLBACK 2")
    lines.append("REPORT ERIN")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleave unique creates, updates, removals, closes and rollbacks."""
    lines = []
    live = []
    for index in range(1, 321):
        ident = "H{0:05d}".format(index)
        if live and index % 4 == 0:
            victim = live.pop(RNG.randrange(len(live)))
            lines.append("REMOVE {0}".format(victim))
        else:
            rep = RNG.choice(REPS)
            region = RNG.choice(REGIONS)
            amount = RNG.randrange(0, 9000)
            lines.append("REGISTER {0} {1} {2} {3}".format(ident, rep, region, amount))
            live.append(ident)
        if index % 3 == 0 and live:
            lines.append("UPDATE {0} {1}".format(RNG.choice(live), RNG.randrange(0, 9000)))
        if index % 5 == 0 and live:
            lines.append("CLOSE {0}".format(RNG.choice(live)))
        if index % 50 == 0:
            lines.append("ROLLBACK 3")
        if index % 25 == 0:
            lines.append("LEADERBOARD 5")
        if index % 37 == 0:
            lines.append("FILTER status=CLOSED min=100")
    lines.append("REPORT ALICE")
    lines.append("EXIT")
    return lines


add("19_stress_scale", "stress", "625-command register/update/query scale run", stress_scale())
add("20_stress_churn", "stress", "Interleaved create/update/remove/rollback churn", stress_churn())

MANIFEST = {"schema_version": "2.0", "task_id": "p442_business_sales_performance_tracker",
            "default_timeout_ms": 2000, "float_tol": None, "cases": ENTRIES}
(ROOT / "manifest.json").write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print("generated", len(ENTRIES), "cases")
