#!/usr/bin/env python3
"""Generate deterministic Model-B medical analyzer cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(7777)
MODALITIES = ("CT", "MR", "XR", "US")
REGIONS = ("HEAD", "CHEST", "ABDOMEN", "PELVIS", "SPINE")
TYPES = ("NODULE", "MASS", "CALC", "FRACTURE", "OPACITY")
CASES_LIST = []


def add_case(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{case_id}.in"
    payload = "\n".join(lines)
    if payload:
        payload += "\n"
    path.write_text(payload, encoding="utf-8")
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(i, modality, region, quality):
    return f"REGISTER id={i} modality={modality} region={region} quality={quality}"


def finding(i, kind, size, confidence):
    return f"FIND id={i} type={kind} size={size} confidence={confidence}"


def build_smoke():
    add_case("01_smoke_basic", "smoke", "Register, inspect, analyze, and report one study.", [
        reg("S1", "CT", "HEAD", 80),
        "INSPECT id=S1",
        finding("S1", "NODULE", 10, 7000),
        "ANALYZE id=S1",
        "REPORT id=S1",
        "EXIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Two studies, filtering, ranking, and rollback.", [
        reg("S2", "MR", "CHEST", 90),
        reg("S3", "XR", "SPINE", 40),
        finding("S2", "MASS", 30, 8800),
        finding("S3", "FRACTURE", 15, 6000),
        "ANALYZE id=S3",
        "FILTER modality=MR",
        "LEADERBOARD top=3",
        "ROLLBACK steps=2",
        "INSPECT id=S2",
        "EXIT",
    ])


def build_functional():
    add_case("03_func_register_inspect", "functional", "Multiple registrations and repository inspection.", [
        reg("S1", "CT", "HEAD", 78),
        reg("S2", "MR", "CHEST", 91),
        reg("S3", "US", "ABDOMEN", 65),
        "INSPECT id=S1",
        "INSPECT id=S2",
        "FILTER",
        "LEADERBOARD top=2",
        "EXIT",
    ])
    add_case("04_func_findings_analyze", "functional", "Several finding types and aggregate scoring.", [
        reg("F1", "CT", "CHEST", 85),
        finding("F1", "NODULE", 12, 8000),
        finding("F1", "MASS", 40, 9300),
        finding("F1", "CALC", 5, 2000),
        "ANALYZE id=F1",
        "INSPECT id=F1",
        "REPORT id=F1",
        "EXIT",
    ])
    add_case("05_func_grade_boundaries", "functional", "Lexical grade sweep across exact score boundaries.", [
        reg("B0", "CT", "HEAD", 49),
        reg("B1", "MR", "HEAD", 80),
        finding("B1", "NODULE", 100, 1250),
        reg("B2", "MR", "HEAD", 80),
        finding("B2", "NODULE", 100, 1255),
        reg("B3", "MR", "HEAD", 80),
        finding("B3", "NODULE", 100, 3750),
        reg("B4", "MR", "HEAD", 80),
        finding("B4", "NODULE", 100, 3755),
        reg("B5", "MR", "HEAD", 80),
        finding("B5", "NODULE", 100, 7500),
        reg("B6", "MR", "HEAD", 80),
        finding("B6", "NODULE", 100, 7505),
        "ANALYZE id=B0", "ANALYZE id=B1", "ANALYZE id=B2", "ANALYZE id=B3",
        "ANALYZE id=B4", "ANALYZE id=B5", "ANALYZE id=B6",
        "FILTER minScore=250 maxScore=750",
        "LEADERBOARD top=7",
        "EXIT",
    ])
    add_case("06_func_report_lifecycle", "functional", "Report state, invalidation, removal, and restore.", [
        reg("R1", "CT", "PELVIS", 70),
        "REPORT id=R1",
        finding("R1", "OPACITY", 22, 4200),
        "REPORT id=R1",
        "ANALYZE id=R1",
        "REPORT id=R1",
        finding("R1", "NODULE", 9, 5100),
        "REPORT id=R1",
        "ANALYZE id=R1",
        "REPORT id=R1",
        "REMOVE id=R1",
        "INSPECT id=R1",
        "ROLLBACK steps=1",
        "INSPECT id=R1",
        "EXIT",
    ])
    add_case("07_func_filter_predicates", "functional", "Combined predicate filtering and empty result.", [
        reg("A1", "CT", "CHEST", 88),
        reg("A2", "CT", "CHEST", 51),
        reg("A3", "MR", "CHEST", 77),
        reg("A4", "CT", "HEAD", 92),
        finding("A1", "NODULE", 20, 6000),
        finding("A2", "MASS", 80, 4000),
        finding("A3", "OPACITY", 30, 9000),
        finding("A4", "CALC", 4, 3000),
        "ANALYZE id=A1", "ANALYZE id=A2", "ANALYZE id=A3",
        "FILTER modality=CT region=CHEST",
        "FILTER modality=CT region=CHEST status=ANALYZED",
        "FILTER minScore=500 maxScore=1500",
        "FILTER modality=US",
        "EXIT",
    ])
    add_case("08_func_leaderboard_ties", "functional", "Top-K ranking, filters, and id tie-breaks.", [
        reg("T1", "CT", "HEAD", 80),
        reg("T2", "CT", "HEAD", 80),
        reg("T3", "MR", "HEAD", 80),
        reg("T4", "CT", "HEAD", 80),
        finding("T1", "NODULE", 100, 5000),
        finding("T2", "NODULE", 100, 5000),
        finding("T3", "NODULE", 100, 8000),
        finding("T4", "NODULE", 100, 1000),
        "LEADERBOARD top=3",
        "LEADERBOARD top=2 modality=CT",
        "FILTER minScore=1000",
        "EXIT",
    ])
    add_case("09_func_rollback_chain", "functional", "Multi-step rollback and repository restoration.", [
        reg("R1", "US", "ABDOMEN", 66),
        reg("R2", "XR", "SPINE", 73),
        finding("R1", "NODULE", 14, 3600),
        "ANALYZE id=R1",
        "INSPECT id=R1",
        "ROLLBACK steps=1",
        "INSPECT id=R1",
        "ROLLBACK steps=2",
        "INSPECT id=R1",
        "INSPECT id=R2",
        "ROLLBACK steps=5",
        "INSPECT id=R2",
        "FILTER",
        "EXIT",
    ])
    add_case("10_func_cross_command", "functional", "Cross-command state and rollback after deletion.", [
        reg("C1", "MR", "HEAD", 84),
        finding("C1", "MASS", 35, 7300),
        "ANALYZE id=C1",
        "REPORT id=C1",
        finding("C1", "CALC", 6, 2200),
        "REPORT id=C1",
        "REMOVE id=C1",
        "ROLLBACK steps=2",
        "REPORT id=C1",
        "ANALYZE id=C1",
        "REPORT id=C1",
        "REMOVE id=C1",
        "FILTER",
        "LEADERBOARD top=5",
        "EXIT",
    ])


def build_boundary():
    add_case("11_edge_empty", "boundary", "Empty repository queries and no-op exit.", [
        "",
        "FILTER",
        "LEADERBOARD top=1",
        "ROLLBACK steps=1",
        "",
        "EXIT",
    ])
    add_case("12_edge_thresholds", "boundary", "Inclusive filters, alert boundaries, and tie cutoffs.", [
        reg("Q0", "CT", "HEAD", 49),
        reg("Q1", "CT", "HEAD", 50),
        reg("Q2", "CT", "HEAD", 50),
        finding("Q2", "NODULE", 100, 3750),
        "ANALYZE id=Q0",
        "ANALYZE id=Q1",
        "ANALYZE id=Q2",
        "FILTER minScore=0 maxScore=750",
        "FILTER minScore=750 maxScore=750",
        "FILTER minScore=751",
        "LEADERBOARD top=20",
        "EXIT",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "Zero values, size cap, and rejected extremes.", [
        reg("Z0", "US", "PELVIS", 0),
        finding("Z0", "CALC", 1, 0),
        "ANALYZE id=Z0",
        "INSPECT id=Z0",
        reg("Z1", "CT", "CHEST", 100),
        finding("Z1", "MASS", 200, 10000),
        finding("Z1", "NODULE", 100, 10000),
        "ANALYZE id=Z1",
        "REPORT id=Z1",
        reg("Z2", "XR", "SPINE", -1),
        finding("Z2", "FRACTURE", 0, 1),
        finding("Z2", "FRACTURE", 201, 1),
        finding("Z2", "FRACTURE", 1, 10001),
        "INSPECT id=Z2",
        "LEADERBOARD top=2",
        "EXIT",
    ])
    add_case("14_edge_single_and_ties", "boundary", "Single entity, single rank, and equal scores.", [
        reg("ONE", "MR", "ABDOMEN", 60),
        finding("ONE", "NODULE", 100, 2500),
        "ANALYZE id=ONE",
        "LEADERBOARD top=1",
        "FILTER modality=MR region=ABDOMEN quality=99",
        "REGISTER id=ONE modality=CT region=HEAD quality=50",
        "EXIT",
    ])


def build_control():
    add_case("15_cf_early_exits", "control_flow", "Early exit token, trailing arguments, and ignored suffix.", [
        reg("E1", "CT", "HEAD", 55),
        "EXIT extra",
        "FILTER",
        reg("E1", "CT", "HEAD", 55),
        "QUIT",
        "REGISTER id=E9 modality=US region=HEAD quality=90",
    ])
    add_case("16_cf_loop_continue_break", "control_flow", "Blank-line continuation, guard branches, and loops.", [
        "",
        "BOGUS",
        reg("L1", "XR", "CHEST", 72),
        "",
        finding("L1", "OPACITY", 18, 4800),
        "FILTER region=CHEST",
        "INSPECT id=NOPE",
        "ANALYZE id=L1",
        "REPORT id=L1",
        "REMOVE id=L1",
        "INSPECT id=L1",
        "ROLLBACK steps=3",
        "FILTER modality=XR",
        "LEADERBOARD top=1",
        "",
        "EXIT",
    ])


def build_errors():
    add_case("17_err_syntax_args", "error_handling", "Syntax recovery followed by valid operations.", [
        "NOPE",
        "REGISTER id=X",
        "REGISTER id=X modality=CT region=HEAD",
        "REGISTER id=X modality=ZZ region=HEAD quality=50",
        "REGISTER id=X modality=CT region=HEAD quality=101",
        "REGISTER id=X id=Y modality=CT region=HEAD quality=50",
        "REGISTER id=X modality=CT region=HEAD quality=-1",
        "REGISTER id=X modality=CT region=HEAD quality=1.5",
        reg("X", "CT", "HEAD", 75),
        "REGISTER id=X modality=CT region=HEAD quality=75",
        finding("X", "MASS", 0, 100),
        finding("X", "MASS", 1, 10001),
        finding("X", "BOGUS", 1, 100),
        "FILTER minScore=9 maxScore=1",
        "LEADERBOARD top=0",
        "LEADERBOARD top=21",
        "ROLLBACK steps=0",
        "INSPECT id=X",
        "EXIT",
    ])
    add_case("18_err_domain_recovery", "error_handling", "Not-found/state errors and recovery commands.", [
        finding("G0", "NODULE", 1, 100),
        "INSPECT id=G0",
        "REPORT id=G0",
        reg("G1", "MR", "HEAD", 80),
        "REGISTER id=G1 modality=CT region=HEAD quality=80",
        "REPORT id=G1",
        "ANALYZE id=G1",
        "REPORT id=G1",
        "REMOVE id=G1",
        "REMOVE id=G1",
        "ROLLBACK steps=1",
        "INSPECT id=G1",
        "ROLLBACK steps=3",
        "ROLLBACK steps=1",
        "FILTER",
        "EXIT",
    ])


def build_stress():
    lines = []
    for index in range(1, 81):
        ident = f"S{index:03d}"
        lines.append(reg(ident, MODALITIES[rng.randrange(4)], REGIONS[rng.randrange(5)], rng.randint(0, 100)))
        for _ in range(3):
            lines.append(finding(ident, TYPES[rng.randrange(5)], rng.randint(1, 200), rng.randint(0, 10000)))
        lines.append(f"ANALYZE id={ident}")
    for index in range(1, 81):
        lines.append(f"REPORT id=S{index:03d}")
    for index in range(1, 31):
        lines.append(f"INSPECT id=S{index:03d}")
    for _ in range(15):
        m = MODALITIES[rng.randrange(4)]
        lines.append(f"FILTER modality={m} minScore={rng.randint(0, 1200)}")
    for _ in range(10):
        lines.append(f"LEADERBOARD top={rng.randint(1, 20)} region={REGIONS[rng.randrange(5)]}")
    for index in range(73, 81):
        lines.append(f"REMOVE id=S{index:03d}")
    for _ in range(8):
        lines.append(f"ROLLBACK steps={rng.randint(1, 5)}")
    lines.append("EXIT")
    add_case("19_stress_scale", "stress", "Large deterministic scale run with 550 commands.", lines)

    churn = []
    for index in range(1, 31):
        ident = f"T{index:03d}"
        churn.append(reg(ident, MODALITIES[rng.randrange(4)], REGIONS[rng.randrange(5)], rng.randint(30, 100)))
        churn.append(finding(ident, TYPES[rng.randrange(5)], rng.randint(1, 120), rng.randint(0, 10000)))
        churn.append(finding(ident, TYPES[rng.randrange(5)], rng.randint(1, 120), rng.randint(0, 10000)))
    for turn in range(110):
        ident = f"T{rng.randint(1, 30):03d}"
        phase = turn % 4
        if phase == 0:
            churn.append(finding(ident, TYPES[rng.randrange(5)], rng.randint(1, 200), rng.randint(0, 10000)))
        elif phase == 1:
            churn.append(f"ANALYZE id={ident}")
        elif phase == 2:
            churn.append(f"REMOVE id={ident}")
        else:
            churn.append(f"ROLLBACK steps={rng.randint(1, 5)}")
        if turn % 11 == 0:
            churn.append(f"FILTER modality={MODALITIES[rng.randrange(4)]}")
    churn.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback churn.", churn)


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p097_medical_image_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(CASES_LIST)} cases")


if __name__ == "__main__":
    main()
