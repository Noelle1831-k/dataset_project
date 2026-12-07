"""Aggregate statistics and integer metric formatting."""

from store import CELLS, count_conflicts, filled_count
from query import candidate_total


def compute_score(board):
    """Integer progress score: openness, user fills and activity all contribute."""
    givens = board.givens_count
    filled = filled_count(board)
    score = (CELLS - givens) * 3
    score += (filled - givens) * 7
    score += board.hints * 4
    score -= board.invalid * 2
    score -= board.undos
    return score


def stats_line(board):
    """Render the stable STATS line consumed by all four implementations."""
    givens = board.givens_count
    filled = filled_count(board)
    empties = CELLS - filled
    conflicts = count_conflicts(board.cells)
    candidates = candidate_total(board)
    score = compute_score(board)
    return (
        "STATS givens=%d filled=%d empties=%d moves=%d invalid=%d "
        "hints=%d undos=%d conflicts=%d candidates=%d score=%d"
        % (
            givens,
            filled,
            empties,
            board.moves,
            board.invalid,
            board.hints,
            board.undos,
            conflicts,
            candidates,
            score,
        )
    )
