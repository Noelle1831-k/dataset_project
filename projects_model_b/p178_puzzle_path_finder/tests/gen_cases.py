"""Deterministic case generator for Puzzle Path Finder (seed 7777)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
RNG = random.Random(7777)
MANIFEST = []


def emit(case_id, tag, description, lines):
    """Write one .in program and queue its manifest entry."""
    os.makedirs(CASE_DIR, exist_ok=True)
    with open(os.path.join(CASE_DIR, case_id + ".in"), "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def board(size, sx, sy, gx, gy):
    """INIT line helper."""
    return ["INIT size=%d start=%d,%d goal=%d,%d" % (size, sx, sy, gx, gy)]


def arrows(prefix, cells, dirs):
    """PLACE block helper: cells and dirs are parallel sequences."""
    out = []
    for idx, cell in enumerate(cells):
        out.append("PLACE id=%s%d x=%d y=%d dir=%s" % (prefix, idx, cell[0], cell[1], dirs[idx]))
    return out


def case_smoke_basic():
    lines = board(4, 0, 0, 0, 3)
    lines += arrows("d", [(0, 0), (0, 1), (0, 2)], ["D", "D", "D"])
    lines += ["STEP n=9", "STATE", "EVAL", "EXIT"]
    emit("01_smoke_basic", "smoke", "Straight three-tick run to the goal.", lines)


def case_smoke_workflow():
    lines = board(6, 1, 1, 5, 1)
    lines += ["WALL x=2 y=1", "WALL x=3 y=1", "PLACE id=n1 x=1 y=1 dir=R",
              "PLACE id=n2 x=0 y=0 dir=D", "ROTATE id=n2 steps=1", "QUERY sort=id",
              "RANK k=2", "STATS", "STEP n=3", "STATE", "UNDO n=2", "STATE", "EXIT"]
    emit("02_smoke_workflow", "smoke", "Walls, rotation, readers, then rollback.", lines)


def case_func_init_state():
    lines = ["STATE"] + board(3, 0, 0, 2, 2) + ["STATE"] + board(8, 7, 7, 0, 0)
    lines += ["STATE", "EVAL"] + board(5, 2, 2, 2, 4)
    lines += ["PLACE id=p x=2 y=2 dir=D", "STATE", "EXIT"]
    emit("03_func_init_state", "functional", "Repeated INIT resets counters and journal.", lines)


def case_func_place_rotate():
    lines = board(5, 0, 0, 4, 4)
    lines += ["PLACE id=r1 x=1 y=1 dir=U", "ROTATE id=r1", "ROTATE id=r1 steps=3",
              "ROTATE id=r1 steps=4", "ROTATE id=r1 steps=0", "ROTATE id=r1 steps=7",
              "PLACE id=r2 x=2 y=2 dir=L", "PLACE id=r1 x=3 y=3 dir=U",
              "PLACE id=r3 x=1 y=1 dir=D", "WALL x=2 y=2", "QUERY sort=dir", "STATS", "EXIT"]
    emit("04_func_place_rotate", "functional", "Rotation modulo four plus place conflicts.", lines)


def case_func_step_complete():
    lines = board(6, 0, 0, 3, 2)
    lines += arrows("s", [(0, 0), (1, 0), (1, 1), (1, 2), (2, 2)], ["R", "D", "D", "R", "R"])
    lines += ["STEP n=20", "EVAL", "QUERY dir=R", "RANK k=3", "STATS", "STATE", "EXIT"]
    emit("05_func_step_complete", "functional", "Five-tick L shaped route reaches COMPLETE.", lines)


def case_func_step_stuck():
    lines = board(4, 0, 0, 3, 3)
    lines += ["STEP n=5", "UNDO", "PLACE id=a x=0 y=0 dir=R", "WALL x=1 y=0", "STEP n=5",
              "UNDO", "WALL x=1 y=0", "ROTATE id=a steps=1", "STEP n=2", "STATE", "EXIT"]
    emit("06_func_step_stuck", "functional", "Missing arrow and wall-block branches both STUCK.", lines)


def case_func_undo_chain():
    lines = board(5, 0, 0, 4, 4)
    lines += ["PLACE id=a x=2 y=2 dir=U", "UNDO", "STATE", "UNDO n=2", "STATE",
              "PLACE id=a x=1 y=1 dir=R", "ROTATE id=a steps=2", "STEP n=4", "UNDO n=99",
              "STATE", "UNDO", "STATE", "EXIT"]
    emit("07_func_undo_chain", "functional", "Journal clamp, multi-step replay and empty undo.", lines)


def case_func_query_filters():
    lines = board(8, 0, 0, 7, 7)
    lines += ["PLACE id=q1 x=2 y=3 dir=R", "PLACE id=q2 x=2 y=5 dir=D",
              "PLACE id=q3 x=4 y=3 dir=R", "PLACE id=q4 x=6 y=1 dir=U",
              "PLACE id=q5 x=2 y=3 dir=L", "QUERY", "QUERY dir=R", "QUERY x=2",
              "QUERY y=3 sort=x", "QUERY sort=y limit=2", "QUERY sort=dir limit=0",
              "QUERY dir=ALL sort=id limit=64", "EXIT"]
    emit("08_func_query_filters", "functional", "Direction/cell filters, all sort modes, limit sweep.", lines)


def case_func_rank_topk():
    lines = board(9, 0, 0, 8, 8)
    lines += ["PLACE id=b1 x=7 y=7 dir=U", "PLACE id=b2 x=6 y=7 dir=R",
              "PLACE id=b3 x=8 y=6 dir=D", "PLACE id=b4 x=7 y=8 dir=L",
              "PLACE id=b5 x=0 y=0 dir=R", "RANK", "RANK k=1", "RANK k=64", "EXIT"]
    emit("09_func_rank_topk", "functional", "Distance leaderboard with id tie-breaking.", lines)


def case_func_stats_rollup():
    lines = board(12, 0, 0, 5, 5)
    lines += ["PLACE id=m1 x=5 y=4 dir=U", "PLACE id=m2 x=5 y=3 dir=U",
              "PLACE id=m3 x=0 y=5 dir=R", "PLACE id=m4 x=5 y=0 dir=D",
              "PLACE id=m5 x=0 y=0 dir=R", "PLACE id=m6 x=0 y=1 dir=R",
              "PLACE id=m7 x=11 y=11 dir=L", "STATS", "QUERY sort=id", "EXIT"]
    emit("10_func_stats_rollup", "functional", "Odd-count median, mean scaled by 100, p90, outliers.", lines)


def case_edge_empty():
    lines = ["", "# empty board reader sweep", "STATE", "EVAL", "STATS", "QUERY",
             "RANK", "UNDO", "WALL x=1 y=1", "PLACE id=a x=1 y=1 dir=U", "STEP",
             "ROTATE id=a", "REMOVE id=a", "", "INIT size=1 start=0,0 goal=0,1",
             "INIT size=2 start=0,0 goal=0,0", "STATE", "EXIT"]
    emit("11_edge_empty", "boundary", "Idle-state readers, blank lines and degenerate INITs.", lines)


def case_edge_thresholds():
    lines = board(2, 0, 0, 1, 1)
    lines += ["PLACE id=e x=0 y=0 dir=R", "ROTATE id=e steps=0", "ROTATE id=e steps=999",
              "ROTATE id=e steps=1000", "STEP n=1", "STEP n=999", "QUERY limit=64",
              "QUERY limit=0", "QUERY limit=65", "RANK k=64", "RANK k=65",
              "INIT size=1 start=0,0 goal=0,1", "INIT size=17 start=0,0 goal=1,1", "EXIT"]
    emit("12_edge_thresholds", "boundary", "Exact accepted/rejected edges for size, steps, n, limit, k.", lines)


def case_extremes():
    lines = board(4, 0, 0, 3, 3)
    lines += ["PLACE id=z x=0 y=0 dir=U", "ROTATE id=z steps=-1", "ROTATE id=z steps=+2",
              "PLACE id=n x=-1 y=2 dir=R", "PLACE id=m x=2 y=-1 dir=D", "WALL x=-2 y=0",
              "WALL x=99 y=99", "PLACE id=h x=999999999 y=0 dir=R", "STEP n=0",
              "STEP n=-5", "QUERY x=-1", "RANK k=0", "UNDO n=0", "UNDO n=-3",
              "INIT size=+4 start=0,0 goal=3,3", "EXIT"]
    emit("13_edge_zero_neg_extremes", "boundary", "Signed values, integer overflow guard, zero operands.", lines)


def case_single_and_ties():
    lines = board(5, 0, 0, 2, 2)
    lines += ["PLACE id=t2 x=2 y=3 dir=R", "STATS", "RANK", "QUERY",
              "PLACE id=t1 x=1 y=2 dir=U", "STATS", "RANK k=2", "QUERY sort=x",
              "PLACE id=t0 x=2 y=1 dir=D", "STATS", "RANK k=3", "QUERY sort=id", "EXIT"]
    emit("14_edge_single_and_ties", "boundary", "One arrow, then three equal-distance ties.", lines)


def case_cf_early_exits():
    lines = board(4, 0, 0, 0, 3) + ["PLACE id=x x=0 y=0 dir=D", "STATE", "EXIT",
                                   "PLACE id=y x=9 y=9 dir=Q", "STEP n=500", "STATE"]
    emit("15_cf_early_exits", "control_flow", "EXIT stops the loop before trailing garbage runs.", lines)


def case_cf_loop_break():
    lines = board(6, 0, 0, 5, 0)
    lines += ["PLACE id=r0 x=0 y=0 dir=R", "PLACE id=r1 x=1 y=0 dir=R", "WALL x=3 y=0",
              "STEP n=999", "UNDO", "ROTATE id=r1 steps=1", "STEP n=999", "UNDO",
              "ROTATE id=r1 steps=3", "STEP n=999", "STATE", "EVAL", "EXIT"]
    emit("16_cf_loop_continue_break", "control_flow", "Loop breaks: missing arrow, off-grid, guard on finished run.", lines)


def case_err_syntax():
    lines = ["init size=5 start=0,0 goal=4,4", "place id=a x=1 y=1 dir=R",
             "PLACE id=a x=1 y=1", "PLACE id=a x=1 y=1 dir=R extra=1",
             "PLACE id=a x=1 y=1 dir=X", "PLACE id=a x=1 y=1 dir=R",
             "PLACE id=a x=abc y=1 dir=R", "BOGUS", "HELLO=world", "PLACE id",
             "PLACE id= x=1 y=1 dir=R", "rotATE id=a steps=2",
             "PLACE id=b x=2 y=2 dir=D", "State", "EXIT"]
    emit("17_err_syntax_args", "error_handling", "Lowercase verbs, malformed pairs, bad types, unknown command.", lines)


def case_err_recovery():
    lines = board(4, 0, 0, 0, 3)
    lines += ["PLACE id=a x=0 y=0 dir=R", "PLACE id=b x=1 y=0 dir=D", "WALL x=1 y=0",
              "WALL x=0 y=0", "WALL x=0 y=3", "WALL x=2 y=1", "STEP n=1", "STATE",
              "REMOVE id=b", "ROTATE id=b", "REMOVE id=a", "PLACE id=c x=1 y=0 dir=L",
              "PLACE id=d x=0 y=0 dir=D", "PLACE id=e x=0 y=1 dir=D",
              "PLACE id=f x=0 y=2 dir=D", "STEP n=9", "EVAL", "UNDO n=5", "STATE", "EXIT"]
    emit("18_err_domain_recovery", "error_handling", "Domain errors followed by fully valid recovery.", lines)


def case_func_journal_cap():
    lines = board(16, 0, 0, 15, 15)
    for idx in range(70):
        lines.append("PLACE id=j%02d x=%d y=%d dir=%s" % (
            idx, idx % 16, idx // 16, "URDL"[idx % 4]))
    lines += ["STATE", "UNDO n=999", "STATE", "UNDO", "UNDO n=80", "STATE", "EXIT"]
    emit("21_func_journal_cap", "functional", "Seventy snapshots exercise the 64-deep journal eviction.", lines)


def case_func_mixed_session():
    lines = board(9, 4, 4, 8, 4)
    lines += ["PLACE id=m0 x=4 y=4 dir=R", "ROTATE id=m0 steps=2", "ROTATE id=m0 steps=2",
              "PLACE id=m1 x=5 y=4 dir=R", "PLACE id=m2 x=6 y=4 dir=R",
              "PLACE id=m3 x=7 y=4 dir=R", "STEP n=6", "EVAL", "QUERY sort=x limit=2",
              "RANK k=2", "STATS", "UNDO n=2", "STATE", "REMOVE id=m3", "QUERY dir=R",
              "PLACE id=m4 x=7 y=4 dir=U", "STEP n=3", "STATE", "EVAL", "EXIT"]
    emit("22_func_mixed_session", "functional", "Long mixed session: rotate back, run, rollback, reroute.", lines)


def case_stress_scale():
    rng = random.Random(7777)
    lines = board(10, 0, 0, 9, 9)
    serial = 0
    for _ in range(600):
        roll = rng.randrange(0, 100)
        if roll < 34:
            serial += 1
            ident = "p%03d" % serial
            lines.append("PLACE id=%s x=%d y=%d dir=%s" % (
                ident, rng.randrange(0, 10), rng.randrange(0, 10),
                rng.choice(["U", "R", "D", "L"])))
        elif roll < 48:
            pick = rng.randrange(1, serial + 1) if serial else 1
            lines.append("ROTATE id=p%03d steps=%d" % (pick, rng.randrange(0, 5)))
        elif roll < 60:
            lines.append("STEP n=%d" % rng.randrange(1, 4))
        elif roll < 70:
            lines.append("QUERY sort=%s limit=%d" % (
                rng.choice(["id", "x", "y", "dir"]), rng.randrange(0, 7)))
        elif roll < 78:
            lines.append("WALL x=%d y=%d" % (rng.randrange(0, 10), rng.randrange(0, 10)))
        elif roll < 86:
            lines.append("STATS")
        elif roll < 92:
            lines.append("RANK k=%d" % rng.randrange(1, 8))
        elif roll < 97:
            lines.append("UNDO n=%d" % rng.randrange(1, 4))
        else:
            pick = rng.randrange(1, serial + 1) if serial else 1
            lines.append("REMOVE id=p%03d" % pick)
    lines += ["STATE", "EXIT"]
    emit("19_stress_scale", "stress", "600 deterministic mixed commands on a 10x10 board.", lines)


def case_stress_churn():
    lines = board(12, 0, 0, 11, 11)
    serial = 0
    for cycle in range(60):
        serial += 1
        lines.append("PLACE id=c%03d x=%d y=%d dir=%s" % (
            serial, RNG.randrange(0, 12), RNG.randrange(0, 12),
            RNG.choice(["U", "R", "D", "L"])))
        if cycle % 3 == 0:
            lines.append("ROTATE id=c%03d steps=1" % max(1, serial - 2))
        if cycle % 4 == 0:
            lines.append("STEP n=2")
        if cycle % 5 == 0:
            lines.append("UNDO")
        if cycle % 6 == 0:
            lines.append("REMOVE id=c%03d" % RNG.randrange(1, serial + 1))
        if cycle % 7 == 0:
            lines.append("RANK k=3")
        if cycle % 9 == 0:
            lines.append("QUERY sort=x")
    lines += ["STATE", "STATS", "UNDO n=999", "STATE", "EXIT"]
    emit("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query cycles.", lines)


def main():
    """Generate every program plus the manifest."""
    case_smoke_basic()
    case_smoke_workflow()
    case_func_init_state()
    case_func_place_rotate()
    case_func_step_complete()
    case_func_step_stuck()
    case_func_undo_chain()
    case_func_query_filters()
    case_func_rank_topk()
    case_func_stats_rollup()
    case_edge_empty()
    case_edge_thresholds()
    case_extremes()
    case_single_and_ties()
    case_cf_early_exits()
    case_cf_loop_break()
    case_err_syntax()
    case_err_recovery()
    case_func_journal_cap()
    case_func_mixed_session()
    case_stress_scale()
    case_stress_churn()
    payload = {
        "schema_version": "2.0",
        "task_id": "p178_puzzle_path_finder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": sorted(MANIFEST, key=lambda item: item["id"]),
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(payload, fh, indent=2)
        fh.write("\n")
    print("cases=%d" % len(MANIFEST))


if __name__ == "__main__":
    main()
