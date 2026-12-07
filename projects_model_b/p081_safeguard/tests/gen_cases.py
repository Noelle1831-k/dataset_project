"""Deterministic SafeGuard case generator (seed 7777) writing .in files + manifest."""

import json
import os
import random

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASEDIR = os.path.join(BASE, "tests", "cases")
TYPES = ("laptop", "mobile", "server")
CASES = []


def emit(cid, tag, desc, lines):
    """Write one .in file and register its manifest entry."""
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(os.path.join(CASEDIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(body)
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )


emit(
    "01_smoke_basic",
    "smoke",
    "Three enrollments, one update, one threat and a ranked report.",
    [
        "ENROLL id=lap01 type=laptop posture=88",
        "ENROLL id=mob01 type=mobile posture=62",
        "ENROLL id=srv01 type=server posture=41",
        "UPDATE id=lap01 posture=95",
        "THREAT id=srv01 sev=4",
        "SCAN id=srv01 depth=2",
        "RANK k=3",
        "REPORT",
        "EXIT",
    ],
)

emit(
    "02_smoke_workflow",
    "smoke",
    "Enroll, mutate, rank, rollback two snapshots and re-enroll over a stale id.",
    [
        "ENROLL id=w1 type=laptop posture=70",
        "ENROLL id=w2 type=mobile posture=55",
        "THREAT id=w1 sev=3",
        "UPDATE id=w2 posture=80",
        "SCAN id=w1 depth=1",
        "RANK k=2",
        "ROLLBACK steps=2",
        "REPORT",
        "ENROLL id=w1 type=laptop posture=20",
        "RANK k=5",
        "REPORT",
        "QUIT",
    ],
)

emit(
    "03_func_enroll_lifecycle",
    "functional",
    "All device types, duplicate id rejection and mixed mutation ordering.",
    [
        "ENROLL id=f1 type=laptop posture=90",
        "ENROLL id=f2 type=mobile posture=45",
        "ENROLL id=f3 type=server posture=12",
        "ENROLL id=f1 type=mobile posture=30",
        "ENROLL id=f2 type=tablet posture=30",
        "UPDATE id=f3 posture=60",
        "THREAT id=f3 sev=2",
        "THREAT id=f2 sev=1",
        "RANK k=10",
        "REPORT",
    ],
)

emit(
    "04_func_posture_risk_math",
    "functional",
    "Posture sweeps 100 -> 0 -> 50 and threat penalty accumulation.",
    [
        "ENROLL id=u1 type=laptop posture=100",
        "SCAN id=u1 depth=1",
        "UPDATE id=u1 posture=0",
        "SCAN id=u1 depth=1",
        "UPDATE id=u1 posture=50",
        "THREAT id=u1 sev=1",
        "SCAN id=u1 depth=2",
        "THREAT id=u1 sev=2",
        "REPORT",
    ],
)

emit(
    "05_func_threat_quarantine",
    "functional",
    "Repeated severe threats push risk past the quarantine line and flip blocked.",
    [
        "ENROLL id=q1 type=server posture=60",
        "THREAT id=q1 sev=5",
        "RANK k=1",
        "THREAT id=q1 sev=5",
        "THREAT id=q1 sev=5",
        "RANK k=1",
        "REPORT",
        "SCAN id=q1 depth=2",
        "EXIT",
    ],
)

emit(
    "06_func_scan_depths",
    "functional",
    "Depth 1/2/3 exposure and coverage arithmetic for two devices.",
    [
        "ENROLL id=d1 type=mobile posture=80",
        "ENROLL id=d2 type=server posture=25",
        "THREAT id=d2 sev=3",
        "SCAN id=d1 depth=1",
        "SCAN id=d1 depth=2",
        "SCAN id=d1 depth=3",
        "SCAN id=d2 depth=1",
        "SCAN id=d2 depth=2",
        "SCAN id=d2 depth=3",
    ],
)

emit(
    "07_func_rank_filters",
    "functional",
    "Predicate combinations over type, minposture and maxrisk plus empty boards.",
    [
        "ENROLL id=r1 type=laptop posture=90",
        "ENROLL id=r2 type=laptop posture=30",
        "ENROLL id=r3 type=mobile posture=65",
        "ENROLL id=r4 type=server posture=10",
        "ENROLL id=r5 type=mobile posture=55",
        "RANK k=10 type=laptop",
        "RANK k=10 minposture=60",
        "RANK k=10 maxrisk=2000",
        "RANK k=10 type=server minposture=50",
        "RANK k=10 type=mobile maxrisk=3000",
        "RANK k=2 type=laptop minposture=95",
        "REPORT",
    ],
)

emit(
    "08_func_rank_tiebreak",
    "functional",
    "Identical risk values resolved by threat count then identifier ascending.",
    [
        "ENROLL id=b3 type=laptop posture=60",
        "ENROLL id=b1 type=laptop posture=60",
        "ENROLL id=b2 type=laptop posture=60",
        "ENROLL id=a9 type=laptop posture=60",
        "THREAT id=b3 sev=1",
        "THREAT id=b1 sev=2",
        "THREAT id=b1 sev=1",
        "RANK k=10",
        "RANK k=3",
        "RANK k=1",
        "REPORT",
    ],
)

emit(
    "09_func_rollback_chain",
    "functional",
    "Five mutations unwound one and two steps at a time until the journal empties.",
    [
        "ENROLL id=j1 type=server posture=70",
        "THREAT id=j1 sev=2",
        "UPDATE id=j1 posture=40",
        "THREAT id=j1 sev=4",
        "ENROLL id=j2 type=mobile posture=20",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=2",
        "RANK k=10",
        "REPORT",
        "ROLLBACK steps=1",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=1",
    ],
)

emit(
    "10_func_report_math",
    "functional",
    "Mean, lower-middle median, max and nearest-rank p90 over an odd population.",
    [
        "ENROLL id=m1 type=laptop posture=100",
        "ENROLL id=m2 type=laptop posture=80",
        "ENROLL id=m3 type=laptop posture=60",
        "ENROLL id=m4 type=laptop posture=40",
        "ENROLL id=m5 type=laptop posture=20",
        "THREAT id=m5 sev=1",
        "THREAT id=m3 sev=3",
        "REPORT",
        "UPDATE id=m2 posture=0",
        "REPORT",
        "RANK k=3",
    ],
)

emit(
    "11_edge_empty",
    "boundary",
    "Blank lines and empty-state queries before any device exists.",
    [
        "",
        "   ",
        "REPORT",
        "RANK",
        "RANK k=50",
        "RANK type=server",
        "ROLLBACK steps=1",
        "",
        "SCAN id=none depth=1",
        "UPDATE id=none posture=1",
        "THREAT id=none sev=1",
        "REPORT",
    ],
)

emit(
    "12_edge_thresholds",
    "boundary",
    "Exact boundary sweeps for quarantine 7000 and scan exposure 2000/5000.",
    [
        "ENROLL id=t7 type=server posture=30",
        "ENROLL id=t6 type=server posture=38",
        "THREAT id=t6 sev=1",
        "THREAT id=t6 sev=1",
        "THREAT id=t6 sev=1",
        "RANK k=10",
        "THREAT id=t6 sev=1",
        "RANK k=10",
        "ENROLL id=e2 type=laptop posture=80",
        "ENROLL id=e5 type=laptop posture=50",
        "ENROLL id=e4 type=laptop posture=58",
        "THREAT id=e4 sev=1",
        "THREAT id=e4 sev=1",
        "THREAT id=e4 sev=1",
        "SCAN id=e2 depth=3",
        "SCAN id=e2 depth=1",
        "SCAN id=e5 depth=3",
        "SCAN id=e4 depth=3",
        "RANK k=1",
        "RANK k=50",
        "RANK k=0",
        "RANK k=51",
        "RANK minposture=101",
        "RANK maxrisk=10001",
        "SCAN id=e2 depth=0",
        "SCAN id=e2 depth=4",
    ],
)

emit(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero posture, capped penalties and malformed numeric spellings.",
    [
        "ENROLL id=z0 type=server posture=0",
        "THREAT id=z0 sev=5",
        "THREAT id=z0 sev=5",
        "THREAT id=z0 sev=5",
        "THREAT id=z0 sev=5",
        "RANK k=1",
        "REPORT",
        "ENROLL id=z1 type=server posture=-1",
        "ENROLL id=z2 type=server posture=+40",
        "ENROLL id=z3 type=server posture=040",
        "ENROLL id=z4 type=server posture=9999999999",
        "ENROLL id=z5 type=server posture=100",
        "SCAN id=z5 depth=1",
        "RANK k=2",
    ],
)

emit(
    "14_edge_single_and_ties",
    "boundary",
    "One device, k=50 truncation-free board and a four-way risk tie.",
    [
        "ENROLL id=solo type=mobile posture=100",
        "RANK k=50",
        "REPORT",
        "ENROLL id=t1 type=laptop posture=50",
        "ENROLL id=t2 type=laptop posture=50",
        "ENROLL id=t3 type=laptop posture=50",
        "ENROLL id=t4 type=laptop posture=50",
        "THREAT id=t4 sev=1",
        "THREAT id=t4 sev=1",
        "THREAT id=t3 sev=2",
        "RANK k=50",
        "RANK k=50 type=laptop",
        "REPORT",
    ],
)

emit(
    "15_cf_early_exits",
    "control_flow",
    "EXIT terminates mid-stream so the trailing ghost commands never run.",
    [
        "ENROLL id=e1 type=mobile posture=40",
        "REPORT",
        "EXIT",
        "ENROLL id=ghost type=server posture=10",
        "REPORT",
        "RANK k=55",
    ],
)

emit(
    "16_cf_loop_continue_break",
    "control_flow",
    "Errors continue the loop, QUIT breaks it and trailing commands are skipped.",
    [
        "",
        "ENROLL id=c1 type=laptop posture=100",
        "UPDATE id=c1",
        "BOGUS",
        "THREAT id=c1 sev=0",
        "THREAT id=c1 sev=6",
        "THREAT id=c1 sev=one",
        "ROLLBACK steps=0",
        "RANK k=0",
        "THREAT id=c1 sev=2",
        "QUIT",
        "REPORT",
        "RANK k=1",
    ],
)

emit(
    "17_err_syntax_args",
    "error_handling",
    "Token-shape, key-case, enum, numeric and identifier rejections.",
    [
        "ENROLL",
        "ENROLL id",
        "ENROLL id= type=laptop posture=50",
        "ENROLL id=x1 id=x2 type=laptop posture=50",
        "ENROLL id=x1 type=laptop posture=50 extra=7",
        "ENROLL id=x1 TYPE=laptop posture=50",
        "ENROLL id=x1 type=desktop posture=50",
        "ENROLL id=x1 type=Laptop posture=50",
        "ENROLL id=x1 type=laptop posture=101",
        "ENROLL id=x1 type=laptop posture=0x10",
        "ENROLL id=bad!id type=laptop posture=50",
        "ENROLL id=waytoolongidentifier9 type=laptop posture=50",
        "ENROLL id=x1 type=laptop posture=50",
        "THREAT id=absent sev=3",
        "UPDATE id=absent posture=10",
        "SCAN id=absent depth=2",
        "THREAT sev=3",
        "RANK k=abc",
        "RANK minposture=101",
        "ROLLBACK",
        "ROLLBACK steps=101",
        "REPORT x=1",
        "SCAN id=x1 depth=2",
    ],
)

emit(
    "18_err_domain_recovery",
    "error_handling",
    "Every rejected request is followed by a valid command that must still mutate.",
    [
        "ENROLL id=r1 type=laptop posture=101",
        "ENROLL id=r1 type=laptop posture=80",
        "THREAT id=r1 sev=9",
        "THREAT id=r1 sev=5",
        "THREAT id=r2 sev=5",
        "UPDATE id=r1 posture=101",
        "UPDATE id=r1 posture=40",
        "ROLLBACK steps=0",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=9",
        "ROLLBACK steps=2",
        "ENROLL id=r1 type=mobile posture=10",
        "ENROLL id=r1 type=mobile posture=90",
        "ENROLL id=r3 type=server posture=50",
        "SCAN id=r3 depth=3",
        "THREAT id=r3 sev=2",
        "RANK k=2",
        "REPORT",
    ],
)


def gen_scale():
    """700-line deterministic mix of every command."""
    rng = random.Random(7777)
    lines = []
    ids = ["s%02d" % i for i in range(1, 25)]
    for idx, did in enumerate(ids):
        lines.append(
            "ENROLL id=%s type=%s posture=%d" % (did, TYPES[idx % 3], rng.randrange(0, 101))
        )
    for _ in range(676):
        did = ids[rng.randrange(0, len(ids))]
        pick = rng.randrange(0, 100)
        if pick < 30:
            lines.append("UPDATE id=%s posture=%d" % (did, rng.randrange(0, 101)))
        elif pick < 58:
            lines.append("THREAT id=%s sev=%d" % (did, rng.randrange(1, 6)))
        elif pick < 76:
            lines.append("SCAN id=%s depth=%d" % (did, rng.randrange(1, 4)))
        elif pick < 90:
            lines.append("RANK k=%d type=%s" % (rng.randrange(1, 51), TYPES[rng.randrange(0, 3)]))
        elif pick < 96:
            lines.append("REPORT")
        else:
            lines.append("THREAT id=%s sev=%d" % (did, rng.randrange(6, 10)))
    lines.append("EXIT")
    return lines


def gen_churn():
    """500 interleaved create / threat / update / rollback / query cycles."""
    rng = random.Random(7777)
    lines = []
    depth = 0
    for phase in range(25):
        for slot in range(4):
            did = "c%02d_%d" % (phase, slot)
            lines.append(
                "ENROLL id=%s type=%s posture=%d"
                % (did, TYPES[(phase + slot) % 3], rng.randrange(20, 91))
            )
            depth += 1
        for _ in range(8):
            did = "c%02d_%d" % (phase, rng.randrange(0, 4))
            lines.append("THREAT id=%s sev=%d" % (did, rng.randrange(1, 6)))
            depth += 1
        for _ in range(2):
            did = "c%02d_%d" % (phase, rng.randrange(0, 4))
            lines.append("UPDATE id=%s posture=%d" % (did, rng.randrange(0, 101)))
            depth += 1
        steps = rng.randrange(1, 6)
        if depth >= steps:
            lines.append("ROLLBACK steps=%d" % steps)
            depth -= steps
        else:
            lines.append("REPORT")
        for _ in range(2):
            did = "c%02d_%d" % (phase, rng.randrange(0, 4))
            lines.append("SCAN id=%s depth=%d" % (did, rng.randrange(1, 4)))
        lines.append("RANK k=%d" % rng.randrange(1, 21))
        lines.append("THREAT id=c%02d_9 sev=%d" % (phase, rng.randrange(1, 6)))
        lines.append("UPDATE id=c%02d_9 posture=50" % phase)
    lines.append("EXIT")
    return lines


emit("19_stress_scale", "stress", "700 deterministic commands across all seven verbs.",
     gen_scale())
emit("20_stress_adversarial_churn", "stress",
     "500 churn commands mixing enroll, threat, rollback and query cycles.", gen_churn())

with open(os.path.join(BASE, "tests", "manifest.json"), "w", encoding="utf-8") as fh:
    json.dump(
        {
            "schema_version": "2.0",
            "task_id": "p081_safeguard",
            "default_timeout_ms": 2000,
            "float_tol": None,
            "cases": CASES,
        },
        fh,
        indent=1,
    )
    fh.write("\n")

print("generated %d cases" % len(CASES))
