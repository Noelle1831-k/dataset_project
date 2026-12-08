"""Predicate scans, range queries and deterministic top-K leaderboards."""

from domain import COLOR_COUNT


def filter_positions(board, color):
    """Collect every cell of one colour in row-major order."""
    found = []
    for y in range(board.height):
        for x in range(board.width):
            if board.get(x, y) == color:
                found.append((x, y, color))
    return found


def color_counts(board):
    """Return one count per colour, indexed by colour minus one."""
    counts = [0] * COLOR_COUNT
    for value in board.cells:
        if 1 <= value <= COLOR_COUNT:
            counts[value - 1] += 1
    return counts


def leaderboard(board, limit=3):
    """Sort colours by descending population then ascending colour id."""
    counts = color_counts(board)
    ranked = [(color + 1, counts[color]) for color in range(COLOR_COUNT) if counts[color] > 0]
    ranked.sort(key=lambda item: (-item[1], item[0]))
    return ranked[:limit]


def column_loads(board):
    """Measure occupied blocks per column for range/aggregate diagnostics."""
    loads = []
    for x in range(board.width):
        occupied = 0
        for y in range(board.height):
            if board.get(x, y) != 0:
                occupied += 1
        loads.append(occupied)
    return loads
