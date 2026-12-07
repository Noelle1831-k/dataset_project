"""Deterministic case generator for the Code Collaboration Manager (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p094_code_collaboration_manager"
DEFAULT_TIMEOUT = 2000


def stress_scale():
    """~560 commands: bulk creation plus mixed review/conflict/report traffic."""
    rng = random.Random(7777)
    out = []
    ids = ["w%03d" % i for i in range(60)]
    sizes = {}
    for index, wid in enumerate(ids):
        size = rng.randint(10, 900)
        sizes[wid] = size
        out.append("CREATE id=%s owner=dev%02d lines=%d priority=%d"
                   % (wid, index % 20, size, rng.randint(1, 5)))
    for _ in range(400):
        wid = rng.choice(ids)
        branch = rng.randint(0, 4)
        if branch == 0:
            out.append("REVIEW id=%s lines=%d" % (wid, rng.randint(1, sizes[wid] // 2 + 1)))
        elif branch == 1:
            out.append("CONFLICT id=%s delta=%d" % (wid, rng.choice([-3, -2, -1, 1, 2, 3])))
        elif branch == 2:
            out.append("REPORT id=%s" % wid)
        elif branch == 3:
            out.append("MERGE id=%s" % wid)
        else:
            out.append("REVIEW id=%s lines=%d" % (wid, rng.randint(1, 500)))
    for _ in range(60):
        out.append("FILTER min_score=%d top=5" % rng.randint(0, 80))
    for _ in range(40):
        out.append("REPORT id=%s" % rng.choice(ids))
    out.append("ROLLBACK steps=3")
    out.append("FILTER min_score=0 top=10")
    out.append("EXIT")
    return out


def stress_churn():
    """~560 adversarial cycles mixing creation, merge, rollback and scans."""
    rng = random.Random(7777)
    out = []
    live = []
    for cycle in range(120):
        wid = "c%03d" % cycle
        out.append("CREATE id=%s owner=team%02d lines=%d priority=%d"
                   % (wid, cycle % 8, rng.randint(5, 400), rng.randint(1, 5)))
        live.append(wid)
        for _ in range(2):
            out.append("REVIEW id=%s lines=%d" % (rng.choice(live), rng.randint(1, 120)))
        out.append("CONFLICT id=%s delta=%d" % (rng.choice(live), rng.choice([-2, -1, 1, 2])))
        if cycle % 3 == 0:
            out.append("MERGE id=%s" % rng.choice(live))
        if cycle % 4 == 0:
            out.append("ROLLBACK steps=%d" % rng.randint(1, 2))
        if cycle % 10 == 0:
            out.append("ROLLBACK steps=6")
        if cycle % 5 == 0:
            out.append("FILTER min_score=0 top=4")
    out.append("FILTER min_score=0")
    out.append("REPORT id=c119")
    out.append("ROLLBACK steps=40")
    out.append("FILTER min_score=0 top=6")
    out.append("EXIT")
    return out


CASES = [
    ("01_smoke_basic", "smoke",
     "Two creations, one detail read and a default ranking scan.",
     """CREATE id=alpha owner=ann lines=120 priority=2
REPORT id=alpha
CREATE id=beta owner=bob lines=40 priority=5
FILTER min_score=0
EXIT
"""),
    ("02_smoke_workflow", "smoke",
     "Full lifecycle: review to full coverage, resolve conflicts, merge.",
     """CREATE id=svc owner=dev1 lines=200 priority=3
REVIEW id=svc lines=100
REVIEW id=svc lines=100
CONFLICT id=svc delta=2
MERGE id=svc
CONFLICT id=svc delta=-2
MERGE id=svc
REPORT id=svc
FILTER min_score=60 status=MERGED
EXIT
"""),
    ("03_func_create_chain", "functional",
     "Creation across priorities and detail reporting for every workspace.",
     """CREATE id=alpha owner=ann lines=120 priority=2
CREATE id=beta owner=bob lines=40 priority=5
CREATE id=gamma owner=cyd lines=75 priority=1
REPORT id=alpha
REPORT id=beta
REPORT id=gamma
FILTER min_score=0
"""),
    ("04_func_review_cap", "functional",
     "Reviewed-line accumulation with capping at the declared line total.",
     """CREATE id=r1 owner=ann lines=10 priority=3
REVIEW id=r1 lines=4
REVIEW id=r1 lines=9
REPORT id=r1
REVIEW id=r1 lines=1
REPORT id=r1
FILTER min_score=0
"""),
    ("05_func_conflict_bounds", "functional",
     "Conflict counter growth, score collapse and recovery to zero.",
     """CREATE id=c1 owner=bo lines=50 priority=2
CONFLICT id=c1 delta=3
CONFLICT id=c1 delta=4
REPORT id=c1
CONFLICT id=c1 delta=-5
CONFLICT id=c1 delta=-2
REVIEW id=c1 lines=25
FILTER min_score=0
REPORT id=c1
"""),
    ("06_func_merge_gate", "functional",
     "Merge policy rejects empty coverage, then conflicts, then succeeds.",
     """CREATE id=m1 owner=ann lines=20 priority=4
MERGE id=m1
REVIEW id=m1 lines=19
MERGE id=m1
CONFLICT id=m1 delta=1
REVIEW id=m1 lines=1
MERGE id=m1
CONFLICT id=m1 delta=-1
MERGE id=m1
REPORT id=m1
MERGE id=m1
"""),
    ("07_func_filter_tiebreak", "functional",
     "Equal scores must fall back to ascending identifier ordering.",
     """CREATE id=aa owner=o1 lines=100 priority=2
CREATE id=ab owner=o2 lines=100 priority=2
CREATE id=zz owner=o3 lines=100 priority=2
CREATE id=hi owner=o4 lines=10 priority=5
REVIEW id=aa lines=50
REVIEW id=ab lines=50
REVIEW id=zz lines=50
FILTER min_score=0 top=4
FILTER min_score=20
"""),
    ("08_func_filter_status_top", "functional",
     "Every status projection branch plus case folding and top truncation.",
     """CREATE id=s1 owner=o1 lines=30 priority=2
CREATE id=s2 owner=o2 lines=60 priority=4
CREATE id=s3 owner=o3 lines=90 priority=1
REVIEW id=s1 lines=30
MERGE id=s1
REVIEW id=s2 lines=20
CONFLICT id=s3 delta=1
FILTER min_score=0 status=OPEN
FILTER min_score=0 status=REVIEW
FILTER min_score=0 status=MERGED
FILTER min_score=0 status=ALL top=2
FILTER min_score=0 status=open
"""),
    ("09_func_rollback_chain", "functional",
     "Layered rollbacks undo merges, reviews, conflicts and creations.",
     """CREATE id=j1 owner=ann lines=40 priority=2
CREATE id=j2 owner=bob lines=80 priority=4
REVIEW id=j1 lines=10
CONFLICT id=j1 delta=1
ROLLBACK steps=1
REPORT id=j1
ROLLBACK steps=2
FILTER min_score=0
ROLLBACK steps=5
CREATE id=j3 owner=cid lines=20 priority=3
ROLLBACK steps=1
FILTER min_score=0
"""),
    ("10_func_cross_state", "functional",
     "Interleaved mutations across three workspaces with cross reads.",
     """CREATE id=x1 owner=ann lines=64 priority=3
CREATE id=x2 owner=bob lines=32 priority=3
CREATE id=x3 owner=cyd lines=16 priority=1
REVIEW id=x1 lines=32
REVIEW id=x2 lines=32
CONFLICT id=x3 delta=2
REPORT id=x1
REPORT id=x2
REPORT id=x3
REVIEW id=x1 lines=32
MERGE id=x1
FILTER min_score=0
REPORT id=x1
"""),
    ("11_func_priority_bands", "functional",
     "Priority bands 1..5 and extreme conflict deltas drive the score bands.",
     """CREATE id=p1 owner=o1 lines=0 priority=1
CREATE id=p2 owner=o2 lines=7 priority=5
REVIEW id=p2 lines=7
CONFLICT id=p2 delta=10
CONFLICT id=p2 delta=-10
MERGE id=p2
REPORT id=p1
REPORT id=p2
FILTER min_score=0 top=10
"""),
    ("12_edge_empty", "boundary",
     "Empty registry, zero-line workspace and unknown identifiers.",
     """
FILTER min_score=0
REPORT id=ghost
CREATE id=zero owner=zed lines=0 priority=2
REPORT id=zero
REVIEW id=zero lines=5
MERGE id=zero
FILTER min_score=0 status=BOGUS
FILTER min_score=0
EXIT
"""),
    ("13_edge_thresholds", "boundary",
     "Exact score equality sweeps for the FILTER min_score predicate.",
     """CREATE id=a owner=o lines=10 priority=1
CREATE id=b owner=o lines=10 priority=5
REVIEW id=a lines=10
REVIEW id=b lines=10
FILTER min_score=74
FILTER min_score=75
FILTER min_score=90
FILTER min_score=91
FILTER min_score=100
FILTER min_score=0 top=200
CONFLICT id=b delta=10
CONFLICT id=b delta=-10
FILTER min_score=90
"""),
    ("14_edge_zero_neg_extremes", "boundary",
     "Negative fields, leading zeros and the maximum line bound.",
     """CREATE id=neg owner=o lines=-5 priority=1
CREATE id=neg2 owner=o lines=5 priority=-2
CREATE id=neg3 owner=o lines=5 priority=6
CONFLICT id=neg delta=-0
CREATE id=big owner=o lines=200000 priority=1
CREATE id=tiny owner=o lines=1 priority=5
REVIEW id=tiny lines=1
REPORT id=tiny
FILTER min_score=0 top=3
CREATE id=x7 owner=o lines=007 priority=2
"""),
    ("15_edge_single_and_ties", "boundary",
     "Single-element median, four-way score ties and top=1 truncation.",
     """CREATE id=solo owner=o lines=9 priority=3
REPORT id=solo
FILTER min_score=0 top=1
CREATE id=m1 owner=o lines=4 priority=3
CREATE id=m2 owner=o lines=4 priority=3
CREATE id=m3 owner=o lines=4 priority=3
CREATE id=m0 owner=o lines=4 priority=3
FILTER min_score=0
FILTER min_score=0 top=2
"""),
    ("16_cf_early_exits", "control_flow",
     "EXIT stops the loop immediately; trailing lines must never run.",
     """CREATE id=e1 owner=ann lines=30 priority=2
REPORT id=e1

EXIT
CREATE id=e2 owner=bob lines=40 priority=3
FILTER min_score=0
"""),
    ("17_cf_guard_continue", "control_flow",
     "Guard clauses skip duplicate, unknown and malformed commands.",
     """CREATE id=g1 owner=ann lines=50 priority=2
CREATE id=g1 owner=dup lines=10 priority=1
FILTER min_score=0 min_score=50
BOGUS
MERGE id=ghost
REVIEW id=g1 lines=25
REVIEW id=g1 lines=0
CONFLICT id=g1 delta=0
REPORT id=g1
FILTER min_score=0
"""),
    ("18_cf_alternating", "control_flow",
     "Alternating review/conflict branches, then a QUIT terminator.",
     """CREATE id=a1 owner=o lines=12 priority=2
REVIEW id=a1 lines=3
CONFLICT id=a1 delta=1
REVIEW id=a1 lines=3
CONFLICT id=a1 delta=-1
REVIEW id=a1 lines=3
CONFLICT id=a1 delta=2
REVIEW id=a1 lines=3
CONFLICT id=a1 delta=-1
CONFLICT id=a1 delta=-1
MERGE id=a1
REPORT id=a1
FILTER min_score=0
QUIT
"""),
    ("19_err_syntax_args", "error_handling",
     "Malformed tokens, duplicate keys, bad numbers, then clean recovery.",
     """CREATE
CREATE id=x owner=y lines=1
CREATE id=x owner=y lines=abc priority=2
CREATE id= owner=y lines=1 priority=2
CREATE id=x id=x lines=1 priority=2
CREATE id=x owner=y lines=1 priority=2 extra=3
BOGUS cmd=1
REVIEW id=x lines=999999
FILTER min_score=-1
FILTER
CREATE id=x owner=y lines=1 priority=2
REPORT id=x
EXIT
"""),
    ("20_err_domain_recovery", "error_handling",
     "Duplicate, missing, policy, status and range failures with recovery.",
     """CREATE id=d1 owner=ann lines=25 priority=3
CREATE id=d1 owner=dup lines=5 priority=2
REVIEW id=nope lines=5
MERGE id=d1
ROLLBACK steps=0
CONFLICT id=d1 delta=-1
REVIEW id=d1 lines=30
MERGE id=d1
MERGE id=d1
ROLLBACK steps=99
REPORT id=d1
FILTER min_score=0
"""),
    ("21_err_after_rollback", "error_handling",
     "Errors do not corrupt the journal; rollback restores exact prior state.",
     """CREATE id=r1 owner=ann lines=10 priority=1
CREATE id=r2 owner=bob lines=20 priority=2
REVIEW id=r2 lines=5
BOGUS
CONFLICT id=r2 delta=1
ROLLBACK steps=2
REPORT id=r2
FILTER min_score=0
ROLLBACK steps=2
FILTER min_score=0
EXIT
"""),
    ("22_stress_scale", "stress",
     "60 workspaces and roughly 560 mixed commands at scale.",
     "\n".join(stress_scale()) + "\n"),
    ("23_stress_adversarial_churn", "stress",
     "120 creation cycles with merge, conflict and rollback churn.",
     "\n".join(stress_churn()) + "\n"),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    tags = {}
    for cid, tag, description, body in CASES:
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        tags[tag] = tags.get(tag, 0) + 1
        manifest_cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": DEFAULT_TIMEOUT,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": DEFAULT_TIMEOUT,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases %s" % (len(manifest_cases), sorted(tags.items()))
          )


if __name__ == "__main__":
    main()
