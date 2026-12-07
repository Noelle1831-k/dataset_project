"""Aggregate statistics and mission status reporting."""

from mutations import mission_complete
from parser import clamp
from store import max_cost
from store import total_cost
from store import visited_count

STATUS_ACTIVE = "ACTIVE"
STATUS_COMPLETE = "COMPLETE"
MAX_PROGRESS = 100


def progress_percent(board):
    """Floor percentage of placed tokens already collected."""
    if board.placed <= 0:
        return 0
    raw = (board.collected * 100) // board.placed
    return clamp(raw, 0, MAX_PROGRESS)


def average_cost(board):
    """Floor of the mean traversal cost across the whole board."""
    cells = board.cells()
    if cells <= 0:
        return 0
    return total_cost(board) // cells


def status_of(board):
    if mission_complete(board):
        return STATUS_COMPLETE
    return STATUS_ACTIVE


def stats_line(board):
    """Render the single-line statistics report consumed by the runner."""
    visited = visited_count(board)
    average = average_cost(board)
    peak = max_cost(board)
    progress = progress_percent(board)
    status = status_of(board)
    return ("OK STATS turn=%d energy=%d score=%d placed=%d collected=%d "
            "visited=%d avgcost=%d maxcost=%d progress=%d status=%s undos=%d"
            % (board.turn, board.energy, board.score, board.placed,
               board.collected, visited, average, peak, progress, status,
               board.undos))
