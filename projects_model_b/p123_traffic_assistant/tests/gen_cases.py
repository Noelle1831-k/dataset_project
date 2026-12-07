"""Deterministic generator for the Traffic Assistant case corpus.

Writes tests/cases/*.in plus tests/manifest.json using a fixed seed so that the
corpus is byte-identical on every run and every language.
"""
import json
import pathlib
import random

SEED = 7777
R = random.Random(SEED)
BASE = pathlib.Path(__file__).resolve().parent
TASK_ID = "p123_traffic_assistant"
CASES = []


def reg(sid, a, b, cls, length, quality=None):
    """Render one REGISTER line with optional quality."""
    text = "REGISTER id=%s a=%s b=%s class=%s length=%d" % (sid, a, b, cls, length)
    if quality is not None:
        text += " quality=%d" % quality
    return text


def add(cid, tag, lines, desc):
    CASES.append({"id": cid, "tag": tag, "lines": lines, "description": desc})


def build_functional():
    add("03_func_register", "functional", [
        reg("H1", "A", "B", "HWY", 1200, 95),
        reg("A1", "B", "C", "ART", 640, 70),
        reg("L1", "C", "D", "LOC", 180),
        reg("H1", "X", "Y", "HWY", 10, 50),
        "INSPECT id=H1",
        "INSPECT id=A1",
        "INSPECT id=L1",
        "REGISTER id=Z9 a=A b=B class=HWY length=0 quality=10",
        "REGISTER id=Z8 a=A b=A class=HWY length=10",
        "REGISTER id=Z7 a=A b=B class=BOAT length=10",
        "EXIT",
    ], "REGISTER across all classes, default quality, duplicate and invariant rejects")

    add("04_func_update", "functional", [
        reg("U1", "A", "B", "ART", 900, 40),
        "UPDATE id=U1 flow=250",
        "UPDATE id=U1 accidents=3",
        "UPDATE id=U1 quality=88",
        "UPDATE id=U1",
        "UPDATE id=U1 flow=1001",
        "UPDATE id=NOPE flow=10",
        "INSPECT id=U1",
        "UPDATE id=U1 flow=0 accidents=0 quality=100",
        "REPORT",
        "EXIT",
    ], "Single-key updates, rejected empty update, unknown id, full reset")

    add("05_func_remove", "functional", [
        reg("R1", "A", "B", "HWY", 300, 60),
        reg("R2", "B", "C", "ART", 300, 70),
        reg("R3", "C", "D", "LOC", 300, 80),
        "REMOVE id=R2",
        "REMOVE id=R2",
        "REPORT",
        "REGISTER id=R2 a=B b=C class=ART length=300 quality=70",
        "FILTER sort=ID",
        "EXIT",
    ], "Idempotent remove rejection and re-registration after delete")

    add("06_func_route", "functional", [
        reg("P1", "A", "B", "HWY", 400, 90),
        reg("P2", "B", "C", "HWY", 400, 90),
        reg("P3", "A", "D", "ART", 900, 70),
        reg("P4", "D", "C", "ART", 900, 70),
        reg("P5", "B", "D", "LOC", 2000, 40),
        "ROUTE from=A to=C",
        "ROUTE from=A to=C pref=SAFEST",
        "ROUTE from=A to=C pref=BALANCED",
        "UPDATE id=P2 accidents=4 flow=900",
        "ROUTE from=A to=C pref=SAFEST",
        "ROUTE from=A to=C pref=BALANCED",
        "ROUTE from=D to=A",
        "ROUTE from=C to=A pref=SAFEST",
        "EXIT",
    ], "Parallel corridors under every preference profile plus accident weight")

    add("07_func_filter_sort", "functional", [
        reg("F1", "A", "B", "HWY", 800, 100),
        reg("F2", "B", "C", "ART", 400, 40),
        reg("F3", "C", "D", "LOC", 1200, 90),
        reg("F4", "D", "E", "HWY", 400, 40),
        "UPDATE id=F1 flow=120",
        "UPDATE id=F2 flow=120",
        "UPDATE id=F3 flow=120",
        "UPDATE id=F4 flow=650",
        "FILTER sort=QUALITY order=DESC",
        "FILTER sort=FLOW order=ASC limit=2",
        "FILTER sort=LENGTH order=DESC limit=3",
        "FILTER sort=TIME order=ASC",
        "FILTER class=HWY min_quality=50",
        "FILTER max_flow=120 min_quality=40",
        "FILTER limit=0",
        "EXIT",
    ], "All sort fields, both directions, limit slicing and predicate conjunctions")

    add("08_func_report", "functional", [
        reg("M1", "A", "B", "HWY", 1000, 10),
        reg("M2", "B", "C", "HWY", 2000, 20),
        reg("M3", "C", "D", "ART", 3000, 30),
        reg("M4", "D", "E", "ART", 4000, 40),
        reg("M5", "E", "F", "LOC", 5000, 50),
        "UPDATE id=M1 flow=800 accidents=2",
        "UPDATE id=M2 flow=700 accidents=1",
        "UPDATE id=M3 flow=699",
        "REPORT",
        "REMOVE id=M5",
        "REPORT",
        "EXIT",
    ], "Median, p90, congestion boundary and spread across shrinking populations")

    add("09_func_rollback_chain", "functional", [
        reg("J1", "A", "B", "HWY", 500, 50),
        reg("J2", "B", "C", "ART", 500, 60),
        "UPDATE id=J1 flow=700",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "ROLLBACK steps=1",
        "ROUTE from=A to=C",
        "EXIT",
    ], "Layered snapshot replay contradicting then restoring network state")

    add("10_func_cross_state", "functional", [
        reg("X1", "A", "B", "HWY", 700, 80),
        "UPDATE id=X1 accidents=2",
        "ROUTE from=A to=B pref=BALANCED",
        "REMOVE id=X1",
        "ROUTE from=A to=B pref=BALANCED",
        "REGISTER id=X1 a=A b=B class=LOC length=700 quality=80",
        "ROUTE from=A to=B pref=FASTEST",
        "ROLLBACK steps=3",
        "INSPECT id=X1",
        "REPORT",
        "EXIT",
    ], "Cross-command state transitions with removal, recreation and deep rollback")


def build_edges():
    add("11_edge_empty", "boundary", [
        "REPORT",
        "FILTER",
        "ROUTE from=A to=B",
        "INSPECT id=GHOST",
        "ROLLBACK steps=1",
        "REMOVE id=GHOST",
        "",
        "EXIT",
    ], "Every query command against a completely empty registry")

    add("12_edge_thresholds", "boundary", [
        reg("T1", "A", "B", "HWY", 1000, 0),
        reg("T2", "B", "C", "ART", 1000, 50),
        reg("T3", "C", "D", "LOC", 1000, 100),
        "UPDATE id=T1 flow=699",
        "UPDATE id=T2 flow=700",
        "UPDATE id=T3 flow=701",
        "REPORT",
        "FILTER max_flow=700",
        "FILTER min_quality=100",
        "FILTER min_quality=0 max_flow=701 limit=0",
        "ROLLBACK steps=0",
        "ROLLBACK steps=50",
        "ROLLBACK steps=6",
        "REPORT",
        "EXIT",
    ], "Exact 699/700/701 congestion boundaries, quality limits and rollback depth limits")

    add("13_edge_zero_neg_extremes", "boundary", [
        reg("E1", "A", "B", "LOC", 1, 0),
        "UPDATE id=E1 flow=-1",
        "UPDATE id=E1 accidents=-5",
        "UPDATE id=E1 quality=101",
        "REGISTER id=E2 a=A b=B class=HWY length=-40",
        "REGISTER id=E3 a=A b=B class=HWY length=999999999999",
        "REGISTER id=E4 a=A b=B class=HWY length=100000 quality=100",
        "UPDATE id=E4 flow=1000 accidents=100",
        "INSPECT id=E4",
        "ROUTE from=A to=B",
        "REPORT",
        "EXIT",
    ], "Zero, negative and maximum magnitudes with rejection followed by recovery")

    add("14_edge_single_and_ties", "boundary", [
        reg("S1", "A", "B", "HWY", 100, 90),
        "REPORT",
        "FILTER sort=QUALITY order=DESC",
        "REGISTER id=S2 a=B b=C class=HWY length=100 quality=90",
        reg("S3", "C", "D", "HWY", 100, 90),
        "FILTER sort=QUALITY order=ASC",
        "FILTER sort=FLOW order=DESC",
        "FILTER sort=ID order=DESC",
        "ROUTE from=A to=D pref=FASTEST",
        "EXIT",
    ], "Single-segment report then fully tied sort keys resolved by identifier")


def build_control():
    add("15_cf_early_exits", "control_flow", [
        reg("Q1", "A", "B", "HWY", 200, 90),
        "EXIT junk=1",
        "INSPECT id=Q1",
        "QUIT",
        "REPORT",
        "REMOVE id=Q1",
        "EXIT",
    ], "EXIT with stray arguments is rejected, QUIT terminates and later lines are ignored")

    add("16_cf_loop_continue_break", "control_flow", [
        "   ",
        "\t",
        "FILTER",
        "BOGUS",
        "REGISTER id=W1 a=A b=B class=HWY length=10",
        "INSPECT id=W1",
        reg("W2", "B", "C", "ART", 10),
        "INSPECT id=W2",
        "FILTER sort=ID order=DESC limit=1",
        "UPDATE id=W2 flow=800",
        "REPORT",
        "FILTER class=LOC",
        "REMOVE id=W1",
        "FILTER",
        "exit",
    ], "Whitespace skipping, guard clauses, alternating branches and lower-case exit")


def build_errors():
    add("17_err_syntax_args", "error_handling", [
        "REGISTER id=A1 a=X b=Y class=HWY length=100",
        "REGISTER id=A2 a=X b=Y",
        "REGISTER id=A3 a=X b=Y class=HWY length=100 length=200",
        "REGISTER id=A4 a=X b=Y class=HWY length=abc",
        "UPDATE id=A1 flow=0x10",
        "UPDATE id=A1 flow=10 flow=20",
        "UPDATE id=A1 sprocket=3",
        "INSPECT id=A1 extra=1",
        "FILTER sort=WEIGHT",
        "FILTER order=UP",
        "FILTER limit=101",
        "route from=X to=Y pref=SCENIC",
        "REPORT verbose=1",
        "INSPECT id=A1",
        "EXIT",
    ], "Malformed tokens, duplicate keys, bad types and bad enums with trailing recovery")

    add("18_err_domain_recovery", "error_handling", [
        "INSPECT id=NONE",
        reg("G1", "A", "B", "HWY", 400, 60),
        "REGISTER id=G1 a=C b=D class=ART length=400",
        "UPDATE id=G1 flow=700",
        "REMOVE id=NONE",
        "ROLLBACK steps=9",
        "ROUTE from=A to=Z",
        "ROUTE from=A to=B",
        "UPDATE id=G1 flow=1000 accidents=100 quality=0",
        "INSPECT id=G1",
        "ROLLBACK steps=2",
        "INSPECT id=G1",
        "REPORT",
        "EXIT",
    ], "Domain-level failures each followed by a valid recovery command")

    scale = []
    nodes = ["N%d" % i for i in range(10)]
    live = []
    for i in range(40):
        sid = "S%03d" % i
        a = R.choice(nodes)
        b = R.choice(nodes)
        if a == b:
            b = nodes[(nodes.index(a) + 1) % len(nodes)]
        scale.append(reg(sid, a, b, R.choice(["HWY", "ART", "LOC"]),
                         R.randint(50, 5000), R.randint(20, 100)))
        live.append(sid)
    for _ in range(560):
        pick = R.randint(0, 5)
        if pick == 0:
            scale.append("UPDATE id=%s flow=%d accidents=%d"
                         % (R.choice(live), R.randint(0, 1000), R.randint(0, 5)))
        elif pick == 1:
            scale.append("FILTER sort=%s order=%s limit=%d"
                         % (R.choice(["ID", "QUALITY", "FLOW", "LENGTH", "TIME"]),
                            R.choice(["ASC", "DESC"]), R.randint(0, 10)))
        elif pick == 2:
            scale.append("ROUTE from=%s to=%s pref=%s"
                         % (R.choice(nodes), R.choice(nodes),
                            R.choice(["FASTEST", "SAFEST", "BALANCED"])))
        elif pick == 3:
            scale.append("REPORT")
        elif pick == 4:
            scale.append("ROLLBACK steps=%d" % R.randint(1, 2))
        else:
            scale.append("INSPECT id=%s" % R.choice(live))
    scale.append("EXIT")
    add("19_stress_scale", "stress", scale,
        "40 registered segments followed by 560 interleaved update/filter/route/report/rollback commands")

    churn = []
    pool = []
    for cycle in range(40):
        sid = "C%03d" % cycle
        churn.append(reg(sid, "X%d" % (cycle % 7), "X%d" % ((cycle * 3 + 1) % 7),
                         R.choice(["HWY", "ART", "LOC"]), R.randint(100, 2000),
                         R.randint(0, 100)))
        pool.append(sid)
        if cycle % 3 == 1:
            churn.append("UPDATE id=%s flow=%d accidents=%d quality=%d"
                         % (pool[-1], R.randint(600, 1000), R.randint(0, 8), R.randint(0, 100)))
        if cycle % 5 == 2 and pool:
            churn.append("REMOVE id=%s" % pool.pop(R.randint(0, len(pool) - 1)))
        if cycle % 4 == 3:
            churn.append("ROLLBACK steps=%d" % R.randint(1, 3))
        churn.append("ROUTE from=X%d to=X%d pref=%s"
                     % (R.randint(0, 6), R.randint(0, 6),
                        R.choice(["FASTEST", "SAFEST", "BALANCED"])))
        if cycle % 2 == 0:
            churn.append("FILTER sort=%s order=%s limit=%d"
                         % (R.choice(["ID", "QUALITY", "FLOW"]),
                            R.choice(["ASC", "DESC"]), R.randint(1, 5)))
        if cycle % 7 == 6:
            churn.append("REPORT")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", churn,
        "Interleaved create/update/remove/rollback/query cycles over a shifting registry")


def build_smoke():
    add("01_smoke_basic", "smoke", [
        reg("S1", "ALPHA", "BRAVO", "HWY", 1000, 90),
        "INSPECT id=S1",
        "REPORT",
        "EXIT",
    ], "One segment, one inspection and one report")
    add("02_smoke_workflow", "smoke", [
        reg("S1", "ALPHA", "BRAVO", "HWY", 1000, 90),
        reg("S2", "BRAVO", "CHARLIE", "ART", 600, 70),
        "UPDATE id=S1 flow=400 accidents=1",
        "ROUTE from=ALPHA to=CHARLIE pref=BALANCED",
        "FILTER sort=QUALITY order=DESC limit=5",
        "ROLLBACK steps=1",
        "REPORT",
        "EXIT",
    ], "End-to-end register, update, route, filter, rollback, report flow")


build_smoke()
build_functional()
build_edges()
build_control()
build_errors()


def main():
    (BASE / "cases").mkdir(parents=True, exist_ok=True)
    entries = []
    for case in CASES:
        name = case["id"]
        (BASE / "cases" / (name + ".in")).write_text("\n".join(case["lines"]) + "\n")
        entries.append({
            "id": name,
            "tag": case["tag"],
            "in_file": "cases/%s.in" % name,
            "out_file": "cases/%s.out" % name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print("cases=%d seed=%d" % (len(entries), SEED))


if __name__ == "__main__":
    main()
