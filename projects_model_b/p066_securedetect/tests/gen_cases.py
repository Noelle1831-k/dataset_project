"""Generate the deterministic 20-case SecureDetect semantic suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CATEGORIES = ["MALWARE", "PHISH", "INTRUSION", "EXFIL", "ANOMALY"]
SOURCES = ["gateway", "endpoint", "dns", "flow", "auth"]
STATUSES = ["OPEN", "MITIGATED", "IGNORED"]


def registration(ident, category, severity, confidence, source, status="OPEN"):
    """Format one valid register command."""
    return f"REGISTER id={ident} category={category} severity={severity} confidence={confidence} source={source} status={status}"


def base_records():
    """A compact fixture exercising alerts, ties and statuses."""
    return [
        registration("T-A", "MALWARE", 5, 4000, "gateway", "OPEN"),
        registration("T-B", "PHISH", 4, 3500, "dns", "MITIGATED"),
        registration("T-C", "INTRUSION", 3, 10000, "flow", "OPEN"),
        registration("T-D", "MALWARE", 2, 1000, "endpoint", "IGNORED"),
        registration("T-E", "ANOMALY", 5, 4000, "auth", "OPEN"),
    ]


def functional_filter():
    return base_records() + [
        "FILTER category=MALWARE",
        "FILTER status=OPEN",
        "FILTER severity=5",
        "FILTER source=gateway",
        "FILTER field=alert value=1",
        "FILTER min_score=10000 max_score=12000",
        "FILTER category=MALWARE status=OPEN min_score=12000",
        "FILTER field=status value=MITIGATED",
        "FILTER min_score=20000",
        "INSPECT id=T-D",
    ]


def functional_leaderboard():
    return base_records() + [
        "LEADERBOARD n=2",
        "LEADERBOARD n=5 status=OPEN",
        "LEADERBOARD n=3 category=MALWARE",
        "LEADERBOARD n=99",
        "UPDATE id=T-D field=confidence value=9999",
        "UPDATE id=T-D field=severity value=5",
        "LEADERBOARD n=2",
        "REMOVE id=T-A",
        "LEADERBOARD n=2",
    ]


def functional_report():
    records = base_records() + [
        "UPDATE id=T-B field=status value=IGNORED",
        "UPDATE id=T-C field=confidence value=7001",
        "REMOVE id=T-D",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "ROLLBACK steps=3",
        "REPORT",
    ]
    return records


def functional_rollback():
    return ["REGISTER id=R-1 category=MALWARE severity=4 confidence=8000 source=gateway"] + [
        "UPDATE id=R-1 field=severity value=5",
        "UPDATE id=R-1 field=status value=MITIGATED",
        "REMOVE id=R-1",
        "INSPECT id=R-1",
        "ROLLBACK steps=1",
        "INSPECT id=R-1",
        "ROLLBACK steps=2",
        "REPORT",
        "ROLLBACK steps=4",
        "ROLLBACK steps=0",
        "REPORT",
    ]


def stress_scale():
    lines = []
    live = []
    for index in range(60):
        ident = f"S-{1000 + index}"
        lines.append(registration(ident, CATEGORIES[index % 5], 1 + index % 5,
                                  RNG.randrange(0, 10001), SOURCES[index % 5],
                                  STATUSES[index % 3]))
        live.append(ident)
    next_ident = 2000
    for step in range(540):
        roll = RNG.randrange(100)
        if roll < 34:
            ident = RNG.choice(live)
            field = RNG.choice(["severity", "confidence", "status", "category", "source"])
            if field == "severity":
                value = 1 + RNG.randrange(5)
            elif field == "confidence":
                value = RNG.randrange(0, 10001)
            elif field == "status":
                value = RNG.choice(STATUSES)
            elif field == "category":
                value = RNG.choice(CATEGORIES)
            else:
                value = RNG.choice(SOURCES)
            lines.append(f"UPDATE id={ident} field={field} value={value}")
        elif roll < 57:
            mode = RNG.randrange(5)
            if mode == 0:
                lines.append("FILTER category=" + RNG.choice(CATEGORIES))
            elif mode == 1:
                lines.append("FILTER status=" + RNG.choice(STATUSES))
            elif mode == 2:
                lines.append("FILTER min_score=" + str(RNG.randrange(0, 15001)))
            elif mode == 3:
                lines.append("FILTER field=alert value=" + str(RNG.randrange(2)))
            else:
                lines.append("FILTER severity=" + str(1 + RNG.randrange(5)))
        elif roll < 72:
            lines.append("LEADERBOARD n=" + str(1 + RNG.randrange(8)))
        elif roll < 82:
            lines.append("INSPECT id=" + RNG.choice(live))
        elif roll < 88 and live:
            ident = RNG.choice(live)
            lines.append("REMOVE id=" + ident)
            live.remove(ident)
        elif roll < 94:
            lines.append("REPORT")
        else:
            ident = f"S-{next_ident}"
            next_ident += 1
            lines.append(registration(ident, CATEGORIES[step % 5], 1 + step % 5,
                                      RNG.randrange(0, 10001), SOURCES[step % 5]))
            live.append(ident)
    lines.extend(["REPORT", "LEADERBOARD n=5", "FILTER min_score=12000", "EXIT"])
    return lines


def stress_churn():
    lines = []
    for cycle in range(18):
        ident = f"C-{cycle}"
        lines.append(registration(ident, CATEGORIES[cycle % 5], 2 + cycle % 4,
                                  1000 + cycle * 137, SOURCES[cycle % 5]))
        lines.append(f"UPDATE id={ident} field=confidence value={cycle * 499 % 10001}")
        lines.append(f"FILTER category={CATEGORIES[cycle % 5]}")
        lines.append(f"LEADERBOARD n=3 status=OPEN")
        if cycle % 3 == 1:
            lines.append(f"REMOVE id={ident}")
            lines.append(f"INSPECT id={ident}")
            lines.append("ROLLBACK steps=2")
        elif cycle % 3 == 2:
            lines.append(f"UPDATE id={ident} field=status value=MITIGATED")
            lines.append("ROLLBACK steps=1")
            lines.append(f"INSPECT id={ident}")
        else:
            lines.append("REPORT")
            lines.append("ROLLBACK steps=0")
    lines.extend(["REPORT", "LEADERBOARD n=10", "FILTER status=OPEN", "EXIT"])
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Register, inspect and report one threat.",
     ["REGISTER id=T-1 category=MALWARE severity=5 confidence=9000 source=gateway", "INSPECT id=T-1", "REPORT", "EXIT"]),
    ("02_smoke_workflow", "smoke", "Cross-command workflow with update, filter and leaderboard.",
     ["REGISTER id=A-1 category=PHISH severity=2 confidence=5000 source=dns"] +
     ["REGISTER id=A-2 category=PHISH severity=4 confidence=8001 source=dns",
      "UPDATE id=A-1 field=severity value=5", "FILTER category=PHISH", "LEADERBOARD n=2", "REPORT", "EXIT"]),
    ("03_func_register", "functional", "Registration variants, statuses and alert scores.",
     ["REGISTER id=R-1 category=MALWARE severity=1 confidence=0 source=flow",
      "REGISTER id=R-2 category=PHISH severity=5 confidence=9999 source=DNS status=mitigated",
      "REGISTER id=R-3 category=EXFIL severity=3 confidence=1 source=endpoint status=IGNORED",
      "INSPECT id=R-1", "INSPECT id=R-2", "INSPECT id=R-3"]),
    ("04_func_update", "functional", "Every mutable field and score recomputation.",
     ["REGISTER id=U-1 category=ANOMALY severity=1 confidence=100 source=auth"] +
     ["UPDATE id=U-1 field=category value=malware", "UPDATE id=U-1 field=severity value=5",
      "UPDATE id=U-1 field=confidence value=10000", "UPDATE id=U-1 field=source value=GATEWAY",
      "UPDATE id=U-1 field=status value=MITIGATED", "INSPECT id=U-1", "UPDATE id=u-1 field=status value=OPEN"]),
    ("05_func_remove", "functional", "Removal affects filters, counts and revisions.",
     base_records() + ["REMOVE id=T-C", "FILTER status=OPEN", "REPORT", "INSPECT id=T-C", "REMOVE id=T-C"]),
    ("06_func_filter", "functional", "All conjunctive filter branches and ranges.", functional_filter()),
    ("07_func_leaderboard", "functional", "Top-K ranking, tie-breaks and filtering.", functional_leaderboard()),
    ("08_func_report", "functional", "Statistics before and after chained rollback.", functional_report()),
    ("09_func_rollback", "functional", "Rollback chain restores revisions and records.", functional_rollback()),
    ("10_func_inspect", "functional", "Inspection of sparse and tie-scored records.",
     base_records() + ["INSPECT id=T-A", "INSPECT id=T-C", "INSPECT id=T-E", "REPORT"]),
    ("11_edge_empty", "boundary", "Empty repository aggregates and no-op rollback.",
     ["", "   ", "REPORT", "FILTER", "LEADERBOARD n=1", "ROLLBACK steps=0", "FILTER min_score=0", "EXIT"]),
    ("12_edge_thresholds", "boundary", "Exact alert boundary and inclusive ranges.",
     ["REGISTER id=B-1 category=MALWARE severity=5 confidence=3998 source=a",
      "REGISTER id=B-2 category=MALWARE severity=5 confidence=3999 source=b",
      "REGISTER id=B-3 category=MALWARE severity=5 confidence=4000 source=c",
      "REGISTER id=B-4 category=MALWARE severity=5 confidence=4001 source=d",
      "INSPECT id=B-1", "INSPECT id=B-2", "INSPECT id=B-3", "INSPECT id=B-4",
      "FILTER field=alert value=0", "FILTER field=alert value=1", "FILTER min_score=12000 max_score=12000",
      "FILTER min_score=11999 max_score=12001", "REPORT"]),
    ("13_edge_zero_neg_extremes", "boundary", "Zero confidence, maxima and signed bound rejection.",
     ["REGISTER id=Z-0 category=EXFIL severity=1 confidence=0 source=zero",
      "REGISTER id=Z-MAX category=EXFIL severity=5 confidence=10000 source=max",
      "UPDATE id=Z-0 field=severity value=0", "UPDATE id=Z-0 field=confidence value=-1",
      "UPDATE id=Z-MAX field=confidence value=10001", "FILTER min_score=-1", "FILTER max_score=99999",
      "INSPECT id=Z-MAX", "REPORT", "ROLLBACK steps=-1"]),
    ("14_edge_single_and_ties", "boundary", "Single record, duplicate keys and score ties.",
     ["REGISTER id=SINGLE category=PHISH severity=2 confidence=0 source=one"] +
     ["INSPECT id=SINGLE", "LEADERBOARD n=1", "ROLLBACK steps=1", "REPORT", "INSPECT id=SINGLE",
      "REGISTER id=TIE-B category=PHISH severity=4 confidence=4000 source=two",
      "REGISTER id=TIE-A category=PHISH severity=4 confidence=4000 source=two",
      "REGISTER id=TIE-B category=INTRUSION severity=1 confidence=0 source=dup",
      "LEADERBOARD n=9", "FILTER min_score=10000"]),
    ("15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit the line loop.",
     ["REGISTER id=E-1 category=ANOMALY severity=3 confidence=5000 source=a",
      "REPORT", "EXIT", "REGISTER id=E-2 category=ANOMALY severity=5 confidence=10000 source=b",
      "INSPECT id=E-1", "QUIT"]),
    ("16_cf_loop_continue_break", "control_flow", "Alternating predicates and recovery guards.",
     ["REGISTER id=L-1 category=MALWARE severity=1 confidence=1 source=a",
      "FILTER category=MALWARE", "FILTER category=PHISH", "FILTER min_score=0",
      "FILTER min_score=99999", "UPDATE id=L-1 field=status value=IGNORED",
      "FILTER status=IGNORED", "UPDATE id=L-1 field=status value=OPEN",
      "FILTER status=OPEN", "FILTER severity=1", "FILTER severity=5",
      "LEADERBOARD n=1", "LEADERBOARD n=2 status=OPEN", "REPORT", "QUIT"]),
    ("17_err_syntax_args", "error_handling", "Bad syntax, keys, duplicates and bounds recover.",
     ["BOGUS", "REGISTER id", "REGISTER id=X category=A severity=1 confidence=2 source=s status=OPEN extra=1",
      "REGISTER id=X id=Y category=A severity=1 confidence=2 source=s",
      "REGISTER category=A severity=1 confidence=2 source=s",
      "REGISTER id=X category=A severity=one confidence=2 source=s",
      "REGISTER id=X category=A severity=9 confidence=2 source=s",
      "REGISTER id=X category=A severity=1 confidence=10001 source=s",
      "REGISTER id=X category=A severity=1 confidence=2 source=s",
      "INSPECT id=X", "REPORT", "ROLLBACK steps=999"]),
    ("18_err_domain_recovery", "error_handling", "Domain conflicts followed by successful recovery.",
     ["REGISTER id=D-1 category=PHISH severity=2 confidence=3000 source=dns",
      "REGISTER id=D-1 category=MALWARE severity=5 confidence=9000 source=flow",
      "UPDATE id=D-1 field=status value=BROKEN", "UPDATE id=D-1 field=owner value=analyst",
      "UPDATE id=NOPE field=severity value=2", "REMOVE id=NOPE", "INSPECT id=NOPE",
      "UPDATE id=D-1 field=status value=MITIGATED", "INSPECT id=D-1",
      "FILTER field=category value=PHISH category=MALWARE", "ROLLBACK steps=1",
      "REPORT", "INSPECT id=D-1"]),
    ("19_stress_scale", "stress", "Large deterministic mixed workload.", stress_scale()),
    ("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.", stress_churn()),
]


def main():
    """Write all input fixtures and the v2 manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, lines in CASES:
        path = CASES_DIR / f"{case_id}.in"
        text = "\n".join(lines)
        if text:
            text += "\n"
        path.write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p066_securedetect",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
