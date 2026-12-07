#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases and the manifest."""

from __future__ import annotations

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)
CONDITIONS = ["CARDIAC", "ORTHO", "NEURO", "PULMONARY", "METABOLIC"]


def case(case_id, tag, description, lines):
    """Register one protocol input while retaining its manifest metadata."""
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": "\n".join(lines).rstrip() + "\n",
    }


def basic_functional_cases():
    """Return the smoke and functional command coverage cases."""
    result = []
    result.append(case("01_smoke_basic", "smoke", "Core add, list, and stats flow.", [
        "ADD 1001 HeelSlides ORTHO 2 15 8",
        "ADD 1002 March CARDIAC 1 30 12",
        "LIST",
        "STATS",
        "QUIT",
    ]))
    result.append(case("02_smoke_workflow", "smoke", "Prescribe, log, rank, undo workflow.", [
        "ADD 1101 ArmRaises PULMONARY 2 12 7",
        "PRESCRIBE sam 1101 3",
        "LOG sam 1101 12 7",
        "LOG sam 1101 10 6",
        "RANK sam",
        "UNDO",
        "RANK sam",
        "STATS",
    ]))
    result.append(case("03_func_add_update_list", "functional", "Adds and updates library records.", [
        "ADD 1201 SitToStand ORTHO 3 10 9",
        "ADD 1202 BallSqueeze NEURO 2 20 6",
        "ADD 1203 StepUps ORTHO 4 18 11",
        "UPDATE 1201 5 25 15",
        "LIST ORTHO",
        "UPDATE 1203 1 5 3",
        "LIST",
        "STATS",
    ]))
    result.append(case("04_func_delete_cascade", "functional", "Delete cascades through prescriptions.", [
        "ADD 1301 GripOpen ORTHO 2 12 5",
        "ADD 1302 GripClose ORTHO 2 12 5",
        "PRESCRIBE ana 1301 4",
        "PRESCRIBE ben 1301 2",
        "PRESCRIBE ben 1302 6",
        "DELETE 1301",
        "LIST ORTHO",
        "RANK ben",
        "STATS",
        "DELETE 1301",
    ]))
    result.append(case("05_func_prescribe_log", "functional", "Session totals drive adherence metrics.", [
        "ADD 1401 CalfRaise ORTHO 3 20 8",
        "ADD 1402 March CARDIAC 2 40 15",
        "PRESCRIBE mia 1401 4",
        "PRESCRIBE mia 1402 5",
        "LOG mia 1401 20 8",
        "LOG mia 1401 18 7",
        "LOG mia 1402 40 15",
        "LOG mia 1402 50 16",
        "LOG mia 1402 35 12",
        "RANK mia",
        "LIST CARDIAC",
    ]))
    result.append(case("06_func_rank_ties", "functional", "Equal scores break by completion and id.", [
        "ADD 1501 Alpha CARDIAC 2 20 10",
        "ADD 1502 Beta CARDIAC 4 40 20",
        "ADD 1503 Gamma CARDIAC 1 10 5",
        "PRESCRIBE zed 1503 4",
        "PRESCRIBE zed 1501 4",
        "PRESCRIBE zed 1502 4",
        "LOG zed 1501 20 5",
        "LOG zed 1503 10 2",
        "LOG zed 1502 40 10",
        "LOG zed 1501 20 5",
        "LOG zed 1503 10 3",
        "LOG zed 1502 40 10",
        "RANK zed",
    ]))
    result.append(case("07_func_undo_chain", "functional", "A chain of inverse snapshots.", [
        "ADD 1601 Bridge ORTHO 2 8 6",
        "PRESCRIBE leo 1601 2",
        "LOG leo 1601 8 6",
        "UPDATE 1601 4 16 12",
        "UNDO",
        "UNDO",
        "RANK leo",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
    ]))
    result.append(case("08_func_stats", "functional", "Global counts and mean score.", [
        "ADD 1701 A CARDIAC 1 10 5",
        "ADD 1702 B ORTHO 2 20 10",
        "ADD 1703 C NEURO 3 30 15",
        "PRESCRIBE p1 1701 2",
        "PRESCRIBE p1 1702 4",
        "PRESCRIBE p2 1703 5",
        "LOG p1 1701 10 5",
        "LOG p1 1701 10 5",
        "LOG p1 1702 20 10",
        "LOG p2 1703 15 7",
        "STATS",
        "DELETE 1702",
        "STATS",
    ]))
    result.append(case("09_func_condition_filter", "functional", "Filter every condition and absent scan.", [
        "ADD 1801 NeckTurn NEURO 1 10 4",
        "ADD 1802 BreathIn PULMONARY 2 12 6",
        "ADD 1803 SugarStep METABOLIC 3 30 14",
        "ADD 1804 PulseWalk CARDIAC 2 40 18",
        "ADD 1805 KneeBend ORTHO 4 8 5",
        "LIST NEURO",
        "LIST PULMONARY",
        "LIST METABOLIC",
        "LIST CARDIAC",
        "LIST ORTHO",
        "LIST NEURO",
        "LIST BAD",
    ]))
    result.append(case("10_func_multi_patient", "functional", "Independent patient leaderboards.", [
        "ADD 1901 Row CARDIAC 3 25 12",
        "ADD 1902 Lift ORTHO 2 8 6",
        "ADD 1903 Balance NEURO 4 12 9",
        "PRESCRIBE nia 1901 5",
        "PRESCRIBE nia 1903 2",
        "PRESCRIBE omar 1902 3",
        "PRESCRIBE omar 1901 4",
        "LOG nia 1901 25 12",
        "LOG nia 1901 25 12",
        "LOG nia 1903 6 4",
        "LOG omar 1902 8 6",
        "LOG omar 1902 8 6",
        "LOG omar 1901 10 3",
        "RANK nia",
        "RANK omar",
        "STATS",
    ]))
    return result


def boundary_cases():
    """Return empty, threshold, extreme, and tie boundary inputs."""
    result = []
    result.append(case("11_edge_empty", "boundary", "Blank and whitespace-only lines.", [
        "   ",
        "\t",
        "",
        "QUIT",
    ]))
    result.append(case("12_edge_thresholds", "boundary", "Exact numeric boundary sweeps.", [
        "ADD 2001 EdgeMin ORTHO 1 1 1",
        "ADD 2002 EdgeMax CARDIAC 5 500 120",
        "ADD 2003 DiffZero ORTHO 0 10 10",
        "ADD 2004 DiffHigh ORTHO 6 10 10",
        "ADD 2005 RepsZero ORTHO 1 0 10",
        "ADD 2006 RepsHigh ORTHO 1 501 10",
        "ADD 2007 MinZero ORTHO 1 10 0",
        "ADD 2008 MinHigh ORTHO 1 10 121",
        "PRESCRIBE low 2001 21",
        "PRESCRIBE high 2002 1",
        "PRESCRIBE bad 2001 0",
        "PRESCRIBE bad 2001 22",
        "LOG low 2001 0 0",
        "LOG low 2001 1000 600",
        "LOG high 2002 500 120",
        "LOG high 2002 500 120",
        "RANK low",
        "RANK high",
        "STATS",
    ]))
    result.append(case("13_edge_zero_neg_extremes", "boundary", "Zero, negatives, signs, and maximum id.", [
        "ADD -1 Negative ORTHO 2 10 5",
        "ADD 0 Zero ORTHO 2 10 5",
        "ADD +1 Plus ORTHO 2 10 5",
        "ADD 0001 Leading ORTHO 1 1 1",
        "ADD 1000000 MaxId METABOLIC 5 500 120",
        "ADD 1000001 TooBig METABOLIC 5 500 120",
        "ADD 2101 Tiny ORTHO 1 1 1",
        "PRESCRIBE z 2101 1",
        "LOG z 2101 0 0",
        "UPDATE 2101 5 500 120",
        "DELETE 2101",
        "STATS",
    ]))
    result.append(case("14_edge_single_and_ties", "boundary", "Single record and deterministic equality.", [
        "ADD 2201 Only ORTHO 3 10 5",
        "PRESCRIBE solo 2201 2",
        "LOG solo 2201 10 5",
        "RANK solo",
        "PRESCRIBE duo 2201 2",
        "LOG duo 2201 10 5",
        "RANK duo",
        "UPDATE 2201 1 10 5",
        "RANK solo",
        "LIST",
    ]))
    return result


def control_and_error_cases():
    """Return control-flow, syntax-error, and recovery suites."""
    result = []
    result.append(case("15_cf_early_exits", "control_flow", "Guard exits and QUIT short circuit.", [
        "ADD 2301 First CARDIAC 1 10 5",
        "STATS",
        "LIST",
        "BOGUS 1 2 3",
        "RANK nobody",
        "QUIT",
        "ADD 2302 Hidden ORTHO 1 1 1",
        "STATS",
    ]))
    result.append(case("16_cf_loop_continue_break", "control_flow", "Alternating scans and recovery loops.", [
        "ADD 2401 One CARDIAC 1 10 5",
        "ADD 2402 Two ORTHO 2 20 10",
        "ADD 2403 Three NEURO 3 30 15",
        "PRESCRIBE loop 2401 3",
        "PRESCRIBE loop 2402 3",
        "LOG loop 2401 5 2",
        "BAD",
        "LIST CARDIAC",
        "LOG loop 2402 40 20",
        "LIST ORTHO",
        "RANK loop",
        "UNDO",
        "RANK loop",
        "LOG loop 2401 10 5",
        "LOG loop 2402 20 10",
        "LIST NEURO",
        "STATS",
    ]))
    result.append(case("17_err_syntax_args", "error_handling", "Malformed fields and arity, then recovery.", [
        "ADD",
        "ADD 2501",
        "ADD 2501 Good ORTHO 2 10 5 extra",
        "ADD bad Good ORTHO 2 10 5",
        "ADD 2501 Bad$Name ORTHO 2 10 5",
        "ADD 2501 Good ortho 2 10 5",
        "ADD 2501 Good ORTHO -2 10 5",
        "UPDATE 2501 2 10",
        "UPDATE 2501 2 10 5 6",
        "DELETE",
        "DELETE 2501 2502",
        "PRESCRIBE",
        "PRESCRIBE bad$ 2501 2",
        "PRESCRIBE p 2501 two",
        "LOG p 2501 -1 5",
        "LOG p 2501 5 -1",
        "LIST ORTHO NEURO",
        "RANK p q",
        "STATS extra",
        "UNDO extra",
        "ADD 2501 Good ORTHO 2 10 5",
        "PRESCRIBE p 2501 2",
        "LOG p 2501 10 5",
        "RANK p",
    ]))
    result.append(case("18_err_domain_recovery", "error_handling", "Domain failures followed by valid work.", [
        "UNDO",
        "UPDATE 2601 2 10 5",
        "DELETE 2601",
        "PRESCRIBE p 2601 2",
        "ADD 2601 Valid NEURO 2 10 5",
        "ADD 2601 Again NEURO 2 10 5",
        "PRESCRIBE p 2601 2",
        "PRESCRIBE p 2601 3",
        "LOG p 2601 10 5",
        "RANK ghost",
        "STATS",
        "DELETE 2601",
        "STATS",
        "UNDO",
        "RANK p",
        "ADD 2602 Other ORTHO 1 5 3",
        "LOG p 2602 1 1",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
    ]))
    return result


def exercise_line(exercise_id, index):
    """Create one deterministic exercise command."""
    name = "Ex{:03d}".format(index)
    condition = CONDITIONS[index % len(CONDITIONS)]
    difficulty = 1 + (index % 5)
    reps = 5 + (index * 7) % 90
    minutes = 3 + (index * 11) % 40
    return "ADD {} {} {} {} {} {}".format(
        exercise_id, name, condition, difficulty, reps, minutes
    )


def stress_scale():
    """Create a 600+ command scale workload."""
    lines = []
    ids = []
    for index in range(120):
        exercise_id = 3001 + index
        ids.append(exercise_id)
        lines.append(exercise_line(exercise_id, index))
    pairs = []
    for patient_index in range(20):
        patient = "bulk{:02d}".format(patient_index)
        for offset in range(4):
            exercise_id = ids[patient_index * 4 + offset]
            target = 1 + ((patient_index + offset) % 21)
            pairs.append((patient, exercise_id))
            lines.append("PRESCRIBE {} {} {}".format(patient, exercise_id, target))
    for _ in range(250):
        patient, exercise_id = RNG.choice(pairs)
        reps = RNG.randrange(0, 81)
        minutes = RNG.randrange(0, 31)
        lines.append("LOG {} {} {} {}".format(patient, exercise_id, reps, minutes))
    for index in range(40):
        exercise_id = RNG.choice(ids)
        lines.append("UPDATE {} {} {} {}".format(
            exercise_id,
            1 + index % 5,
            5 + (index * 13) % 120,
            3 + (index * 17) % 60,
        ))
    for index in range(30):
        lines.append("DELETE {}".format(ids[-1 - index]))
    for index in range(30):
        lines.append("LIST {}".format(CONDITIONS[index % len(CONDITIONS)]))
    for index in range(20):
        lines.append("RANK bulk{:02d}".format(index % 20))
    for _ in range(15):
        lines.append("STATS")
    for _ in range(35):
        lines.append("UNDO")
    lines.append("QUIT")
    return case("19_stress_scale", "stress", "Large library, sessions, filters, stats, and undo.", lines)


def adversarial_churn():
    """Create an interleaved mutation/rollback/query workload."""
    lines = []
    ids = []
    pairs = []
    patients = ["churn{:02d}".format(index) for index in range(12)]
    for index in range(80):
        exercise_id = 4001 + index
        ids.append(exercise_id)
        lines.append(exercise_line(exercise_id, index + 3))
    for index, exercise_id in enumerate(ids[:48]):
        patient = patients[index % len(patients)]
        pairs.append((patient, exercise_id))
        lines.append("PRESCRIBE {} {} {}".format(patient, exercise_id, 1 + index % 21))
    for index in range(100):
        patient, exercise_id = pairs[index % len(pairs)]
        lines.append("LOG {} {} {} {}".format(
            patient, exercise_id, 5 + (index * 3) % 60, 2 + index % 20
        ))
    for index in range(40):
        exercise_id = ids[index]
        lines.append("UPDATE {} {} {} {}".format(
            exercise_id, 1 + index % 5, 10 + index, 5 + index % 30
        ))
    for index in range(25):
        if index % 2 == 0:
            lines.append("UNDO")
        else:
            lines.append("DELETE {}".format(ids[-1 - index]))
        lines.append("LIST {}".format(CONDITIONS[index % len(CONDITIONS)]))
    for index in range(25):
        patient = patients[index % len(patients)]
        lines.append("RANK {}".format(patient))
        lines.append("STATS")
    while len(lines) < 600:
        mode = len(lines) % 7
        if mode == 0:
            exercise_id = 5001 + len(lines)
            lines.append(exercise_line(exercise_id, len(lines)))
        elif mode == 1:
            lines.append("LIST {}".format(CONDITIONS[len(lines) % len(CONDITIONS)]))
        elif mode == 2:
            lines.append("PRESCRIBE {} {} 3".format(
                patients[len(lines) % len(patients)],
                ids[(len(lines) * 3) % len(ids)],
            ))
        elif mode == 3:
            patient, exercise_id = pairs[len(lines) % len(pairs)]
            lines.append("LOG {} {} {} {}".format(
                patient, exercise_id, 1 + len(lines) % 50, len(lines) % 25
            ))
        elif mode == 4:
            lines.append("UNDO")
        elif mode == 5:
            lines.append("DELETE {}".format(ids[len(lines) % len(ids)]))
        else:
            lines.append("STATS")
    lines = lines[:600]
    lines.append("QUIT")
    return case("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn.", lines)


def main():
    """Write all inputs and a schema-2.0 manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    all_cases = basic_functional_cases() + boundary_cases() + control_and_error_cases()
    all_cases.append(stress_scale())
    all_cases.append(adversarial_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p446_medical_exercise_assistant",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in all_cases:
        input_name = entry["id"] + ".in"
        (CASES / input_name).write_text(entry["text"], encoding="utf-8")
        manifest["cases"].append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": "cases/" + input_name,
            "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated {} cases".format(len(all_cases)))


if __name__ == "__main__":
    main()
