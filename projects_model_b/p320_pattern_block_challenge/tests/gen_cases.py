"""Deterministic input/manifest generator for the Model-B puzzle engine."""
import json
import random
from pathlib import Path

RNG = random.Random(7777)
ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
KINDS = ["tri", "rhom", "trap", "hex"]
SORTS = ["id", "area", "kind", "pos"]
STATUSES = ["placed", "removed", "all"]

def rhom_fill(level, block_id=1):
    """Eight horizontal rhombi tile a 4x4 target."""
    lines = ["INIT level=%d" % level]
    bid = block_id
    for row in range(4):
        for col in (0, 2):
            lines.append("PLACE id=%d kind=rhom rot=0 row=%d col=%d" % (bid, row, col))
            bid += 1
    return lines, bid

def stress_scale():
    """A 657-command board fill followed by randomized valid/invalid churn."""
    lines = ["INIT level=18"]
    for idx in range(1, 55):
        row, col = (idx - 1) // 6, (idx - 1) % 6
        lines.append("PLACE id=%d kind=tri rot=0 row=%d col=%d" % (idx, row, col))
    lines.append("REPORT sort=pos hint=1")
    active = list(range(1, 55))
    next_id = 100
    for _ in range(600):
        pick = RNG.randint(0, 9)
        if pick <= 2:
            kind = RNG.choice(KINDS)
            lines.append("PLACE id=%d kind=%s rot=%d row=%d col=%d" % (
                next_id, kind, RNG.randint(0, 3), RNG.randint(0, 10), RNG.randint(0, 8)))
            next_id += 1
        elif pick <= 4:
            lines.append("MOVE id=%d row=%d col=%d" % (
                RNG.choice(active), RNG.randint(0, 10), RNG.randint(0, 8)))
        elif pick <= 5:
            lines.append("REMOVE id=%d" % RNG.choice(active))
        elif pick <= 6:
            lines.append("UNDO steps=%d" % RNG.randint(1, 4))
        elif pick <= 8:
            lines.append("REPORT status=%s sort=%s limit=%d" % (
                RNG.choice(STATUSES), RNG.choice(SORTS), RNG.randint(0, 4)))
        else:
            lines.append("REPORT kind=%s hint=%d" % (RNG.choice(KINDS), RNG.randint(0, 1)))
    lines.append("EXIT")
    return lines

def adversarial_churn():
    """Fifty create/update/remove/rollback/query cycles."""
    lines = []
    for cycle in range(50):
        level = 1 + (cycle % 18)
        lines.append("INIT level=%d" % level)
        lines.append("PLACE id=1 kind=tri rot=0 row=0 col=0")
        lines.append("PLACE id=2 kind=rhom rot=%d row=0 col=1" % (cycle % 4))
        lines.append("PLACE id=3 kind=trap rot=%d row=1 col=2" % (cycle % 4))
        lines.append("MOVE id=2 row=%d col=%d" % (cycle % 4, 1 + cycle % 3))
        lines.append("REMOVE id=1")
        lines.append("UNDO steps=2")
        lines.append("REPORT status=removed sort=id")
        lines.append("REPORT sort=area limit=1")
        lines.append("PLACE id=4 kind=hex rot=%d row=2 col=0" % (cycle % 4))
    lines.append("EXIT")
    return lines

def build_cases():
    """Return the fixed 22-case suite in manifest order."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", [
        "INIT level=1",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "PLACE id=2 kind=rhom rot=0 row=0 col=1",
        "REPORT hint=1",
        "EXIT",
        "PLACE id=3 kind=tri rot=0 row=3 col=3",
    ], "basic init, place, hint report, exit"))
    cases.append(("02_smoke_workflow", "smoke", [
        "INIT level=2",
        "PLACE id=10 kind=hex rot=0 row=0 col=0",
        "PLACE id=11 kind=trap rot=0 row=0 col=3",
        "PLACE id=12 kind=rhom rot=1 row=1 col=4",
        "REPORT sort=pos",
        "UNDO steps=2",
        "REPORT",
        "EXIT",
    ], "mixed block workflow with two-step rollback"))
    cases.append(("03_func_init_levels", "functional", [
        "INIT level=1", "REPORT",
        "INIT level=9", "REPORT",
        "INIT level=18", "REPORT hint=1",
        "EXIT",
    ], "level geometry across minimum, middle, maximum levels"))
    cases.append(("04_func_place_kinds", "functional", [
        "INIT level=3",
        "PLACE id=1 kind=tri rot=3 row=0 col=0",
        "PLACE id=2 kind=rhom rot=1 row=0 col=1",
        "PLACE id=3 kind=trap rot=0 row=0 col=3",
        "PLACE id=4 kind=hex rot=0 row=2 col=0",
        "REPORT sort=kind",
        "EXIT",
    ], "all four block kinds and multiple rotations"))
    cases.append(("05_func_move_rotation", "functional", [
        "INIT level=2",
        "PLACE id=1 kind=hex rot=0 row=0 col=0",
        "MOVE id=1 row=2 col=0",
        "MOVE id=1 row=1 col=0 rot=1",
        "PLACE id=2 kind=tri rot=0 row=0 col=4",
        "MOVE id=2 row=3 col=1",
        "MOVE id=2 row=0 col=4",
        "REPORT sort=pos",
        "EXIT",
    ], "move with kept rotation, explicit rotation, occupancy recovery"))
    cases.append(("06_func_remove_status", "functional", [
        "INIT level=2",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "PLACE id=2 kind=trap rot=0 row=0 col=1",
        "PLACE id=3 kind=tri rot=0 row=1 col=0",
        "REMOVE id=2",
        "REPORT status=removed sort=id",
        "REMOVE id=2",
        "REPORT status=all sort=area",
        "EXIT",
    ], "tombstone lifecycle and repeated removal rejection"))
    cases.append(("07_func_undo_chain", "functional", [
        "INIT level=4",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "PLACE id=2 kind=rhom rot=0 row=0 col=1",
        "PLACE id=3 kind=trap rot=0 row=1 col=0",
        "PLACE id=4 kind=tri rot=0 row=4 col=3",
        "MOVE id=2 row=2 col=1",
        "REMOVE id=3",
        "UNDO steps=2",
        "REPORT",
        "UNDO steps=99",
        "REPORT hint=1",
        "EXIT",
    ], "chained move/remove rollback and over-large undo"))
    cases.append(("08_func_report_filters", "functional", [
        "INIT level=3",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "PLACE id=2 kind=tri rot=0 row=0 col=1",
        "PLACE id=3 kind=rhom rot=0 row=0 col=2",
        "PLACE id=4 kind=hex rot=0 row=2 col=0",
        "REPORT kind=tri status=placed sort=area",
        "REPORT status=removed sort=kind",
        "REPORT limit=2 sort=area",
        "EXIT",
    ], "kind/status filters, empty results, and top-K report"))
    cases.append(("09_func_sort_ties", "functional", [
        "INIT level=2",
        "PLACE id=5 kind=tri rot=0 row=0 col=0",
        "PLACE id=2 kind=tri rot=0 row=0 col=1",
        "PLACE id=9 kind=tri rot=0 row=0 col=2",
        "PLACE id=7 kind=rhom rot=0 row=1 col=0",
        "PLACE id=3 kind=rhom rot=0 row=1 col=2",
        "REPORT sort=area limit=2",
        "REPORT sort=kind limit=3",
        "REPORT sort=pos hint=1",
        "EXIT",
    ], "multi-key tie-breaking across area, kind, and position"))
    fill, _ = rhom_fill(1, 1)
    cases.append(("10_func_complete_hint", "functional", fill + [
        "REPORT hint=1",
        "UNDO",
        "REPORT hint=1",
        "EXIT",
    ], "complete-board hint then rollback exposes an empty cell"))
    cases.append(("11_edge_empty", "boundary", [
        "INIT level=18",
        "REPORT kind=all status=all sort=pos hint=1",
        "REPORT kind=hex status=removed limit=1000",
        "UNDO",
        "EXIT",
    ], "empty board stats, empty filter, and empty undo"))
    cases.append(("12_edge_thresholds", "boundary", [
        "INIT level=18",
        "PLACE id=99999 kind=tri rot=3 row=8 col=5",
        "REPORT limit=1 hint=1 sort=pos",
        "INIT level=1",
        "PLACE id=1 kind=rhom rot=0 row=0 col=0",
        "REPORT hint=0",
        "INIT level=1",
    ] + rhom_fill(1, 1)[0][1:] + [
        "REPORT hint=1 limit=1000",
        "EXIT",
    ], "maximum ids/level/coordinates, limit maxima, exact completion"))
    cases.append(("13_edge_zero_neg_extremes", "boundary", [
        "INIT level=1",
        "PLACE id=0 kind=tri rot=0 row=0 col=0",
        "PLACE id=-1 kind=tri rot=0 row=0 col=0",
        "PLACE id=1 kind=tri rot=-1 row=0 col=0",
        "PLACE id=1 kind=tri rot=0 row=-1 col=0",
        "PLACE id=1 kind=tri rot=0 row=0 col=-1",
        "UNDO steps=-1",
        "REPORT limit=-2",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "INIT level=-1",
        "REPORT",
        "EXIT",
    ], "zero/negative id, rotation, coordinate, level, and option bounds"))
    cases.append(("14_edge_single_ties", "boundary", [
        "INIT level=2",
        "PLACE id=7 kind=tri rot=0 row=0 col=0",
        "REPORT sort=area hint=1 limit=1",
        "REPORT sort=kind status=placed",
        "UNDO",
        "REPORT status=all",
        "EXIT",
    ], "single-record sort stability and undo-to-empty board"))
    cases.append(("15_cf_early_exits", "control_flow", [
        "",
        "REPORT",
        "INIT level=1",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "EXIT",
        "PLACE id=2 kind=tri rot=0 row=0 col=1",
        "REPORT",
    ], "early EXIT short-circuit with blank line and pre-init guard"))
    cases.append(("16_cf_loop_continue", "control_flow", [
        "INIT level=2",
        "NOPE",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "PLACE id=2 kind=rhom rot=0",
        "PLACE id=3 kind=tri rot=0 row=0 col=1",
        "REMOVE id=99",
        "UNDO steps=0",
        "REPORT status=removed",
        "PLACE id=4 kind=trap rot=0 row=1 col=1",
        "QUIT",
        "REPORT",
    ], "continued processing after each guarded error, then QUIT"))
    cases.append(("17_cf_alt_exit", "control_flow", [
        "INIT level=3",
        "PLACE id=1 kind=hex rot=1 row=0 col=0",
        "REPORT hint=1",
        "QUIT",
        "",
        "REMOVE id=1",
        "EXIT",
    ], "alternating branch path through QUIT and trailing EOF lines"))
    cases.append(("18_err_syntax_args", "error_handling", [
        "INIT level=1 extra=2",
        "PLACE id=1 kind=tri rot=0 row=0 col=0 col=1",
        "PLACE id=1 kind=tri rot=0 row=0",
        "PLACE id=one kind=tri rot=0 row=0 col=0",
        "REPORT sort=bogus",
        "REPORT hint=2",
        "BOGUS",
        "INIT level=1",
        "PLACE id=1 kind=tri rot=0 row=0 col=0.0",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "REPORT",
        "EXIT",
    ], "malformed key/value syntax, duplicate keys, bad tokens, unknown command"))
    cases.append(("19_err_domain_recovery", "error_handling", [
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "MOVE id=1 row=1 col=1",
        "UNDO",
        "INIT level=2",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "PLACE id=1 kind=tri rot=0 row=0 col=1",
        "PLACE id=2 kind=tri rot=0 row=0 col=0",
        "MOVE id=99 row=0 col=0",
        "REMOVE id=88",
        "PLACE id=3 kind=hex rot=0 row=3 col=3",
        "REMOVE id=1",
        "REMOVE id=1",
        "REPORT status=removed",
        "PLACE id=4 kind=tri rot=0 row=0 col=2",
        "EXIT",
    ], "pre-init guards, duplicate/occupied/not-found/bounds, then recovery"))
    cases.append(("20_err_type_bounds", "error_handling", [
        "INIT level=0",
        "INIT level=19",
        "INIT level=1",
        "PLACE id=100000 kind=tri rot=0 row=0 col=0",
        "PLACE id=1 kind=tri rot=4 row=0 col=0",
        "PLACE id=1 kind=tri rot=0 row=99 col=0",
        "REPORT kind=star",
        "REPORT status=gone",
        "REPORT sort=time",
        "REPORT limit=1001",
        "UNDO steps=101",
        "PLACE id=1 kind=tri rot=0 row=0 col=0",
        "REPORT hint=1",
        "EXIT",
    ], "enum, level, id, rotation, coordinate, and option upper bounds"))
    cases.append(("21_stress_scale", "stress", stress_scale(),
        "657-command fill/churn workload with reports and rollback"))
    cases.append(("22_stress_adversarial_churn", "stress", adversarial_churn(),
        "501-command interleaved 50-cycle create/update/remove/rollback/query"))
    return cases

def main():
    """Write all .in files and the 2.0 manifest atomically per case."""
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, lines, description in build_cases():
        path = CASES / (case_id + ".in")
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest_cases.append({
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
        "task_id": "p320_pattern_block_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest_cases))

if __name__ == "__main__":
    main()
