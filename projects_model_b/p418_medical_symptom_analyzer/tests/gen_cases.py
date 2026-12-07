"""Deterministic case generator for the symptom analyzer (seed 7777)."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"

SYMPTOMS = [
    "fever", "cough", "chills", "rash", "headache", "nausea", "fatigue",
    "dyspnea", "pain", "dizziness", "vomiting", "sorethroat", "congestion",
    "malaise", "tachycardia", "hypoxia",
]
NAMES = ["Flu", "Sepsis", "Migraine", "Pneumonia", "Gastritis", "Allergy",
         "Anemia", "Bronchitis", "Colds", "Rash"]
ORDERS = ["acuity_desc", "acuity_asc", "weight_desc", "id_asc"]


def reg(cid, name, acuity, weight, syms):
    return "REGISTER %s %s %s %s %s" % (cid, name, acuity, weight, syms)


def pick(rng, count):
    return ",".join(sorted(rng.sample(SYMPTOMS, count)))


def build_smoke():
    one = [
        reg("c1", "Flu", 40, 300, "fever,cough"),
        reg("c2", "Sepsis", 92, 900, "fever,chills,tachycardia"),
        reg("c3", "Migraine", 55, 250, "headache,nausea"),
        "ANALYZE fever,chills",
        "REPORT",
    ]
    two = [
        reg("c10", "Pneumonia", 70, 500, "fever,cough,dyspnea"),
        "UPDATE c10 weight=650",
        "FILTER 60 100 * acuity_desc",
        "UPDATE c10 symptoms=fever,dyspnea",
        "ANALYZE fever,dyspnea,cough",
        "REMOVE c10",
        "ROLLBACK 2",
        "REPORT",
    ]
    return [("01_smoke_basic", "smoke", one),
            ("02_smoke_workflow", "smoke", two)]


def build_functional(rng):
    f3 = [
        reg("r1", "Flu", 35, 250, "fever,cough,chills"),
        reg("r2", "Sepsis", 95, 950, "fever,chills,tachycardia"),
        reg("r3", "Cold", 20, 120, "congestion,sorethroat"),
        reg("r4", "Pneumonia", 75, 600, "fever,cough,dyspnea"),
        "ANALYZE fever",
        "ANALYZE fever,cough,dyspnea",
        "ANALYZE congestion",
        "ANALYZE burning",
    ]
    f4 = [
        reg("m1", "Migraine", 50, 300, "headache,nausea"),
        "UPDATE m1 acuity=70",
        "UPDATE m1 weight=450",
        "UPDATE m1 symptoms=headache,nausea,photophobia",
        "UPDATE m1 acuity=50 weight=350 symptoms=headache",
        "UPDATE m1 acuity=86",
        "UPDATE m1 symptoms=headache,aura",
        "FILTER 0 100 headache acuity_asc",
        "ANALYZE headache",
        "REPORT",
    ]
    f5 = [
        reg("x1", "Allergy", 30, 150, "rash,congestion"),
        reg("x2", "Anemia", 45, 300, "fatigue,headache"),
        "REMOVE x1",
        "REMOVE x1",
        "REMOVE x2",
        reg("x2", "Bronchitis", 65, 400, "cough,fever"),
        "FILTER 0 100 * id_asc",
        "ANALYZE fever",
        "REPORT",
    ]
    f6 = [
        reg("o1", "Alpha", 10, 900, "fever"),
        reg("o2", "Bravo", 90, 100, "cough"),
        reg("o3", "Charlie", 40, 500, "rash"),
        reg("o4", "Delta", 70, 300, "headache"),
        reg("o5", "Echo", 40, 500, "nausea"),
        reg("o6", "Foxtrot", 55, 700, "fatigue"),
    ]
    for order in ORDERS:
        f6.append("FILTER 0 100 * " + order)
    f6.append("FILTER 40 70 * weight_desc")
    f6.append("FILTER 41 69 * id_asc")
    f7 = [
        reg("p1", "Flu", 30, 200, "fever,cough"),
        reg("p2", "Sepsis", 95, 900, "fever,chills"),
        reg("p3", "Rash", 50, 300, "rash,fever"),
        reg("p4", "Cold", 12, 100, "congestion"),
        "FILTER 30 95 fever acuity_desc",
        "FILTER 0 100 chills id_asc",
        "FILTER 0 100 unknown id_asc",
        "FILTER 0 30 * weight_desc",
        "ROLLBACK 1",
        "FILTER 0 100 fever id_asc",
    ]
    f8 = [
        reg("j1", "Alpha", 30, 200, "fever"),
        reg("j2", "Bravo", 40, 300, "cough"),
        "UPDATE j1 acuity=55",
        "UPDATE j2 weight=500",
        "ROLLBACK 1",
        "FILTER 0 100 * id_asc",
        "ROLLBACK 2",
        "FILTER 0 100 * id_asc",
        reg("j3", "Charlie", 60, 400, "rash"),
        "ROLLBACK 3",
        "REPORT",
    ]
    f9 = [
        reg("a1", "Equal", 60, 300, "fever,cough"),
        reg("a2", "Equal", 60, 300, "fever,cough"),
        reg("a3", "Equal", 60, 300, "cough"),
        reg("a4", "Heavy", 90, 900, "fever"),
        reg("a5", "Mild", 20, 100, "fever,cough,chills"),
        "ANALYZE fever",
        "ANALYZE fever,cough",
        "FILTER 60 60 * weight_desc",
        "REPORT",
    ]
    f10 = [
        reg("s1", "Low", 10, 100, "fatigue"),
        reg("s2", "LowMid", 20, 150, "fatigue,fever"),
        reg("s3", "Mid", 30, 200, "fever"),
        reg("s4", "MidHigh", 40, 250, "cough"),
        reg("s5", "High", 90, 900, "fever,cough"),
        reg("s6", "Critical", 95, 950, "fever,chills"),
        "REPORT",
        "FILTER 20 40 * acuity_asc",
        "ROLLBACK 1",
        "REPORT",
    ]
    return [("03_func_register_analyze", "functional", f3),
            ("04_func_update_fields", "functional", f4),
            ("05_func_remove_lifecycle", "functional", f5),
            ("06_func_filter_orders", "functional", f6),
            ("07_func_filter_predicate", "functional", f7),
            ("08_func_rollback_chain", "functional", f8),
            ("09_func_analyze_ranking_ties", "functional", f9),
            ("10_func_report_stats", "functional", f10)]


def build_boundary():
    e11 = ["", "REPORT", "ANALYZE fever", "FILTER 0 100 * id_asc",
           "ROLLBACK 1", "", "REPORT"]
    e12 = [
        reg("t0", "Zero", 0, 1, "fever"),
        reg("t1", "Max", 100, 1000, "fever,chills"),
        reg("t2", "Edge", 70, 100, "fever"),
        reg("t3", "High", 70, 99, "fever"),
        reg("t4", "Mod", 20, 100, "fever"),
        reg("t5", "Low", 19, 100, "fever"),
        reg("t6", "Alert", 84, 100, "fever,cough"),
        "UPDATE t6 acuity=85",
        "FILTER 85 85 * id_asc",
        "FILTER 0 0 * acuity_desc",
        "FILTER 100 100 * weight_desc",
        "UPDATE t0 acuity=100 weight=1",
        "ROLLBACK 100",
        "REPORT",
    ]
    e13 = [
        reg("n1", "Neg", -1, 500, "fever"),
        reg("n1", "Neg", 40, -2, "fever"),
        reg("n1", "Neg", "1e2", 500, "fever"),
        reg("n0", "Zero", 0, 500, "fever"),
        "UPDATE n0 acuity=+20 weight=007",
        "UPDATE n0 weight=1000 symptoms=fever,fever",
        reg("n2", "Many", 50, 100, "a,b,c,d,e,f,g,h,i"),
        reg("n3", "Tiny", 50, 100, "a"),
        "UPDATE n0 acuity=999",
        "UPDATE n0 weight=-5",
        "ANALYZE fever,fever",
        "REPORT",
    ]
    e14 = [
        reg("u1", "Single", 50, 200, "fever"),
        "ANALYZE fever",
        "ANALYZE fever,cough",
        "FILTER 0 100 * id_asc",
        reg("u2", "TwinA", 50, 200, "rash"),
        reg("u3", "TwinB", 50, 200, "rash"),
        reg("u4", "TwinC", 50, 200, "rash"),
        "FILTER 50 50 * acuity_desc",
        "ANALYZE rash",
        "REPORT",
    ]
    return [("11_edge_empty", "boundary", e11),
            ("12_edge_thresholds", "boundary", e12),
            ("13_edge_zero_neg_extremes", "boundary", e13),
            ("14_edge_single_and_ties", "boundary", e14)]


def build_control():
    c15 = [
        reg("q1", "Flu", 40, 200, "fever"),
        "FILTER 0 100 * id_asc",
        "EXIT",
        reg("q2", "Ghost", 50, 300, "cough"),
        "REPORT",
        "ANALYZE cough",
    ]
    c16 = [
        "NOPE",
        "FILTER 0 100 * id_asc",
        "",
        "FILTER 0 100 * wrong_order",
        "FILTER 0 100 * id_asc",
        "REPORT",
        "FILTER 101 0 * id_asc",
        "FILTER 0 100 fever id_asc",
        reg("w1", "Flu", 40, 200, "fever"),
        "ANALYZE fever",
        "REPORT",
        "QUIT",
        "REPORT",
    ]
    return [("15_cf_early_exits", "control_flow", c15),
            ("16_cf_loop_continue_break", "control_flow", c16)]


def build_errors():
    e17 = [
        "REGISTER",
        "REGISTER c1 Flu 40",
        "REGISTER c1 Flu 40 300",
        "REGISTER bad-id Flu 40 300 fever",
        "REGISTER c1 9Flu 40 300 fever",
        reg("c0", "Base", 30, 200, "fever"),
        "REGISTER c1 Flu 4.5 300 fever",
        "REGISTER c1 Flu 40 0 fever",
        "REGISTER c1 Flu 40 300 fever,",
        "REGISTER c1 Flu 40 300 Fever",
        "UPDATE c0",
        "UPDATE ghost acuity=50",
        "UPDATE c0 unknown=5",
        "FILTER a b * id_asc",
        "FILTER 50 40 * id_asc",
        "FILTER 0 100 * bogus",
        "FILTER 0 100 * id_asc extra",
        "REPORT extra",
        "ANALYZE",
        "ANALYZE fever,",
        "LOWER",
        reg("c9", "Flu", 30, 200, "fever,cough"),
        "ANALYZE fever",
        "REPORT",
    ]
    e18 = [
        "REMOVE ghost",
        "UPDATE ghost acuity=10",
        "ROLLBACK 1",
        reg("d1", "Sepsis", 90, 800, "fever,chills"),
        reg("d1", "Sepsis", 91, 800, "fever"),
        "UPDATE d1 unknown=7",
        "UPDATE d1 acuity=101",
        "UPDATE d1 acuity=90 weight=850 symptoms=fever",
        "ANALYZE fever,chills",
        "FILTER 90 90 fever acuity_asc",
        "REPORT",
        "ROLLBACK 1",
        "REPORT",
    ]
    return [("17_err_syntax_args", "error_handling", e17),
            ("18_err_domain_recovery", "error_handling", e18)]


def build_stress(rng):
    lines = []
    ids = []
    for i in range(220):
        cid = "s%03d" % i
        lines.append(reg(cid, NAMES[i % len(NAMES)] + str(i),
                         rng.randrange(0, 101), rng.randrange(1, 1001),
                         pick(rng, rng.randrange(1, 5))))
        ids.append(cid)
    for _ in range(160):
        lines.append("ANALYZE " + pick(rng, rng.randrange(1, 5)))
    for _ in range(40):
        low = rng.randrange(0, 81)
        high = min(low + rng.randrange(0, 20), 100)
        sym = "*" if rng.randrange(4) == 0 else rng.choice(SYMPTOMS)
        lines.append("FILTER %d %d %s %s" % (low, high, sym, rng.choice(ORDERS)))
    for _ in range(60):
        cid = rng.choice(ids)
        kind = rng.randrange(3)
        if kind == 0:
            lines.append("UPDATE %s acuity=%d" % (cid, rng.randrange(0, 101)))
        elif kind == 1:
            lines.append("UPDATE %s weight=%d" % (cid, rng.randrange(1, 1001)))
        else:
            lines.append("UPDATE %s symptoms=%s" % (cid, pick(rng, rng.randrange(1, 5))))
    for _ in range(30):
        lines.append("REPORT")
    for _ in range(16):
        lines.append("ROLLBACK %d" % rng.randrange(1, 11))
    return lines


def build_churn(rng):
    lines = []
    for cycle in range(20):
        prefix = "k%02d" % cycle
        for slot in range(3):
            lines.append(reg(prefix + str(slot), NAMES[(cycle + slot) % len(NAMES)],
                             rng.randrange(0, 101), rng.randrange(1, 1001),
                             pick(rng, rng.randrange(1, 4))))
        lines.append("UPDATE %s0 acuity=%d" % (prefix, rng.randrange(0, 101)))
        lines.append("UPDATE %s1 symptoms=%s" % (prefix, pick(rng, rng.randrange(1, 4))))
        lines.append("ANALYZE " + pick(rng, rng.randrange(1, 4)))
        lines.append("FILTER %d %d * %s" % (rng.randrange(0, 60), rng.randrange(60, 101),
                                            rng.choice(ORDERS)))
        lines.append("REMOVE %s2" % prefix)
        lines.append("ROLLBACK %d" % rng.randrange(1, 4))
        lines.append("REPORT")
    return lines


def main():
    rng = random.Random(7777)
    cases = []
    for cid, tag, lines in build_smoke() + build_functional(rng) + build_boundary():
        cases.append((cid, tag, lines, "deterministic %s scenario" % tag))
    for cid, tag, lines in build_control() + build_errors():
        cases.append((cid, tag, lines, "deterministic %s scenario" % tag))
    cases.append(("19_stress_scale", "stress", build_stress(rng),
                  "526 deterministic commands across 220 records"))
    cases.append(("20_stress_adversarial_churn", "stress", build_churn(rng),
                  "20 create/update/remove/rollback/query cycles"))
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p418_medical_symptom_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, lines, description in cases:
        text = "\n".join(lines) + "\n"
        path = CASES / (cid + ".in")
        path.write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=1), encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
