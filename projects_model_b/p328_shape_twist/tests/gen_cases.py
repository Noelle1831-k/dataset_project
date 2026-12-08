"""Generate the deterministic Shape Twist conformance corpus (20 cases)."""

import json
import random
from pathlib import Path

RNG = random.Random(7777)
ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
MANIFEST = ROOT / "manifest.json"


def add_case(rows, case_id, tag, description, lines):
    rows.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "lines": lines,
    })


def functional_case(case_id, description, lines):
    add_case(CASES_DATA, case_id, "functional", description, lines)


CASES_DATA = []

add_case(CASES_DATA, "01_smoke_basic", "smoke", "single square placement and evaluation", [
    "INIT rows=3 cols=3 mask=111/111/111",
    "PLACE id=A kind=S x=0 y=0",
    "EVAL",
    "STATE",
    "EXIT",
])
add_case(CASES_DATA, "02_smoke_workflow", "smoke", "two pieces, twist, removal and undo", [
    "INIT rows=4 cols=4 mask=1111/1001/1001/1111",
    "PLACE id=A kind=T x=0 y=0",
    "PLACE id=B kind=C x=1 y=1",
    "EVAL",
    "TWIST id=B rot=1",
    "REMOVE id=A",
    "EVAL",
    "UNDO steps=2",
    "STATE",
    "EXIT",
])

functional_case("03_func_place_twist_remove", "all three piece kinds and removal", [
    "INIT rows=5 cols=5 mask=11111/11111/11111/11111/11111",
    "PLACE id=A kind=S x=0 y=0 rot=1 flip=1",
    "PLACE id=B kind=T x=2 y=2",
    "TWIST id=B rot=1",
    "REMOVE id=A",
    "EVAL",
    "STATE",
    "EXIT",
])
functional_case("04_func_rotation_flip_matrix", "rotation and mirror cycle on a triangle", [
    "INIT rows=4 cols=4 mask=1111/1111/1111/1111",
    "PLACE id=A kind=T x=0 y=0",
    "TWIST id=A rot=1",
    "TWIST id=A rot=2",
    "TWIST id=A rot=3",
    "TWIST id=A flip=1",
    "TWIST id=A rot=0",
    "STATE",
    "EVAL",
    "EXIT",
])
functional_case("05_func_bounds_collision", "duplicate, collision and shape bounds errors", [
    "INIT rows=4 cols=4 mask=1111/1111/1111/1111",
    "PLACE id=A kind=S x=0 y=0",
    "PLACE id=B kind=S x=0 y=0",
    "PLACE id=A kind=S x=0 y=0",
    "PLACE id=B kind=T x=3 y=0",
    "PLACE id=B kind=T x=2 y=2",
    "TWIST id=B rot=1",
    "STATE",
    "EXIT",
])
functional_case("06_func_rollback_chain", "two-step then one-step rollback and exhausted journal", [
    "INIT rows=4 cols=4 mask=1111/1111/1111/1111",
    "PLACE id=A kind=S x=0 y=0",
    "PLACE id=B kind=T x=2 y=2",
    "TWIST id=A rot=1 flip=1",
    "UNDO steps=2",
    "STATE",
    "UNDO steps=1",
    "UNDO steps=1",
    "EVAL",
    "EXIT",
])
functional_case("07_func_eval_penalty", "coverage, overshoot and missing penalties", [
    "INIT rows=4 cols=4 mask=1111/1001/1001/1111",
    "PLACE id=A kind=S x=1 y=1",
    "EVAL",
    "REMOVE id=A",
    "PLACE id=A kind=T x=0 y=0",
    "EVAL",
    "PLACE id=B kind=C x=1 y=0",
    "EVAL",
    "REMOVE id=B",
    "EXIT",
])
functional_case("08_func_state_sorted_ties", "identifier sorting across equal-size pieces", [
    "INIT rows=5 cols=5 mask=11111/11111/11111/11111/11111",
    "PLACE id=Z9 kind=C x=2 y=2",
    "PLACE id=A kind=S x=0 y=0",
    "PLACE id=M_2 kind=T x=0 y=2",
    "PLACE id=B kind=S x=2 y=0",
    "STATE",
    "EVAL",
    "EXIT",
])
functional_case("09_func_twist_recovery", "missing, malformed and valid twist requests", [
    "INIT rows=4 cols=4 mask=1111/1111/1111/1111",
    "PLACE id=A kind=T x=0 y=0",
    "TWIST id=A rot=2 flip=1",
    "TWIST id=A",
    "TWIST id=Z rot=1",
    "TWIST id=A rot=4",
    "TWIST id=A flip=-1",
    "STATE",
    "EVAL",
    "REMOVE id=A",
    "REMOVE id=A",
    "PLACE id=B kind=C x=0 y=1",
    "STATE",
    "EXIT",
])
functional_case("10_func_cross_command_cycle", "cross-command state after mixed undo history", [
    "INIT rows=5 cols=5 mask=11111/11111/11011/11111/11111",
    "PLACE id=A kind=S x=0 y=0",
    "PLACE id=B kind=C x=2 y=2",
    "EVAL",
    "TWIST id=B rot=1 flip=1",
    "REMOVE id=A",
    "PLACE id=A kind=T x=0 y=0",
    "EVAL",
    "UNDO steps=1",
    "UNDO steps=1",
    "STATE",
    "EXIT",
])

add_case(CASES_DATA, "11_edge_empty", "boundary", "one-cell silhouette, empty inventory and empty undo", [
    "INIT rows=2 cols=2 mask=10/00",
    "EVAL",
    "UNDO",
    "STATE",
    "PLACE id=S1 kind=S x=0 y=0",
    "EVAL",
    "UNDO steps=1",
    "EXIT",
])
add_case(CASES_DATA, "12_edge_thresholds", "boundary", "identifier and orientation range thresholds", [
    "INIT rows=2 cols=2 mask=11/11",
    "PLACE id=ABCDEFGHIJKL kind=S x=0 y=0",
    "TWIST id=ABCDEFGHIJKL rot=3",
    "TWIST id=ABCDEFGHIJKL rot=4",
    "TWIST id=ABCDEFGHIJKL flip=2",
    "TWIST id=ABCDEFGHIJKL rot=0 flip=1",
    "UNDO steps=0",
    "UNDO steps=1",
    "UNDO steps=1000",
    "UNDO steps=1000",
    "STATE",
    "EXIT",
])
add_case(CASES_DATA, "13_edge_zero_neg_extremes", "boundary", "zero-sized board, binary mask and extreme integers", [
    "INIT rows=1 cols=1 mask=1",
    "EVAL",
    "PLACE id=A kind=S x=0 y=0",
    "PLACE id=A kind=T x=0 y=0",
    "PLACE id=A kind=C x=0 y=0",
    "PLACE id=A kind=S x=-1 y=0",
    "PLACE id=A kind=S x=999999999999999999 y=0",
    "PLACE id=A kind=S x=0 y=0 rot=-1",
    "INIT rows=0 cols=2 mask=1/1",
    "INIT rows=2 cols=2 mask=00/00",
    "INIT rows=2 cols=2 mask=1/1",
    "STATE",
    "EXIT",
])
add_case(CASES_DATA, "14_edge_single_and_ties", "boundary", "single-cell target and reset journal isolation", [
    "INIT rows=2 cols=2 mask=11/00",
    "EVAL",
    "PLACE id=B kind=T x=0 y=0",
    "STATE",
    "REMOVE id=B",
    "UNDO steps=1",
    "STATE",
    "INIT rows=1 cols=1 mask=1",
    "UNDO steps=1",
    "STATE",
    "EXIT",
])

add_case(CASES_DATA, "15_cf_early_exits", "control_flow", "blank and invalid lines, guarded EXIT and QUIT", [
    "",
    "NOPE",
    "INIT rows=2 cols=2 mask=11/11",
    "EXIT extra",
    "PLACE id=A kind=S x=0 y=0",
    "QUIT",
    "STATE",
])
add_case(CASES_DATA, "16_cf_loop_continue_break", "control_flow", "bad lines skipped before command loop break", [
    "INIT rows=4 cols=4 mask=1111/1111/1111/1111",
    "",
    "PLACE",
    "PLACE id=A kind=S x=0 y=0",
    "REMOVE id=Z",
    "PLACE id=B kind=T x=2 y=2",
    "EVAL 9",
    "STATE",
    "EXIT",
    "PLACE id=C kind=C x=1 y=1",
])

add_case(CASES_DATA, "17_err_syntax_args", "error_handling", "syntax, key, identifier and mask failures", [
    "INIT rows=3 cols=3 mask=111/111/111",
    "PLACE id=A kind=S x",
    "PLACE id=A kind=X x=0 y=0",
    "PLACE id=bad! kind=S x=0 y=0",
    "PLACE id=A kind=S x=0 y=0 extra=1",
    "PLACE id=A kind=S x=0 y=0 x=1",
    "EVAL x=0",
    "remove id=A",
    "BOGUS",
    "INIT rows=3 cols=3 mask=111/11",
    "INIT rows=3 cols=3 mask=00/00/00",
    "PLACE id=A kind=T x=0 y=0",
    "STATE",
    "EXIT",
])
add_case(CASES_DATA, "18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", [
    "EVAL",
    "UNDO steps=1",
    "PLACE id=A kind=S x=0 y=0",
    "INIT rows=4 cols=4 mask=1111/1111/1111/1111",
    "PLACE id=A kind=S x=0 y=0",
    "PLACE id=A kind=T x=1 y=1",
    "PLACE id=B kind=S x=0 y=0",
    "PLACE id=B kind=T x=2 y=2",
    "TWIST id=Q rot=2",
    "REMOVE id=Q",
    "REMOVE id=A",
    "REMOVE id=A",
    "UNDO steps=1",
    "EVAL",
    "STATE",
    "EXIT",
])

stress_lines = ["INIT rows=8 cols=8 mask=10101010/01010101/10101010/01010101/10101010/01010101/10101010/01010101"]
ids = ["P%d" % index for index in range(6)]
kinds = ["S", "T", "C"]
for _ in range(600):
    roll = RNG.randrange(100)
    if roll < 42:
        stress_lines.append("PLACE id=%s kind=%s x=%d y=%d rot=%d flip=%d" % (
            RNG.choice(ids), RNG.choice(kinds), RNG.randrange(8),
            RNG.randrange(8), RNG.randrange(4), RNG.randrange(2)))
    elif roll < 58:
        stress_lines.append("TWIST id=%s rot=%d flip=%d" % (
            RNG.choice(ids), RNG.randrange(4), RNG.randrange(2)))
    elif roll < 72:
        stress_lines.append("REMOVE id=%s" % RNG.choice(ids))
    elif roll < 83:
        stress_lines.append("EVAL")
    elif roll < 92:
        stress_lines.append("UNDO steps=%d" % (RNG.randrange(3) + 1))
    else:
        stress_lines.append("STATE")
stress_lines.extend(["EVAL", "STATE", "QUIT"])
add_case(CASES_DATA, "19_stress_scale", "stress", "600 deterministic mixed commands at grid scale", stress_lines)

churn = ["INIT rows=6 cols=6 mask=111111/100001/100001/100001/100001/111111"]
for index in range(110):
    piece = "C%d" % (index % 7)
    churn.append("PLACE id=%s kind=%s x=%d y=%d rot=%d flip=%d" % (
        piece, kinds[index % 3], (index * 3) % 5, (index * 5) % 5,
        index % 4, (index // 2) % 2))
    churn.append("TWIST id=%s rot=%d" % (piece, (index + 1) % 4))
    churn.append("EVAL")
    churn.append("REMOVE id=%s" % piece)
    churn.append("UNDO steps=%d" % ((index % 3) + 1))
    if index % 17 == 0:
        churn.append("STATE")
churn.extend(["EVAL", "STATE", "EXIT"])
add_case(CASES_DATA, "20_stress_adversarial_churn", "stress", "550 interleaved create/update/remove/rollback commands", churn)

CASES.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for case in CASES_DATA:
    path = ROOT / case["in_file"]
    text = "\n".join(case["lines"])
    if not text.endswith("\n"):
        text += "\n"
    path.write_text(text, encoding="utf-8")
    manifest_cases.append({key: value for key, value in case.items() if key != "lines"})
manifest = {
    "schema_version": "2.0",
    "task_id": "p328_shape_twist",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(manifest_cases))
