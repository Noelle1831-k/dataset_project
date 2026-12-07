"""Deterministic generator for the 22 protocol cases (seed 7777)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")


def pack(text):
    """Normalise an authored case body into protocol lines."""
    body = text.strip("\n")
    if not body:
        return []
    return body.split("\n")


def curated():
    """Hand-authored smoke/functional/boundary/control/error cases."""
    return [
        ("01_smoke_basic", "smoke", "register, inspect, update and report",
         pack("""
REGISTER id=P-100 owner=ada title=Apollo budget=9000000 due=120
INSPECT id=P-100
UPDATE id=P-100 progress=40 tasks=12
INSPECT id=P-100
REPORT
EXIT
""")),
        ("02_smoke_workflow", "smoke", "two projects, done policy and projection",
         pack("""
REGISTER id=P-1 owner=ada title=Alpha budget=15000000 due=90
REGISTER id=P-2 owner=bob title=Beta budget=4000000 due=30
UPDATE id=P-2 status=DONE
FILTER status=DONE
FILTER owner=ada
REPORT
EXIT
""")),
        ("03_func_register_duplicate", "functional", "register variants and duplicate guard",
         pack("""
REGISTER id=P-1 owner=ada title=Alpha budget=15000000 due=90
REGISTER id=P-2 owner=bob title=Beta budget=4000000 due=30
REGISTER id=P-1 owner=ada title=Dup budget=1 due=1
REGISTER id=P-3 owner=cy title=Gamma budget=0 due=0
INSPECT id=P-3
FILTER sort=budget order=desc
REPORT
EXIT
""")),
        ("04_func_update_policy", "functional", "done/progress coupling and reopen rule",
         pack("""
REGISTER id=P-1 owner=ada title=Alpha budget=5000000 due=60
UPDATE id=P-1 progress=100
UPDATE id=P-1 status=HOLD
INSPECT id=P-1
UPDATE id=P-1 status=DONE tasks=7
UPDATE id=P-1 progress=30
INSPECT id=P-1
UPDATE id=P-1 status=OPEN
EXIT
""")),
        ("05_func_remove_inspect", "functional", "remove then lookup misses",
         pack("""
REGISTER id=A-1 owner=ada title=One budget=700000 due=10
REGISTER id=A-2 owner=bob title=Two budget=250000 due=20
REGISTER id=A-3 owner=cy title=Three budget=990000 due=30
REMOVE id=A-2
INSPECT id=A-2
REMOVE id=A-9
FILTER
REPORT
EXIT
""")),
        ("06_func_filter_predicates", "functional", "owner/status/budget/progress chains",
         pack("""
REGISTER id=F-1 owner=ada title=One budget=1000000 due=10
REGISTER id=F-2 owner=ada title=Two budget=300000 due=20
REGISTER id=F-3 owner=bob title=Three budget=800000 due=30
UPDATE id=F-3 status=HOLD
FILTER owner=ada
FILTER status=HOLD
FILTER min_budget=500000 max_progress=100
FILTER min_budget=900000
FILTER owner=zed
FILTER status=OPEN max_progress=0 sort=due order=desc
EXIT
""")),
        ("07_func_sort_ties", "functional", "multi-key ordering and id tie-breaks",
         pack("""
REGISTER id=P-2 owner=ada title=Beta budget=2000000 due=40
REGISTER id=P-1 owner=ada title=Alpha budget=2000000 due=40
REGISTER id=P-10 owner=ada title=Ten budget=2000000 due=40
UPDATE id=P-1 progress=60
UPDATE id=P-10 progress=60
UPDATE id=P-2 progress=10
FILTER sort=budget order=desc
FILTER sort=progress order=desc
FILTER sort=due order=asc
FILTER sort=risk order=desc limit=3
EXIT
""")),
        ("08_func_limit_topk", "functional", "limit sweeps over ranked projections",
         pack("""
REGISTER id=K-1 owner=ada title=One budget=100000 due=1
REGISTER id=K-2 owner=ada title=Two budget=900000 due=2
REGISTER id=K-3 owner=bob title=Three budget=500000 due=3
REGISTER id=K-4 owner=bob title=Four budget=700000 due=4
UPDATE id=K-1 progress=80
UPDATE id=K-2 progress=20
UPDATE id=K-3 progress=50
UPDATE id=K-4 progress=90
FILTER limit=0
FILTER sort=risk order=desc limit=2
FILTER sort=budget order=asc limit=1
FILTER status=OPEN limit=1000
EXIT
""")),
        ("09_func_report_median", "functional", "even-count median and stall alerts",
         pack("""
REGISTER id=R-4 owner=dee title=Four budget=2000000 due=40
REGISTER id=R-2 owner=bob title=Two budget=1000000 due=20
REGISTER id=R-3 owner=cy title=Three budget=4000000 due=30
REGISTER id=R-1 owner=ada title=One budget=3000000 due=10
UPDATE id=R-1 progress=10
UPDATE id=R-2 progress=20
UPDATE id=R-3 progress=30
UPDATE id=R-4 progress=100
REPORT
EXIT
""")),
        ("10_func_rollback_chain", "functional", "nested rollback restores snapshots",
         pack("""
REGISTER id=B-1 owner=ada title=One budget=5000000 due=5
REGISTER id=B-2 owner=bob title=Two budget=6000000 due=6
UPDATE id=B-1 progress=75
REMOVE id=B-2
ROLLBACK n=1
INSPECT id=B-2
ROLLBACK n=2
INSPECT id=B-1
ROLLBACK n=1
FILTER
ROLLBACK n=9
EXIT
""")),
        ("11_func_cross_state", "functional", "mixed transitions keep counters consistent",
         pack("""
REGISTER id=X-1 owner=ada title=One budget=1200000 due=12
REGISTER id=X-2 owner=bob title=Two budget=3000000 due=24
UPDATE id=X-1 status=DONE
UPDATE id=X-2 progress=24 tasks=4
UPDATE id=X-1 progress=55 tasks=2
FILTER status=DONE
FILTER status=OPEN sort=risk order=desc
REPORT
UPDATE id=X-2 status=HOLD
UPDATE id=X-1 progress=100
REPORT
EXIT
""")),
        ("12_edge_empty", "boundary", "empty store projections and empty rollback",
         pack("""
FILTER
REPORT
ROLLBACK n=1
FILTER limit=0
FILTER status=OPEN
EXIT
""")),
        ("13_edge_thresholds", "boundary", "stall and budget boundaries",
         pack("""
REGISTER id=T-A owner=ada title=A budget=0 due=0
UPDATE id=T-A progress=24 tasks=100000
REGISTER id=T-B owner=bob title=B budget=100000000 due=100000
UPDATE id=T-B progress=25
UPDATE id=T-B progress=99
FILTER max_progress=24
FILTER min_budget=100000000
REPORT
UPDATE id=T-B progress=100
FILTER status=DONE
EXIT
""")),
        ("14_edge_zero_neg_extremes", "boundary", "negative and oversized literals",
         pack("""
REGISTER id=T-A owner=ada title=A budget=0 due=0
UPDATE id=T-A progress=-1
UPDATE id=T-A progress=101
UPDATE id=T-A tasks=-1
UPDATE id=T-A tasks=100001
REGISTER id=T-B owner=bob title=B budget=-1 due=5
REGISTER id=T-C owner=cy title=C budget=5 due=-1
REGISTER id=AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA owner=dee title=D budget=1 due=1
REGISTER id=T-D owner=b@d title=D budget=100000001 due=1
REGISTER id=T-E owner=eve title=E budget=100000000 due=0
UPDATE id=T-E progress=+100
INSPECT id=T-E
EXIT
""")),
        ("15_edge_single_and_ties", "boundary", "single entity with identical sort keys",
         pack("""
REGISTER id=P-10 owner=ada title=Ten budget=1000000 due=10
REGISTER id=P-2 owner=ada title=Two budget=1000000 due=10
REGISTER id=P-1 owner=ada title=One budget=1000000 due=10
FILTER sort=budget order=desc
FILTER sort=due order=desc
FILTER sort=id order=desc limit=2
UPDATE id=P-10 status=HOLD
FILTER status=HOLD
INSPECT id=P-2
EXIT
""")),
        ("16_cf_early_exits", "control_flow", "EXIT stops the stream before later lines",
         pack("""
REGISTER id=E-1 owner=ada title=One budget=42 due=1

FILTER
EXIT
REGISTER id=E-2 owner=bob title=Two budget=43 due=2
REPORT
QUIT
""")),
        ("17_cf_loop_continue_break", "control_flow", "blank lines and guarded repairs",
         pack("""
REGISTER id=L-1 owner=ada title=One budget=10 due=1

UPDATE id=L-1 progress=60
FILTER status=OPEN

UPDATE id=L-1
UPDATE id=L-1 status=NOPE
UPDATE id=L-1 progress=0
FILTER max_progress=0

UPDATE id=L-1 progress=100
FILTER status=DONE limit=1
REPORT
QUIT
""")),
        ("18_cf_alt_branch", "control_flow", "alternating status branches",
         pack("""
REGISTER id=M-1 owner=ada title=One budget=100 due=1
REGISTER id=M-2 owner=bob title=Two budget=200 due=2
REGISTER id=M-3 owner=cy title=Three budget=300 due=3
UPDATE id=M-1 status=HOLD
UPDATE id=M-2 status=DONE
UPDATE id=M-3 progress=40
FILTER status=HOLD
FILTER status=DONE
FILTER status=OPEN sort=progress order=desc
UPDATE id=M-1 status=OPEN
UPDATE id=M-2 progress=10
REPORT
EXIT
""")),
        ("19_err_syntax_args", "error_handling", "malformed tokens and unknown verbs",
         pack("""
BOGUS id=X
REGISTER id=X
REGISTER id=X owner=ada title=One budget=5
REGISTER id=X owner=ada title=One budget=5 due=1 extra=9
REGISTER id=X id=X owner=ada title=One budget=5 due=1
UPDATE id=X progress=5 progress=6
FILTER sort=bogus
FILTER order=sideways
INSPECT
REMOVE
REPORT
EXIT
""")),
        ("20_err_domain_recovery", "error_handling", "bad values then valid recovery",
         pack("""
REGISTER id=Q-1 owner=ada title=One budget=-5 due=1
REGISTER id=Q-1 owner=ada title=One budget=5000000 due=1
REGISTER id=Q-1 owner=ada title=One budget=5000000 due=1
UPDATE id=Q-1 progress=250
UPDATE id=Q-1 tasks=999999999
UPDATE id=Q-1 status=PAUSED
UPDATE id=Q-9 progress=10
INSPECT id=Q-9
ROLLBACK n=0
UPDATE id=Q-1 progress=100 tasks=3
ROLLBACK n=2
INSPECT id=Q-1
REPORT
EXIT
""")),
    ]


OWNERS = ["ada", "bob", "cy", "dee", "eli"]


def stress_scale(rng):
    """500+ command scale run with deterministic registers and queries."""
    out = []
    live = []
    depth = 0
    for i in range(160):
        pid = "P%04d" % i
        out.append("REGISTER id=%s owner=%s title=T%04d budget=%d due=%d"
                   % (pid, rng.choice(OWNERS), i, rng.randint(0, 5000000),
                      rng.randint(0, 900)))
        live.append(pid)
        depth += 1
    for i in range(240):
        pid = rng.choice(live)
        mode = rng.randint(0, 2)
        if mode == 0:
            out.append("UPDATE id=%s progress=%d" % (pid, rng.randint(0, 100)))
        elif mode == 1:
            out.append("UPDATE id=%s status=%s tasks=%d"
                       % (pid, rng.choice(["OPEN", "HOLD", "DONE"]),
                          rng.randint(0, 500)))
        else:
            out.append("UPDATE id=%s progress=%d tasks=%d"
                       % (pid, rng.randint(0, 100), rng.randint(0, 50)))
        depth += 1
    for i in range(40):
        pid = rng.choice(live)
        out.append("REMOVE id=%s" % pid)
        live.remove(pid)
        depth += 1
    for i in range(40):
        out.append("FILTER sort=%s order=%s limit=%d"
                   % (rng.choice(["id", "budget", "progress", "due", "risk"]),
                      rng.choice(["asc", "desc"]), rng.randint(0, 50)))
    for i in range(20):
        out.append("REPORT")
    for i in range(10):
        out.append("INSPECT id=%s" % rng.choice(live))
    for i in range(5):
        count = rng.randint(1, min(3, depth))
        out.append("ROLLBACK n=%d" % count)
        depth -= count
    out.append("EXIT")
    return out


def stress_churn(rng):
    """Interleaved create/update/remove/rollback/query cycles."""
    out = []
    live = []
    depth = 0
    for cycle in range(90):
        pid = "C%03d" % cycle
        out.append("REGISTER id=%s owner=%s title=Churn budget=%d due=%d"
                   % (pid, rng.choice(OWNERS), rng.randint(0, 9000000),
                      rng.randint(0, 400)))
        live.append(pid)
        depth += 1
        out.append("UPDATE id=%s progress=%d" % (pid, rng.randint(0, 100)))
        depth += 1
        if cycle % 3 == 0 and len(live) > 2:
            victim = rng.choice(live[:-1])
            out.append("REMOVE id=%s" % victim)
            live.remove(victim)
            depth += 1
        if cycle % 5 == 0 and depth >= 3:
            count = rng.randint(1, 3)
            out.append("ROLLBACK n=%d" % count)
            depth -= count
        if cycle % 4 == 0:
            out.append("FILTER sort=risk order=desc limit=5")
        if cycle % 9 == 0:
            out.append("FILTER status=OPEN sort=due order=asc limit=7")
        if cycle % 10 == 9:
            out.append("REPORT")
    out.append("EXIT")
    return out


def build():
    rng = random.Random(7777)
    cases = curated()
    cases.append(("21_stress_scale", "stress", "516 mixed commands at scale",
                  stress_scale(rng)))
    cases.append(("22_stress_adversarial_churn", "stress", "churn cycles with rollbacks",
                  stress_churn(rng)))
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case_id, tag, desc, lines in cases:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        out_path = os.path.join(CASES_DIR, out_name)
        if os.path.exists(out_path):
            os.remove(out_path)
        timeout = 4000 if tag == "stress" else 2000
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p441_project_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest_cases)


if __name__ == "__main__":
    total = build()
    print("generated %d cases" % total)
