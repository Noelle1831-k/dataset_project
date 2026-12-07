"""Aggregate statistics and report line formatting."""

from store import EMPTY_ID


def summarize(board):
    """Build the aggregate stat record used by the STATS command."""
    placed = board.placed_count()
    correct = board.correct_count()
    empty = board.total - placed
    rot_total = board.rotation_sum()
    return {
        "placed": placed,
        "correct": correct,
        "empty": empty,
        "rot": rot_total,
    }


def efficiency_permille(correct, placed):
    """Integer permille score; floor division on non-negative values only."""
    denominator = placed
    if denominator < 1:
        denominator = 1
    return (10000 * correct) // denominator


def average_rotation(rot_total, placed):
    """Integer mean rotation, guarding the zero-placement case."""
    if placed <= 0:
        return 0
    return rot_total // placed


def median_rotation(board):
    """Median rotation over placed pieces using integer averaging."""
    values = []
    for piece in board.pieces:
        if piece.placed >= 0:
            values.append(piece.rot)
    if not values:
        return 0
    values.sort()
    n = len(values)
    mid = n // 2
    if n % 2 == 1:
        return values[mid]
    low = values[mid - 1]
    high = values[mid]
    return (low + high) // 2


def outlier_count(board, threshold):
    """Count placed pieces whose rotation exceeds a threshold."""
    count = 0
    for piece in board.pieces:
        if piece.placed < 0:
            continue
        if piece.rot > threshold:
            count += 1
    return count


def format_stats(board, ranking_mod):
    """Render the three STATS report lines as a list of strings."""
    stats = summarize(board)
    best = ranking_mod.best_id(board)
    top = ranking_mod.rank_desc(ranking_mod.correct_ids(board), 5)
    eff = efficiency_permille(stats["correct"], stats["placed"])
    lines = []
    lines.append(
        "STATS placed=%d correct=%d empty=%d rot=%d best=%d"
        % (stats["placed"], stats["correct"], stats["empty"], stats["rot"], best)
    )
    lines.append("EFF %d" % eff)
    if top:
        lines.append("RANK " + " ".join(str(pid) for pid in top))
    else:
        lines.append("RANK -")
    return lines


def render_board(board):
    """Render STATE: geometry, row token lines, and the placement tally."""
    lines = []
    lines.append("BOARD %d %d" % (board.rows, board.cols))
    row = 0
    while row < board.rows:
        tokens = []
        col = 0
        while col < board.cols:
            owner = board.slots[row * board.cols + col]
            if owner == EMPTY_ID:
                tokens.append(".")
            else:
                tokens.append(str(owner))
            col += 1
        lines.append(" ".join(tokens))
        row += 1
    correct = board.correct_count()
    placed = board.placed_count()
    lines.append("PLACED %d correct %d" % (placed, correct))
    return lines
