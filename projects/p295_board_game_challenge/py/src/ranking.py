"""Deterministic multi-key ranking of board cells by traversal cost."""

RANK_MIN = 1


def compare_cells(left, right):
    """Order by cost descending, then row ascending, then column ascending."""
    if left[2] != right[2]:
        return -1 if left[2] > right[2] else 1
    if left[0] != right[0]:
        return -1 if left[0] < right[0] else 1
    if left[1] != right[1]:
        return -1 if left[1] < right[1] else 1
    return 0


def collect_ranked(board):
    """Insertion sort into the canonical ranking order."""
    cells = []
    for r in range(board.rows):
        row = board.cost[r]
        for c in range(board.cols):
            cells.append((r, c, row[c]))
    ordered = []
    for cell in cells:
        pos = len(ordered)
        while pos > 0 and compare_cells(ordered[pos - 1], cell) > 0:
            pos -= 1
        ordered.insert(pos, cell)
    return ordered


def clamp_rank(k, total):
    if k > total:
        return total
    return k


def rank_query(board, k):
    """Emit the k most expensive cells with fully deterministic tie-breaks."""
    if k < RANK_MIN:
        return "ERR RANGE"
    total = board.rows * board.cols
    ordered = collect_ranked(board)
    emit = clamp_rank(k, total)
    parts = ["OK RANK", str(emit)]
    index = 0
    while index < emit:
        cell = ordered[index]
        parts.append(str(cell[0]))
        parts.append(str(cell[1]))
        parts.append(str(cell[2]))
        index += 1
    return " ".join(parts)
