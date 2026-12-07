"""Deterministic case generator for Knowledge Source (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def case(case_id, tag, description, lines):
    body = "\n".join(lines).rstrip() + "\n"
    (CASES / f"{case_id}.in").write_text(body)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def functional_cases():
    lines = [
        "REGISTER id=ALPHA title=Almanac category=Science pages=120 quality=900",
        "REGISTER id=BETA title=Atlas category=Geography pages=80 quality=700",
        "HIGHLIGHT id=ALPHA start=10 end=30",
        "SEARCH sort=id",
        "REPORT",
        "EXIT",
    ]
    entries = [case("01_smoke_basic", "smoke", "Basic registration, highlight, search, and report", lines)]
    entries.append(case("02_smoke_workflow", "smoke", "Cross-command create/update/remove workflow", [
        "REGISTER id=W1 title=WorldBook category=Reference pages=400 quality=750",
        "REGISTER id=W2 title=Handbook category=Reference pages=200 quality=850",
        "UPDATE id=W1 field=pages value=450",
        "HIGHLIGHT id=W1 start=0 end=45",
        "REMOVE id=W2",
        "SEARCH category=reference sort=pages order=desc",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "QUIT",
    ]))
    entries.append(case("03_func_register", "functional", "Registration invariants and duplicate detection", [
        "REGISTER id=R1 title=Manual category=Engineering pages=1 quality=0",
        "REGISTER id=R2 title=Codex category=History pages=99999 quality=1000",
        "REGISTER id=R3 title=Lexicon category=Language pages=500 quality=500",
        "REGISTER id=R1 title=Manual2 category=Art pages=2 quality=1",
        "SEARCH sort=quality order=desc",
        "EXIT",
    ]))
    entries.append(case("04_func_update", "functional", "Every update field and version progression", [
        "REGISTER id=U1 title=Old category=Draft pages=50 quality=200",
        "UPDATE id=U1 field=title value=Revised",
        "UPDATE id=U1 field=category value=Final",
        "UPDATE id=U1 field=pages value=75",
        "UPDATE id=U1 field=quality value=950",
        "HIGHLIGHT id=U1 start=70 end=75",
        "UPDATE id=U1 field=pages value=74",
        "UPDATE id=U1 field=pages value=80",
        "SEARCH id_placeholder=bad",
        "REPORT",
        "EXIT",
    ]))
    entries.append(case("05_func_remove", "functional", "Remove lookup and empty aggregate behavior", [
        "REGISTER id=D1 title=Disposable category=Temp pages=10 quality=100",
        "REGISTER id=D2 title=Keep category=Temp pages=20 quality=200",
        "REMOVE id=D1",
        "SEARCH sort=id",
        "REMOVE id=D1",
        "REMOVE id=D2",
        "SEARCH",
        "REPORT",
        "EXIT",
    ]))
    entries.append(case("06_func_highlight", "functional", "Overlap merging and exact coverage basis points", [
        "REGISTER id=H1 title=Longform category=Science pages=200 quality=800",
        "HIGHLIGHT id=H1 start=0 end=10",
        "HIGHLIGHT id=H1 start=5 end=20",
        "HIGHLIGHT id=H1 start=30 end=40",
        "HIGHLIGHT id=H1 start=35 end=50",
        "HIGHLIGHT id=H1 start=15 end=35",
        "SEARCH sort=id",
        "REPORT",
        "EXIT",
    ]))
    entries.append(case("07_func_search", "functional", "Combined predicates, ordering, and top-K limits", [
        "REGISTER id=A1 title=Alpha category=Science pages=10 quality=100",
        "REGISTER id=A2 title=Beta category=Science pages=20 quality=900",
        "REGISTER id=A3 title=Gamma category=Science pages=30 quality=500",
        "REGISTER id=A4 title=Delta category=History pages=40 quality=700",
        "REGISTER id=A5 title=Epsilon category=History pages=50 quality=300",
        "REGISTER id=A6 title=Zeta category=History pages=60 quality=600",
        "SEARCH category=science min_quality=500 sort=quality order=desc limit=2",
        "SEARCH max_pages=30 sort=pages order=desc limit=3",
        "SEARCH sort=title order=desc limit=4",
        "SEARCH category=missing",
        "EXIT",
    ]))
    entries.append(case("08_func_report", "functional", "Median, p90, means, category tie, and largest source", [
        "REGISTER id=M1 title=One category=Alpha pages=100 quality=1000",
        "HIGHLIGHT id=M1 start=0 end=100",
        "REGISTER id=M2 title=Two category=Beta pages=201 quality=500",
        "HIGHLIGHT id=M2 start=0 end=100",
        "REGISTER id=M3 title=Three category=Alpha pages=302 quality=0",
        "REPORT",
        "SEARCH sort=pages",
        "EXIT",
    ]))
    entries.append(case("09_func_rollback", "functional", "Chained rollback snapshots and destructive remove", [
        "REGISTER id=K1 title=First category=Art pages=100 quality=100",
        "REGISTER id=K2 title=Second category=Art pages=200 quality=200",
        "UPDATE id=K1 field=pages value=150",
        "HIGHLIGHT id=K2 start=0 end=100",
        "REMOVE id=K1",
        "ROLLBACK steps=2",
        "SEARCH sort=pages",
        "ROLLBACK steps=1",
        "SEARCH sort=pages",
        "ROLLBACK steps=9",
        "REPORT",
        "EXIT",
    ]))
    entries.append(case("10_func_tiebreak", "functional", "Multi-key sorting with id tie-breaking", [
        "REGISTER id=T1 title=Same category=Same pages=10 quality=500",
        "REGISTER id=T2 title=Same category=Same pages=10 quality=500",
        "REGISTER id=T3 title=Same category=Same pages=10 quality=500",
        "REGISTER id=T4 title=Aaa category=Same pages=10 quality=500",
        "SEARCH sort=title order=desc",
        "SEARCH sort=quality order=desc",
        "SEARCH sort=category order=asc",
        "SEARCH sort=pages order=desc limit=2",
        "EXIT",
    ]))
    return entries


def boundary_cases():
    entries = [case("11_edge_empty", "boundary", "Blank input, empty report, and empty rollback", [
        "", "   ", "SEARCH", "REPORT", "ROLLBACK steps=1", "ROLLBACK steps=0", "EXIT",
    ])]
    entries.append(case("12_edge_thresholds", "boundary", "Exact minimum and maximum protocol thresholds", [
        "REGISTER id=E1 title=Tiny category=Edge pages=1 quality=0",
        "HIGHLIGHT id=E1 start=0 end=1",
        "REGISTER id=E2 title=Massive category=Edge pages=100000 quality=1000",
        "HIGHLIGHT id=E2 start=99999 end=100000",
        "SEARCH min_quality=0 max_pages=1",
        "SEARCH min_quality=1000 max_pages=100000",
        "UPDATE id=E1 field=quality value=1001",
        "UPDATE id=E2 field=pages value=0",
        "HIGHLIGHT id=E1 start=1 end=1",
        "REPORT",
        "EXIT",
    ]))
    entries.append(case("13_edge_zero_neg_extremes", "boundary", "Zero, signed, and extreme scalar handling", [
        "REGISTER id=Z1 title=Zero category=Edge pages=0 quality=0",
        "REGISTER id=Z2 title=Neg category=Edge pages=-1 quality=-1",
        "REGISTER id=Z3 title=Big category=Edge pages=100001 quality=1001",
        "REGISTER id=Z4 title=Valid category=Edge pages=1 quality=0",
        "HIGHLIGHT id=Z4 start=-1 end=1",
        "HIGHLIGHT id=Z4 start=0 end=-1",
        "SEARCH max_pages=0",
        "SEARCH min_quality=0 sort=id",
        "REPORT",
        "EXIT",
    ]))
    entries.append(case("14_edge_single_and_ties", "boundary", "Single-record aggregates and duplicate category ties", [
        "REGISTER id=S1 title=Solo category=Tie pages=7 quality=333",
        "HIGHLIGHT id=S1 start=2 end=5",
        "REPORT",
        "SEARCH sort=title",
        "UPDATE id=S1 field=category value=Other",
        "REPORT",
        "EXIT",
    ]))
    return entries


def control_cases():
    entries = [case("15_cf_early_exits", "control_flow", "EXIT short-circuits all following input", [
        "REGISTER id=C1 title=Before category=Flow pages=10 quality=10",
        "SEARCH sort=id",
        "EXIT",
        "REMOVE id=C1",
        "REPORT",
    ])]
    trailing = []
    for index in range(18):
        trailing.append(f"UPDATE id=N{index:02d} field=pages value={index}")
    trailing.extend([
        "REGISTER id=C2 title=After category=Flow pages=12 quality=20",
        "SEARCH sort=id limit=1",
        "QUIT",
        "REGISTER id=C3 title=Ignored category=Flow pages=1 quality=1",
    ])
    entries.append(case("16_cf_loop_continue_break", "control_flow", "Repeated recoverable errors then clean early exit", trailing))
    return entries


def error_cases():
    entries = [case("17_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys, and unknown verbs", [
        "REGISTER",
        "REGISTER id=S title=T category=C pages",
        "REGISTER id=S title=T category=C pages=10 quality=1 extra=2",
        "REGISTER id=S id=S title=T category=C pages=10 quality=1",
        "REPORT extra=1",
        "NOPE arg=1",
        "REGISTER id=S1 title=OK category=Good pages=x quality=1",
        "UPDATE id=S1 field=pages value=+7",
        "REGISTER id=S1 title=Good category=Good pages=10 quality=10",
        "REPORT",
        "EXIT",
    ])]
    entries.append(case("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery", [
        "REGISTER id=Q1 title=First category=Good pages=10 quality=100",
        "REGISTER id=Q1 title=Duplicate category=Good pages=10 quality=100",
        "UPDATE id=Q1 field=quality value=1001",
        "UPDATE id=Q1 field=unknown value=1",
        "UPDATE id=Q1 field=pages value=-1",
        "UPDATE id=Q9 field=pages value=2",
        "REMOVE id=Q9",
        "HIGHLIGHT id=Q1 start=9 end=11",
        "ROLLBACK steps=2",
        "ROLLBACK steps=0",
        "SEARCH sort=id",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "EXIT",
    ]))
    return entries


def stress_cases():
    lines = []
    for index in range(60):
        pages = 50 + (index * 37) % 950
        quality = (index * 71) % 1001
        lines.append(f"REGISTER id=S{index:03d} title=Book{index:03d} category=Cat{index % 7} pages={pages} quality={quality}")
    for index in range(120):
        ident = f"S{RNG.randrange(60):03d}"
        field = "pages" if index % 3 else "quality"
        value = RNG.randrange(50, 1001) if field == "pages" else RNG.randrange(0, 1001)
        lines.append(f"UPDATE id={ident} field={field} value={value}")
    for index in range(120):
        ident = f"S{RNG.randrange(60):03d}"
        start = RNG.randrange(0, 30)
        lines.append(f"HIGHLIGHT id={ident} start={start} end={start + 10}")
    for index in range(180):
        category = f"cat{RNG.randrange(0, 8)}"
        quality = RNG.randrange(0, 1001)
        pages = RNG.randrange(50, 1001)
        lines.append(f"SEARCH category={category} min_quality={quality} max_pages={pages} sort=quality order=desc limit=5")
    lines.extend(["REPORT"] * 20)
    lines.extend(["ROLLBACK steps=1"] * 20)
    lines.append("EXIT")
    return [case("19_stress_scale", "stress", "520 deterministic commands over sixty sources", lines)]


def adversarial_cases():
    lines = []
    for index in range(40):
        lines.append(f"REGISTER id=X{index:03d} title=Churn{index:03d} category=Group{index % 5} pages=100 quality={index * 20}")
    for index in range(520):
        ident = f"X{RNG.randrange(40):03d}"
        phase = index % 6
        if phase == 0:
            lines.append(f"UPDATE id={ident} field=quality value={RNG.randrange(0, 1001)}")
        elif phase == 1:
            lines.append(f"HIGHLIGHT id={ident} start=0 end=10")
        elif phase == 2:
            lines.append(f"REMOVE id={ident}")
        elif phase == 3:
            lines.append("ROLLBACK steps=1")
        elif phase == 4:
            lines.append(f"SEARCH category=group{index % 5} sort=id limit=3")
        else:
            lines.append(f"UPDATE id={ident} field=pages value={100 + index % 300}")
    lines = lines[:580]
    lines.append("SEARCH sort=quality order=desc limit=5")
    lines.append("REPORT")
    lines.append("EXIT")
    return [case("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles", lines)]


def main():
    entries = []
    entries.extend(functional_cases())
    entries.extend(boundary_cases())
    entries.extend(control_cases())
    entries.extend(error_cases())
    entries.extend(stress_cases())
    entries.extend(adversarial_cases())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p368_knowledge_source",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "tests" / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
