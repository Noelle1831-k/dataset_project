"""Deterministic semantic-preservation case generator for p097.

Writes tests/cases/*.in plus tests/manifest.json; the oracle outputs are
produced by `smoke_runner.py --record-oracle`, never by this script.
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)


def case(cid, tag, lines, desc):
    return {"id": cid, "tag": tag, "lines": lines, "description": desc}


def lesion(lid, sid, area, contrast, margin, count):
    return "LESION %s %s %d %d %d %d" % (lid, sid, area, contrast, margin, count)


def study(sid, modality, age, region):
    return "STUDY %s %s %d %s" % (sid, modality, age, region)


def build():
    out = []

    out.append(case("01_smoke_basic", "smoke", [
        study("S1", "CT", 44, "BRAIN"),
        lesion("L1", "S1", 900, 8000, 2000, 2),
        lesion("L2", "S1", 1200, 6000, 4000, 1),
        "QUERY S1",
        "STATS",
        "RANK 2",
    ], "one study, two lesions, query plus aggregate stats and a top-2 rank"))

    out.append(case("02_smoke_workflow", "smoke", [
        study("S2", "MRI", 61, "LIVER"),
        lesion("L3", "S2", 2500, 9000, 1500, 1),
        "MEASURE L3 -400 -1200",
        "UPDATE L3 margin 500",
        "REPORT S2",
        "DELETE L3",
        "UNDO 2",
        "QUERY S2",
        "QUIT",
    ], "measure, update, report, delete and a two-frame undo"))

    out.append(case("03_func_study_crud", "functional", [
        study("A1", "CT", 30, "CHEST"),
        study("A2", "US", 12, "ABDOMEN"),
        study("A3", "XR", 88, "SPINE"),
        study("A1", "CT", 31, "CHEST"),
        study("A4", "PET", 50, "BRAIN"),
        study("A5", "CT", 121, "CHEST"),
        "STATS",
        "RESET",
        "STATS",
        study("B1", "CT", 0, "CHEST"),
        "STATS",
    ], "study creation, duplicate id, bad modality, age range, reset"))

    out.append(case("04_func_lesion_severity", "functional", [
        study("S1", "CT", 55, "BRAIN"),
        lesion("L1", "S1", 8000, 9000, 1000, 1),
        lesion("L2", "S1", 4000, 7000, 2500, 2),
        lesion("L3", "S1", 300, 1000, 9000, 3),
        lesion("L4", "S1", 60000, 10000, 0, 1),
        "QUERY S1",
        "RANK 10",
        "STATS",
    ], "severity basis points and tier boundaries across four lesions"))

    out.append(case("05_func_measure_clamp", "functional", [
        study("S1", "CT", 40, "BRAIN"),
        lesion("L1", "S1", 500, 500, 500, 1),
        "MEASURE L1 100000 20000",
        "QUERY S1",
        "MEASURE L1 -999999 -999999",
        "QUERY S1",
        "MEASURE L9 1 1",
        "UPDATE L1 area 0",
        "UPDATE L1 contrast 99999",
        "QUERY S1",
    ], "clamping of area and contrast in both directions plus missing lesion"))

    out.append(case("06_func_update_fields", "functional", [
        study("S1", "CT", 40, "BRAIN"),
        lesion("L1", "S1", 1000, 6000, 3000, 1),
        "UPDATE L1 area 20000",
        "UPDATE L1 contrast 0",
        "UPDATE L1 margin 9000",
        "UPDATE L1 count 4",
        "UPDATE L1 count 99",
        "UPDATE L1 bogus 5",
        "UPDATE L2 area 5",
        "REPORT S1",
    ], "each updatable field, count clamp, bad field and missing lesion"))

    out.append(case("07_func_delete_and_empty", "functional", [
        study("S1", "CT", 40, "BRAIN"),
        lesion("L1", "S1", 1000, 5000, 2000, 1),
        lesion("L2", "S1", 2000, 7000, 1000, 2),
        "QUERY S1",
        "DELETE L1",
        "QUERY S1",
        "DELETE L2",
        "QUERY S1",
        "DELETE L2",
        "STATS",
        "REPORT S1",
    ], "deleting lesions down to an empty study and double delete error"))

    out.append(case("08_func_query_ordering", "functional", [
        study("S1", "CT", 50, "BRAIN"),
        lesion("L9", "S1", 3000, 6000, 2000, 1),
        lesion("L2", "S1", 3000, 6000, 2000, 1),
        lesion("L7", "S1", 3000, 6000, 2000, 1),
        lesion("L1", "S1", 9000, 8000, 3000, 2),
        "QUERY S1",
        "QUERY S9",
        "QUERY",
    ], "tie broken by ascending id, worst lesion first, unknown study"))

    out.append(case("09_func_rank_topk", "functional", [
        study("S1", "CT", 50, "BRAIN"),
        study("S2", "MRI", 70, "LIVER"),
        lesion("L1", "S1", 2000, 8000, 1000, 1),
        lesion("L2", "S2", 2000, 8000, 1000, 1),
        lesion("L3", "S1", 5000, 9000, 1000, 3),
        lesion("L4", "S2", 900, 1000, 8000, 1),
        "RANK 3",
        "RANK 99",
        "RANK 0",
        "RANK x",
        "RANK",
    ], "global top-k with equal-severity tie-break by area then id"))

    out.append(case("10_func_undo_multi", "functional", [
        study("S1", "CT", 40, "BRAIN"),
        lesion("L1", "S1", 1000, 5000, 2000, 1),
        "UPDATE L1 area 4000",
        "UPDATE L1 contrast 8000",
        lesion("L2", "S1", 2000, 4000, 3000, 1),
        "DELETE L2",
        "UNDO 2",
        "QUERY S1",
        "UNDO 9",
        "QUERY S1",
        "UNDO 9",
        "STATS",
    ], "multi-frame undo including create/delete inverse replay"))

    out.append(case("11_func_batch_atomic", "functional", [
        study("S1", "CT", 40, "BRAIN"),
        lesion("L1", "S1", 1000, 5000, 2000, 1),
        "BATCH 3",
        lesion("L2", "S1", 3000, 6000, 2000, 2),
        "UPDATE L1 area 2500",
        "DELETE L1",
        "QUERY S1",
        "BATCH 2",
        lesion("L3", "S1", 6000, 7000, 1000, 1),
        "DELETE L9",
        "STATS",
        "BATCH 65",
        "BATCH 1",
        study("S2", "US", 20, "KIDNEY"),
        "STATS",
    ], "atomic batch commit and rollback plus batch size overflow"))

    out.append(case("12_edge_empty", "boundary", [
        "",
        "   ",
        "\t  \t ",
    ], "empty and whitespace-only stdin yields no output"))

    out.append(case("13_edge_thresholds", "boundary", [
        study("S1", "CT", 60, "BRAIN"),
        lesion("L1", "S1", 500, 7000, 2500, 1),
        lesion("L2", "S1", 499, 7000, 2500, 1),
        lesion("L3", "S1", 500, 6999, 2500, 1),
        lesion("L4", "S1", 500, 7000, 2501, 1),
        "STATS",
        "QUERY S1",
        "UPDATE L1 margin 2500",
        "UPDATE L1 contrast 7000",
        "UPDATE L1 count 1",
        lesion("L5", "S1", 1, 0, 0, 1),
        lesion("L6", "S1", 100000, 10000, 10000, 50),
        "RANK 6",
    ], "exact boundaries for malignant flag, tiers and range limits"))

    out.append(case("14_edge_zero_neg_extremes", "boundary", [
        study("S0", "XR", 0, "R0"),
        lesion("L1", "S0", 1, 0, 0, 1),
        "MEASURE L1 -1 -1",
        "MEASURE L1 0 0",
        "UPDATE L1 count 0",
        "UPDATE L1 area -100",
        "UPDATE L1 margin -5",
        "QUERY S0",
        "STATS",
    ], "zero and negative deltas clamp to the legal minima"))

    out.append(case("15_edge_single_and_ties", "boundary", [
        study("S1", "US", 5, "NODE"),
        lesion("L1", "S1", 100, 100, 100, 1),
        "QUERY S1",
        "RANK 1",
        "RANK 2",
        lesion("L2", "S1", 100, 100, 100, 1),
        lesion("L10", "S1", 100, 100, 100, 1),
        "QUERY S1",
        "STATS",
        "REPORT S1",
    ], "single lesion, identical scores, lexicographic id ordering L10 vs L2"))

    out.append(case("16_cf_early_exits", "control_flow", [
        "QUIT",
        study("S1", "CT", 1, "A"),
        "STOP",
        "UNKNOWN arg",
        "STATS extra",
        "RESET extra",
        lesion("L1", "S1", 1000, 5000, 1000, 1),
        "QUERY S1",
        "UNDO 0",
        "UNDO -3",
    ], "early exits via quit, guard clauses and arity checks"))

    out.append(case("17_cf_loop_continue_break", "control_flow", [
        study("S1", "CT", 20, "A"),
        lesion("L1", "S1", 1000, 3000, 1000, 1),
        lesion("L2", "S1", 2000, 4000, 2000, 1),
        lesion("L3", "S1", 3000, 5000, 3000, 1),
        "BATCH 4",
        "UPDATE L1 contrast 3000",
        "UPDATE L2 margin 2000",
        "DELETE L9",
        "UPDATE L3 area 3000",
        "QUERY S1",
        "UNDO 3",
        "STATS",
        "BATCH 0",
        "BATCH 3",
        "DELETE L1",
        "DELETE L2",
        "DELETE L3",
        "QUERY S1",
    ], "batch loop with mixed successes, continue on failures and rollback"))

    out.append(case("18_err_syntax_args", "error_handling", [
        "STUDY",
        "STUDY S1 CT x A",
        "LESION L1",
        "LESION L1 S1 1 2 3",
        "MEASURE L1 1",
        "UPDATE L1 area",
        "DELETE",
        "UNDO",
        "REPORT",
        "RANK",
        "STATS 1 2",
        "STUDY S1 CT 40 A",
        lesion("L1", "S1", 1000, 5000, 2000, 1),
        "QUERY S1",
    ], "every arity and integer-parse failure followed by recovery"))

    out.append(case("19_err_domain_recovery", "error_handling", [
        "STUDY S1 ZZ 40 BRAIN",
        "STUDY S1 CT 40 BRAIN",
        "STUDY S1 CT 40 BRAIN",
        lesion("L1", "S9", 1000, 5000, 2000, 1),
        lesion("L1", "S1", 0, 5000, 2000, 1),
        lesion("L1", "S1", 1000, 10001, 2000, 1),
        lesion("L1", "S1", 1000, 5000, 2000, 1),
        lesion("L1", "S1", 1000, 5000, 2000, 1),
        "UPDATE L1 nope 4",
        "UPDATE L9 area 5",
        "MEASURE L1 x 5",
        "QUERY S1",
        "STATS",
        "UNDO 1",
        "QUERY S1",
    ], "domain and range errors each followed by a valid recovery command"))

    head = [
        study("S1", "CT", 40, "BRAIN"),
        study("S2", "MRI", 55, "LIVER"),
        study("S3", "US", 30, "KIDNEY"),
        study("S4", "XR", 70, "SPINE"),
    ]
    body = list(head)
    ids = 0
    for step in range(120):
        ids += 1
        sid = "S%d" % (1 + (ids % 4))
        body.append(lesion("L%d" % ids, sid, RNG.randint(20, 30000),
                           RNG.randint(0, 10000), RNG.randint(0, 10000),
                           RNG.randint(1, 6)))
        if step % 5 == 0:
            body.append("MEASURE L%d %d %d" % (ids, RNG.randint(-500, 500),
                                               RNG.randint(-1000, 1000)))
        if step % 7 == 0 and ids > 6:
            body.append("DELETE L%d" % (ids - 6))
        if step % 11 == 0:
            body.append("RANK 5")
            body.append("STATS")
        if step % 13 == 0:
            body.append("UNDO 2")
    body.append("QUERY S2")
    body.append("REPORT S1")
    body.append("STATS")
    out.append(case("20_stress_scale", "stress", body,
                    "600+ deterministic mixed commands at scale"))

    churn = [study("S1", "CT", 40, "BRAIN"), study("S2", "MRI", 66, "LIVER")]
    live = []
    n = 0
    for step in range(150):
        n += 1
        op = RNG.randint(0, 6)
        if op <= 1:
            lid = "L%d" % n
            live.append(lid)
            churn.append(lesion(lid, "S%d" % (1 + (n % 2)), RNG.randint(100, 9000),
                                RNG.randint(0, 10000), RNG.randint(0, 10000),
                                RNG.randint(1, 4)))
        elif op <= 3 and live:
            lid = live[RNG.randint(0, len(live) - 1)]
            churn.append("UPDATE %s %s %d" % (lid, ["area", "contrast", "margin", "count"][RNG.randint(0, 3)],
                                              RNG.randint(0, 12000)))
        elif op <= 4 and live:
            lid = live.pop(RNG.randint(0, len(live) - 1))
            churn.append("DELETE " + lid)
        elif op == 5:
            churn.append("UNDO %d" % RNG.randint(1, 4))
        else:
            churn.append("RANK %d" % RNG.randint(1, 8))
            churn.append("QUERY S1")
    churn.append("STATS")
    churn.append("REPORT S2")
    out.append(case("21_stress_adversarial_churn", "stress", churn,
                    "interleaved add/update/delete/undo/query churn"))

    out.append(case("22_func_stats_report", "functional", [
        study("S1", "CT", 45, "BRAIN"),
        lesion("L1", "S1", 2000, 8000, 2000, 1),
        lesion("L2", "S1", 4000, 9000, 1000, 2),
        lesion("L3", "S1", 100, 200, 9000, 1),
        "STATS",
        "REPORT S1",
        "UPDATE L2 area 1",
        "STATS",
        "REPORT S1",
        "RESET",
        "STATS",
        "REPORT S1",
    ], "mean/median/max/min and region rollup before and after mutation"))
    return out


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for item in build():
        text = "\n".join(item["lines"])
        if text != "":
            text += "\n"
        name = item["id"] + ".in"
        with open(os.path.join(CASES, name), "w", encoding="utf-8") as fh:
            fh.write(text)
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p097_medical_image_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2, sort_keys=False)
        fh.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
