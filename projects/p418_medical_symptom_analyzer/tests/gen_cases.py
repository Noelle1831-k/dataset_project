"""Deterministic 20-case semantic-preservation suite generator."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(2026)
CASES = []


def add_case(case_id, tag, description, lines):
    """Register one input case and remember it for the manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    path = CASES_DIR / (case_id + ".in")
    text = "\n".join(lines)
    if text:
        text += "\n"
    path.write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def cond(ident, name, severity, cost, symptoms):
    """Build a canonical condition command line."""
    return "ADD_COND %s %s %d %d %s" % (ident, name, severity, cost, symptoms)


def analyze(patient, symptoms):
    """Build a canonical analysis command line."""
    return "ANALYZE %s %s" % (patient, symptoms)


def build_smoke():
    """Small happy paths that expose basic protocol regressions."""
    add_case(
        "01_smoke_basic", "smoke", "Add three conditions, list, analyze, and stats.",
        [
            cond("flu", "Influenza", 3, 1200, "fever,cough,chills"),
            cond("cold", "Common_Cold", 2, 500, "fever,sneeze,runny"),
            cond("covid", "Covid19", 5, 3000, "fever,cough,taste"),
            analyze("p1", "fever,cough"),
            "LIST",
            "STATS",
            "QUIT",
        ],
    )
    add_case(
        "02_smoke_workflow", "smoke", "CRUD, history, undo, and patient analytics.",
        [
            cond("asthma", "Asthma", 4, 2200, "wheeze,cough,breath"),
            cond("bronch", "Bronchitis", 3, 1400, "cough,mucus,fever"),
            "UPDATE_COND asthma Asthma_Moderate 3 1800 wheeze,cough",
            analyze("alice", "wheeze,cough"),
            "STATS alice",
            "HISTORY 4",
            "UNDO",
            "STATS",
        ],
    )


def build_functional():
    """Cover every command plus ranking, rollback, and cross-command state."""
    add_case(
        "03_func_crud_lifecycle", "functional", "Complete condition create/update/delete lifecycle.",
        [
            cond("a1", "Alpha", 1, 0, "s1,s2"),
            cond("a2", "Beta", 5, 999999, "s2,s3"),
            "UPDATE_COND a1 Alpha_New 4 250 s1,s3,s4",
            "LIST",
            "DEL_COND a2",
            "LIST",
            "STATS",
            "HISTORY 3",
        ],
    )
    add_case(
        "04_func_rank_order", "functional", "Jaccard scores, severity, cost, and id tie-break.",
        [
            cond("z9", "Zeta", 2, 100, "fever,cough"),
            cond("a9", "Alpha", 2, 100, "fever,cough"),
            cond("m9", "Mid", 3, 900, "fever,cough"),
            cond("q9", "Quarter", 5, 50, "fever"),
            analyze("caseA", "fever,cough,sneeze"),
            analyze("caseB", "cough"),
            analyze("caseC", "unknown"),
        ],
    )
    add_case(
        "05_func_update_effects", "functional", "Updates alter candidate scores and output metadata.",
        [
            cond("x1", "Old", 1, 100, "fever,cough"),
            cond("x2", "Stable", 4, 400, "cough,sneeze"),
            analyze("u1", "fever,cough"),
            "UPDATE_COND x1 New 5 25 fever,cough,sneeze",
            analyze("u1", "fever,cough,sneeze"),
            "LIST SYM sneeze",
            "STATS u1",
        ],
    )
    add_case(
        "06_func_delete_query", "functional", "Deletion removes both listing and future matches.",
        [
            cond("d1", "One", 5, 1, "a,b,c"),
            cond("d2", "Two", 4, 2, "a,b"),
            cond("d3", "Three", 3, 3, "a"),
            "DEL_COND d2",
            analyze("p2", "a,b,c"),
            "LIST 3 5",
            "LIST 1 2",
            "STATS",
        ],
    )
    add_case(
        "07_func_undo_add", "functional", "Repeated add undo removes entries in reverse order.",
        [
            cond("r1", "R1", 1, 10, "s1"),
            cond("r2", "R2", 2, 20, "s2"),
            cond("r3", "R3", 3, 30, "s3"),
            "UNDO",
            "LIST",
            "UNDO",
            "HISTORY 5",
            "UNDO",
            "UNDO",
        ],
    )
    add_case(
        "08_func_undo_update_delete", "functional", "Before-images restore updated and deleted records.",
        [
            cond("b1", "Before", 2, 200, "fever"),
            "UPDATE_COND b1 After 5 500 fever,cough",
            "DEL_COND b1",
            "UNDO",
            "LIST",
            "UNDO",
            "ANALYZE z1 fever",
            "UNDO",
            "STATS",
        ],
    )
    add_case(
        "09_func_list_filters", "functional", "Severity ranges, symptom scans, and empty selections.",
        [
            cond("l1", "Low", 1, 10, "rash"),
            cond("l5", "High", 5, 50, "rash,fever"),
            cond("l3", "Mid", 3, 30, "cough"),
            "LIST 2 4",
            "LIST SYM rash",
            "LIST SYM absent",
            "LIST 5 5",
            "LIST 4 2",
        ],
    )
    add_case(
        "10_func_patient_analytics", "functional", "Global and per-patient integer aggregation.",
        [
            cond("p1", "POne", 2, 101, "a,b"),
            cond("p2", "PTwo", 4, 202, "b,c"),
            cond("p3", "PThree", 5, 303, "c,d"),
            analyze("sam", "a,b"),
            analyze("sam", "b,c,d"),
            analyze("lee", "a,c"),
            "STATS sam",
            "STATS lee",
            "STATS nobody",
            "STATS",
        ],
    )


def build_boundary():
    """Exercise blank input, inclusive edges, zeros, and single-item ties."""
    add_case(
        "11_edge_empty", "boundary", "Whitespace-only input exits cleanly with no output.",
        ["", "   ", "\t\t"],
    )
    add_case(
        "12_edge_thresholds", "boundary", "Exact severity and cost boundaries.",
        [
            cond("min", "Min", 1, 0, "a"),
            cond("max", "Max", 5, 1000000, "a,b,c,d"),
            "LIST 1 1",
            "LIST 5 5",
            "ANALYZE threshold a,b,c,d",
            "ANALYZE threshold2 a,b,unknown",
            "STATS",
        ],
    )
    add_case(
        "13_edge_zero_neg_extremes", "boundary", "Negative, zero, and too-large numeric arguments.",
        [
            cond("neg", "Neg", -1, -5, "a"),
            cond("zero", "Zero", 1, 0, "zero"),
            cond("huge", "Huge", 6, 1000001, "a"),
            "ADD_COND bad Bad 3 10",
            "UPDATE_COND zero Zero 2 0 zero",
            "DEL_COND absent",
            "ANALYZE zero zero",
            "ANALYZE empty,",
            "STATS",
        ],
    )
    add_case(
        "14_edge_single_and_ties", "boundary", "One condition and exact score ties resolved by id.",
        [
            cond("tieB", "TieB", 3, 300, "a,b"),
            cond("tieA", "TieA", 3, 300, "a,b"),
            analyze("single", "a,b"),
            analyze("partial", "a"),
            analyze("none", "zzz"),
            "LIST 3 3",
        ],
    )


def build_control_flow():
    """Guard clauses, short-circuit checks, and loop truncation."""
    add_case(
        "15_cf_early_exits", "control_flow", "Invalid early guards followed by valid recovery.",
        [
            "UPDATE_COND missing Missing 3 10 a,b",
            "DEL_COND nope",
            "HISTORY x",
            "STATS p q",
            cond("ok1", "Ok1", 2, 20, "a,b"),
            "UNDO",
            "ANALYZE guard a,b",
        ],
    )
    add_case(
        "16_cf_loop_continue_break", "control_flow", "Candidate cap and filtered-list iteration.",
        [
            cond("c1", "C1", 5, 100, "a,b,c,d,e"),
            cond("c2", "C2", 4, 100, "a,b,c,d"),
            cond("c3", "C3", 3, 100, "a,b,c"),
            cond("c4", "C4", 2, 100, "a,b"),
            cond("c5", "C5", 1, 100, "a"),
            cond("c6", "C6", 5, 100, "a,b,c,d,e,f"),
            cond("c7", "C7", 3, 0, "a,b,c,d,e,f,g"),
            analyze("cap", "a,b,c,d,e,f,g"),
            "LIST 1 5",
            "LIST SYM c",
        ],
    )


def build_errors():
    """Bad syntax and domain errors must not poison subsequent commands."""
    add_case(
        "17_err_syntax_args", "error_handling", "Syntax, argument, label, and unknown-command errors.",
        [
            "ADD_COND",
            "ADD_COND a b",
            "ADD_COND bad! Bad 2 10 a",
            "ADD_COND a1 A1 2",
            "LIST SYM",
            "LIST 1 2 3",
            "HISTORY -1",
            "HISTORY 1 2",
            "FROBNICATE a",
            cond("valid", "Valid", 2, 10, "a,b"),
            "STATS too many",
            "LIST",
        ],
    )
    add_case(
        "18_err_domain_recovery", "error_handling", "Duplicate and domain failures followed by rollback.",
        [
            cond("dup", "Dup", 3, 30, "x,y"),
            cond("dup", "Again", 4, 40, "x"),
            "UPDATE_COND ghost Ghost 2 20 x",
            "DEL_COND ghost",
            "ADD_COND range Range 0 20 x",
            "ADD_COND range Range 6 20 x",
            "ADD_COND range Range 3 9999999 x",
            "ADD_COND range Range 3 30 x,y",
            analyze("recover", "x,y"),
            "HISTORY 3",
            "UNDO",
            "STATS",
            "UNDO",
            "LIST",
        ],
    )


def build_stress():
    """Large deterministic workloads with mixed commands and churn."""
    lines = []
    pool = ["fever", "cough", "chills", "sneeze", "rash", "ache", "nausea", "dizzy"]
    for index in range(60):
        symptoms = ",".join(RNG.sample(pool, RNG.randint(1, 4)))
        ident = "s%03d" % index
        lines.append(cond(ident, "Cond_%03d" % index, RNG.randint(1, 5), RNG.randint(0, 5000), symptoms))
    active = ["s%03d" % index for index in range(60)]
    for step in range(640):
        action = RNG.randrange(100)
        if action < 32:
            count = RNG.randint(1, 5)
            symptoms = ",".join(RNG.sample(pool, count))
            lines.append(analyze("pat%d" % RNG.randrange(12), symptoms))
        elif action < 48:
            low = RNG.randint(1, 5)
            high = RNG.randint(low, 5)
            lines.append("LIST %d %d" % (low, high))
        elif action < 60:
            lines.append("LIST SYM " + RNG.choice(pool))
        elif action < 78 and active:
            ident = RNG.choice(active)
            symptoms = ",".join(RNG.sample(pool, RNG.randint(1, 4)))
            lines.append("UPDATE_COND %s C_%d  %d %d %s" % (
                ident, step, RNG.randint(1, 5), RNG.randint(0, 5000), symptoms))
        elif action < 86 and active:
            ident = RNG.choice(active)
            lines.append("DEL_COND " + ident)
            active.remove(ident)
        elif action < 94:
            lines.append("STATS")
        else:
            lines.append("HISTORY %d" % RNG.randint(0, 8))
    lines.append("STATS")
    add_case(
        "19_stress_scale", "stress", "Sixty conditions and 640 deterministic mixed operations.",
        lines,
    )

    churn = []
    symptoms = ["a", "b", "c", "d", "e", "f"]
    for index in range(12):
        churn.append(cond("k%d" % index, "K%d" % index, 1 + index % 5, index * 11,
                          ",".join(RNG.sample(symptoms, 1 + index % 3))))
    generated = 12
    for step in range(408):
        action = RNG.randrange(100)
        if action < 18:
            ident = "k%d" % generated
            generated += 1
            churn.append(cond(ident, "K%d" % generated, RNG.randint(1, 5),
                              RNG.randint(0, 1000), ",".join(RNG.sample(symptoms, RNG.randint(1, 4)))))
        elif action < 42:
            churn.append("UPDATE_COND k%d K%d %d %d %s" % (
                RNG.randrange(max(1, generated)), step, RNG.randint(1, 5),
                RNG.randint(0, 1000), ",".join(RNG.sample(symptoms, RNG.randint(1, 4)))))
        elif action < 56:
            churn.append("DEL_COND k%d" % RNG.randrange(max(1, generated)))
        elif action < 72:
            churn.append("UNDO")
        elif action < 86:
            churn.append(analyze("q%d" % RNG.randrange(5), ",".join(RNG.sample(symptoms, RNG.randint(1, 3)))))
        elif action < 94:
            churn.append("STATS q%d" % RNG.randrange(5))
        else:
            churn.append("HISTORY %d" % RNG.randint(0, 6))
    churn.extend(["STATS", "HISTORY 8", "UNDO"])
    add_case(
        "20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/analyze churn.",
        churn,
    )


def write_manifest():
    """Emit the schema-2.0 manifest consumed by the harness."""
    manifest = {
        "schema_version": "2.0",
        "task_id": "p418_medical_symptom_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )


def build_all():
    """Generate all cases in stable order."""
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    write_manifest()


if __name__ == "__main__":
    build_all()
    print("generated %d cases" % len(CASES))
