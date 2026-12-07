"""Generate the deterministic Tile Placer conformance corpus."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
MANIFEST = os.path.join(ROOT, "tests", "manifest.json")
TILES = ("RUBY", "TOPAZ", "EMERALD", "AMBER", "ONYX")
RNG = random.Random(7777)


def case(case_id, tag, description, lines):
    """Register one textual protocol transcript."""
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    }


def base_cases():
    """Build the fixed smoke, functional, boundary and error corpus."""
    return [
        case("01_smoke_basic", "smoke", "Initialize, place two tiles and inspect.", [
            "INIT rows=4 cols=4 players=2",
            "PLACE player=1 tile=AMBER row=1 col=1",
            "PLACE player=2 tile=TOPAZ row=2 col=2",
            "INSPECT",
            "EXIT",
        ]),
        case("02_smoke_workflow", "smoke", "A compact turn, query, rollback workflow.", [
            "INIT rows=4 cols=4 players=2 target=30",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=2 tile=TOPAZ row=0 col=1",
            "PLACE player=1 tile=RUBY row=0 col=2",
            "INSPECT player=2",
            "ROLLBACK steps=1",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("03_func_all_commands", "functional", "All primary mutation and query commands.", [
            "INIT rows=5 cols=5 players=3 target=50",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=2 tile=EMERALD row=1 col=1",
            "PLACE player=3 tile=ONYX row=4 col=4",
            "PLACE player=1 tile=AMBER row=2 col=3",
            "PLACE player=2 tile=TOPAZ row=3 col=0",
            "INSPECT",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("04_func_adjacency_scoring", "functional", "Same-tile and mixed adjacency bonuses.", [
            "INIT rows=4 cols=4 players=2",
            "PLACE player=1 tile=RUBY row=1 col=1",
            "PLACE player=2 tile=TOPAZ row=1 col=2",
            "PLACE player=1 tile=RUBY row=2 col=1",
            "PLACE player=2 tile=RUBY row=1 col=3",
            "INSPECT player=1",
            "INSPECT player=2",
            "EXIT",
        ]),
        case("05_func_line_bonus", "functional", "A horizontal run crosses the three-tile threshold.", [
            "INIT rows=3 cols=5 players=2",
            "PLACE player=1 tile=RUBY row=1 col=0",
            "PLACE player=2 tile=ONYX row=2 col=4",
            "PLACE player=1 tile=RUBY row=1 col=1",
            "PLACE player=2 tile=AMBER row=0 col=4",
            "PLACE player=1 tile=RUBY row=1 col=2",
            "INSPECT player=1",
            "INSPECT",
            "EXIT",
        ]),
        case("06_func_remove_reversal", "functional", "Removal reverses the stored cell points.", [
            "INIT rows=4 cols=4 players=2",
            "PLACE player=1 tile=EMERALD row=0 col=0",
            "PLACE player=2 tile=TOPAZ row=0 col=1",
            "PLACE player=1 tile=RUBY row=0 col=2",
            "REMOVE row=0 col=1",
            "INSPECT row=0 col=1",
            "INSPECT player=2",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("07_func_rollback_chain", "functional", "Multi-step replay then renewed mutations.", [
            "INIT rows=3 cols=3 players=2",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=2 tile=TOPAZ row=0 col=1",
            "PLACE player=1 tile=RUBY row=1 col=0",
            "PLACE player=2 tile=TOPAZ row=1 col=1",
            "PLACE player=1 tile=EMERALD row=2 col=2",
            "ROLLBACK steps=3",
            "INSPECT",
            "PLACE player=2 tile=AMBER row=2 col=0",
            "ROLLBACK steps=1",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("08_func_leaderboard_ties", "functional", "Equal scores resolve by placements then id.", [
            "INIT rows=3 cols=3 players=2",
            "PLACE player=1 tile=AMBER row=0 col=0",
            "PLACE player=2 tile=AMBER row=2 col=2",
            "PLACE player=1 tile=AMBER row=2 col=0",
            "PLACE player=2 tile=AMBER row=0 col=2",
            "LEADERBOARD",
            "PLACE player=1 tile=RUBY row=1 col=1",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("09_func_inspect_modes", "functional", "Board, cell and player inspection branches.", [
            "INIT rows=3 cols=3 players=2",
            "PLACE player=1 tile=RUBY row=2 col=0",
            "PLACE player=2 tile=ONYX row=0 col=0",
            "INSPECT",
            "INSPECT row=2 col=0",
            "INSPECT row=1 col=1",
            "INSPECT player=2",
            "INSPECT player=9",
            "EXIT",
        ]),
        case("10_func_turn_policy", "functional", "Alternating turn guard and recovery.", [
            "INIT rows=3 cols=3 players=3 target=25",
            "PLACE player=2 tile=RUBY row=0 col=0",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=1 tile=RUBY row=0 col=1",
            "PLACE player=2 tile=TOPAZ row=0 col=2",
            "PLACE player=3 tile=EMERALD row=2 col=2",
            "REMOVE row=0 col=1",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("11_edge_empty", "boundary", "Empty table queries and a zero-step rollback.", [
            "INIT rows=2 cols=2 players=1 target=0",
            "LEADERBOARD",
            "INSPECT",
            "INSPECT row=1 col=1",
            "ROLLBACK steps=0",
            "INSPECT player=1",
            "EXIT",
        ]),
        case("12_edge_thresholds", "boundary", "Minimum target, maximum target and run-length sweep.", [
            "INIT rows=2 cols=2 players=2 target=1",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=2 tile=TOPAZ row=1 col=1",
            "INSPECT",
            "INIT rows=3 cols=3 players=2 target=1000",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=2 tile=ONYX row=2 col=2",
            "PLACE player=1 tile=RUBY row=0 col=1",
            "PLACE player=2 tile=ONYX row=2 col=1",
            "PLACE player=1 tile=RUBY row=0 col=2",
            "INSPECT player=1",
            "ROLLBACK steps=0",
            "EXIT",
        ]),
        case("13_edge_zero_negative_extremes", "boundary", "Zeros, negatives and oversized values recover.", [
            "INIT rows=2 cols=2 players=2",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "INSPECT row=0 col=0",
            "PLACE player=2 tile=ONYX row=-1 col=0",
            "PLACE player=2 tile=ONYX row=0 col=-1",
            "PLACE player=2 tile=ONYX row=99 col=0",
            "INIT rows=-1 cols=2",
            "INIT rows=2 cols=2 players=0",
            "INIT rows=2 cols=2 players=99",
            "INIT rows=2 cols=2 target=-1",
            "INIT rows=2 cols=2 players=2 target=0",
            "PLACE player=1 tile=AMBER row=0 col=0",
            "PLACE player=2 tile=AMBER row=1 col=1",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("14_edge_single_and_ties", "boundary", "One-player repetition and a two-way exact tie.", [
            "INIT rows=2 cols=3 players=1 target=10",
            "PLACE player=1 tile=AMBER row=0 col=0",
            "PLACE player=1 tile=AMBER row=0 col=1",
            "PLACE player=1 tile=AMBER row=1 col=1",
            "INSPECT player=1",
            "LEADERBOARD",
            "INIT rows=2 cols=2 players=2",
            "PLACE player=1 tile=ONYX row=0 col=0",
            "PLACE player=2 tile=ONYX row=1 col=1",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("15_cf_early_exits", "control_flow", "EXIT short-circuits all later transcript lines.", [
            "INIT rows=3 cols=3 players=2",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "INSPECT",
            "",
            "EXIT",
            "PLACE player=2 tile=TOPAZ row=0 col=1",
            "LEADERBOARD",
        ]),
        case("16_cf_loop_continue_break", "control_flow", "Blank lines, invalid guards and EOF termination.", [
            "",
            "INIT rows=3 cols=3 players=2",
            "",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=1 tile=RUBY row=0 col=1",
            "NOPE",
            "PLACE player=2 tile=TOPAZ row=1 col=1",
            "",
            "REMOVE row=2 col=2",
            "INSPECT",
        ]),
        case("17_err_syntax_args", "error_handling", "Malformed tokens and unknown keys follow valid setup.", [
            "INIT rows=4 cols=4 players=2",
            "PLACE player=1",
            "PLACE player=1 tile=RUBY row=0 col=0 extra=2",
            "PLACE player=1 tile=RUBY row=x col=0",
            "INIT rows=4",
            "INIT rows=4 cols=4 rows=5",
            "INSPECT player=1 row=0",
            "FOO",
            "PLACE player=1 tile=RUBY row 0 col=0",
            "LEADERBOARD",
            "EXIT",
        ]),
        case("18_err_domain_recovery", "error_handling", "Domain failures are followed by successful recovery.", [
            "PLACE player=1 tile=RUBY row=0 col=0",
            "INSPECT",
            "ROLLBACK steps=1",
            "INIT rows=3 cols=3 players=2",
            "PLACE player=2 tile=RUBY row=0 col=0",
            "PLACE player=1 tile=RUBY row=0 col=0",
            "PLACE player=1 tile=ONYX row=0 col=1",
            "PLACE player=2 tile=RUBY row=0 col=0",
            "PLACE player=2 tile=ZINC row=1 col=1",
            "PLACE player=2 tile=TOPAZ row=9 col=0",
            "REMOVE row=2 col=2",
            "ROLLBACK steps=99",
            "LEADERBOARD",
            "INSPECT player=1",
            "EXIT",
        ]),
    ]


class StressModel:
    """Small deterministic mirror used to keep churn transcripts coherent."""

    def __init__(self, rows, cols, players):
        self.rows = rows
        self.cols = cols
        self.players = players
        self.board = {}
        self.turn = 1
        self.history = []

    def snap(self):
        return (dict(self.board), self.turn)

    def place(self):
        free = [(r, c) for r in range(self.rows) for c in range(self.cols)
                if (r, c) not in self.board]
        if not free:
            return None
        row, col = free[RNG.randrange(len(free))]
        tile = TILES[RNG.randrange(len(TILES))]
        self.history.append(self.snap())
        self.board[(row, col)] = tile
        player = self.turn
        self.turn = player % self.players + 1
        return f"PLACE player={player} tile={tile} row={row} col={col}"

    def remove(self):
        if not self.board:
            return None
        row, col = list(self.board)[RNG.randrange(len(self.board))]
        self.history.append(self.snap())
        del self.board[(row, col)]
        return f"REMOVE row={row} col={col}"

    def rollback(self):
        if not self.history:
            return "ROLLBACK steps=0"
        steps = 1 + RNG.randrange(min(3, len(self.history)))
        for _ in range(steps):
            board, turn = self.history.pop()
            self.board = board
            self.turn = turn
        return f"ROLLBACK steps={steps}"


def stress_scale():
    """Build 500-800 deterministic mutation-heavy commands."""
    model = StressModel(12, 12, 4)
    lines = ["INIT rows=12 cols=12 players=4 target=1000"]
    for index in range(600):
        choice = RNG.random()
        if choice < 0.68:
            line = model.place()
        elif choice < 0.84:
            line = model.remove()
        elif choice < 0.92:
            line = model.rollback()
        else:
            row = RNG.randrange(12)
            col = RNG.randrange(12)
            line = f"INSPECT row={row} col={col}"
        if line is not None:
            lines.append(line)
        if index > 0 and index % 80 == 0:
            lines.extend(["LEADERBOARD", "INSPECT"])
    lines.append("EXIT")
    return case("19_stress_scale", "stress",
                "600 deterministic operations over a full-size board.", lines)


def stress_churn():
    """Build interleaved create/remove/rollback/query adversarial cycles."""
    model = StressModel(8, 8, 3)
    lines = ["INIT rows=8 cols=8 players=3 target=450"]
    for index in range(360):
        if index % 29 == 0:
            lines.append(f"PLACE player={2 if model.turn == 1 else 1} "
                         f"tile=RUBY row=0 col=0")
        elif index % 11 == 0:
            lines.append(f"INSPECT player={1 + index % 3}")
        elif index % 7 == 0:
            lines.append(model.rollback())
        elif index % 5 == 0:
            lines.append(model.remove() or "REMOVE row=9 col=9")
        else:
            lines.append(model.place() or "LEADERBOARD")
        if index % 45 == 0:
            lines.append("LEADERBOARD")
    lines.extend(["INSPECT", "EXIT"])
    return case("20_stress_adversarial_churn", "stress",
                "Interleaved creation, removal, rollback, guards and queries.",
                lines)


def main():
    """Write all input transcripts and the versioned manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = base_cases() + [stress_scale(), stress_churn()]
    records = []
    for item in cases:
        path = os.path.join("cases", item["id"] + ".in")
        with open(os.path.join(ROOT, "tests", path), "w", encoding="utf-8") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        records.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": path,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p147_tile_placer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print(f"generated {len(records)} cases")


if __name__ == "__main__":
    main()
