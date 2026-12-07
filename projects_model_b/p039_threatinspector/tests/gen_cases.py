#!/usr/bin/env python3
"""Deterministically generate the ThreatInspector conformance corpus."""

import json
import random
from pathlib import Path

SEED = 7777
BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def record(case_id, tag, text, description, timeout=2000):
    body = text.strip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


def stress_one():
    rng = random.Random(SEED)
    lines = []
    existing = []
    for i in range(80):
        rid = "r%03d" % i
        existing.append(rid)
        score = (i * 137 + 41) % 10001
        verdict = ("CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE")[i % 4]
        lines.append("REGISTER id=%s name=scan%02d.bin kind=%s score=%d verdict=%s"
                     % (rid, i, ("FILE", "APP", "PROCESS")[i % 3], score, verdict))
    for i in range(520):
        action = rng.randint(0, 99)
        if action < 31:
            rid = "x%03d" % i
            existing.append(rid)
            score = (i * 83 + 17) % 10001
            verdict = ("CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE")[i % 4]
            lines.append("REGISTER id=%s name=batch%03d.dat kind=%s score=%d verdict=%s"
                         % (rid, i, ("APP", "FILE", "PROCESS")[(i + 1) % 3], score, verdict))
        elif action < 58:
            rid = existing[rng.randint(0, len(existing) - 1)]
            score = rng.randint(0, 10000)
            if i % 3 == 0:
                lines.append("UPDATE id=%s score=%d" % (rid, score))
            else:
                verdict = ("CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE")[i % 4]
                lines.append("UPDATE id=%s score=%d verdict=%s" % (rid, score, verdict))
        elif action < 68:
            lines.append("REMOVE id=%s" % existing[rng.randint(0, len(existing) - 1)])
        elif action < 82:
            lines.append("FILTER kind=%s min=%d max=%d sort=score order=desc limit=6"
                         % (("FILE", "APP", "PROCESS")[i % 3], i % 4000, 6000 + i % 4000))
        elif action < 90:
            lines.append("LEADERBOARD k=%d kind=%s"
                         % (1 + i % 12, ("FILE", "APP", "PROCESS")[i % 3]))
        elif action < 97:
            lines.append("REPORT")
        else:
            lines.append("ROLLBACK n=%d" % (1 + i % 3))
    lines.extend(("REPORT", "EXIT"))
    return "\n".join(lines)


def stress_two():
    rng = random.Random(SEED)
    lines = []
    active = []
    for i in range(40):
        rid = "c%03d" % i
        active.append(rid)
        score = (i * 251) % 10001
        verdict = ("SUSPECT", "CLEAN", "RANSOMWARE", "MALWARE")[i % 4]
        lines.append("REGISTER id=%s name=churn%02d.sys kind=%s score=%d verdict=%s"
                     % (rid, i, ("PROCESS", "APP", "FILE")[i % 3], score, verdict))
    for i in range(560):
        action = rng.randint(0, 99)
        if action < 24:
            rid = "n%03d" % i
            active.append(rid)
            lines.append("REGISTER id=%s name=new%03d.tmp kind=%s score=%d verdict=%s"
                         % (rid, i, ("FILE", "APP", "PROCESS")[i % 3],
                            rng.randint(0, 10000),
                            ("MALWARE", "SUSPECT", "CLEAN", "RANSOMWARE")[i % 4]))
        elif action < 49:
            rid = active[rng.randint(0, len(active) - 1)]
            lines.append("UPDATE id=%s score=%d verdict=%s"
                         % (rid, rng.randint(0, 10000),
                            ("CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE")[i % 4]))
        elif action < 64:
            rid = active[rng.randint(0, len(active) - 1)]
            lines.append("REMOVE id=%s" % rid)
        elif action < 79:
            lines.append("ROLLBACK n=%d" % (1 + rng.randint(0, 2)))
        elif action < 91:
            lines.append("FILTER min=%d max=%d sort=%s order=%s limit=%d"
                         % (rng.randint(0, 3000), rng.randint(7000, 10000),
                            ("score", "id", "name")[i % 3],
                            ("asc", "desc")[i % 2], 1 + i % 7))
        else:
            lines.append("LEADERBOARD k=%d" % (1 + i % 10))
    lines.extend(("FILTER sort=score order=desc limit=10", "REPORT", "QUIT"))
    return "\n".join(lines)


def build_cases():
    cases = []
    cases.append(record("01_smoke_basic", "smoke",
        """
REGISTER id=t1 name=invoice.pdf kind=FILE score=1500 verdict=CLEAN
REGISTER id=t2 name=chat.exe kind=APP score=6200 verdict=SUSPECT
REPORT
FILTER sort=score order=desc
LEADERBOARD k=2
EXIT
""", "Basic registration, report, filter, and rank flow."))
    cases.append(record("02_smoke_workflow", "smoke",
        """
REGISTER id=a1 name=alpha.doc kind=FILE score=1200 verdict=CLEAN
REGISTER id=a2 name=beta.dll kind=APP score=7100 verdict=MALWARE
UPDATE id=a2 score=8300
REMOVE id=a1
FILTER
ROLLBACK n=1
REPORT
QUIT
""", "Stateful create-update-remove-rollback-report workflow."))
    cases.append(record("03_func_register_triage", "functional",
        """
REGISTER id=low name=clean.dat kind=FILE score=0
REGISTER id=guard name=pup.exe kind=APP score=1999 verdict=SUSPECT
REGISTER id=high name=lock.exe kind=PROCESS score=5000 verdict=MALWARE
REGISTER id=crit name=ransom.bin kind=FILE score=10000 verdict=RANSOMWARE
FILTER sort=score order=desc
REPORT
EXIT
""", "Every band boundary and triage action are emitted."))
    cases.append(record("04_func_update_policy", "functional",
        """
REGISTER id=u1 name=mod.bin kind=FILE score=3000 verdict=SUSPECT
UPDATE id=u1 score=8200
UPDATE id=u1 verdict=RANSOMWARE
UPDATE id=u1 score=1000 verdict=CLEAN
FILTER id_placeholder=ignored
UPDATE id=u1
UPDATE id=u1 score=5000
REPORT
EXIT
""".replace("FILTER id_placeholder=ignored\n", "FILTER sort=id\n"),
        "Partial updates, policy action changes, and missing-field guard."))
    cases.append(record("05_func_remove_lookup", "functional",
        """
REGISTER id=d1 name=one.sys kind=PROCESS score=400 verdict=CLEAN
REGISTER id=d2 name=two.sys kind=PROCESS score=9400 verdict=RANSOMWARE
REMOVE id=d1
REMOVE id=d1
UPDATE id=d1 score=1
FILTER kind=PROCESS
LEADERBOARD k=3
REPORT
EXIT
""", "Deletion, duplicate deletion failure, and stale-id recovery."))
    cases.append(record("06_func_rollback_chain", "functional",
        """
REGISTER id=b1 name=base.one kind=FILE score=1000
REGISTER id=b2 name=base.two kind=APP score=2000
UPDATE id=b1 score=9000
UPDATE id=b2 verdict=MALWARE
REMOVE id=b1
FILTER sort=id
ROLLBACK n=2
FILTER sort=id
ROLLBACK n=3
FILTER
REPORT
ROLLBACK n=1
EXIT
""", "Nested rollback chain crossing registers, updates, and removal."))
    cases.append(record("07_func_filter_predicates", "functional",
        """
REGISTER id=f1 name=alpha.bin kind=FILE score=1200 verdict=CLEAN
REGISTER id=f2 name=beta.exe kind=APP score=4800 verdict=SUSPECT
REGISTER id=f3 name=gamma.dll kind=APP score=7600 verdict=MALWARE
REGISTER id=f4 name=delta.tmp kind=FILE score=9100 verdict=MALWARE
REGISTER id=f5 name=omega.sys kind=PROCESS score=10000 verdict=RANSOMWARE
FILTER kind=APP
FILTER kind=APP min=5000 max=8000 sort=name
FILTER verdict=MALWARE sort=score order=asc limit=1
FILTER min=9000 sort=id order=desc
REPORT
EXIT
""", "Conjunctive predicates, ranges, limits, and alternate sorts."))
    cases.append(record("08_func_sort_ties", "functional",
        """
REGISTER id=s1 name=zeta.dat kind=FILE score=7000 verdict=MALWARE
REGISTER id=s2 name=alpha.dat kind=FILE score=7000 verdict=MALWARE
REGISTER id=s3 name=beta.dat kind=FILE score=7000 verdict=MALWARE
REGISTER id=s4 name=omega.exe kind=APP score=7000 verdict=SUSPECT
FILTER sort=score order=desc
FILTER sort=name order=asc
FILTER sort=name order=desc limit=2
FILTER sort=id order=desc
LEADERBOARD k=4
EXIT
""", "Stable id tie-breaks under score, name, and id ordering."))
    cases.append(record("09_func_leaderboard", "functional",
        """
REGISTER id=l1 name=one.exe kind=APP score=9100 verdict=MALWARE
REGISTER id=l2 name=two.exe kind=APP score=9100 verdict=MALWARE
REGISTER id=l3 name=three.exe kind=APP score=8700 verdict=SUSPECT
REGISTER id=l4 name=four.bin kind=FILE score=9900 verdict=RANSOMWARE
REGISTER id=l5 name=five.sys kind=PROCESS score=9400 verdict=MALWARE
LEADERBOARD
LEADERBOARD k=2 kind=APP
LEADERBOARD k=1 kind=FILE
LEADERBOARD k=10 kind=PROCESS
EXIT
""", "Top-K ranking, tie order, and per-kind leaderboards."))
    cases.append(record("10_func_report_stats", "functional",
        """
REGISTER id=m1 name=m1.bin kind=FILE score=100 verdict=CLEAN
REGISTER id=m2 name=m2.bin kind=FILE score=300 verdict=CLEAN
REGISTER id=m3 name=m3.exe kind=APP score=500 verdict=SUSPECT
REGISTER id=m4 name=m4.exe kind=APP score=700 verdict=MALWARE
REGISTER id=m5 name=m5.sys kind=PROCESS score=9000 verdict=RANSOMWARE
UPDATE id=m3 score=801
REPORT
FILTER kind=FILE sort=score
EXIT
""", "Integer mean, lower median, p90, extrema, and grouped counters."))
    cases.append(record("11_edge_empty", "boundary",
        """

   
REPORT
FILTER
LEADERBOARD
ROLLBACK
ROLLBACK n=1
EXIT
""", "Empty-state report, queries, and rollback without history."))
    cases.append(record("12_edge_thresholds", "boundary",
        """
REGISTER id=h0 name=h0 kind=FILE score=0
REGISTER id=h1 name=h1 kind=FILE score=1999
REGISTER id=h2 name=h2 kind=FILE score=2000
REGISTER id=h3 name=h3 kind=FILE score=4999
REGISTER id=h4 name=h4 kind=FILE score=5000
REGISTER id=h5 name=h5 kind=FILE score=7999
REGISTER id=h6 name=h6 kind=FILE score=8000
REGISTER id=h7 name=h7 kind=FILE score=10000
FILTER sort=score order=asc
LEADERBOARD k=8
REPORT
EXIT
""", "Exact score-band threshold sweep including inclusive edges."))
    cases.append(record("13_edge_zero_neg_extremes", "boundary",
        """
REGISTER id=z0 name=zero.bin kind=FILE score=0
REGISTER id=z1 name=zero.bin kind=FILE score=10000 verdict=RANSOMWARE
REGISTER id=z2 name=neg.bin kind=FILE score=-1
REGISTER id=z3 name=big.bin kind=FILE score=10001
REGISTER id=!bad name=x kind=FILE score=1
REGISTER id=z4 name=bad name kind=FILE score=1
REGISTER id=z5 name=x kind=BAD score=1
REGISTER id=z6 name=x kind=FILE score=1 verdict=BAD
FILTER min=-1
FILTER max=10001
FILTER min=9000 max=1000
FILTER limit=0
FILTER limit=101
LEADERBOARD k=0
LEADERBOARD k=21
ROLLBACK n=0
ROLLBACK n=101
UPDATE id=z0 score=10001
REMOVE id=missing
REPORT
EXIT
""", "Zero and maximum scores plus signed, oversized, and range errors."))
    cases.append(record("14_edge_single_and_ties", "boundary",
        """
REGISTER id=one name=only.dat kind=APP score=5000 verdict=SUSPECT
FILTER limit=1
LEADERBOARD k=1
UPDATE id=one score=5000
FILTER min=4999 max=5000
REMOVE id=one
FILTER
LEADERBOARD k=1
REPORT
EXIT
""", "Single-record queries, inclusive range, and empty tie state."))
    cases.append(record("15_cf_early_exits", "control_flow",
        """
REGISTER id=e1 name=early.exe kind=APP score=7777 verdict=MALWARE
FILTER kind=APP
EXIT
REGISTER id=e2 name=ignored.exe kind=APP score=9999
REPORT
""", "EXIT short-circuits the input loop; later commands are ignored."))
    cases.append(record("16_cf_loop_continue_break", "control_flow",
        """

FROBNICATE x=1
REGISTER id=k1 name=loop.one kind=FILE score=10
UPDATE id=k1 score=1999
UPDATE id=k1 score=2000
FILTER min=0 max=2000 sort=id
REMOVE id=k1
ROLLBACK n=1
FILTER
ROLLBACK n=9
REGISTER id=k2 name=loop.two kind=APP score=3333 verdict=SUSPECT
REPORT
QUIT
""", "Blank-line continue, guarded commands, alternating branches, and QUIT."))
    cases.append(record("17_err_syntax_args", "error_handling",
        """
FROB x=1
REGISTER id=x name=a kind=FILE score=100 score
REGISTER id=x id=y name=a kind=FILE score=100
REGISTER id=x name=a kind=FILE score=100 unknown=1
REGISTER id=x kind=FILE score=100
REPORT x=1
UPDATE id=x
REGISTER id=x name=valid.bin kind=FILE score=100
UPDATE id=x verdict=SUSPECT
FILTER limit=0
FILTER sort=score
EXIT trailing=1
""", "Unknown commands, malformed tokens, duplicates, and arity errors."))
    cases.append(record("18_err_domain_recovery", "error_handling",
        """
REGISTER id=r1 name=recover.bin kind=FILE score=6000 verdict=MALWARE
REGISTER id=r1 name=again.bin kind=FILE score=1
UPDATE id=absent score=100
REMOVE id=absent
UPDATE id=r1 score=abc
UPDATE id=r1 score=10001
UPDATE id=r1 verdict=UNKNOWN
REGISTER id=r2 name=bad.id kind=ROOT score=1
ROLLBACK n=5
FILTER kind=APP
UPDATE id=r1 score=9000
REGISTER id=r3 name=recovered.pup kind=PROCESS score=2500 verdict=SUSPECT
REMOVE id=r1
ROLLBACK n=2
FILTER sort=id
REPORT
EXIT
""", "Domain failures followed by successful recovery and rollback."))
    cases.append(record("19_stress_scale", "stress",
        stress_one(), "600+ deterministic mixed commands across a large registry.", 4000))
    cases.append(record("20_stress_adversarial_churn", "stress",
        stress_two(), "600+ interleaved churn, rollback, and query cycles.", 4000))
    return cases


def main():
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p039_threatinspector",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
