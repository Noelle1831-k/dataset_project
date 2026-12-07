"""Deterministic case generator for the p119 Art_Renderer task (seed 7777)."""
import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
COMMANDS = ["CREATE", "STROKE", "FILTER", "REMOVE", "INSPECT", "RANK", "ROLLBACK", "EXIT"]
KINDS = ["BLUR", "SHARPEN", "POSTERIZE", "GRAIN", "EDGE"]
rng = random.Random(SEED)


def emit(manifest, case_id, tag, lines, description):
    with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    manifest.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def basic_cases():
    return [
        ("01_smoke_basic", "smoke",
         ["CREATE canvas 64 64 8", "STROKE canvas 120 400", "INSPECT canvas",
          "RANK 3", "EXIT"],
         "one layer create/stroke/inspect/rank"),
        ("02_smoke_workflow", "smoke",
         ["CREATE a 32 32 4", "CREATE b 64 48 12", "STROKE a 40 800",
          "FILTER a SHARPEN 300", "FILTER b BLUR 120", "REMOVE b",
          "RANK 2", "ROLLBACK 1", "INSPECT b", "EXIT"],
         "two-layer workflow with archive and undo"),
        ("03_func_create_stroke", "functional",
         ["CREATE wide 256 16 3", "CREATE tall 16 256 9", "STROKE wide 1 0",
          "STROKE wide 999 1000", "STROKE tall 500 250", "STROKE tall 500 250",
          "INSPECT wide", "INSPECT tall", "RANK 2", "EXIT"],
         "stroke accumulation and intensity clamping"),
        ("04_func_filter_kinds", "functional",
         ["CREATE art 80 60 5", "FILTER art BLUR 400", "FILTER art SHARPEN 250",
          "FILTER art POSTERIZE 275", "FILTER art GRAIN 330", "FILTER art EDGE 120",
          "INSPECT art", "RANK 1", "EXIT"],
         "all five filters chained on one layer"),
        ("05_func_inspect_fields", "functional",
         ["CREATE dot 1 1 0", "CREATE sheet 4096 4096 15", "CREATE mid 33 77 7",
          "STROKE dot 7 900", "FILTER sheet POSTERIZE 1000", "FILTER mid GRAIN 550",
          "INSPECT dot", "INSPECT sheet", "INSPECT mid", "RANK 3", "EXIT"],
         "field rendering across palette and dimension extremes"),
        ("06_func_remove_archive", "functional",
         ["CREATE l1 20 20 2", "CREATE l2 20 20 2", "CREATE l3 20 20 2",
          "STROKE l1 30 400", "STROKE l2 30 400", "STROKE l3 30 400",
          "REMOVE l2", "INSPECT l2", "RANK 5", "CREATE l2 10 10 1",
          "ROLLBACK 1", "ROLLBACK 1", "INSPECT l2", "RANK 5", "EXIT"],
         "soft delete, duplicate guard and archive undo"),
        ("07_func_rank_tiebreak", "functional",
         ["CREATE aaa 1 1 6", "CREATE bbb 1 1 6", "CREATE ccc 1 1 6",
          "CREATE zeta 1 1 6", "CREATE mike 1 1 6", "STROKE aaa 2 0",
          "STROKE bbb 5 0", "STROKE ccc 3 0", "STROKE zeta 2 0",
          "STROKE mike 2 0", "RANK 10", "EXIT"],
         "score tie then strokes desc then id asc"),
        ("08_func_rank_topk", "functional",
         ["CREATE k1 40 40 1", "CREATE k2 40 40 2", "CREATE k3 40 40 3",
          "CREATE k4 40 40 4", "CREATE k5 40 40 5", "CREATE k6 40 40 6",
          "STROKE k1 60 100", "STROKE k2 50 200", "STROKE k3 40 300",
          "STROKE k4 30 400", "STROKE k5 20 500", "STROKE k6 10 600",
          "RANK 1", "RANK 3", "RANK 50", "RANK 0", "RANK 51", "EXIT"],
         "top-k truncation and k bounds"),
        ("09_func_rollback_chain", "functional",
         ["CREATE r1 30 30 2", "CREATE r2 30 30 2", "STROKE r1 10 500",
          "FILTER r2 EDGE 200", "REMOVE r1", "ROLLBACK 2", "INSPECT r1",
          "INSPECT r2", "ROLLBACK 100", "ROLLBACK 1", "RANK 2", "EXIT"],
         "rollback chains restore strokes, filters and archives"),
        ("10_func_cross_state", "functional",
         ["CREATE x 12 12 3", "CREATE y 12 12 3", "STROKE x 8 1000",
          "FILTER y SHARPEN 800", "RANK 2", "ROLLBACK 1", "INSPECT y",
          "STROKE y 4 500", "REMOVE x", "RANK 2", "ROLLBACK 1", "RANK 2",
          "INSPECT x", "EXIT"],
         "interleaved mutation and query state machine"),
        ("21_func_palette_drift", "functional",
         ["CREATE p 24 24 0", "FILTER p POSTERIZE 150", "FILTER p POSTERIZE 150",
          "FILTER p POSTERIZE 400", "INSPECT p", "FILTER p BLUR 200",
          "FILTER p GRAIN 999", "INSPECT p", "RANK 1", "EXIT"],
         "posterize palette wrap and mixed filter totals"),
    ]


def edge_cases():
    return [
        ("11_edge_empty", "boundary",
         ["", "   ", "\t", "RANK 1", "ROLLBACK 1", "INSPECT ghost", "EXIT"],
         "blank lines and queries against an empty registry"),
        ("12_edge_thresholds", "boundary",
         ["CREATE lo 1 1 0", "CREATE hi 4096 4096 15", "CREATE bad 0 10 3",
          "CREATE bad 4097 10 3", "CREATE bad 10 10 16", "STROKE lo 1 1000",
          "STROKE lo 100000 1000", "FILTER lo BLUR 0", "FILTER lo EDGE 1000",
          "RANK 1", "RANK 50", "CREATE pal 5 5 15", "INSPECT pal", "EXIT"],
         "inclusive bounds sweeps for dims, palette, strokes and rank"),
        ("13_edge_zero_neg_extremes", "boundary",
         ["CREATE z 10 10 0", "STROKE z -0 000", "FILTER z BLUR -0",
          "CREATE n -1 10 3", "STROKE z -5 100", "STROKE z 1 -1",
          "RANK -1", "ROLLBACK 0", "ROLLBACK -3", "FILTER z GRAIN 999999999999999999999",
          "INSPECT z", "EXIT"],
         "negative, zero-padded and oversized numeric tokens"),
        ("14_edge_single_and_ties", "boundary",
         ["CREATE solo 7 9 11", "RANK 1", "STROKE solo 1 0", "RANK 1",
          "CREATE twin 7 9 11", "STROKE twin 1 0", "RANK 2", "REMOVE solo",
          "RANK 2", "REMOVE twin", "RANK 1", "EXIT"],
         "single layer, tie pairs and empty-after-removal"),
        ("22_edge_median_even", "boundary",
         ["CREATE m1 10 10 1", "CREATE m2 10 10 1", "CREATE m3 10 10 1",
          "CREATE m4 10 10 1", "STROKE m1 10 0", "STROKE m2 20 0",
          "STROKE m3 30 0", "STROKE m4 40 0", "RANK 4", "REMOVE m1",
          "RANK 3", "EXIT"],
         "even-count median floor and odd-count median"),
    ]


def control_cases():
    return [
        ("15_cf_early_exits", "control_flow",
         ["CREATE q 4 4 1", "STROKE q 2 100", "", "QUIT", "CREATE ignored 2 2 2"],
         "QUIT short-circuits the loop and trailing input is ignored"),
        ("16_cf_loop_continue_break", "control_flow",
         ["", "   ", "CREATE q 8 8 2", "NOPE", "", "stroke q 5 200", "",
          "fIlTeR q edge 0", "RANK 1", "EXIT"],
         "blank-line continue, lower-case verbs and alternating invalid/valid"),
    ]


def error_cases():
    return [
        ("17_err_syntax_args", "error_handling",
         ["CREATE", "CREATE onlyid 10", "CREATE too 10 10 1 extra",
          "STROKE", "STROKE a", "FILTER a", "REMOVE a b", "RANK", "RANK 2 3",
          "ROLLBACK", "ROLLBACK 1 2", "CREATE bad-id 10 10 1",
          "CREATE pad 10 10 3x", "FILTER pad SMUDGE 100", "INSPECT pad",
          "EXIT"],
         "arity, identifier, numeric and filter-name syntax errors"),
        ("18_err_domain_recovery", "error_handling",
         ["STROKE ghost 5 100", "FILTER ghost BLUR 10", "REMOVE ghost",
          "INSPECT ghost", "CREATE keep 16 16 4", "STROKE keep 4 500",
          "REMOVE keep", "STROKE keep 1 1", "FILTER keep GRAIN 10",
          "REMOVE keep", "ROLLBACK 40", "ROLLBACK 2", "INSPECT keep",
          "CREATE keep 8 8 2", "RANK 2", "EXIT"],
         "missing, archived and duplicate errors followed by recovery"),
    ]


def stress_cases():
    pool = ["l%02d" % index for index in range(40)]
    scale = []
    picks = (["CREATE"] * 45 + ["STROKE"] * 25 + ["FILTER"] * 15 +
             ["REMOVE"] * 5 + ["ROLLBACK"] * 6 + ["INSPECT"] * 2 + ["RANK"] * 3)
    for _ in range(650):
        verb = picks[rng.randrange(len(picks))]
        key = pool[rng.randrange(len(pool))]
        if verb == "CREATE":
            cols = rng.choice([8, 16, 32, 64, 128, 256, 1024])
            rows = rng.choice([8, 16, 32, 64, 128, 256, 1024])
            line = "CREATE %s %d %d %d" % (key, cols, rows, rng.randrange(16))
        elif verb == "STROKE":
            line = "STROKE %s %d %d" % (key, rng.randint(1, 500), rng.randrange(0, 1001, 25))
        elif verb == "FILTER":
            line = "FILTER %s %s %d" % (key, KINDS[rng.randrange(5)], rng.randrange(0, 1001, 5))
        elif verb == "REMOVE":
            line = "REMOVE %s" % key
        elif verb == "ROLLBACK":
            line = "ROLLBACK %d" % rng.randint(1, 6)
        elif verb == "INSPECT":
            line = "INSPECT %s" % key
        else:
            line = "RANK %d" % rng.randint(1, 10)
        scale.append(line)
    scale.append("EXIT")
    churn = []
    for cycle in range(9):
        for step in range(55):
            key = "c%02d" % ((cycle * 7 + step) % 23)
            mode = (cycle + step) % 6
            if mode == 0:
                churn.append("CREATE %s %d %d %d" % (key, 16 + (step % 5) * 8, 24, (step + cycle) % 16))
            elif mode == 1:
                churn.append("STROKE %s %d %d" % (key, 1 + step * 3, (cycle + 1) * 100 % 1000))
            elif mode == 2:
                churn.append("FILTER %s %s %d" % (key, KINDS[(cycle + step) % 5], (step * 17) % 1000))
            elif mode == 3:
                churn.append("REMOVE %s" % key)
            elif mode == 4:
                churn.append("ROLLBACK %d" % (1 + step % 4))
            else:
                churn.append("RANK %d" % (1 + step % 7))
        churn.append("INSPECT c00")
    churn.append("EXIT")
    return [
        ("19_stress_scale", "stress", scale, "651 deterministic mixed commands"),
        ("20_stress_adversarial_churn", "stress", churn, "interleaved churn cycles with undo"),
    ]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = []
    for case_id, tag, lines, description in (basic_cases() + edge_cases() +
                                             control_cases() + error_cases()):
        emit(manifest, case_id, tag, lines, description)
    for case_id, tag, lines, description in stress_cases():
        emit(manifest, case_id, tag, lines, description)
    payload = {
        "schema_version": "2.0",
        "task_id": "p119_art_renderer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(payload, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(manifest))


if __name__ == "__main__":
    main()
