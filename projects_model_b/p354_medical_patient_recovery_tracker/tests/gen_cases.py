"""Deterministic generator for the 20-case recovery-tracker suite (seed 7777)."""

import json
import random
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent
CASES_DIR = BASE_DIR / "cases"
TASK_ID = "p354_medical_patient_recovery_tracker"
PLANS = ("basic", "plus", "intensive")
KINDS = ("med", "pt", "appt")


def reg(pid, name, plan, baseline):
    return "REGISTER id=%s name=%s plan=%s baseline=%d" % (pid, name, plan, baseline)


def ms(pid, kind, points):
    return "MILESTONE id=%s kind=%s points=%d" % (pid, kind, points)


def upd(pid, status):
    return "UPDATE id=%s status=%s" % (pid, status)


def rep(pid):
    return "REPORT id=%s" % pid


def flt(**fields):
    parts = ["FILTER"]
    for key in ("status", "plan", "kind", "min_score", "sort", "k"):
        if key in fields and fields[key] is not None:
            parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def board(k):
    return "LEADERBOARD k=%d" % k


def rb(**fields):
    parts = ["ROLLBACK"]
    for key in ("id", "steps"):
        if key in fields and fields[key] is not None:
            parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def smoke_basic():
    return [
        reg("P100", "Amara", "basic", 200),
        reg("P101", "Boris", "plus", 150),
        ms("P100", "med", 60),
        ms("P101", "pt", 90),
        rep("P100"), rep("P101"),
        flt(sort="score"), board(2),
        "EXIT",
    ]


def smoke_workflow():
    return [
        reg("P200", "Chen", "plus", 300),
        reg("P201", "Dara", "intensive", 100),
        ms("P200", "appt", 45), ms("P200", "pt", 70),
        ms("P201", "med", 150),
        upd("P200", "on_hold"), rep("P200"), rep("P201"),
        flt(status="active", sort="id"),
        upd("P200", "active"), ms("P200", "med", 20),
        board(3), rep("P200"), "QUIT",
    ]


def func_kinds():
    return [
        reg("K1", "Evan", "basic", 0),
        ms("K1", "med", 100), rep("K1"),
        ms("K1", "pt", 50), rep("K1"),
        ms("K1", "appt", 40), rep("K1"),
        reg("K2", "Faye", "intensive", 400),
        ms("K2", "pt", 200), ms("K2", "med", 0),
        rep("K2"), flt(kind="pt", sort="score"),
        flt(kind="appt", sort="id"), "EXIT",
    ]


def func_states():
    return [
        reg("S1", "Gita", "plus", 250),
        upd("S1", "on_hold"), rep("S1"),
        ms("S1", "med", 30), rep("S1"),
        upd("S1", "active"), ms("S1", "pt", 40),
        upd("S1", "discharged"), rep("S1"),
        ms("S1", "appt", 10), upd("S1", "active"),
        flt(status="discharged", sort="id"),
        reg("S2", "Hugo", "basic", 100),
        upd("S2", "on_hold"), upd("S2", "on_hold"),
        rep("S2"), "EXIT",
    ]


def func_trends():
    return [
        reg("T1", "Ines", "basic", 100),
        ms("T1", "med", 10), rep("T1"),
        ms("T1", "med", 90), rep("T1"),
        ms("T1", "med", 20), rep("T1"),
        ms("T1", "med", 20), rep("T1"),
        reg("T2", "Jonas", "plus", 0), rep("T2"),
        reg("T3", "Kira", "intensive", 0),
        ms("T3", "med", 0), rep("T3"),
        flt(sort="score"), board(5), "EXIT",
    ]


def func_filters():
    lines = [
        reg("F1", "Lena", "basic", 100), ms("F1", "med", 50),
        reg("F2", "Milo", "plus", 500), ms("F2", "pt", 80),
        reg("F3", "Nina", "intensive", 800), ms("F3", "appt", 200),
        reg("F4", "Omar", "basic", 300), ms("F4", "pt", 10),
        reg("F5", "Pia", "plus", 200),
        upd("F5", "on_hold"),
        flt(status="active", sort="score"),
        flt(plan="basic", sort="id"),
        flt(kind="pt", sort="name"),
        flt(status="on_hold", plan="plus"),
        flt(plan="intensive", min_score=800),
        flt(min_score=1000),
        flt(sort="id", k=2),
    ]
    return lines + ["EXIT"]


def func_sorting():
    return [
        reg("Z9", "Rhea", "basic", 300),
        reg("A1", "Rhea", "basic", 300),
        reg("M5", "Samir", "plus", 300),
        ms("M5", "med", 20),
        reg("B2", "Tara", "intensive", 300),
        flt(sort="id"), flt(sort="name"), flt(sort="score"),
        flt(sort="score", k=2), flt(sort="name", k=1),
        board(4), "EXIT",
    ]


def func_leaderboard():
    lines = []
    for index, pid in enumerate(("L1", "L2", "L3", "L4", "L5")):
        lines.append(reg(pid, "Tie%d" % index, PLANS[index % 3], 400))
    lines.append(ms("L1", "med", 100))
    lines.append(ms("L2", "med", 100))
    lines.append(ms("L4", "pt", 90))
    lines += [board(2), board(5), board(1), flt(sort="score"),
              upd("L3", "discharged"), board(5), "EXIT"]
    return lines


def func_rollback_patient():
    return [
        reg("R1", "Uma", "plus", 100),
        ms("R1", "med", 20), ms("R1", "med", 40),
        ms("R1", "pt", 60), ms("R1", "appt", 80),
        reg("R2", "Vik", "basic", 50),
        ms("R2", "med", 10),
        rep("R1"), rb(id="R1", steps=2), rep("R1"),
        rb(id="R2", steps=1), rep("R2"),
        flt(sort="id"), rb(id="R1", steps=5), rep("R1"),
        "EXIT",
    ]


def func_cross():
    return [
        reg("X1", "Wena", "intensive", 600),
        reg("X2", "Xu", "plus", 0),
        ms("X1", "appt", 100), ms("X2", "pt", 150),
        upd("X2", "on_hold"),
        rep("X1"), rep("X2"),
        rb(steps=2), board(3),
        rep("X1"), flt(sort="id"),
        upd("X1", "discharged"), rb(id="X1", steps=1),
        rep("X1"), board(2), "EXIT",
    ]


def edge_empty():
    return [
        "", "   ",
        flt(), board(1), rb(), rep("P404"),
        "EXIT",
    ]


def edge_thresholds():
    return [
        reg("B0", "Yara", "basic", 0),
        reg("B8", "Zane", "plus", 800),
        ms("B8", "med", 200),
        rep("B0"), rep("B8"),
        ms("B0", "med", 0), rep("B0"),
        flt(min_score=0, sort="id"),
        flt(min_score=1000, sort="id"),
        flt(min_score=999, sort="id"),
        board(1), rb(steps=99), flt(sort="id"), "EXIT",
    ]


def edge_extremes():
    return [
        reg("N1", "A0", "basic", -1),
        reg("N2", "B0", "plus", 801),
        ms("N1", "med", -5),
        ms("N1", "med", 201),
        reg("N3", "C0", "gold", 10),
        reg("N4", "Bad Name!", "basic", 10),
        reg("N5", "X" * 25, "basic", 10),
        reg("N6", "D0", "basic", 0),
        ms("N6", "med", 0), ms("N6", "appt", 0), rep("N6"),
        reg("N7", "E0", "intensive", 999999),
        flt(min_score=0, sort="id"), "EXIT",
    ]


def edge_single_ties():
    return [
        reg("Q1", "Zoe", "plus", 500),
        ms("Q1", "med", 100),
        rep("Q1"), flt(sort="name"), board(50), rb(steps=1),
        rep("Q1"), reg("Q2", "Zoe", "plus", 500),
        ms("Q2", "med", 100), flt(sort="name"), flt(sort="score"),
        board(2), "EXIT",
    ]


def cf_early_exit():
    return [
        reg("C1", "Ada", "basic", 100), ms("C1", "med", 20), rep("C1"),
        "EXIT",
        reg("C2", "BAD", "basic", 0), "this is garbage",
    ]


def cf_branches():
    return [
        reg("G1", "Bea", "basic", 100),
        upd("G1", "on_hold"), upd("G1", "active"),
        upd("G1", "on_hold"), upd("G1", "active"),
        ms("G1", "med", 10), rb(id="G1", steps=1),
        ms("G1", "med", 10), rb(id="G1", steps=1),
        flt(status="on_hold"), flt(status="active", min_score=100),
        flt(status="active", min_score=101),
        flt(plan="intensive"), board(1),
        reg("G2", "Cyrus", "intensive", 900),
        flt(min_score=900, k=1), flt(sort="score", k=0),
        rb(steps=1), board(2), "EXIT",
    ]


def err_syntax():
    return [
        "MILESTONE id=E1 kind=med",
        "REGISTER id=E1 name=Bob plan=gold baseline=10",
        "REGISTER id=E1 name=Bob plus baseline=10",
        "REGISTER id=E1 name=Bob plan=basic baseline=ten",
        "REPORT",
        "REPORT id= id=E1",
        "FILTER sort=age",
        "FILTER min_score=-2",
        "LEADERBOARD k=0",
        "ROLLBACK steps=0",
        "UPDATE id=E1",
        "FROBNICATE id=E1",
        "REGISTER name=Bob plan=basic baseline=10",
        "   ",
        "EXIT",
    ]


def err_recovery():
    return [
        reg("D1", "Dora", "plus", 100),
        ms("D1", "med", 70),
        reg("D1", "Dora", "plus", 100),
        ms("D1", "med", 30), rep("D1"),
        ms("D1", "pt", 500), rep("D1"),
        upd("D1", "discharged"), ms("D1", "appt", 5),
        rep("D1"), rb(id="D1", steps=2), rep("D1"),
        rb(id="D1", steps=99), rep("D1"),
        rb(id="D9", steps=1), flt(sort="id"),
        reg("D2", "Elio", "basic", 50), ms("D2", "med", 0),
        rep("D2"), flt(min_score=0, sort="score"), "EXIT",
    ]


def stress_scale():
    rng = random.Random(7777)
    lines = []
    for index in range(14):
        pid = "P%03d" % (index + 1)
        lines.append(reg(pid, "Pt%03d" % (index + 1), PLANS[index % 3], index * 50))
    for cycle in range(40):
        for index in range(14):
            if cycle % 5 != 4 or index % 3 == 0:
                pid = "P%03d" % (index + 1)
                lines.append(ms(pid, KINDS[(cycle + index) % 3], rng.randint(0, 200)))
        if cycle % 3 == 0:
            lines.append(flt(sort=("score", "id", "name")[cycle % 3], k=rng.randint(0, 6)))
        if cycle % 4 == 0:
            lines.append(board(rng.randint(1, 7)))
        if cycle % 6 == 5:
            lines.append(upd("P%03d" % (cycle % 14 + 1), "on_hold"))
        if cycle % 6 == 2:
            lines.append(rb(id="P%03d" % (cycle % 14 + 1), steps=rng.randint(1, 3)))
    lines += [flt(sort="score"), board(10), "EXIT"]
    return lines


def stress_churn():
    rng = random.Random(7777)
    lines = []
    live = []
    for cycle in range(18):
        pid = "C%02d" % (cycle + 1)
        lines.append(reg(pid, "Ch%02d" % (cycle + 1), PLANS[cycle % 3], rng.randint(0, 500)))
        live.append(pid)
        for step in range(3):
            lines.append(ms(pid, KINDS[(cycle + step) % 3], rng.randint(1, 120)))
        lines.append(rep(pid))
        if cycle % 3 == 1:
            lines.append(upd(pid, "on_hold"))
            lines.append(rb(id=pid, steps=2))
        if cycle % 4 == 2:
            target = live[(cycle + 1) % len(live)]
            lines.append(upd(target, "discharged"))
            lines.append(rb(id=target, steps=1))
        if cycle % 5 == 3:
            lines.append(rb(id=pid, steps=99))
            lines.append(flt(sort="id"))
        if cycle % 7 == 6:
            lines.append(board(4))
            lines.append(flt(status="active", sort="score", k=3))
    lines += [flt(sort="score"), board(6), "EXIT"]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Two registrations, milestones, report, filter and board.", smoke_basic),
    ("02_smoke_workflow", "smoke", "Full workflow with hold/active toggle and board refresh.", smoke_workflow),
    ("03_func_kinds", "functional", "All three milestone kinds and their weights.", func_kinds),
    ("04_func_states", "functional", "Status transitions, idempotent update error, terminal lock.", func_states),
    ("05_func_trends", "functional", "Rising, falling, flat, single and empty trend branches.", func_trends),
    ("06_func_filters", "functional", "Status, plan, kind, min_score and limit predicates.", func_filters),
    ("07_func_sorting", "functional", "Tie ordering by id, name and score with limits.", func_sorting),
    ("08_func_leaderboard", "functional", "Top-K ranking, tie-break by id, discharged entry.", func_leaderboard),
    ("09_func_rollback_patient", "functional", "Patient-scoped multi-step rollback and replay.", func_rollback_patient),
    ("10_func_cross", "functional", "Cross-command chain with global rollback then scoped rollback.", func_cross),
    ("11_edge_empty", "boundary", "Blank lines, empty registry queries and missing id.", edge_empty),
    ("12_edge_thresholds", "boundary", "Score cap, min_score 999/1000 and steps=99 sweep.", edge_thresholds),
    ("13_edge_extremes", "boundary", "Negative, oversized and malformed extremes.", edge_extremes),
    ("14_edge_single_ties", "boundary", "Single patient, board beyond size and duplicate-name ties.", edge_single_ties),
    ("15_cf_early_exit", "control_flow", "EXIT terminates the stream before trailing garbage.", cf_early_exit),
    ("16_cf_branches", "control_flow", "Alternating transitions, guarded filters and rollback branches.", cf_branches),
    ("17_err_syntax", "error_handling", "Syntax, vocabulary, range and unknown-verb errors.", err_syntax),
    ("18_err_recovery", "error_handling", "Every error followed by a valid recovery command.", err_recovery),
    ("19_stress_scale", "stress", "14 patients and ~500 deterministic chained commands.", stress_scale),
    ("20_stress_churn", "stress", "18 churn cycles mixing create, update, rollback and queries.", stress_churn),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, description, builder in CASES:
        lines = builder()
        text = "\n".join(lines)
        if text and not text.endswith("\n"):
            text += "\n"
        path = CASES_DIR / (case_id + ".in")
        path.write_text(text, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (BASE_DIR / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases (seed 7777)" % len(entries))


if __name__ == "__main__":
    main()
