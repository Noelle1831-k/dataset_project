"""Evaluation metrics and statistics aggregation."""

from query import active_cells
from ranking import solve_board


class Stats:
    def __init__(self):
        self.presses = 0
        self.sets = 0
        self.undos = 0
        self.solves = 0

    def reset(self):
        self.presses = 0
        self.sets = 0
        self.undos = 0
        self.solves = 0


def energy(board):
    total = 0
    for (r, c) in active_cells(board):
        total += (r + 1) * (c + 1)
    return total


def eval_report(board):
    cells = active_cells(board)
    on = len(cells)
    if on == 0:
        return "EVAL on=0 energy=0 solvable=1"
    solvable = 1 if solve_board(board) is not None else 0
    return "EVAL on=%d energy=%d solvable=%d" % (on, energy(board), solvable)


def stats_report(board, hist, stats):
    return "STATS presses=%d sets=%d undos=%d solves=%d depth=%d on=%d" % (
        stats.presses, stats.sets, stats.undos,
        stats.solves, hist.size(), board.on_count())
