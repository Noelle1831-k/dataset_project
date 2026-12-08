"""Deterministically generate the SecurityWatcher semantic case corpus."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
SEED = 7777


def lines(*items):
    """Join command fragments with canonical newlines."""
    return "\n".join(items) + "\n"


def build_stress(rng):
    """Scale case: dense registers followed by mixed maintenance traffic."""
    out = []
    ids = []
    for index in range(1, 401):
        ident = "proc%03d" % index
        ids.append(ident)
        kind = ("process", "file", "log")[index % 3]
        risk = rng.randint(0, 100)
        out.append("REGISTER id=%s name=watch%03d kind=%s risk=%d" % (
            ident, index, kind, risk))
    for _step in range(80):
        ident = rng.choice(ids)
        out.append("UPDATE id=%s risk=%d" % (ident, rng.randint(0, 100)))
    for _step in range(30):
        out.append("QUARANTINE id=%s" % rng.choice(ids))
    for step in range(20):
        sort = ("risk", "id", "name")[step % 3]
        out.append("FILTER sort=%s limit=12 min_risk=%d" % (
            sort, step % 40))
    for step in range(10):
        out.append("REPORT")
        out.append("FILTER kind=%s status=active" % (
            ("process", "file", "log")[step % 3]))
    for step in range(5):
        out.append("ROLLBACK count=%d" % (step + 1))
    out.extend(("FILTER status=quarantined", "REPORT", "EXIT"))
    return lines(*out)


def build_churn():
    """Adversarial churn across create, mutate, remove, undo, and query."""
    out = []
    for cycle in range(1, 31):
        for slot in range(1, 4):
            ident = "c%02d_%02d" % (cycle, slot)
            out.append("REGISTER id=%s name=n%02d_%02d kind=%s risk=%d" % (
                ident, cycle, slot,
                ("process", "file", "log")[(cycle + slot) % 3],
                (cycle * 7 + slot * 13) % 101))
        base = "c%02d_01" % cycle
        out.append("UPDATE id=%s risk=%d" % (base, (cycle * 9) % 101))
        out.append("QUARANTINE id=%s" % base)
        out.append("FILTER sort=risk limit=5")
        out.append("ROLLBACK count=1")
        out.append("REPORT")
        out.append("UPDATE id=%s status=removed" % ("c%02d_02" % cycle))
        out.append("FILTER status=removed")
        out.append("ROLLBACK count=2")
    out.extend(("FILTER sort=id", "REPORT", "EXIT"))
    return lines(*out)


def corpus():
    """Return all 20 tuples: id, tag, description, input text."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Register, filter, report, exit.",
        lines("REGISTER id=p1 name=sshd kind=process risk=65",
              "FILTER", "REPORT", "EXIT")))
    cases.append(("02_smoke_workflow", "smoke", "Lifecycle workflow and undo.",
        lines("REGISTER id=a1 name=agent kind=process risk=88",
              "REGISTER id=a2 name=cfg kind=file risk=42",
              "REGISTER id=a3 name=auth kind=log risk=57",
              "QUARANTINE id=a1",
              "UPDATE id=a2 status=removed",
              "FILTER status=active sort=risk",
              "ROLLBACK count=2", "REPORT", "EXIT")))
    cases.append(("03_func_register", "functional", "All artifact kinds register.",
        lines("REGISTER id=one name=daemon kind=process risk=0",
              "REGISTER id=two name=shadow kind=file risk=100",
              "REGISTER id=three name=syslog kind=log risk=51",
              "REGISTER id=four name=tmpwatch kind=file risk=27",
              "FILTER sort=id", "REPORT", "EXIT")))
    cases.append(("04_func_update", "functional", "Patch risk, name, and status fields.",
        lines("REGISTER id=u1 name=oldname kind=process risk=10",
              "REGISTER id=u2 name=worker kind=file risk=44",
              "UPDATE id=u1 risk=73",
              "UPDATE id=u1 name=newname",
              "UPDATE id=u2 status=quarantined",
              "UPDATE id=u2 risk=95",
              "FILTER status=active sort=risk desc",
              "FILTER status=quarantined sort=id",
              "REPORT", "EXIT")))
    cases.append(("05_func_quarantine", "functional", "Quarantine transitions and guards.",
        lines("REGISTER id=q1 name=edge kind=process risk=61",
              "REGISTER id=q2 name=mail kind=file risk=90",
              "REGISTER id=q3 name=trace kind=log risk=30",
              "QUARANTINE id=q1",
              "QUARANTINE id=q2",
              "QUARANTINE id=q1",
              "FILTER status=quarantined sort=risk",
              "REPORT", "EXIT")))
    cases.append(("06_func_remove_status", "functional", "Removal through status updates.",
        lines("REGISTER id=r1 name=gone kind=file risk=77",
              "REGISTER id=r2 name=stay kind=process risk=20",
              "UPDATE id=r1 status=removed",
              "QUARANTINE id=r2",
              "UPDATE id=r2 status=removed",
              "FILTER status=removed sort=id",
              "REPORT", "EXIT")))
    cases.append(("07_func_rollback", "functional", "Multi-step rollback snapshots.",
        lines("REGISTER id=b1 name=alpha kind=process risk=10",
              "REGISTER id=b2 name=beta kind=file risk=20",
              "REGISTER id=b3 name=gamma kind=log risk=30",
              "UPDATE id=b1 risk=80",
              "QUARANTINE id=b2",
              "UPDATE id=b3 status=removed",
              "ROLLBACK count=1", "FILTER",
              "ROLLBACK count=2", "FILTER",
              "ROLLBACK count=3", "REPORT", "EXIT")))
    cases.append(("08_func_filter_range", "functional", "Inclusive range and facet filters.",
        lines("REGISTER id=f01 name=a kind=process risk=0",
              "REGISTER id=f02 name=b kind=file risk=25",
              "REGISTER id=f03 name=c kind=log risk=50",
              "REGISTER id=f04 name=d kind=process risk=75",
              "REGISTER id=f05 name=e kind=file risk=100",
              "FILTER min_risk=25 max_risk=75 sort=risk",
              "FILTER kind=file", "FILTER status=active min_risk=75",
              "FILTER min_risk=26 max_risk=74",
              "REPORT", "EXIT")))
    cases.append(("09_func_sort_ties", "functional", "Multi-key tie breaks and limits.",
        lines("REGISTER id=t3 name=same kind=file risk=50",
              "REGISTER id=t1 name=same kind=process risk=50",
              "REGISTER id=t2 name=same kind=log risk=50",
              "REGISTER id=t4 name=alpha kind=file risk=50",
              "FILTER sort=risk order=asc",
              "FILTER sort=risk order=desc",
              "FILTER sort=name order=asc",
              "FILTER sort=name order=desc",
              "FILTER sort=id order=desc limit=2",
              "FILTER sort=risk limit=0", "EXIT")))
    cases.append(("10_func_report_metrics", "functional", "Even median and percentile rollup.",
        lines("REGISTER id=m1 name=a kind=process risk=0",
              "REGISTER id=m2 name=b kind=file risk=10",
              "REGISTER id=m3 name=c kind=log risk=20",
              "REGISTER id=m4 name=d kind=process risk=80",
              "REGISTER id=m5 name=e kind=file risk=81",
              "REGISTER id=m6 name=f kind=log risk=90",
              "QUARANTINE id=m6", "UPDATE id=m5 status=removed",
              "REPORT", "FILTER sort=risk", "EXIT")))
    cases.append(("11_edge_empty", "boundary", "Empty state and no-history boundary.",
        lines("", "   ", "FILTER", "FILTER sort=name order=desc",
              "REPORT", "ROLLBACK count=1", "REPORT", "EXIT")))
    cases.append(("12_edge_thresholds", "boundary", "Risk 74/75/76 and alert boundaries.",
        lines("REGISTER id=h1 name=low kind=process risk=74",
              "REGISTER id=h2 name=edge kind=file risk=75",
              "REGISTER id=h3 name=high kind=log risk=76",
              "REPORT",
              "FILTER min_risk=75",
              "QUARANTINE id=h2", "REPORT",
              "UPDATE id=h3 status=quarantined", "REPORT",
              "FILTER max_risk=74", "ROLLBACK count=1", "REPORT", "EXIT")))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Extreme risks and argument errors.",
        lines("REGISTER id=z name=zero kind=process risk=0",
              "REGISTER id=o name=max kind=file risk=100",
              "UPDATE id=z risk=0", "UPDATE id=o status=quarantined",
              "UPDATE id=z risk=-1", "UPDATE id=z risk=101",
              "REGISTER id=x name=x kind=log risk=101",
              "FILTER min_risk=0 max_risk=0",
              "FILTER sort=risk order=asc limit=1",
              "REPORT", "EXIT")))
    cases.append(("14_edge_single_and_ties", "boundary", "Single record and four-way tie.",
        lines("REGISTER id=s1 name=only kind=log risk=50",
              "REPORT", "FILTER sort=name order=desc",
              "REGISTER id=s2 name=b kind=file risk=50",
              "REGISTER id=s3 name=b kind=process risk=50",
              "FILTER sort=risk limit=1", "FILTER sort=id limit=3",
              "REPORT", "EXIT")))
    cases.append(("15_cf_early_exits", "control_flow", "EXIT short-circuits trailing commands.",
        lines("REGISTER id=e1 name=cancel kind=process risk=40",
              "FILTER", "EXIT", "REPORT",
              "REGISTER id=e2 name=ignored kind=file risk=99")))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Blank lines and guarded branches.",
        lines("", "REGISTER id=l1 name=scan kind=process risk=74",
              "", "REGISTER id=l2 name=scan2 kind=file risk=75",
              "FILTER min_risk=75",
              "UPDATE id=l1 risk=76",
              "FILTER min_risk=75 status=active",
              "QUARANTINE id=l1",
              "FILTER status=active min_risk=75",
              "ROLLBACK count=1",
              "REPORT", "QUIT", "FILTER")))
    cases.append(("17_err_syntax_args", "error_handling", "Syntax and field errors then recovery.",
        lines("register id=x name=y kind=file risk=1",
              "WHATEVER id=x",
              "REGISTER id=x name=y kind=file",
              "REGISTER id=x name=y kind=file risk=1 risk=2",
              "REGISTER id=x name=y kind=file risk=abc",
              "REGISTER id=x name=y kind=file risk=12 extra=1",
              "FILTER min_risk=90 max_risk=10",
              "FILTER limit=-1",
              "REGISTER id=x name=y kind=file risk=12",
              "FILTER", "REPORT", "EXIT")))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain rejections followed by recovery.",
        lines("REGISTER id=d1 name=one kind=process risk=50",
              "REGISTER id=d1 name=dup kind=file risk=10",
              "REGISTER id=d2 name=two kind=driver risk=10",
              "REGISTER id=d3 name=three kind=log risk=10",
              "QUARANTINE id=missing",
              "QUARANTINE id=d1",
              "UPDATE id=d3 status=holding",
              "UPDATE id=d3 risk=70",
              "FILTER status=quarantined",
              "ROLLBACK count=99",
              "UPDATE id=d1 status=removed",
              "FILTER", "REPORT", "EXIT")))
    rng = random.Random(SEED)
    cases.append(("19_stress_scale", "stress", "548-line seeded maintenance workload.",
        build_stress(rng)))
    cases.append(("20_stress_adversarial_churn", "stress", "Thirty churn cycles with undo.",
        build_churn()))
    return cases


def main():
    """Write .in files and the manifest consumed by the smoke runner."""
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for case_id, tag, description, content in corpus():
        name = case_id + ".in"
        with open(os.path.join(CASES, name), "w", encoding="utf-8") as handle:
            handle.write(content)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 4000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p194_securitywatcher",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(entries), "cases")


if __name__ == "__main__":
    main()
