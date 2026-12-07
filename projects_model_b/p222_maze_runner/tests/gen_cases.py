"""Deterministic protocol case generator for p222_maze_runner (seed 7777)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
TASK_ID = "p222_maze_runner"
rng = random.Random(7777)
DIRS = ("N", "S", "E", "W")
KINDS = ("star", "wall", "open")
SORTS = ("dist", "row", "col")
DEFINITIONS = []


def add(cid, tag, description, lines):
    """Register one case definition with its exact stdin payload."""
    DEFINITIONS.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def stress_scale():
    """Generate the 600-command deterministic scale workload."""
    lines = ["INIT level=4 rows=9 cols=9"]
    for _ in range(596):
        pick = rng.randint(0, 99)
        if pick < 55:
            lines.append("MOVE d=" + rng.choice(DIRS))
        elif pick < 68:
            lines.append("COLLECT")
        elif pick < 80:
            lines.append("UNDO n={}".format(rng.randint(1, 3)))
        elif pick < 90:
            lines.append("QUERY kind={} sort={} limit={}".format(
                rng.choice(KINDS), rng.choice(SORTS), rng.randint(0, 12)))
        elif pick < 95:
            lines.append("STATE")
        elif pick < 98:
            lines.append("SCORE")
        else:
            lines.append("STATS")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Generate interleaved create/update/collect/undo/query cycles."""
    lines = ["INIT level=3 rows=7 cols=7"]
    for _ in range(34):
        lines.append("INIT level={} rows={} cols={}".format(
            rng.randint(1, 9), rng.randint(3, 9), rng.randint(3, 9)))
        lines.append("MOVE d=" + rng.choice(DIRS))
        lines.append("COLLECT")
        lines.append("UNDO n={}".format(rng.randint(1, 5)))
        lines.append("QUERY kind={} sort={} limit=5".format(
            rng.choice(KINDS), rng.choice(SORTS)))
        lines.append("STATE")
    lines.extend(["SCORE", "STATS", "EXIT"])
    return lines


def build_definitions():
    """Populate every required tag bucket with explicit command scripts."""
    add("01_smoke_basic", "smoke", "Default board, state and star index listing.",
        ["INIT", "STATE", "QUERY kind=star sort=dist limit=5", "EXIT"])
    route = ["MOVE d=S", "MOVE d=E", "MOVE d=E", "COLLECT",
             "MOVE d=S", "MOVE d=E", "MOVE d=S", "MOVE d=S", "MOVE d=S",
             "COLLECT", "MOVE d=E", "MOVE d=S", "MOVE d=E", "MOVE d=E"]
    add("02_smoke_workflow", "smoke", "Two-star pickup then full exit traversal.",
        ["INIT level=5 rows=7 cols=7"] + route +
        ["STATE", "SCORE", "STATS", "QUERY kind=star", "EXIT"])
    add("03_func_init_bounds", "functional", "Pristine re-INIT across legal size walls.",
        ["INIT level=1 rows=3 cols=3", "STATE",
         "INIT level=9 rows=3 cols=3", "STATE", "QUERY kind=star",
         "INIT level=3 rows=21 cols=21", "QUERY kind=wall limit=5", "EXIT"])
    add("04_func_move_grid", "functional", "Cardinal moves, bounds hits and wall refusals.",
        ["INIT level=2 rows=5 cols=5", "MOVE d=N", "MOVE d=W", "MOVE d=S",
         "MOVE d=E", "MOVE d=S", "MOVE d=S", "MOVE d=E", "MOVE d=E",
         "MOVE d=N", "STATE", "QUERY kind=open sort=dist limit=6", "EXIT"])
    add("05_func_collect_chain", "functional", "Collect both stars, then undo one pickup.",
        ["INIT level=5 rows=7 cols=7"] + route[:10] +
        ["COLLECT", "QUERY kind=star", "COLLECT", "UNDO n=1", "COLLECT",
         "STATE", "STATS", "EXIT"])
    add("06_func_undo_chain", "functional", "Nested undo restores steps, stars and journal.",
        ["INIT level=5 rows=7 cols=7", "MOVE d=S", "MOVE d=E", "MOVE d=E",
         "COLLECT", "UNDO n=2", "MOVE d=E", "COLLECT", "STATE",
         "UNDO n=4", "STATE", "SCORE", "EXIT"])
    add("07_func_query_sorts", "functional", "Filter kinds with every sort mode and top-K cap.",
        ["INIT level=5 rows=9 cols=9", "QUERY kind=star sort=dist limit=3",
         "QUERY kind=star sort=row limit=100", "QUERY kind=wall sort=col limit=4",
         "QUERY kind=open sort=dist limit=5", "QUERY kind=open sort=row limit=2",
         "QUERY kind=wall sort=dist", "EXIT"])
    add("08_func_score_bonus", "functional", "Finish level with bonus, then post-finish refusals.",
        ["INIT level=5 rows=7 cols=7"] + route +
        ["SCORE", "MOVE d=S", "COLLECT", "STATE", "EXIT"])
    add("09_func_stats_multi", "functional", "Multiple collection distances feed integer stats.",
        ["INIT level=9 rows=9 cols=9", "MOVE d=E", "MOVE d=E", "COLLECT",
         "MOVE d=S", "MOVE d=S", "MOVE d=S", "MOVE d=E", "MOVE d=S",
         "COLLECT", "STATE", "STATS", "UNDO n=3", "STATS", "EXIT"])
    add("10_func_cross_state", "functional", "Collect, undo, recollect across registry state.",
        ["INIT level=4 rows=8 cols=8", "MOVE d=E", "MOVE d=E", "MOVE d=E",
         "MOVE d=E", "MOVE d=E", "MOVE d=E", "COLLECT", "UNDO n=1",
         "MOVE d=E", "COLLECT", "STATE", "QUERY kind=star sort=col limit=2",
         "SCORE", "EXIT"])
    add("11_edge_empty", "boundary", "Blank lines only, then EOF after a state probe.",
        ["", "   ", "INIT rows=3 cols=3 level=1", "", "STATE", "QUERY kind=wall"])
    add("12_edge_thresholds", "boundary", "Exact min/max level and size sweeps plus overshoots.",
        ["INIT level=1 rows=3 cols=3", "STATE", "INIT level=9 rows=21 cols=21",
         "QUERY kind=wall limit=10", "INIT level=0 rows=3 cols=3",
         "INIT level=10 rows=3 cols=3", "INIT level=1 rows=2 cols=3",
         "INIT level=1 rows=22 cols=3", "INIT level=1 rows=3 cols=2",
         "INIT level=1 rows=1 cols=1", "STATE", "EXIT"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and oversized numeric guards.",
        ["INIT level=1 rows=3 cols=3", "UNDO n=0", "UNDO n=-1", "UNDO n=999",
         "QUERY kind=open limit=0", "QUERY kind=open limit=1001",
         "MOVE d=X", "MOVE d=", "QUERY kind=", "UNDO n=+2", "STATE", "EXIT"])
    add("14_edge_single_ties", "boundary", "Tiny board exposes distance ties and stable ordering.",
        ["INIT level=1 rows=3 cols=3", "QUERY kind=open sort=dist limit=9",
         "QUERY kind=open sort=row limit=9", "QUERY kind=open sort=col limit=9",
         "QUERY kind=wall sort=dist limit=9", "STATE", "EXIT"])
    add("15_cf_early_exits", "control_flow", "EXIT short-circuits the remaining stream.",
        ["INIT level=2 rows=5 cols=5", "STATE", "EXIT", "MOVE d=S", "FOO bar",
         "STATE"])
    add("16_cf_loop_continue_break", "control_flow", "Blank lines, alternating guards, QUIT break.",
        ["", "INIT level=2 rows=5 cols=5", "", "MOVE d=N", "STATE",
         "MOVE d=E", "COLLECT", "MOVE d=W", "MOVE d=S", "MOVE d=S",
         "", "QUERY kind=star sort=dist", "QUIT", "MOVE d=E", "STATE"])
    add("17_err_syntax_args", "error_handling", "Malformed keys, types, arity and unknown verbs.",
        ["MOVE", "INIT level", "INIT level=abc", "INIT level=1 rows=3 cols=3 extra=7",
         "MOVE d=S extra=1", "UNDO", "QUERY kind=star sort=bogus", "FOO",
         "STATE", "INIT rows=3 cols=3 level=1", "STATE", "EXIT"])
    add("18_err_domain_recovery", "error_handling", "Pre-init and wall failures followed by recovery.",
        ["MOVE d=S", "UNDO n=1", "STATE", "INIT level=2 rows=5 cols=5",
         "MOVE d=N", "MOVE d=W", "MOVE d=Z", "MOVE d=S", "COLLECT",
         "MOVE d=E", "COLLECT", "UNDO n=1", "STATE", "SCORE", "EXIT"])
    add("19_stress_scale", "stress", "600 mixed deterministic commands over one level.",
        stress_scale())
    add("20_stress_adversarial_churn", "stress", "Interleaved INIT/MOVE/COLLECT/UNDO/QUERY churn.",
        stress_churn())
    add("21_func_undo_deep", "functional", "Repeated single-step undo drains the journal to empty.",
        ["INIT level=5 rows=7 cols=7", "MOVE d=S", "MOVE d=E", "MOVE d=E",
         "COLLECT", "UNDO n=1", "UNDO n=1", "UNDO n=1", "UNDO n=1",
         "UNDO n=1", "STATE", "STATS", "EXIT"])
    add("22_edge_query_limits", "boundary", "Limit boundaries 0, 1 and exact match counts.",
        ["INIT level=5 rows=9 cols=9", "QUERY kind=star sort=dist limit=0",
         "QUERY kind=star sort=dist limit=1", "QUERY kind=star sort=row limit=2",
         "QUERY kind=wall sort=col limit=3", "STATE", "EXIT"])


def write_cases():
    """Render case inputs and the manifest consumed by the smoke runner."""
    build_definitions()
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for entry in DEFINITIONS:
        filename = entry["id"] + ".in"
        payload = "\n".join(entry["lines"]) + "\n"
        (CASES_DIR / filename).write_text(payload, encoding="utf-8")
        manifest_cases.append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": "cases/" + filename,
            "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(manifest_cases)))


if __name__ == "__main__":
    write_cases()
