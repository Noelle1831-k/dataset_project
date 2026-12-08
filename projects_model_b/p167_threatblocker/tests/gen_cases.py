"""Deterministic case generator for the ThreatBlocker Model-B cohort."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
CASE_IDS = []


def reg(ident, channel, severity, confidence, nbytes=None):
    """Render a REGISTER line."""
    line = f"REGISTER id={ident} channel={channel} severity={severity} confidence={confidence}"
    if nbytes is not None:
        line += f" bytes={nbytes}"
    return line


def stress_scale():
    """600+ mixed commands over a growing registry."""
    rng = random.Random(7777)
    channels = ["NET", "PROC", "FILE"]
    lines = []
    ids = []
    for i in range(400):
        ident = "sig%04d" % i
        ids.append(ident)
        lines.append(reg(ident, channels[i % 3], rng.randrange(0, 101),
                         rng.randrange(0, 10001), rng.randrange(0, 100000)))
        if i % 4 == 0 and i > 0:
            lines.append(f"UPDATE id={ids[i - 1]} severity={rng.randrange(0, 101)}")
        if i % 9 == 0:
            lines.append(f"CONTAIN id={ident} mode=QUARANTINE")
    for i in range(50):
        lines.append(f"UPDATE id={ids[rng.randrange(0, len(ids))]} confidence={rng.randrange(0, 10001)}")
    for i in range(40):
        lines.append("FILTER sort=%s min_score=%d limit=%d" %
                     (("score", "id", "bytes")[i % 3], rng.randrange(0, 60), rng.randrange(1, 9)))
    for i in range(20):
        lines.append("REPORT" + (" channel=" + channels[i % 3] if i % 2 else ""))
    for i in range(20):
        lines.append(f"ROLLBACK steps={rng.randrange(1, 4)}")
    lines.append("EXIT")
    return lines, "bulk triage: registrations, updates, filters, reports and rollbacks"


def stress_churn():
    """Interleaved create/update/clear/rollback cycles."""
    rng = random.Random(7777)
    channels = ["NET", "PROC", "FILE"]
    lines = []
    ids = []
    for cycle in range(190):
        ident = "churn-%03d" % cycle
        ids.append(ident)
        lines.append(reg(ident, channels[cycle % 3], rng.randrange(10, 101),
                         rng.randrange(1000, 10001), rng.randrange(0, 5000)))
        lines.append(f"UPDATE id={ident} severity={rng.randrange(0, 101)}")
        lines.append(f"CONTAIN id={ident} mode=CLEAR")
        if cycle >= 3 and cycle % 5 == 0:
            lines.append(f"ROLLBACK steps={rng.randrange(1, 3)}")
        if cycle % 7 == 0:
            lines.append("FILTER sort=score limit=5")
        if cycle % 11 == 0:
            lines.append("REPORT")
        if cycle % 13 == 0:
            target = ids[rng.randrange(0, len(ids))]
            lines.append(f"CONTAIN id={target} mode=BLOCK")
        if cycle % 17 == 0:
            lines.append("INSPECT id=" + ids[rng.randrange(0, len(ids))])
    lines.append("FILTER sort=id")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines, "adversarial churn across containment, rollback and query paths"


def threshold_case():
    """Exact policy boundary sweeps."""
    lines = []
    for score in (19, 20, 39, 40, 84, 85):
        ident = "t%02d" % score
        lines.append(reg(ident, "NET", score, 10000))
        lines.append(f"CONTAIN id={ident} mode=BLOCK")
        lines.append(f"CONTAIN id={ident} mode=QUARANTINE")
    lines.append("FILTER sort=id")
    lines.append("REPORT")
    return lines, "exact 20/40/85 boundaries for quarantine, block and auto-block"


def history_cap_case():
    """Overflow the 64 snapshot journal and roll back through it."""
    lines = [reg("h%03d" % i, "PROC", i % 101, 10000) for i in range(70)]
    lines.append("ROLLBACK steps=64")
    lines.append("ROLLBACK steps=1")
    lines.append("REPORT")
    lines.append("FILTER sort=id limit=3")
    return lines, "journal cap of 64 snapshots with stacked rollbacks"


FUNC = [
    ("03_func_register_contain",
     ["REGISTER id=s1 channel=NET severity=70 confidence=9000 bytes=10",
      "REGISTER id=s2 channel=PROC severity=45 confidence=8000 bytes=20",
      "REGISTER id=s3 channel=FILE severity=10 confidence=5000 bytes=30",
      "CONTAIN id=s1 mode=BLOCK",
      "CONTAIN id=s2 mode=QUARANTINE",
      "CONTAIN id=s3 mode=CLEAR",
      "FILTER status=QUARANTINED",
      "FILTER channel=FILE",
      "REPORT"],
     "containment modes and status filters"),
    ("04_func_update_policy",
     ["REGISTER id=u1 channel=NET severity=20 confidence=5000 bytes=7",
      "UPDATE id=u1 confidence=10000",
      "UPDATE id=u1 severity=100",
      "UPDATE id=u1 bytes=1234",
      "INSPECT id=u1",
      "UPDATE id=u1 severity=0",
      "REPORT channel=NET"],
     "auto-block escalation and metric revisions"),
    ("05_func_filter_channels",
     ["REGISTER id=f1 channel=NET severity=99 confidence=10000 bytes=100",
      "REGISTER id=f2 channel=NET severity=5 confidence=10000 bytes=200",
      "REGISTER id=f3 channel=PROC severity=50 confidence=10000 bytes=300",
      "REGISTER id=f4 channel=FILE severity=100 confidence=10000 bytes=400",
      "FILTER channel=NET min_score=10",
      "FILTER channel=NET max_score=10",
      "FILTER min_score=50 max_score=99",
      "FILTER status=BLOCKED"],
     "channel, status and inclusive score windows"),
    ("06_func_sort_ties",
     ["REGISTER id=c3 channel=NET severity=50 confidence=10000 bytes=10",
      "REGISTER id=c1 channel=PROC severity=50 confidence=10000 bytes=10",
      "REGISTER id=c2 channel=FILE severity=50 confidence=10000 bytes=10",
      "FILTER sort=score",
      "FILTER sort=id",
      "FILTER sort=bytes limit=2",
      "FILTER sort=bytes min_score=50"],
     "identical scores resolve by ascending id in every sort mode"),
    ("07_func_rollback_chain",
     ["REGISTER id=r1 channel=NET severity=10 confidence=10000",
      "UPDATE id=r1 severity=50",
      "CONTAIN id=r1 mode=QUARANTINE",
      "UPDATE id=r1 bytes=555",
      "ROLLBACK steps=1",
      "INSPECT id=r1",
      "ROLLBACK steps=2",
      "INSPECT id=r1",
      "ROLLBACK steps=9",
      "REGISTER id=r2 channel=FILE severity=1 confidence=1"],
     "stacked rollbacks restore successive snapshots"),
    ("08_func_inspect_report",
     ["REGISTER id=m1 channel=NET severity=100 confidence=10000 bytes=1",
      "REGISTER id=m2 channel=NET severity=80 confidence=10000 bytes=2",
      "REGISTER id=m3 channel=PROC severity=60 confidence=10000 bytes=3",
      "REGISTER id=m4 channel=FILE severity=40 confidence=10000 bytes=4",
      "REPORT",
      "REPORT channel=PROC",
      "INSPECT id=m3",
      "REPORT channel=FILE"],
     "even-count median, p90 and scoped rollups"),
    ("09_func_leaderboard_limit",
     [reg("L%02d" % i, ("NET", "PROC", "FILE")[i % 3], (i * 13) % 101,
          ((i * 7919) % 10001), i * 10) for i in range(12)] +
     ["FILTER sort=score limit=3",
      "FILTER sort=score limit=0 min_score=40",
      "FILTER sort=bytes limit=4",
      "FILTER sort=id limit=5",
      "REPORT"],
     "top-K leaderboards with fixed limits"),
    ("10_func_state_transitions",
     ["REGISTER id=x1 channel=NET severity=20 confidence=10000",
      "CONTAIN id=x1 mode=QUARANTINE",
      "CONTAIN id=x1 mode=QUARANTINE",
      "CONTAIN id=x1 mode=BLOCK",
      "CONTAIN id=x1 mode=BLOCK",
      "CONTAIN id=x1 mode=CLEAR",
      "CONTAIN id=x1 mode=CLEAR",
      "CONTAIN id=x1 mode=BLOCK",
      "UPDATE id=x1 severity=90",
      "INSPECT id=x1"],
     "legal transitions, repeated-state conflicts and re-blocking"),
    ("11_func_cross_command",
     ["REGISTER id=k1 channel=NET severity=30 confidence=9000 bytes=64",
      "REGISTER id=k2 channel=PROC severity=95 confidence=10000 bytes=83",
      "UPDATE id=k1 severity=70 confidence=10000",
      "REPORT",
      "ROLLBACK steps=1",
      "FILTER min_score=70",
      "INSPECT id=k1",
      "CONTAIN id=k2 mode=CLEAR",
      "REPORT channel=PROC"],
     "state carried across every command family"),
]

BOUNDARY = [
    ("12_edge_empty",
     ["", "   ", "REPORT", "FILTER", "REPORT channel=NET", "FILTER sort=id limit=1",
      "ROLLBACK steps=1", "EXIT"],
     "empty registry queries and a rollback on empty history"),
    ("13_edge_thresholds", None, "policy threshold sweep"),
    ("14_edge_zero_neg_extremes",
     ["REGISTER id=z0 channel=NET severity=0 confidence=0 bytes=0",
      "REGISTER id=z1 channel=FILE severity=100 confidence=10000 bytes=1000000000",
      "UPDATE id=z1 severity=-1",
      "UPDATE id=z0 confidence=10001",
      "UPDATE id=z0 bytes=1000000001",
      "UPDATE id=z1 severity=100000",
      "CONTAIN id=z0 mode=BLOCK",
      "CONTAIN id=z0 mode=QUARANTINE",
      "INSPECT id=z0",
      "REPORT"],
     "zero, maximum values and negative or oversized arguments"),
    ("15_edge_single_and_ties",
     ["REGISTER id=only channel=PROC severity=33 confidence=10000 bytes=9",
      "REPORT",
      "INSPECT id=only",
      "REGISTER id=tie2 channel=PROC severity=33 confidence=10000 bytes=9",
      "REGISTER id=tie1 channel=PROC severity=33 confidence=10000 bytes=9",
      "REPORT",
      "FILTER sort=score",
      "FILTER sort=bytes"],
     "single-sample and equal-pair median behaviour"),
    ("16_edge_history_cap", None, "snapshot journal cap"),
]

CF = [
    ("17_cf_early_exits",
     ["REGISTER id=e1 channel=NET severity=40 confidence=10000",
      "EXIT",
      "REGISTER id=never channel=NET severity=99 confidence=10000"],
     "EXIT stops the stream before trailing lines"),
    ("18_cf_loop_continue_break",
     ["\t", "register id=c1 channel=net severity=42 confidence=10000",
      "bogus", "REGISTER id=c2 channel=PROC severity=0 confidence=0",
      "   INSPECT id=c1   ",
      "QUIT",
      "FILTER",
      "REPORT channel=BAD",
      "EXIT args=1",
      "REGISTER id=c3 channel=FILE severity=10 confidence=10000"],
     "blank/short-circuit lines continue, QUIT breaks, trailing args rejected"),
]

ERR = [
    ("19_err_syntax_args",
     ["REGISTER", "REGISTER id=a1", "REGISTER id=a1 channel=NET",
      "REGISTER id=a1 channel=NET severity=50",
      "REGISTER id=a1 channel=NET severity=50 confidence=5000 junk",
      "REGISTER id=a1 channel=NET severity=50 confidence=5000 =x",
      "REGISTER id=a1 channel=NET severity=50 confidence=5000 extra=1",
      "REGISTER id=a1 channel=XX severity=50 confidence=5000",
      "REGISTER id=a1 channel=NET severity=abc confidence=5000",
      "REGISTER id=dup channel=NET severity=1 confidence=1",
      "REGISTER id=dup channel=NET severity=1 confidence=1",
      "INSPECT id=ghost", "CONTAIN id=ghost mode=BLOCK", "UPDATE id=ghost severity=3",
      "ROLLBACK steps=0", "ROLLBACK steps=65", "NOPE",
      "REGISTER id=good channel=NET severity=60 confidence=10000 bytes=8",
      "INSPECT id=good"],
     "syntax, range, duplicate and lookup failures with recovery"),
    ("20_err_domain_recovery",
     ["REGISTER id=p1 channel=NET severity=10 confidence=10000",
      "CONTAIN id=p1 mode=BLOCK",
      "CONTAIN id=p1 mode=QUARANTINE",
      "CONTAIN id=p1 mode=BLOCK",
      "CONTAIN id=p1 mode=BLOCK",
      "CONTAIN id=p1 mode=CLEAR",
      "ROLLBACK steps=2",
      "INSPECT id=p1",
      "UPDATE id=p1 severity=100 confidence=10000",
      "CONTAIN id=p1 mode=QUARANTINE",
      "CONTAIN id=p1 mode=BLOCK",
      "CONTAIN id=p1 mode=CLEAR",
      "FILTER sort=id",
      "REPORT"],
     "policy denials and conflicts followed by valid recovery"),
]

STRESS = [("21_stress_scale", stress_scale, "scale run"),
          ("22_stress_adversarial_churn", stress_churn, "churn run")]


def build_cases():
    """Materialise the ordered case list."""
    cases = []
    smoke = [
        ("01_smoke_basic",
         ["REGISTER id=sig-001 channel=NET severity=60 confidence=8000 bytes=512",
          "INSPECT id=sig-001", "REPORT", "EXIT"],
         "single registration, inspection and report"),
        ("02_smoke_workflow",
         ["REGISTER id=a1 channel=NET severity=88 confidence=9700 bytes=2048",
          "REGISTER id=a2 channel=PROC severity=30 confidence=4000",
          "UPDATE id=a2 severity=95 confidence=9900",
          "CONTAIN id=a1 mode=CLEAR",
          "FILTER sort=score",
          "ROLLBACK steps=1",
          "INSPECT id=a2", "EXIT"],
         "register, auto-block, contain, rollback workflow"),
    ]
    for ident, lines, desc in smoke:
        cases.append((ident, "smoke", lines, desc))
    for ident, lines, desc in FUNC:
        cases.append((ident, "functional", lines, desc))
    for ident, lines, desc in BOUNDARY:
        if lines is None:
            if ident == "13_edge_thresholds":
                lines, desc = threshold_case()
            else:
                lines, desc = history_cap_case()
        cases.append((ident, "boundary", lines, desc))
    for ident, lines, desc in CF:
        cases.append((ident, "control_flow", lines, desc))
    for ident, lines, desc in ERR:
        cases.append((ident, "error_handling", lines, desc))
    for ident, factory, desc in STRESS:
        lines, detail = factory()
        cases.append((ident, "stress", lines, desc + ": " + detail))
    return cases


def main():
    """Write .in files plus manifest.json."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest = {"schema_version": "2.0", "task_id": "p167_threatblocker",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for ident, tag, lines, desc in cases:
        payload = "\n".join(lines).rstrip("\n") + "\n"
        (CASES_DIR / f"{ident}.in").write_text(payload, encoding="utf-8")
        manifest["cases"].append({
            "id": ident,
            "tag": tag,
            "in_file": f"cases/{ident}.in",
            "out_file": f"cases/{ident}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({"ok": True, "cases": len(manifest["cases"]),
                      "tags": sorted({c["tag"] for c in manifest["cases"]})}))


if __name__ == "__main__":
    main()
