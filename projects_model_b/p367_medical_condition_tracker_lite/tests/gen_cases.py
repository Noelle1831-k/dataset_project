"""Generate the deterministic Model-B case corpus (seed 7777)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TEST_DIR = os.path.join(ROOT, "tests")
CASE_DIR = os.path.join(TEST_DIR, "cases")
TASK_ID = "p367_medical_condition_tracker_lite"
rng = random.Random(7777)
CASES = []


def add_case(case_id, tag, lines, description):
    os.makedirs(CASE_DIR, exist_ok=True)
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add_case("01_smoke_basic", "smoke", [
    "REGISTER c1 Migraine 7 90",
    "LOG c1 nausea 5 30",
    "LOG c1 light 4 20",
    "REPORT c1",
    "FILTER 6 0",
    "REPORT ALL",
    "EXIT",
], "Basic registration, symptom logging and reports.")

add_case("02_smoke_workflow", "smoke", [
    "REGISTER a1 Asthma 5 365",
    "REGISTER b2 Eczema 3 40",
    "UPDATE a1 6 400",
    "LOG a1 wheeze 5 25",
    "LOG b2 itch 4 60",
    "REPORT ALL",
    "REMOVE b2",
    "REPORT ALL",
    "ROLLBACK 1",
    "FILTER 3 0",
    "EXIT",
], "Multi-record workflow with removal and undo.")

add_case("03_func_register_update", "functional", [
    "REGISTER r1 Arthritis 6 800",
    "REGISTER r1 Arthritis 6 800",
    "UPDATE r1 8 900",
    "REPORT r1",
    "UPDATE r2 5 100",
    "FILTER 0 0",
    "ROLLBACK 1",
    "REPORT r1",
    "EXIT",
], "Registration conflict and update behavior.")

add_case("04_func_log_symptoms", "functional", [
    "REGISTER s1 Migraine 7 120",
    "LOG s1 nausea 6 40",
    "LOG s1 light 4 25",
    "LOG s1 nausea 3 20",
    "LOG s1 light 5 35",
    "REPORT s1",
    "ROLLBACK 2",
    "REPORT s1",
    "FILTER 0 0",
    "EXIT",
], "Symptom aggregation, averages and log rollback.")

add_case("05_func_remove_state", "functional", [
    "REGISTER m1 Rhinitis 4 60",
    "REGISTER m2 Sinusitis 6 90",
    "REGISTER m3 Vertigo 5 30",
    "REMOVE m2",
    "FILTER 0 0",
    "REPORT m2",
    "REPORT ALL",
    "ROLLBACK 1",
    "FILTER 4 0",
    "EXIT",
], "Removal from the index followed by restoration.")

add_case("06_func_rollback_chain", "functional", [
    "REGISTER k1 Gastritis 5 100",
    "REGISTER k2 Dermatitis 3 45",
    "UPDATE k1 7 140",
    "LOG k2 itch 5 20",
    "REMOVE k1",
    "ROLLBACK 2",
    "REPORT k1",
    "REPORT k2",
    "ROLLBACK 3",
    "REPORT ALL",
    "ROLLBACK 1",
    "FILTER 0 0",
    "EXIT",
], "Long reverse-replay chain and empty-history guard.")

add_case("07_func_filter_sort", "functional", [
    "REGISTER p7a Migraine 7 20",
    "REGISTER p7b Migraine 7 20",
    "REGISTER p5a Asthma 5 100",
    "REGISTER p5b Asthma 5 200",
    "FILTER 5 0",
    "FILTER 7 20",
    "FILTER 5 101",
    "UPDATE p5b 6 200",
    "FILTER 6 0",
    "REPORT ALL",
    "EXIT",
], "Inclusive filtering and severity/duration/id ordering.")

add_case("08_func_report_all", "functional", [
    "REGISTER a1 Asthma 4 300",
    "REGISTER b1 Bronchitis 6 120",
    "REGISTER c1 COPD 9 500",
    "REGISTER d1 Dermatitis 2 30",
    "REGISTER e1 Emphysema 8 600",
    "LOG a1 cough 4 15",
    "LOG b1 cough 6 30",
    "LOG c1 breath 7 50",
    "LOG d1 itch 2 10",
    "LOG e1 breath 8 65",
    "UPDATE d1 5 80",
    "REPORT ALL",
    "FILTER 5 0",
    "EXIT",
], "Registry totals, band counts and top-three burdens.")

add_case("09_func_report_detail", "functional", [
    "REGISTER d1 Migraine 6 100",
    "LOG d1 nausea 5 20",
    "LOG d1 aura 7 15",
    "LOG d1 nausea 4 10",
    "LOG d1 light 3 5",
    "LOG d1 aura 5 12",
    "LOG d1 sound 2 8",
    "REPORT d1",
    "ROLLBACK 1",
    "REPORT d1",
    "EXIT",
], "Symptom grouping with count/severity/name tie-breaks.")

add_case("10_func_cross_command", "functional", [
    "REGISTER x1 Eczema 4 120",
    "REGISTER x2 Psoriasis 7 240",
    "LOG x1 itch 5 30",
    "LOG x2 scale 6 45",
    "FILTER 4 100",
    "UPDATE x1 6 180",
    "REPORT ALL",
    "LOG x1 dry 4 20",
    "FILTER 6 100",
    "ROLLBACK 2",
    "REPORT ALL",
    "REMOVE x2",
    "FILTER 0 0",
    "EXIT",
], "Interleaved CRUD, queries and replay state.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "FILTER 0 0",
    "REPORT ALL",
    "REPORT ghost",
    "ROLLBACK 1",
    "REMOVE ghost",
    "REPORT ghost",
    "QUIT",
], "Empty registry behavior and missing identifiers.")

add_case("12_edge_thresholds", "boundary", [
    "REGISTER t1 Mild 3 0",
    "REGISTER t2 Guard 4 0",
    "REGISTER t3 Mid 6 0",
    "REGISTER t4 High 7 100",
    "REGISTER t5 Max 10 3650",
    "FILTER 4 0",
    "FILTER 7 101",
    "FILTER 10 3650",
    "FILTER 3 0",
    "FILTER 11 0",
    "UPDATE t2 7 1",
    "FILTER 7 0",
    "REPORT t5",
    "EXIT",
], "Exact inclusive severity and duration boundaries.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER z0 Minimal 1 0",
    "LOG z0 ache 1 0",
    "UPDATE z0 1 0",
    "FILTER 0 0",
    "FILTER 1 3650",
    "UPDATE z0 -1 0",
    "LOG z0 ache 10 1440",
    "REPORT z0",
    "ROLLBACK 0",
    "ROLLBACK -1",
    "REGISTER bad Name 0 100",
    "FILTER 0 0",
    "EXIT",
], "Zero floors, negative tokens and maximum values.")

add_case("14_edge_single_and_ties", "boundary", [
    "REGISTER t1 Alpha 7 100",
    "REGISTER t2 Beta 7 100",
    "REGISTER t3 Gamma 5 100",
    "LOG t1 ache 5 50",
    "LOG t2 ache 5 50",
    "LOG t3 ache 5 50",
    "FILTER 5 100",
    "REPORT ALL",
    "REPORT t3",
    "ROLLBACK 3",
    "FILTER 5 100",
    "EXIT",
], "Single records and exact multi-key ties.")

add_case("15_cf_early_exits", "control_flow", [
    "FILTER 0 0",
    "EXIT extra",
    "REGISTER e1 Flu 2 5",
    "REPORT e1",
    "QUIT",
    "REGISTER ignored Cold 1 1",
], "Malformed exit continues, QUIT terminates before later input.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "",
    "REPORT ALL",
    "",
    "REMOVE absent",
    "REGISTER l1 Allergy 3 20",
    "LOG l1 sneeze 4 10",
    "UNKNOWN",
    "FILTER 2 0",
    "REPORT l1",
    "EXIT trailing",
    "UPDATE l1 6 30",
    "REPORT ALL",
    "",
    "QUIT",
    "UPDATE l1 1 1",
], "Blank-line continuation, guarded branches and an early break.")

add_case("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "REGISTER x1",
    "REGISTER x1 Cond 5",
    "REGISTER x1 Cond five 10",
    "REGISTER x1 Cond 11 10",
    "UPDATE",
    "UPDATE missing 5 5",
    "LOG x1 s 9",
    "REMOVE",
    "FILTER",
    "FILTER a 10",
    "FILTER 5 -1",
    "REPORT",
    "ROLLBACK 1 extra",
    "EXIT extra",
    "REGISTER good Cond 4 10",
    "UPDATE good 5 20",
    "REPORT good",
    "EXIT",
], "Syntax, type and arity errors followed by recovery.")

add_case("18_err_domain_recovery", "error_handling", [
    "REGISTER q1 Flu 2 5",
    "REGISTER q1 Flu 2 5",
    "UPDATE absent 5 10",
    "LOG absent cough 4 20",
    "REMOVE absent",
    "REPORT absent",
    "ROLLBACK 9",
    "UPDATE q1 9 15",
    "REMOVE q1",
    "LOG q1 cough 3 10",
    "ROLLBACK 1",
    "REPORT q1",
    "REGISTER q1 Flu 6 40",
    "REGISTER q1 Flu 6 40",
    "FILTER 0 0",
    "EXIT",
], "Domain errors followed by state-preserving recovery.")

stress = []
ids = ["c%03d" % index for index in range(50)]
for identifier in ids:
    stress.append("REGISTER %s Condition%s %d %d" % (
        identifier, identifier.upper(), rng.randint(1, 10), rng.randint(0, 3650)
    ))
for _ in range(250):
    identifier = rng.choice(ids)
    stress.append("LOG %s symptom%d %d %d" % (
        identifier, rng.randint(1, 9), rng.randint(1, 10), rng.randint(0, 1440)
    ))
for _ in range(150):
    identifier = rng.choice(ids)
    stress.append("UPDATE %s %d %d" % (
        identifier, rng.randint(1, 10), rng.randint(0, 3650)
    ))
for _ in range(30):
    stress.append("FILTER %d %d" % (rng.randint(3, 8), rng.randint(0, 300)))
for _ in range(20):
    stress.append("REPORT " + rng.choice(ids + ["ALL"]))
for identifier in rng.sample(ids, 50):
    stress.append("REMOVE " + identifier)
stress.append("EXIT")
add_case("19_stress_scale", "stress", stress, "550 deterministic mixed operations at scale.")

churn = []
for index in range(50):
    identifier = "h%02d" % index
    churn.extend([
        "REGISTER %s Churn 5 %d" % (identifier, 50 + index),
        "UPDATE %s 7 %d" % (identifier, 80 + index),
        "LOG %s ache 6 20" % identifier,
        "LOG %s ache 4 15" % identifier,
        "FILTER 5 0",
        "REPORT " + identifier,
        "ROLLBACK 3",
        "REMOVE " + identifier,
        "ROLLBACK 1",
        "UPDATE %s 4 %d" % (identifier, 30 + index),
    ])
churn.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", churn, "500 interleaved create/undo/remove/query cycles.")

with open(os.path.join(TEST_DIR, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(
        {
            "schema_version": "2.0",
            "task_id": TASK_ID,
            "default_timeout_ms": 2000,
            "float_tol": None,
            "cases": CASES,
        },
        handle,
        indent=2,
    )
    handle.write("\n")
print("generated", len(CASES), "cases")
