"""Deterministic semantic-preservation case generator for p196."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
TASK_ID = "p196_data_classifier"
SEED = 2026


def sample_lines(dataset, rows, features):
    lines = []
    for row in rows:
        sid, label, values = row
        lines.append("SET {} {} {} {}".format(dataset, sid, label, " ".join(map(str, values))))
    return lines


def build_cases():
    rng = random.Random(SEED)
    cases = []

    cases.append((
        "01_smoke_basic", "smoke",
        ["CREATE iris 2 2"] + sample_lines("iris", [
            ("r1", 0, (0, 0)), ("r2", 0, (1, 1)),
            ("r3", 1, (8, 8)), ("r4", 1, (9, 9)),
        ], 2) + [
            "TRAIN iris 1", "PREDICT iris 0 0", "PREDICT iris 12 12",
            "EVAL iris", "QUIT",
        ],
        "Create, label, train, predict and evaluate a tiny dataset."))

    cases.append((
        "02_smoke_workflow", "smoke",
        ["CREATE w 3 3",
         "SET w a 0 1 2 3", "SET w b 1 5 6 7", "SET w c 2 9 9 9",
         "TRAIN w 2", "PREDICT w 4 5 6", "SET w b 2 8 9 10",
         "UNDO", "EVAL w", "DEL w c", "UNDO", "QUIT"],
        "Upsert, undo, delete rollback and a multi-class evaluation."))

    cases.append((
        "03_func_create_set", "functional",
        ["CREATE d 2 3"] + sample_lines("d", [
            ("a", 0, (1, 2)), ("b", 0, (2, 3)), ("c", 1, (7, 8)),
            ("e", 1, (8, 9)), ("f", 2, (-2, -1)),
        ], 2) + ["PREDICT d 0 0", "EVAL d", "QUIT"],
        "Three-class dataset creation and basic SET behavior."))

    cases.append((
        "04_func_upsert_update", "functional",
        ["CREATE u 2 2", "SET u x 0 0 0", "SET u y 1 10 10",
         "TRAIN u 1", "PREDICT u 4 4", "SET u x 1 10 10",
         "PREDICT u 4 4", "UNDO", "PREDICT u 4 4",
         "SET u x 0 -10 -10", "PREDICT u 0 0", "QUIT"],
        "SET replacement changes votes and UNDO restores the old row."))

    cases.append((
        "05_func_delete_undo", "functional",
        ["CREATE z 2 2", "SET z a 0 0 0", "SET z b 0 1 1",
         "SET z c 1 8 8", "SET z d 1 9 9", "TRAIN z 1",
         "DEL z d", "DEL z c", "EVAL z", "PREDICT z 20 20",
         "UNDO", "EVAL z", "UNDO", "EVAL z", "QUIT"],
        "Deletion changes model inputs and successive UNDOs restore rows."))

    cases.append((
        "06_func_train_predict", "functional",
        ["CREATE k 2 2"] + sample_lines("k", [
            ("n1", 0, (0, 0)), ("n2", 0, (0, 2)), ("n3", 0, (2, 1)),
            ("n4", 1, (10, 10)), ("n5", 1, (12, 10)), ("n6", 1, (10, 12)),
        ], 2) + [
            "TRAIN k 3", "PREDICT k 1 1", "PREDICT k 9 9",
            "PREDICT k 5 5", "PREDICT k 11 11", "EVAL k", "QUIT",
        ],
        "k=3 voting, confidence and class-distance arithmetic."))

    cases.append((
        "07_func_eval_ranking", "functional",
        ["CREATE r 3 3"] + sample_lines("r", [
            ("a", 0, (0, 0, 0)), ("b", 0, (0, 1, 0)),
            ("c", 1, (5, 5, 5)), ("d", 1, (5, 6, 5)),
            ("e", 2, (9, 1, 9)), ("f", 2, (8, 1, 8)),
        ], 3) + ["TRAIN r 1", "EVAL r", "TRAIN r 4", "EVAL r", "QUIT"],
        "Evaluation report ordering and precision ties across classes."))

    cases.append((
        "08_func_undo_stack_multi", "functional",
        ["CREATE m 1 2", "SET m p 0 0", "SET m q 1 10",
         "TRAIN m 1", "SET m p 1 5", "DEL m q",
         "UNDO", "UNDO", "UNDO", "UNDO", "PREDICT m 0", "QUIT"],
        "LIFO undo replay across create, set, train and delete."))

    cases.append((
        "09_func_cross_dataset", "functional",
        ["CREATE alpha 2 2", "CREATE beta 1 2",
         "SET alpha a0 0 0 0", "SET alpha a1 1 4 4",
         "SET beta b0 0 7", "SET beta b1 1 -3",
         "TRAIN alpha 1", "TRAIN beta 1",
         "PREDICT alpha 2 2", "PREDICT beta 1",
         "DEL beta b1", "EVAL alpha", "UNDO", "PREDICT beta -4", "QUIT"],
        "Independent dataset state and training hyperparameters."))

    cases.append((
        "10_func_ties_and_ids", "functional",
        ["CREATE tie 2 3",
         "SET tie a 1 4 5", "SET tie b 2 4 5", "SET tie c 0 4 5",
         "SET tie d 1 5 5", "SET tie e 2 3 5",
         "TRAIN tie 5", "PREDICT tie 4 5", "PREDICT tie 4 5",
         "EVAL tie", "QUIT"],
        "Equal distances elect the smallest class id deterministically."))

    cases.append((
        "11_edge_empty", "boundary", ["", "   ", "\t", "  \t  "],
        "Empty and whitespace-only stdin exits cleanly with no output."))

    cases.append((
        "12_edge_thresholds", "boundary",
        ["CREATE lim 1 2",
         "SET lim low 0 -10000", "SET lim high 1 10000",
         "TRAIN lim 1", "TRAIN lim 2",
         "PREDICT lim 10000", "PREDICT lim -10000",
         "PREDICT lim 0", "EVAL lim",
         "CREATE wide 8 8",
         "SET wide x 0 " + " ".join(["-10000"] * 8),
         "SET wide y 7 " + " ".join(["10000"] * 8),
         "TRAIN wide 1", "PREDICT wide " + " ".join(["0"] * 8),
         "QUIT"],
        "Exact endpoints for k, class count, feature count and coordinates."))

    cases.append((
        "13_edge_zero_neg_extremes", "boundary",
        ["CREATE neg 2 2",
         "SET neg z 0 0 -0", "SET neg n 1 -7 -9",
         "SET neg o 0 -10000 10000", "SET neg p 1 10000 -10000",
         "TRAIN neg 2", "PREDICT neg 0 0", "PREDICT neg -10000 -10000",
         "PREDICT neg 10000 10000", "EVAL neg", "QUIT"],
        "Signed zero, negative coordinates and large squared distances."))

    cases.append((
        "14_edge_single_and_ties", "boundary",
        ["CREATE one 1 2",
         "SET one a 0 3", "SET one b 1 7",
         "TRAIN one 1", "PREDICT one 5", "EVAL one",
         "SET one c 1 3", "TRAIN one 3", "PREDICT one 3",
         "EVAL one", "QUIT"],
        "Two-row model, midpoint tie, and repeated-coordinate tie break."))

    cases.append((
        "15_cf_early_exits", "control_flow",
        ["BOGUS", "CREATE", "CREATE d 2", "CREATE bad! 2 2",
         "TRAIN ghost 1", "SET ghost a 0 1 2", "DEL ghost a",
         "CREATE d 2 2", "SET d bad-label x 1 2", "SET d a 0 1 2",
         "SET d b 1 3 4", "TRAIN d 0", "TRAIN d 9",
         "PREDICT d 1", "PREDICT d 2 3 4 5", "EVAL d", "QUIT"],
        "Guard clauses and early returns for malformed command shapes."))

    cases.append((
        "16_cf_loop_continue_break", "control_flow",
        ["CREATE flow 2 2"] + sample_lines("flow", [
            ("s%02d" % i, i % 2, (i, (i * 3) % 11)) for i in range(10)
        ], 2) + [
            "TRAIN flow 4", "PREDICT flow 0 0", "PREDICT flow 9 5",
            "SET flow s00 1 10 10", "PREDICT flow 0 0",
            "DEL flow s03", "UNDO", "TRAIN flow 7", "EVAL flow",
            "PREDICT flow 1", "QUIT"],
        "Repeated command loops with continue/break-style recovery paths."))

    cases.append((
        "17_err_syntax_args", "error_handling",
        ["CREATE", "CREATE d", "CREATE d 2 2 9", "CREATE 123 2 2",
         "SET", "SET d", "SET d x", "SET d x 0", "SET d x 0 1",
         "SET d x 0 1 2", "DEL", "DEL d", "TRAIN", "TRAIN d",
         "PREDICT", "EVAL", "EVAL d extra", "UNDO extra", "QUIT"],
        "Arity, identifier and numeric syntax errors without termination."))

    cases.append((
        "18_err_domain_recovery", "error_handling",
        ["CREATE d 2 2", "CREATE d 2 2", "SET d a 2 1 2",
         "SET d a 0 10001 0", "SET d a 0 1 2", "SET d b 1 8 8",
         "TRAIN d 1", "PREDICT d 4 4", "SET d b 1 7",
         "SET d a 0 9 9", "SET d a 0 1 2", "DEL d nope",
         "UNDO", "PREDICT d 4 4", "EVAL d", "QUIT"],
        "Domain failures are followed by valid recovery and UNDO commands."))

    lines = ["CREATE scale 2 3"]
    for i in range(120):
        label = i % 3
        lines.append("SET scale s{:03d} {} {} {}".format(
            i, label, rng.randint(-60, 60), rng.randint(-60, 60)))
    lines.append("TRAIN scale 7")
    for i in range(500):
        if i % 19 == 0:
            sid = "s{:03d}".format((i * 11) % 120)
            lines.append("SET scale {} {} {} {}".format(
                sid, i % 3, rng.randint(-60, 60), rng.randint(-60, 60)))
        elif i % 31 == 0:
            lines.append("UNDO")
        elif i % 47 == 0:
            lines.append("EVAL scale")
        elif i % 71 == 0:
            lines.append("DEL scale s{:03d}".format((i * 5) % 120))
        else:
            lines.append("PREDICT scale {} {}".format(
                rng.randint(-70, 70), rng.randint(-70, 70)))
    lines.append("QUIT")
    cases.append((
        "19_stress_scale", "stress", lines,
        "Deterministic 600-plus command scale workload with mixed operations."))

    lines = ["CREATE churn 2 2", "CREATE side 1 2"]
    for i in range(30):
        lines.append("SET churn c{:02d} {} {} {}".format(
            i, i % 2, (i * 7) % 31 - 15, (i * 5) % 29 - 14))
    lines.append("TRAIN churn 5")
    for i in range(260):
        bucket = i % 12
        sid = "c{:02d}".format((i * 3) % 30)
        if bucket == 0:
            lines.append("SET churn {} {} {} {}".format(
                sid, i % 2, (i * 13) % 41 - 20, (i * 17) % 43 - 21))
        elif bucket == 1:
            lines.append("SET churn new{} 0 {} 1".format(i, i % 9))
        elif bucket == 2:
            lines.append("DEL churn " + sid)
        elif bucket == 3:
            lines.append("UNDO")
        elif bucket == 4:
            lines.append("TRAIN churn {}".format(1 + i % 9))
        elif bucket == 5:
            lines.append("EVAL churn")
        elif bucket == 6:
            lines.append("SET side q{} 1 {}".format(i, i % 17))
        elif bucket == 7:
            lines.append("UNDO")
        elif bucket == 8:
            lines.append("PREDICT churn {} {}".format(i % 23 - 11, i % 19 - 9))
        elif bucket == 9:
            lines.append("SET side q{} 0 {}".format(i, -i % 17))
        elif bucket == 10:
            lines.append("DEL side q{}".format(max(0, i - 3)))
        else:
            lines.append("PREDICT side {}".format(i % 15 - 7))
    lines.append("QUIT")
    cases.append((
        "20_stress_adversarial_churn", "stress", lines,
        "Interleaved add/update/delete/undo/train/eval churn across datasets."))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, lines, description in build_cases():
        input_path = CASES / (case_id + ".in")
        text = "\n".join(lines)
        if len(text) > 0:
            text += "\n"
        input_path.write_text(text, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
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
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(entries), "cases")


if __name__ == "__main__":
    main()
