"""Deterministic generator for the Model-B predictor test corpus (seed 7777)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RUNNER_SEED = 7777

MANIFEST = []
RNG = random.Random(RUNNER_SEED)


def emit(case_id, tag, description, lines, timeout_ms=2000):
    """Write one input file and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


def vec(width, base):
    """Build a feature vector offset by a shared base value."""
    return ",".join(str(base + step) for step in range(width))


def smoke_basic():
    """Single dataset covering every core command."""
    emit("01_smoke_basic", "smoke", "one dataset: create, load, train, predict, eval, report", [
        "DATASET id=sales target=revenue k=2",
        "ADD id=sales row=1,1 label=10",
        "ADD id=sales row=2,2 label=20",
        "ADD id=sales row=3,3 label=30",
        "TRAIN id=sales",
        "PREDICT id=sales row=2,2",
        "EVAL id=sales",
        "REPORT",
        "EXIT",
    ])


def smoke_workflow():
    """Two datasets exercising the happy path end to end."""
    emit("02_smoke_workflow", "smoke", "two datasets with k=3 and k=1, both evaluated", [
        "DATASET id=house target=price k=3",
        "ADD id=house row=2,1 label=150",
        "ADD id=house row=4,3 label=250",
        "ADD id=house row=6,5 label=350",
        "ADD id=house row=8,7 label=450",
        "TRAIN id=house",
        "PREDICT id=house row=5,4",
        "EVAL id=house",
        "DATASET id=cars target=mpg k=1",
        "ADD id=cars row=3,3 label=30",
        "ADD id=cars row=1,1 label=10",
        "TRAIN id=cars",
        "EVAL id=cars",
        "REPORT",
        "EXIT",
    ])


def func_lifecycle():
    """Registration collisions and lookups on fresh datasets."""
    emit("03_func_dataset_lifecycle", "functional", "create/duplicate/unknown/empty-train transitions", [
        "DATASET id=alpha target=y k=2",
        "DATASET id=beta target=z k=1",
        "REPORT",
        "DATASET id=alpha target=y k=3",
        "PREDICT id=ghost row=1,1",
        "TRAIN id=beta",
        "ADD id=beta row=1,1 label=7",
        "TRAIN id=beta",
        "ADD id=beta row=2,2 label=9",
        "TRAIN id=beta",
        "UNDO id=beta",
        "PREDICT id=beta row=1,1",
        "TRAIN id=beta",
        "PREDICT id=beta row=2,2",
        "REPORT",
        "EXIT",
    ])


def func_add_predict():
    """Used-neighbour capping and repeated predictions."""
    emit("04_func_add_predict", "functional", "k larger than rows, several query vectors", [
        "DATASET id=probe target=score k=5",
        "ADD id=probe row=0,0 label=100",
        "ADD id=probe row=10,0 label=200",
        "ADD id=probe row=0,10 label=300",
        "TRAIN id=probe",
        "PREDICT id=probe row=0,0",
        "PREDICT id=probe row=10,10",
        "PREDICT id=probe row=-5,-5",
        "PREDICT id=probe row=1000,1000",
        "EVAL id=probe",
        "EXIT",
    ])


def func_train_eval():
    """Leave-one-out evaluation with k=1 and k=3."""
    emit("05_func_train_eval", "functional", "1-NN versus 3-NN evaluation on ordered labels", [
        "DATASET id=one target=t k=1",
        "ADD id=one row=1 label=10",
        "ADD id=one row=2 label=20",
        "ADD id=one row=3 label=30",
        "ADD id=one row=4 label=40",
        "TRAIN id=one",
        "EVAL id=one",
        "DATASET id=three target=t k=3",
        "ADD id=three row=1 label=10",
        "ADD id=three row=2 label=20",
        "ADD id=three row=3 label=30",
        "ADD id=three row=4 label=40",
        "TRAIN id=three",
        "EVAL id=three",
        "REPORT",
        "EXIT",
    ])


def func_undo_chain():
    """Chained rollback unwinding adds and a training flag."""
    emit("06_func_undo_chain", "functional", "three snapshots undone in sequence", [
        "DATASET id=chain target=v k=2",
        "ADD id=chain row=1 label=10",
        "ADD id=chain row=2 label=20",
        "ADD id=chain row=3 label=30",
        "TRAIN id=chain",
        "UNDO id=chain",
        "PREDICT id=chain row=2",
        "UNDO id=chain",
        "ADD id=chain row=4 label=40",
        "TRAIN id=chain",
        "PREDICT id=chain row=3",
        "UNDO id=chain",
        "EVAL id=chain",
        "PREDICT id=chain row=1",
        "EXIT",
    ])


def func_report_ranking():
    """Leaderboard reordering after data changes."""
    emit("07_func_report_ranking", "functional", "three evaluations then invalidation and re-eval", [
        "DATASET id=red target=t k=1",
        "ADD id=red row=1 label=10",
        "ADD id=red row=2 label=20",
        "TRAIN id=red",
        "EVAL id=red",
        "DATASET id=green target=t k=2",
        "ADD id=green row=1 label=10",
        "ADD id=green row=2 label=20",
        "ADD id=green row=3 label=30",
        "TRAIN id=green",
        "EVAL id=green",
        "DATASET id=blue target=t k=3",
        "ADD id=blue row=1 label=10",
        "ADD id=blue row=2 label=20",
        "ADD id=blue row=3 label=30",
        "ADD id=blue row=4 label=40",
        "TRAIN id=blue",
        "EVAL id=blue",
        "REPORT",
        "ADD id=green row=4 label=40",
        "TRAIN id=green",
        "EVAL id=green",
        "REPORT",
        "EXIT",
    ])


def func_ties():
    """Identifier and neighbour tie-breaking."""
    emit("08_func_ties", "functional", "equal mae_bp ranked by id, equal distances by label", [
        "DATASET id=zeta target=t k=1",
        "ADD id=zeta row=1 label=5",
        "ADD id=zeta row=2 label=5",
        "TRAIN id=zeta",
        "EVAL id=zeta",
        "DATASET id=alpha target=t k=1",
        "ADD id=alpha row=1 label=5",
        "ADD id=alpha row=2 label=5",
        "TRAIN id=alpha",
        "EVAL id=alpha",
        "REPORT",
        "DATASET id=tie target=t k=1",
        "ADD id=tie row=1,0 label=9",
        "ADD id=tie row=-1,0 label=4",
        "ADD id=tie row=0,1 label=8",
        "TRAIN id=tie",
        "PREDICT id=tie row=0,0",
        "EVAL id=tie",
        "REPORT",
        "EXIT",
    ])


def func_multi_feature():
    """Three- and four-column feature spaces."""
    emit("09_func_multi_feature", "functional", "multi-feature distances and width mismatch guard", [
        "DATASET id=wide target=t k=2",
        "ADD id=wide row=1,2,3 label=60",
        "ADD id=wide row=2,4,6 label=120",
        "ADD id=wide row=3,6,9 label=180",
        "ADD id=wide row=4,8,12 label=240",
        "TRAIN id=wide",
        "PREDICT id=wide row=2,4,6",
        "PREDICT id=wide row=3,3,3",
        "PREDICT id=wide row=1,2",
        "EVAL id=wide",
        "DATASET id=quad target=t k=3",
        "ADD id=quad row=0,0,0,0 label=1",
        "ADD id=quad row=1,0,0,0 label=2",
        "ADD id=quad row=0,1,0,0 label=3",
        "ADD id=quad row=1,1,1,1 label=4",
        "TRAIN id=quad",
        "EVAL id=quad",
        "REPORT",
        "EXIT",
    ])


def func_state():
    """Model staleness after inserts and retraining."""
    emit("10_func_state_transitions", "functional", "ADD invalidates eval and training, retrain restores", [
        "DATASET id=state target=t k=2",
        "ADD id=state row=1 label=10",
        "ADD id=state row=2 label=20",
        "TRAIN id=state",
        "EVAL id=state",
        "ADD id=state row=3 label=70",
        "EVAL id=state",
        "PREDICT id=state row=1",
        "REPORT",
        "TRAIN id=state",
        "EVAL id=state",
        "UNDO id=state",
        "EVAL id=state",
        "UNDO id=state",
        "PREDICT id=state row=2",
        "TRAIN id=state",
        "EVAL id=state",
        "REPORT",
        "EXIT",
    ])


def edge_empty():
    """Empty input lines and empty datasets."""
    emit("11_edge_empty", "boundary", "blank lines, no rows, single row, empty report", [
        "",
        "DATASET id=void target=t k=2",
        "",
        "TRAIN id=void",
        "EVAL id=void",
        "UNDO id=void",
        "PREDICT id=void row=1,1",
        "REPORT",
        "DATASET id=solo target=t k=1",
        "ADD id=solo row=5,5 label=9",
        "TRAIN id=solo",
        "EVAL id=solo",
        "PREDICT id=solo row=5,5",
        "PREDICT id=solo row=0,0",
        "REPORT",
        "",
        "EXIT",
    ])


def edge_thresholds():
    """Exact threshold sweeps for k, labels and features."""
    lines = ["DATASET id=k15 target=t k=15"]
    for step in range(1, 15):
        lines.append("ADD id=k15 row=%d label=%d" % (step, step * 2))
    lines += ["TRAIN id=k15", "EVAL id=k15"]
    lines.append("ADD id=k15 row=15 label=30")
    lines += ["TRAIN id=k15", "EVAL id=k15", "PREDICT id=k15 row=8"]
    lines += [
        "DATASET id=half target=t k=2",
        "ADD id=half row=1 label=1",
        "ADD id=half row=-1 label=2",
        "TRAIN id=half",
        "PREDICT id=half row=0",
        "DATASET id=neg target=t k=2",
        "ADD id=neg row=1 label=-1",
        "ADD id=neg row=-1 label=-2",
        "TRAIN id=neg",
        "PREDICT id=neg row=0",
        "DATASET id=edges target=t k=1",
        "ADD id=edges row=1000,-1000 label=1000",
        "ADD id=edges row=-1000,1000 label=-1000",
        "TRAIN id=edges",
        "PREDICT id=edges row=1000,-1000",
        "EVAL id=edges",
        "REPORT",
        "EXIT",
    ]
    emit("12_edge_thresholds", "boundary", "k=15 exact gate, half-away rounding, label/feature extremes", lines)


def edge_zero_neg():
    """Zero vectors, negative labels and symmetric distances."""
    emit("13_edge_zero_neg_extremes", "boundary", "all-zero features, negative labels, large distances", [
        "DATASET id=zero target=t k=3",
        "ADD id=zero row=0,0 label=-1000",
        "ADD id=zero row=0,0 label=0",
        "ADD id=zero row=0,0 label=1000",
        "TRAIN id=zero",
        "PREDICT id=zero row=0,0",
        "EVAL id=zero",
        "DATASET id=far target=t k=2",
        "ADD id=far row=-1000,1000 label=-5",
        "ADD id=far row=1000,-1000 label=5",
        "ADD id=far row=999,-999 label=6",
        "TRAIN id=far",
        "PREDICT id=far row=0,0",
        "PREDICT id=far row=-1000,-1000",
        "EVAL id=far",
        "REPORT",
        "EXIT",
    ])


def edge_single_ties():
    """Single-row models and symmetrical tie ordering."""
    emit("14_edge_single_and_ties", "boundary", "used=1 clamp, uniform labels, label tie-break", [
        "DATASET id=single target=t k=15",
        "ADD id=single row=7 label=-3",
        "TRAIN id=single",
        "PREDICT id=single row=0",
        "EVAL id=single",
        "DATASET id=flat target=t k=2",
        "ADD id=flat row=0 label=5",
        "ADD id=flat row=2 label=5",
        "ADD id=flat row=4 label=5",
        "TRAIN id=flat",
        "EVAL id=flat",
        "PREDICT id=flat row=1",
        "DATASET id=near target=t k=2",
        "ADD id=near row=2 label=8",
        "ADD id=near row=-2 label=6",
        "ADD id=near row=1 label=9",
        "ADD id=near row=-1 label=4",
        "TRAIN id=near",
        "PREDICT id=near row=0",
        "EVAL id=near",
        "REPORT",
        "EXIT",
    ])


def control_exits():
    """EXIT/QUIT stop processing immediately."""
    emit("15_cf_early_exits", "control_flow", "EXIT mid-stream ignores all trailing commands", [
        "DATASET id=exit target=t k=1",
        "ADD id=exit row=1 label=4",
        "TRAIN id=exit",
        "PREDICT id=exit row=1",
        "EXIT",
        "ADD id=exit row=2 label=99",
        "PREDICT id=exit row=2",
        "REPORT",
    ])


def control_loop():
    """Alternating accepted/rejected lines keep the loop alive."""
    lines = []
    for step in range(1, 13):
        if step % 3 == 0:
            lines.append("ADD id=loop row=%d label=%d" % (step, step * 3))
        elif step % 3 == 1:
            lines.append("ADD id=loop row=%d label=oops" % step)
        else:
            lines.append("")
        lines.append("PREDICT id=loop row=1" if step % 2 else "BOGUS id=loop")
    lines += [
        "DATASET id=loop target=t k=2",
        "ADD id=loop row=1 label=3",
        "ADD id=loop row=2 label=6",
        "ADD id=loop row=3 label=9",
        "TRAIN id=loop",
        "EVAL id=loop",
        "PREDICT id=loop row=2",
    ] + ["UNDO id=loop" if step % 2 else "PREDICT id=loop row=9" for step in range(1, 7)] + [
        "REPORT",
        "QUIT",
    ]
    emit("16_cf_loop_continue_break", "control_flow", "guarded loop with invalid interleaves then QUIT", lines)


def err_syntax():
    """Malformed tokens, key sets and numeric bounds."""
    emit("17_err_syntax_args", "error_handling", "syntax and argument validation sweep with recovery", [
        "DATASET id=x target=y k=2",
        "NOPE",
        "DATASET id=x target=y",
        "DATASET id=x target=y k=abc",
        "DATASET id=x target=y k=0",
        "DATASET id=x target=y k=16",
        "DATASET id= target=y k=2",
        "DATASET id=bad!name target=y k=2",
        "DATASET id=x target=y k=2 extra=1",
        "DATASET id=x id=x2 target=y k=2",
        "ADD id=x row=1,2",
        "ADD id=x row=a,2 label=3",
        "ADD id=x row=1,2,3,4,5,6,7,8,9 label=3",
        "ADD id=x row=1, label=3",
        "ADD id=x row=, label=3",
        "ADD id=x row=1,2 label=9999",
        "ADD id=x row=1001 label=3",
        "TRAIN",
        "TRAIN id=x extra=1",
        "PREDICT id=x",
        "EVAL id=x id=x",
        "REPORT junk",
        "ADD id=x row=1,2 label=3",
        "TRAIN id=x",
        "PREDICT id=x row=1.5,2",
        "PREDICT id=x row=1,2,3",
        "REPORT",
        "EXIT",
    ])


def err_domain():
    """Domain-level failures each followed by successful recovery."""
    emit("18_err_domain_recovery", "error_handling", "NOT_FOUND/EXISTS/STATE/EMPTY then repair commands", [
        "TRAIN id=missing",
        "PREDICT id=missing row=1",
        "EVAL id=missing",
        "UNDO id=missing",
        "DATASET id=recover target=t k=3",
        "DATASET id=recover target=t k=3",
        "TRAIN id=recover",
        "ADD id=recover row=1 label=2",
        "ADD id=recover row=2 label=4",
        "TRAIN id=recover",
        "EVAL id=recover",
        "ADD id=recover row=3 label=9",
        "EVAL id=recover",
        "PREDICT id=recover row=1",
        "TRAIN id=recover",
        "PREDICT id=recover row=1",
        "ADD id=recover row=4 label=11",
        "EVAL id=recover",
        "TRAIN id=recover",
        "UNDO id=recover",
        "TRAIN id=recover",
        "EVAL id=recover",
        "REPORT",
        "EXIT",
    ])


def stress_scale():
    """Full pipeline over three large randomized datasets."""
    lines = []
    for name, width, k in (("s1", 2, 4), ("s2", 3, 6), ("s3", 1, 3)):
        lines.append("DATASET id=%s target=t k=%d" % (name, k))
        for step in range(160):
            base = RNG.randint(-900, 900)
            lines.append("ADD id=%s row=%s label=%d" % (name, vec(width, base), RNG.randint(-1000, 1000)))
        lines.append("TRAIN id=%s" % name)
        for _ in range(30):
            query = ",".join(str(RNG.randint(-1000, 1000)) for _ in range(width))
            lines.append("PREDICT id=%s row=%s" % (name, query))
        lines.append("EVAL id=%s" % name)
    lines += ["REPORT", "EXIT"]
    emit("19_stress_scale", "stress", "480 adds, 3 training runs, 90 predictions, 3 evals", lines, 4000)


def stress_churn():
    """Interleaved mutation, rollback and query churn."""
    lines = ["DATASET id=churn target=t k=2"]
    for step in range(120):
        lines.append("ADD id=churn row=%d label=%d" % (step, (step * 7) % 101))
        pick = step % 6
        if pick == 0:
            lines.append("TRAIN id=churn")
        elif pick == 1:
            lines.append("PREDICT id=churn row=%d" % step)
        elif pick == 2:
            lines.append("UNDO id=churn")
        elif pick == 3:
            lines.append("EVAL id=churn")
        elif pick == 4:
            lines.append("PREDICT id=churn row=bad")
        else:
            lines.append("UNDO id=churn")
    lines += ["TRAIN id=churn", "EVAL id=churn", "REPORT", "EXIT"]
    emit("20_stress_adversarial_churn", "stress", "120 alternating create/train/predict/undo cycles", lines, 4000)


def main():
    """Generate every input file and the manifest."""
    smoke_basic()
    smoke_workflow()
    func_lifecycle()
    func_add_predict()
    func_train_eval()
    func_undo_chain()
    func_report_ranking()
    func_ties()
    func_multi_feature()
    func_state()
    edge_empty()
    edge_thresholds()
    edge_zero_neg()
    edge_single_ties()
    control_exits()
    control_loop()
    err_syntax()
    err_domain()
    stress_scale()
    stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p428_data_predictor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(MANIFEST), "cases with seed", RUNNER_SEED)


if __name__ == "__main__":
    main()
