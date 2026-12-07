"""Deterministic generator for the Harmonic Loop Creator case suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
ROOTS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
QUALS = ["maj", "min", "dom7", "maj7", "min7", "sus2", "sus4", "dim", "aug"]

CASES_LIST = []


def emit(case_id, tag, description, lines):
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def churn(rng, count, prefix):
    """Build an interleaved but mostly valid mutation stream."""
    lines = []
    ids = []
    for tick in range(count):
        pick = rng.random()
        if pick < 0.46 or not ids:
            step_id = "%s%d" % (prefix, tick)
            if len(ids) < 48:
                ids.append(step_id)
            lines.append("ADD %s %s %s %d %d" % (
                step_id, rng.choice(ROOTS), rng.choice(QUALS),
                rng.randint(1, 16), rng.randint(1, 127)))
        elif pick < 0.60:
            lines.append("SET %s %d %d" % (
                rng.choice(ids), rng.randint(1, 16), rng.randint(1, 127)))
        elif pick < 0.70:
            gone = rng.choice(ids)
            ids.remove(gone)
            lines.append("DEL %s" % gone)
        elif pick < 0.78:
            lines.append("MOVE %s %d" % (rng.choice(ids), rng.randrange(len(ids))))
        elif pick < 0.85:
            low = rng.randint(0, 12)
            lines.append("LIST %d %d" % (low, low + rng.randint(0, 10)))
        elif pick < 0.90:
            lines.append("RANK %d" % rng.randint(1, 12))
        elif pick < 0.95:
            lines.append("STATS")
        elif pick < 0.98:
            lines.append("TRANSPOSE %d" % rng.randint(-12, 12))
        else:
            lines.append(rng.choice(["UNDO", "TEMPO %d" % rng.randint(40, 300)]))
    return lines


emit("01_smoke_basic", "smoke", "Set tempo, add two chords, list and aggregate.",
     ["TEMPO 100", "ADD intro C maj 4", "ADD verse G dom7 4 90",
      "LIST 0 5", "STATS"])
emit("02_smoke_workflow", "smoke", "Full create-update-reorder-rank-undo workflow.",
     ["TEMPO 128", "ADD c1 D min 4 96", "ADD c2 A min7 2 110", "ADD c3 A# sus4 3 70",
      "SET c2 3 88", "MOVE c1 1", "LIST 0 9", "RANK 2", "UNDO", "LIST 0 9",
      "STATS", "QUIT"])
emit("03_func_add_list", "functional", "Default velocity, sub-ranges and clamped high bound.",
     ["ADD a C maj 1", "ADD b E min 2 33", "ADD c G sus2 3 127",
      "LIST 0 0", "LIST 1 2", "LIST 0 9", "LIST 5 9", "LIST 2 0"])
emit("04_func_set_delete", "functional", "Update beats and velocity, delete and re-list.",
     ["ADD k1 F maj7 4 70", "ADD k2 D min7 2", "ADD k3 B dim 8 55",
      "SET k2 6 101", "SET k3 1 1", "LIST 0 9", "DEL k2", "LIST 0 9", "STATS",
      "DEL k1", "DEL k3", "STATS"])
emit("05_func_move_chain", "functional", "Repeated reordering keeps order stable.",
     ["ADD p1 C maj 2", "ADD p2 D min 2", "ADD p3 E min 2",
      "ADD p4 F maj 2", "ADD p5 G dom7 2",
      "MOVE p5 0", "LIST 0 9", "MOVE p1 4", "LIST 0 9",
      "MOVE p3 1", "LIST 0 9", "MOVE p3 2", "LIST 0 9"])
emit("06_func_undo_stack", "functional", "Multi-level undo across add, tempo, transpose.",
     ["ADD u1 C maj 4", "TEMPO 60", "TRANSPOSE 7", "ADD u2 G min 2 90",
      "STATS", "UNDO", "UNDO", "LIST 0 9", "STATS",
      "UNDO", "UNDO", "UNDO", "UNDO"])
emit("07_func_rank_ties", "functional", "Equal tension scores break ties by id then pos.",
     ["ADD zz C maj 4", "ADD aa F maj 4", "ADD mm C min 4",
      "ADD bb A dim 4", "RANK 10", "RANK 1", "RANK 4", "SET zz 3 100", "RANK 3"])
emit("08_func_transpose_wrap", "functional", "Global shift wraps mod 12 in both directions.",
     ["ADD t1 C maj 4", "ADD t2 G# min 2", "TRANSPOSE 5", "LIST 0 9",
      "TRANSPOSE 9", "LIST 0 9", "TRANSPOSE -3", "LIST 0 9",
      "TRANSPOSE -24", "LIST 0 9", "STATS"])
emit("09_func_stats_aggregate", "functional", "Even median, floored means and quality tie.",
     ["ADD s1 C maj 1 10", "ADD s2 D min 2 20", "ADD s3 E maj 3 30",
      "ADD s4 F min 10 40", "STATS", "DEL s4", "STATS", "DEL s1", "STATS"])
emit("10_func_tempo_ms", "functional", "Tempo drives integer millisecond conversion.",
     ["ADD m1 C maj 4", "ADD m2 D min 3", "TEMPO 40", "STATS",
      "TEMPO 120", "STATS", "TEMPO 300", "STATS", "UNDO", "STATS"])
emit("11_edge_empty", "boundary", "Empty and whitespace-only input produce no output.",
     ["", "   ", "\t", ""])
emit("12_edge_thresholds", "boundary", "Inclusive numeric bounds swept from both sides.",
     ["ADD e1 C maj 1 1", "ADD e2 C maj 16 127",
      "ADD e3 C maj 0", "ADD e4 C maj 17", "ADD e5 C maj 4 0", "ADD e6 C maj 4 128",
      "TEMPO 39", "TEMPO 40", "TEMPO 300", "TEMPO 301",
      "TRANSPOSE 24", "TRANSPOSE -25", "LIST 0 63", "LIST 63 63", "LIST 0 0"])
emit("13_edge_zero_neg_extremes", "boundary", "Signed tokens, leading zeros and shift normalisation.",
     ["TEMPO +40", "TEMPO 0040", "ADD n1 C maj +1 0001", "ADD n2 D min 16 127",
      "TRANSPOSE -12", "TRANSPOSE -0", "TRANSPOSE -24", "TRANSPOSE 24",
      "LIST 0 9", "STATS"])
emit("14_edge_single_and_ties", "boundary", "Single element, duplicate ids and empty rank.",
     ["ADD solo A min 5 60", "STATS", "RANK 5", "ADD solo C maj 1",
      "ADD tie1 C aug 1", "ADD tie2 C aug 1", "RANK 9", "LIST 0 9", "DEL solo"])
emit("15_cf_early_exits", "control_flow", "QUIT halts the stream; blank lines are skipped.",
     ["ADD q1 C maj 4", "", "LIST 0 9", "QUIT", "ADD q2 D min 4", "STATS"])
emit("16_cf_loop_continue_break", "control_flow", "Guard clauses over scanning loops and recovery.",
     ["ADD r1 C maj 4", "ADD r2 D min 3", "ADD r3 E dim 2",
      "LIST 0 2", "LIST 3 9", "LIST 9 9", "DEL nope", "LIST 0 9",
      "ADD r4 F sus2 1", "MOVE r1 2", "LIST 0 3", "SET r2 0 50",
      "SET r2 8 200", "LIST 0 9", "RANK 2", "STATS"])
emit("17_err_syntax_args", "error_handling", "Unknown commands and wrong arities emit ERR codes.",
     ["HELLO", "ADD a C maj", "ADD a C maj 4 9 9", "TEMPO", "TEMPO 90 1",
      "LIST 1", "LIST 1 2 3", "STATS 1", "UNDO 2", "SET a 2", "DEL", "MOVE a",
      "RANK", "ADD x C maj 4", "LIST 0 0"])
emit("18_err_domain_recovery", "error_handling", "Domain failures recover into valid commands.",
     ["ADD a H maj 4", "ADD a C maj9 4", "ADD a C maj 0", "ADD a C maj 4 128",
      "ADD a C maj 4", "ADD a D min 2", "SET a 17 100", "SET a 2 100",
      "DEL ghost", "MOVE ghost 0", "MOVE a 9", "LIST 0 9", "STATS"])
emit("19_err_capacity", "error_handling", "Capacity 64 rejects new ids until a delete frees space.",
     ["ADD c%02d C maj 1" % i for i in range(64)] +
     ["ADD over C maj 1", "LIST 62 63", "DEL c00", "ADD over C maj 1", "STATS"])
emit("20_stress_scale", "stress", "600 deterministic mixed operations.",
     churn(random.Random(2026), 600, "s"))
emit("21_stress_churn", "stress", "Interleaved churn with undo, ranks and range scans.",
     churn(random.Random(777), 500, "z"))


def main():
    os.makedirs(CASES, exist_ok=True)
    for case in CASES_LIST:
        path = os.path.join(CASES, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p259_harmonic_loop_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES_LIST:
        timeout = 4000 if case["tag"] == "stress" else 2000
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": case["description"],
        })
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
