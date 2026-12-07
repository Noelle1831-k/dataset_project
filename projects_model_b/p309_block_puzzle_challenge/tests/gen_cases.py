"""Generate the deterministic 20-case protocol corpus and its manifest."""

import json
import random
from pathlib import Path

POOL = ("A", "B", "C", "D", "E", "F")
SHAPES = {
    "A": ((0, 0), (0, 1), (0, 2), (0, 3)),
    "B": ((0, 0), (0, 1), (1, 0), (1, 1)),
    "C": ((0, 0), (0, 1), (0, 2), (1, 1)),
    "D": ((0, 0), (1, 0), (2, 0), (2, 1)),
    "E": ((0, 0), (0, 1), (1, 1), (1, 2)),
    "F": ((0, 0), (0, 1)),
}
SIZE = 8
RNG = random.Random(7777)
ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
MANIFEST = []


class Sim:
    """Small deterministic mirror used only to keep generated moves legal."""

    def __init__(self):
        self.next_id = 1
        self.run_id = 0
        self.status = "none"
        self.board = []
        self.hand = []
        self.cursor = 0
        self.score = 0
        self.lines = 0
        self.moves = 0
        self.combo = 0
        self.target = 0
        self.snaps = []

    def init_cmd(self, level, target=None):
        if self.status == "active":
            self.status = "abandoned"
        self.run_id = self.next_id
        self.next_id += 1
        self.status = "active"
        self.board = [[0] * SIZE for _ in range(SIZE)]
        cursor = (7 * self.run_id + 3 * level) % 6
        self.hand = [POOL[(cursor + i) % 6] for i in range(3)]
        self.cursor = cursor + 3
        self.score = 0
        self.lines = 0
        self.moves = 0
        self.combo = 0
        self.target = 5 + 5 * level if target is None else target
        self.snaps = []
        text = "INIT level=%d" % level
        if target is not None:
            text += " target=%d" % target
        return text

    def fits(self, shape, row, col):
        for dr, dc in SHAPES[shape]:
            r, c = row + dr, col + dc
            if r < 0 or r >= SIZE or c < 0 or c >= SIZE or self.board[r][c]:
                return False
        return True

    def clear_count(self, shape, row, col):
        marks = [[self.board[r][c] for c in range(SIZE)] for r in range(SIZE)]
        for dr, dc in SHAPES[shape]:
            marks[row + dr][col + dc] = 1
        rows = sum(1 for r in range(SIZE) if all(marks[r]))
        cols = sum(1 for c in range(SIZE) if all(marks[r][c] for r in range(SIZE)))
        return rows + cols

    def snapshot(self):
        return {
            "board": [row[:] for row in self.board], "hand": list(self.hand),
            "cursor": self.cursor, "score": self.score, "lines": self.lines,
            "moves": self.moves, "combo": self.combo, "status": self.status,
        }

    def place(self, slot, row, col):
        shape = self.hand[slot]
        if not self.fits(shape, row, col):
            return False
        self.snaps.append(self.snapshot())
        for dr, dc in SHAPES[shape]:
            self.board[row + dr][col + dc] = 1
        rows = [r for r in range(SIZE) if all(self.board[r])]
        cols = [c for c in range(SIZE) if all(self.board[r][c] for r in range(SIZE))]
        for r in rows:
            for c in range(SIZE):
                self.board[r][c] = 0
        for c in cols:
            for r in range(SIZE):
                self.board[r][c] = 0
        cleared = len(rows) + len(cols)
        self.combo = self.combo + 1 if cleared else 0
        self.score += len(SHAPES[shape]) * 2 + 5 * cleared * (cleared + 1)
        self.lines += cleared
        self.moves += 1
        self.hand.pop(slot)
        self.hand.append(POOL[self.cursor % 6])
        self.cursor += 1
        if self.lines >= self.target:
            self.status = "complete"
        elif not any(self.fits(sh, r, c) for sh in self.hand
                     for r in range(SIZE) for c in range(SIZE)):
            self.status = "stuck"
        return True

    def undo(self, count):
        for _ in range(count):
            if not self.snaps:
                break
            snap = self.snaps.pop()
            self.board = snap["board"]
            self.hand = snap["hand"]
            self.cursor = snap["cursor"]
            self.score = snap["score"]
            self.lines = snap["lines"]
            self.moves = snap["moves"]
            self.combo = snap["combo"]
            self.status = snap["status"]

    def best_place(self):
        options = []
        for slot, shape in enumerate(self.hand):
            for row in range(SIZE):
                for col in range(SIZE):
                    if self.fits(shape, row, col):
                        clears = self.clear_count(shape, row, col)
                        options.append((clears, slot, row, col))
        if not options:
            self.status = "stuck"
            return None
        best = max(option[0] for option in options)
        choices = [option for option in options if option[0] == best]
        _, slot, row, col = RNG.choice(choices)
        self.place(slot, row, col)
        return "PLACE slot=%d row=%d col=%d" % (slot, row, col)

    def next_command(self, level=1):
        if self.status != "active":
            return self.init_cmd(level)
        return self.best_place()


def add_case(case_id, tag, commands, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(commands) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag, "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def play(sim, count, level=1):
    output = []
    for _ in range(count):
        output.append(sim.next_command(level))
    return output


def complete_run(sim, limit=80):
    output = []
    while sim.status == "active" and len(output) < limit:
        output.append(sim.best_place())
        if output[-1] is None:
            output.pop()
            break
    return output


def main():
    sim = Sim()
    add_case("01_smoke_basic", "smoke", [
        "INIT level=1", "STATE", "PLACE slot=0 row=0 col=0", "QUERY",
        "STATS", "EXIT",
    ], "Initialize, render, place one block, and summarize.")
    add_case("02_smoke_workflow", "smoke", [
        "INIT level=1 target=12", "PLACE slot=0 row=0 col=0",
        "PLACE slot=0 row=2 col=0", "UNDO", "STATE", "QUERY status=active",
        "EXIT",
    ], "Short placement workflow with a rollback.")

    sim = Sim()
    cmds = [sim.init_cmd(1)] + play(sim, 24)
    cmds += ["STATE", "QUERY status=active", "STATS", "UNDO count=2",
             "STATE", "QUERY sort=score order=desc limit=3", "EXIT"]
    add_case("03_func_layout_clear", "functional", cmds,
             "Layout placements, inspect board, and undo two commits.")
    sim = Sim()
    cmds = [sim.init_cmd(1, 15)] + play(sim, 30) + ["UNDO count=1"]
    cmds += play(sim, 12) + ["STATE", "QUERY min_score=10",
                              "STATS level=1 limit=4", "EXIT"]
    add_case("04_func_score_rollback", "functional", cmds,
             "Scoring run, rollback, continuation, and filtered report.")
    sim = Sim()
    cmds = []
    for level in (1, 2, 3):
        cmds.append(sim.init_cmd(level))
        cmds += play(sim, 4, level)
    cmds += ["QUERY sort=level order=desc", "QUERY status=abandoned",
             "QUERY sort=score order=desc limit=2", "STATE run=2", "EXIT"]
    add_case("05_func_queries", "functional", cmds,
             "Three indexed runs and several filter/order combinations.")
    sim = Sim()
    cmds = [sim.init_cmd(2, 20)] + play(sim, 8) + ["UNDO count=3"]
    cmds += ["STATE", "QUERY sort=score order=asc", "EXIT"]
    add_case("06_func_undo_chain", "functional", cmds,
             "Multi-step undo chain restores board and hand state.")
    sim = Sim()
    cmds = [sim.init_cmd(3)] + play(sim, 5, 3)
    cmds += [sim.init_cmd(4)] + play(sim, 3, 4)
    cmds += ["STATE run=1", "STATE run=2", "QUERY level=4", "EXIT"]
    add_case("07_func_cross_state", "functional", cmds,
             "Cross-run explicit state lookup and level filtering.")
    sim = Sim()
    cmds = [sim.init_cmd(1, 1)] + complete_run(sim)
    cmds += [sim.init_cmd(2)]
    cmds += play(sim, 5, 2) + [sim.init_cmd(3)] + play(sim, 2, 3)
    cmds += ["STATS limit=5", "QUERY sort=score order=desc", "EXIT"]
    add_case("08_func_leaderboard", "functional", cmds,
             "Completed, abandoned, and active runs feed statistics.")
    sim = Sim()
    cmds = []
    for _ in range(4):
        cmds.append(sim.init_cmd(1))
    cmds += ["QUERY sort=score order=desc", "QUERY sort=lines order=asc",
             "STATS limit=4", "EXIT"]
    add_case("09_func_tie_break", "functional", cmds,
             "Equal scores exercise deterministic id tie-breaking.")
    sim = Sim()
    cmds = [sim.init_cmd(2, 18)] + play(sim, 12, 2)
    cmds += ["QUERY status=active", "UNDO count=2", "STATE", "STATS limit=2"]
    cmds += [sim.init_cmd(3)] + play(sim, 3, 3) + ["QUERY", "EXIT"]
    add_case("10_func_cross_command", "functional", cmds,
             "Long cross-command state transitions after undo.")

    sim = Sim()
    add_case("11_edge_empty", "boundary", [
        "STATE", "QUERY", "STATS", "UNDO", "QUERY level=9", "STATE run=5",
        "EXIT",
    ], "Every state command on an empty session.")
    sim = Sim()
    cmds = [sim.init_cmd(1, 1)] + complete_run(sim)
    cmds += ["PLACE slot=0 row=0 col=0", "UNDO", "QUERY min_score=%d" % sim.score,
             "QUERY min_score=%d" % (sim.score + 1), "STATS limit=1", "EXIT"]
    add_case("12_edge_thresholds", "boundary", cmds,
             "Target and score threshold equality/just-over sweeps.")
    sim = Sim()
    add_case("13_edge_zero_negative", "boundary", [
        "INIT level=5 target=60", "PLACE slot=2 row=-1 col=0",
        "PLACE slot=0 row=0 col=8", "PLACE slot=9 row=0 col=0",
        "QUERY min_score=0", "STATS level=5 limit=10", "QUERY level=0",
        "UNDO", "STATE", "EXIT",
    ], "Extreme bounds, zeros, negative values, and empty undo.")
    sim = Sim()
    cmds = [sim.init_cmd(1)] + play(sim, 3)
    cmds += [sim.init_cmd(2)] + play(sim, 3, 2) + [sim.init_cmd(3)]
    cmds += ["QUERY sort=score order=desc limit=2", "STATS limit=3",
             "QUERY sort=lines order=desc limit=1", "EXIT"]
    add_case("14_edge_single_ties", "boundary", cmds,
             "Single-move runs, zero-move run, ties, and top-one limit.")

    add_case("15_cf_early_exits", "control_flow", [
        "INIT level=1", "STATE", "", "EXIT", "STATE", "PLACE slot=0 row=0 col=0",
    ], "EXIT short-circuits the remaining command stream.")
    sim = Sim()
    cmds = []
    for level in (1, 2, 3):
        cmds += ["", sim.init_cmd(level), ""]
        cmds += play(sim, 3, level)
    cmds += ["", "QUERY status=abandoned", "QUERY sort=level order=desc limit=2",
             "QUERY min_score=0", "STATS level=2", "STATE run=1", "", "EXIT"]
    add_case("16_cf_loop_continue", "control_flow", cmds,
             "Blank lines and alternating filter guards exercise loops.")

    sim = Sim()
    add_case("17_err_syntax_args", "error_handling", [
        "INIT level", "PLACE slot=0 row=0", "INIT level=0", "INIT level=abc",
        "INIT level=1 level=2", "PLACE slot=0 row=0 col=0 extra=x",
        "BOGUS x=1", "INIT level=1 target=-5", "INIT level=1",
        "STATE", "QUIT",
    ], "Malformed tokens and arguments followed by a valid recovery.")
    sim = Sim()
    cmds = ["STATE", "QUERY level=0", sim.init_cmd(1)]
    cmds += ["PLACE slot=0 row=8 col=0", "PLACE slot=3 row=0 col=0",
             "PLACE slot=0 row=0 col=7", "PLACE slot=0 row=0 col=0",
             "PLACE slot=0 row=0 col=0", "UNDO", "UNDO", "STATE run=99"]
    sim.place(0, 0, 0)
    sim.init_cmd(1, 1)
    cmds += complete_run(sim)
    cmds += ["PLACE slot=0 row=0 col=0", "UNDO", "STATE", "EXIT"]
    add_case("18_err_domain_recovery", "error_handling", cmds,
             "Bounds, occupancy, undo exhaustion, and game-over recovery.")

    sim = Sim()
    cmds = []
    while len(cmds) < 620:
        cmds.append(sim.next_command(1 + (len(cmds) // 90) % 5))
        if len(cmds) % 45 == 0:
            cmds += ["QUERY status=active limit=5", "STATS limit=5"]
    cmds.append("EXIT")
    add_case("19_stress_scale", "stress", cmds,
             "Six-hundred-plus adaptive placements with periodic reports.")
    sim = Sim()
    cmds = [sim.init_cmd(1)]
    while len(cmds) < 560:
        tick = len(cmds)
        if tick % 17 == 0:
            cmds += ["QUERY sort=score order=desc limit=4", "STATS limit=3"]
        elif tick % 11 == 0:
            cmds.append(sim.init_cmd(1 + tick % 5))
        elif tick % 7 == 0:
            cmds.append("UNDO count=1")
            sim.undo(1)
        elif tick % 13 == 0:
            cmds.append("PLACE slot=9 row=0 col=0")
        else:
            cmds.append(sim.next_command(1))
    cmds += ["STATE", "QUERY", "STATS limit=5", "EXIT"]
    add_case("20_stress_adversarial_churn", "stress", cmds,
             "Interleaved creation, undo, invalid input, and report churn.")

    payload = {"schema_version": "2.0", "task_id": "p309_block_puzzle_challenge",
               "default_timeout_ms": 2000, "float_tol": None,
               "cases": MANIFEST}
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(MANIFEST))


if __name__ == "__main__":
    main()
