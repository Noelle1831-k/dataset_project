"""Generate the deterministic Model-B chord CLI case corpus."""
import json
import random
from pathlib import Path

ROOTS = ["C", "D", "E", "F", "G", "A", "B"]
QUALITIES = ["maj", "min", "dom7", "dim", "aug", "sus2", "sus4"]


def add(event_id, chord, quality, beats, velocity):
    return (f"ADD id={event_id} chord={chord} quality={quality} "
            f"beats={beats} velocity={velocity}")


def build_cases():
    """Return (id, tag, description, command-lines) tuples."""
    rng = random.Random(7777)
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Single add and inspect.",
                  [add(1, "C", "maj", 4, 80), "INSPECT id=1", "EXIT"]))
    cases.append(("02_smoke_workflow", "smoke", "Add, update, filter, report.",
                  [add(1, "C", "maj", 4, 72), add(2, "A", "min", 2, 96),
                   "UPDATE id=2 beats=4 velocity=88",
                   "FILTER sort=velocity dir=desc", "REPORT", "EXIT"]))
    cases.append(("03_func_add_update_inspect", "functional", "Every update field.",
                  [add(7, "D", "min", 3, 64), "INSPECT id=7",
                   "UPDATE id=7 chord=G", "UPDATE id=7 quality=dom7",
                   "UPDATE id=7 beats=8", "UPDATE id=7 velocity=101",
                   "INSPECT id=7", "UPDATE id=7", "EXIT"]))
    cases.append(("04_func_remove_lookup", "functional", "Removal and missing IDs.",
                  [add(5, "E", "sus2", 2, 58), add(6, "F", "aug", 5, 111),
                   "INSPECT id=6", "REMOVE id=5", "INSPECT id=5",
                   "REMOVE id=6", "REMOVE id=6", "FILTER", "EXIT"]))
    cases.append(("05_func_filter_bounds", "functional", "Inclusive predicates.",
                  [add(1, "C", "maj", 1, 45), add(2, "C", "min", 2, 60),
                   add(3, "D", "maj", 3, 75), add(4, "D", "dom7", 4, 90),
                   add(5, "E", "min", 6, 105),
                   "FILTER min_beats=2 max_beats=4",
                   "FILTER min_velocity=60 max_velocity=90",
                   "FILTER chord=C", "FILTER quality=min",
                   "FILTER chord=C quality=maj min_velocity=80",
                   "FILTER chord=Z", "EXIT"]))
    cases.append(("06_func_filter_sorting", "functional", "Stable multi-key sorts.",
                  [add(4, "G", "maj", 2, 70), add(2, "C", "min", 2, 90),
                   add(3, "A", "maj", 4, 70), add(1, "F", "dim", 2, 90),
                   "FILTER sort=beats dir=asc",
                   "FILTER sort=beats dir=desc",
                   "FILTER sort=chord dir=desc",
                   "FILTER sort=velocity dir=desc",
                   "FILTER sort=id dir=desc", "EXIT"]))
    cases.append(("07_func_filter_limit_ties", "functional", "Top-K tie behavior.",
                  [add(i, ROOTS[i % 7], "maj", 1 + i % 4, 50 + (i % 3) * 10)
                   for i in range(1, 7)] +
                  ["FILTER sort=velocity dir=desc limit=3",
                   "FILTER sort=chord dir=desc limit=2",
                   "FILTER sort=beats dir=asc limit=4", "EXIT"]))
    cases.append(("08_func_report_metrics", "functional", "Even count median and top tie.",
                  [add(1, "C", "maj", 4, 41), add(2, "C", "min", 3, 90),
                   add(3, "G", "maj", 2, 70), add(4, "D", "maj", 5, 120),
                   "REPORT", "REMOVE id=1", "REPORT", "EXIT"]))
    cases.append(("09_func_rollback_chain", "functional", "Multi-step snapshot replay.",
                  [add(1, "C", "maj", 4, 80), add(2, "D", "min", 2, 60),
                   add(3, "E", "dom7", 3, 70), "UPDATE id=2 velocity=110",
                   "ROLLBACK steps=1", "INSPECT id=2",
                   "ROLLBACK steps=2", "FILTER", "ROLLBACK steps=1",
                   "INSPECT id=1", "ROLLBACK steps=5", "EXIT"]))
    cases.append(("10_func_cross_command", "functional", "Cross-command state coherence.",
                  [add(1, "A", "min", 4, 60), add(2, "B", "maj", 2, 80),
                   "FILTER chord=A", "UPDATE id=1 quality=maj beats=8",
                   "FILTER sort=beats dir=desc", "REPORT", "REMOVE id=2",
                   "REPORT", "ROLLBACK steps=1", "REPORT", "EXIT"]))
    cases.append(("11_edge_empty", "boundary", "Empty track query behavior.",
                  ["", "   ", "FILTER", "REPORT", "INSPECT id=1",
                   "ROLLBACK steps=1", "EXIT"]))
    cases.append(("12_edge_thresholds", "boundary", "Exact min/max accepted bounds.",
                  [add(1, "C", "maj", 1, 40), add(9999, "B", "sus4", 16, 120),
                   "FILTER min_beats=1 max_beats=1",
                   "FILTER min_velocity=40 max_velocity=40",
                   "FILTER min_velocity=120 max_velocity=120",
                   add(2, "C", "maj", 17, 80), add(3, "C", "maj", 0, 80),
                   add(4, "C", "maj", 4, 39), add(5, "C", "maj", 4, 121),
                   add(0, "C", "maj", 4, 80), add(10000, "C", "maj", 4, 80),
                   "EXIT"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Signed and extreme rejects.",
                  [add(-1, "C", "maj", 4, 80), add(1, "C", "maj", -1, -40),
                   add(2, "C", "maj", 4, 80),
                   "UPDATE id=2 velocity=-1", "UPDATE id=2 beats=0",
                   "FILTER min_beats=-1", "FILTER min_velocity=999",
                   "FILTER limit=0", "ROLLBACK steps=0",
                   "ROLLBACK steps=999", "REPORT", "EXIT"]))
    cases.append(("14_edge_single_and_ties", "boundary", "Singleton report and lexical ties.",
                  [add(1, "C", "maj", 3, 77), "REPORT",
                   "INSPECT id=1", "FILTER sort=chord dir=desc",
                   add(2, "G", "min", 3, 77), add(3, "A", "dom7", 3, 77),
                   "REPORT", "FILTER sort=beats dir=desc limit=2", "EXIT"]))
    cases.append(("15_cf_early_exits", "control_flow", "Guard clauses and early exit.",
                  ["BOGUS", "EXIT extra=1", add(1, "C", "maj", 4, 80),
                   "FILTER", "EXIT", add(2, "D", "min", 2, 60), "REPORT"]))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Blank/error continue then quit.",
                  ["", "ADD id=1", "   ", "NOPE", add(1, "C", "maj", 4, 80),
                   "EXIT extra=1", "UPDATE id=1 beats=8", "QUIT",
                   "REPORT"]))
    cases.append(("17_err_syntax_args", "error_handling", "Malformed tokens recover cleanly.",
                  ["ADD", "ADD id=1 chord=C quality=maj beats=4 velocity",
                   "WAT id=1", "FILTER foo=bar",
                   "ADD id=1 id=2 chord=C quality=maj beats=4 velocity=80",
                   "ADD id=1 chord=C quality=maj beats=4 velocity=abc",
                   "EXIT"]))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by recovery.",
                  [add(1, "C", "maj", 4, 80), add(1, "D", "min", 2, 60),
                   "UPDATE id=99 beats=3", "UPDATE id=1 chord=H",
                   "UPDATE id=1 quality=Maj", "UPDATE id=1 beats=99",
                   "INSPECT id=99", "REMOVE id=99",
                   "ROLLBACK steps=1", add(2, "G", "dom7", 3, 95),
                   "FILTER sort=velocity dir=desc", "REPORT", "EXIT"]))

    stress = []
    for event_id in range(1, 121):
        stress.append(add(event_id, ROOTS[event_id % 7],
                          QUALITIES[event_id % 7], 1 + event_id % 16,
                          40 + event_id % 81))
    for event_id in range(1, 121):
        stress.append(f"UPDATE id={event_id} velocity={40 + (event_id * 7) % 81}")
    for index in range(80):
        stress.append(f"FILTER sort={rng.choice(['id', 'chord', 'beats', 'velocity'])} "
                      f"dir={rng.choice(['asc', 'desc'])} limit={rng.randint(1, 20)}")
    for index in range(80):
        stress.append("REPORT")
    for index in range(80):
        stress.append(f"INSPECT id={rng.randint(1, 120)}")
    for index in range(80):
        stress.append(f"REMOVE id={rng.randint(1, 120)}")
    for index in range(40):
        stress.append(f"ROLLBACK steps={rng.randint(1, 3)}")
    for event_id in range(121, 141):
        stress.append(add(event_id, ROOTS[event_id % 7], "sus4",
                          1 + event_id % 16, 40 + event_id % 81))
    stress.append("EXIT")
    cases.append(("19_stress_scale", "stress", "620-command deterministic scale run.", stress))

    churn = []
    for cycle in range(1, 21):
        event_id = 200 + cycle
        churn.extend([
            add(event_id, ROOTS[cycle % 7], QUALITIES[cycle % 7], 1 + cycle % 16, 40 + cycle),
            f"UPDATE id={event_id} velocity={60 + cycle}",
            f"FILTER chord={ROOTS[cycle % 7]} sort=velocity dir=desc",
            "REPORT", f"REMOVE id={event_id}", "ROLLBACK steps=1",
            f"UPDATE id={event_id} beats={1 + cycle % 8}",
            f"REMOVE id={event_id}", "FILTER sort=id dir=asc"])
        if cycle % 5 == 0:
            churn.append("ROLLBACK steps=2")
    churn.extend(["REPORT", "EXIT"])
    cases.append(("20_stress_adversarial_churn", "stress",
                  "Interleaved create/update/remove/rollback cycles.", churn))
    return cases


def main():
    """Write .in files and the manifest beside this generator."""
    here = Path(__file__).resolve().parent
    cases_dir = here / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, lines in build_cases():
        in_path = cases_dir / f"{case_id}.in"
        in_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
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
        "task_id": "p206_music_chord_finder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (here / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
