"""Generate deterministic SecurifyPro protocol cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
KINDS = ("HOST", "SERVER", "NETWORK", "IDENTITY", "DATA")
STATUSES = ("SAFE", "WATCH", "ALERT")
CASES = []


def add(case_id, tag, body, description, timeout_ms=2000):
    text = body.strip("\n") + "\n"
    path = "cases/{}.in".format(case_id)
    (CASES_DIR / "{}.in".format(case_id)).write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": path,
        "out_file": "cases/{}.out".format(case_id),
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


def stress_scale():
    lines = []
    for index in range(160):
        asset_id = "S{:03d}".format(index)
        lines.append("REGISTER id={} kind={} criticality={} exposure={} threat={}".format(
            asset_id, KINDS[index % len(KINDS)], 1 + index % 5,
            (index * 61) % 10001, (index * 17) % 101))
    ids = ["S{:03d}".format(index) for index in range(160)]
    for step in range(420):
        choice = RNG.randrange(100)
        target = ids[RNG.randrange(len(ids))]
        if choice < 52:
            fields = ["exposure={}".format(RNG.randrange(10001))]
            if RNG.randrange(2) == 0:
                fields.append("threat={}".format(RNG.randrange(101)))
            if RNG.randrange(3) == 0:
                fields.append("criticality={}".format(1 + RNG.randrange(5)))
            lines.append("UPDATE id={} {}".format(target, " ".join(fields)))
        elif choice < 64:
            kind = KINDS[RNG.randrange(len(KINDS))]
            minimum = RNG.randrange(0, 7001)
            maximum = minimum + RNG.randrange(0, 3001)
            lines.append("FILTER kind={} min_risk={} max_risk={}".format(kind, minimum, maximum))
        elif choice < 76:
            lines.append("LEADERBOARD k={}".format(1 + RNG.randrange(10)))
        elif choice < 86:
            lines.append("REPORT")
        elif choice < 95:
            lines.append("REPORT id={}".format(target))
        else:
            lines.append("ROLLBACK n={}".format(1 + RNG.randrange(3)))
    lines.append("EXIT")
    return "\n".join(lines)


def stress_churn():
    lines = []
    ids = []
    for index in range(80):
        asset_id = "C{:03d}".format(index)
        ids.append(asset_id)
        lines.append("REGISTER id={} kind={} criticality={} exposure={} threat={}".format(
            asset_id, KINDS[index % len(KINDS)], 1 + index % 5,
            (index * 137) % 10001, (index * 29) % 101))
    next_id = 80
    for step in range(480):
        choice = RNG.randrange(100)
        if choice < 24:
            asset_id = "C{:03d}".format(next_id)
            next_id += 1
            ids.append(asset_id)
            lines.append("REGISTER id={} kind={} criticality={} exposure={} threat={}".format(
                asset_id, KINDS[next_id % len(KINDS)], 1 + next_id % 5,
                (next_id * 97) % 10001, (next_id * 13) % 101))
        elif choice < 48:
            target = ids[RNG.randrange(len(ids))]
            lines.append("UPDATE id={} exposure={} threat={}".format(
                target, RNG.randrange(10001), RNG.randrange(101)))
        elif choice < 62:
            if len(ids) <= 15:
                lines.append("REPORT")
            else:
                pos = RNG.randrange(len(ids))
                target = ids.pop(pos)
                lines.append("REMOVE id={}".format(target))
        elif choice < 72:
            lines.append("ROLLBACK n={}".format(1 + RNG.randrange(2)))
        elif choice < 82:
            lines.append("FILTER status={} min_risk={}".format(
                STATUSES[RNG.randrange(3)], RNG.randrange(7001)))
        elif choice < 92:
            lines.append("LEADERBOARD k={}".format(1 + RNG.randrange(10)))
        else:
            lines.append("REPORT id={}".format(ids[RNG.randrange(len(ids))]))
    lines.append("QUIT")
    return "\n".join(lines)


def build_cases():
    add("01_smoke_basic", "smoke", """
REGISTER id=H001 kind=HOST criticality=3 exposure=2400 threat=10
REGISTER id=S001 kind=SERVER criticality=5 exposure=5000 threat=100
REGISTER id=N-01 kind=NETWORK criticality=2 exposure=1800 threat=25
FILTER
LEADERBOARD k=3
REPORT
REPORT id=S001
EXIT
""", "Register three assets, list them, rank them, and summarize posture.")

    add("02_smoke_workflow", "smoke", """
REGISTER id=W_01 kind=SERVER criticality=2 exposure=1000 threat=0
UPDATE id=W_01 threat=90 exposure=6000
REMOVE id=W_01
REPORT
ROLLBACK n=2
REPORT id=W_01
ROLLBACK
QUIT
""", "Run create-update-remove then reverse two mutations and one more.")

    add("03_func_crud", "functional", """
REGISTER id=F001 kind=DATA criticality=1 exposure=0 threat=0
REGISTER id=F002 kind=IDENTITY criticality=3 exposure=2500 threat=40
UPDATE id=F001 criticality=5 exposure=10000 threat=100
UPDATE id=F002 kind=HOST threat=85
REMOVE id=F002
REPORT id=F001
FILTER kind=DATA
REPORT
""", "Exercise register, targeted update, remove, detail report, and aggregate report.")

    add("04_func_filter_sort", "functional", """
REGISTER id=Z009 kind=NETWORK criticality=4 exposure=6900 threat=70
REGISTER id=A001 kind=HOST criticality=2 exposure=500 threat=10
REGISTER id=M005 kind=NETWORK criticality=3 exposure=1200 threat=0
REGISTER id=B002 kind=SERVER criticality=5 exposure=9000 threat=20
FILTER kind=NETWORK
FILTER status=WATCH
FILTER min_risk=4000 max_risk=8000
FILTER kind=DATA
""", "Check predicates, exclusive upper ranges, empty results, and ID ordering.")

    add("05_func_leaderboard_ties", "functional", """
REGISTER id=T002 kind=HOST criticality=4 exposure=400 threat=0
REGISTER id=T001 kind=HOST criticality=2 exposure=4400 threat=0
REGISTER id=T003 kind=SERVER criticality=5 exposure=2000 threat=100
REGISTER id=T004 kind=DATA criticality=1 exposure=0 threat=0
LEADERBOARD
LEADERBOARD k=1
LEADERBOARD k=10
""", "Verify risk ties break by ascending ID and top-K truncation.")

    add("06_func_rollback_chain", "functional", """
REGISTER id=R001 kind=HOST criticality=1 exposure=100 threat=0
UPDATE id=R001 exposure=800 threat=30
UPDATE id=R001 criticality=4
REGISTER id=R002 kind=DATA criticality=2 exposure=300 threat=0
REMOVE id=R002
ROLLBACK n=3
REPORT id=R001
LEADERBOARD k=2
ROLLBACK n=99
REPORT
""", "Replay a deep mixed mutation chain and an over-wide rollback request.")

    add("07_func_metrics", "functional", """
REGISTER id=K1 kind=HOST criticality=1 exposure=0 threat=0
REGISTER id=K2 kind=HOST criticality=2 exposure=0 threat=0
REGISTER id=K3 kind=HOST criticality=3 exposure=0 threat=0
REGISTER id=K4 kind=HOST criticality=4 exposure=0 threat=0
REGISTER id=K5 kind=HOST criticality=5 exposure=0 threat=0
REGISTER id=K6 kind=SERVER criticality=5 exposure=10000 threat=100
REPORT
FILTER min_risk=7000
""", "Validate floor mean, upper median, nearest-rank p90, and alert totals.")

    add("08_func_cross_state", "functional", """
REGISTER id=X1 kind=HOST criticality=2 exposure=1000 threat=20
REGISTER id=X2 kind=NETWORK criticality=4 exposure=3000 threat=50
UPDATE id=X1 kind=SERVER exposure=9000 threat=95
FILTER kind=SERVER
FILTER status=ALERT
UPDATE id=X2 criticality=1 exposure=200
REMOVE id=X1
FILTER
REPORT
ROLLBACK n=2
REPORT id=X1
""", "Cross command state, status transitions, removal visibility, and rollback.")

    add("09_func_status_matrix", "functional", """
REGISTER id=P1 kind=HOST criticality=1 exposure=500 threat=0
REGISTER id=P2 kind=HOST criticality=1 exposure=5000 threat=50
REGISTER id=P3 kind=HOST criticality=1 exposure=9000 threat=100
REGISTER id=P4 kind=SERVER criticality=4 exposure=200 threat=0
REGISTER id=P5 kind=DATA criticality=5 exposure=5000 threat=30
FILTER status=SAFE
FILTER status=WATCH
FILTER status=ALERT
LEADERBOARD k=5
""", "Sweep all computed statuses and the ranked view after transitions.")

    add("10_func_comprehensive", "functional", """
REGISTER id=A01 kind=IDENTITY criticality=3 exposure=5000 threat=0
REGISTER id=A02 kind=IDENTITY criticality=4 exposure=1200 threat=45
UPDATE id=A02 kind=DATA exposure=8800
FILTER kind=IDENTITY
FILTER min_risk=0 max_risk=5000
LEADERBOARD k=2
REPORT id=A02
ROLLBACK n=1
FILTER kind=IDENTITY
REPORT
""", "Combine filtering, update semantics, ranking, detail report, and rollback.")

    add("11_edge_empty", "boundary", """

REPORT
FILTER
FILTER status=ALERT min_risk=7000 max_risk=10000
LEADERBOARD
ROLLBACK n=5
QUIT
""", "Empty repository queries and rollback errors with ignored blank lines.")

    add("12_edge_thresholds", "boundary", """
REGISTER id=E3999 kind=HOST criticality=4 exposure=798 threat=0
REGISTER id=E4000 kind=HOST criticality=4 exposure=800 threat=0
REGISTER id=E6999 kind=HOST criticality=4 exposure=3948 threat=95
REGISTER id=E7000 kind=SERVER criticality=5 exposure=2000 threat=100
REGISTER id=ECAP kind=DATA criticality=5 exposure=10000 threat=100
FILTER status=SAFE
FILTER status=WATCH
FILTER status=ALERT
FILTER min_risk=4000 max_risk=4001
FILTER min_risk=7000 max_risk=10001
""", "Exact 3999/4000/6999/7000 threshold boundaries plus score capping.")

    add("13_edge_zero_neg", "boundary", """
REGISTER id=ZMIN kind=DATA criticality=1 exposure=0 threat=0
REGISTER id=ZMAX kind=SERVER criticality=5 exposure=10000 threat=100
REGISTER id=ZNEG kind=HOST criticality=1 exposure=-1 threat=0
REGISTER id=ZCRIT0 kind=HOST criticality=0 exposure=100 threat=0
REGISTER id=ZCRIT6 kind=HOST criticality=6 exposure=100 threat=0
UPDATE id=ZMIN threat=-4
UPDATE id=ZMIN threat=101
FILTER max_risk=0
FILTER min_risk=10001 max_risk=10002
REPORT id=ZMAX
""", "Zero, negative, out-of-range, and saturated extreme values.")

    add("14_edge_single_ties", "boundary", """
REGISTER id=ONE kind=NETWORK criticality=3 exposure=0 threat=0
LEADERBOARD k=1
REPORT id=ONE
REGISTER id=ONE2 kind=NETWORK criticality=3 exposure=0 threat=0
REGISTER id=ONE1 kind=NETWORK criticality=3 exposure=0 threat=0
LEADERBOARD k=8
ROLLBACK n=3
REPORT
""", "Single asset, equal-risk ties, ID tie-breaking, and bounded top-K.")

    add("15_cf_early_exits", "control_flow", """
REGISTER id=X01 kind=HOST criticality=2 exposure=100 threat=5
REPORT id=X01
EXIT
REGISTER id=X02 kind=SERVER criticality=5 exposure=10000 threat=100
REMOVE id=X01
REPORT
""", "EXIT short-circuits the loop so following commands are never processed.")

    add("16_cf_loop_continue", "control_flow", """
REGISTER id=L1 kind=HOST criticality=1 exposure=50 threat=0
UPDATE id=L1 exposure=250
UPDATE id=L1 threat=60
UPDATE id=L1 criticality=4
ROLLBACK n=3
FILTER min_risk=1000
UPDATE id=L1 exposure=-2
UPDATE id=L1 exposure=8800 threat=80
FILTER status=WATCH
ROLLBACK n=99
FILTER
REPORT
""", "Continue after errors, replay a rollback loop, and re-enter valid recovery.")

    add("17_err_syntax_args", "error_handling", """
BOGUS id=A
REGISTER
REGISTER id
REGISTER id=BAD! kind=HOST criticality=1 exposure=0
REGISTER id=B1 kind=HOST criticality=one exposure=100
REGISTER id=B2 kind=HOST criticality=1 criticality=2 exposure=100
REGISTER id=B3 kind=router criticality=2 exposure=100
REGISTER id=B4 kind=HOST criticality=9 exposure=100
REGISTER id=B5 kind=HOST criticality=2 exposure=10001
REGISTER id=B6 kind=HOST criticality=2 exposure=100 threat=-1
REGISTER duplicate=1 id=B7 kind=DATA criticality=1 exposure=0
REGISTER id=B8 kind=HOST criticality=1 exposure=100
UPDATE id=B8 exposure=-9
""", "Every syntax, field, argument, type, range, value, and duplicate path.")

    add("18_err_domain_recovery", "error_handling", """
REGISTER id=D1 kind=DATA criticality=2 exposure=500 threat=1
REGISTER id=D1 kind=HOST criticality=2 exposure=0 threat=0
UPDATE id=NOPE exposure=100
REMOVE id=NOPE
REPORT id=NOPE
FILTER status=BROKEN
ROLLBACK n=0
UPDATE id=D1 exposure=9000 threat=70
FILTER status=ALERT
ROLLBACK n=1
REPORT id=D1
UPDATE id=D1 kind=HOST exposure=0 threat=0
FILTER kind=DATA
""", "Domain errors followed by deterministic valid recovery operations.")

    add("19_stress_scale", "stress", stress_scale(),
        "560 deterministic commands across registers, updates, filters, ranks, reports, and rollback.", 4000)
    add("20_stress_adversarial_churn", "stress", stress_churn(),
        "560 interleaved create/update/remove/rollback/query cycles with fixed seed 7777.", 4000)


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p015_securifypro",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
