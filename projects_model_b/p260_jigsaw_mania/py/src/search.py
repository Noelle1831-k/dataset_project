"""Predicate filtering and deterministic multi-key leaderboard ordering."""


def matches(board, criteria):
    """Check a board against optional difficulty, status and size bounds."""
    if "difficulty" in criteria and board.difficulty != criteria["difficulty"]:
        return False
    if "status" in criteria and board.status() != criteria["status"]:
        return False
    if "min_pieces" in criteria and board.pieces < criteria["min_pieces"]:
        return False
    if "max_pieces" in criteria and board.pieces > criteria["max_pieces"]:
        return False
    return True


def filter_boards(registry, criteria):
    """Return all matching boards in identifier order."""
    selected = []
    for board in registry.all_boards():
        if matches(board, criteria):
            selected.append(board)
    return selected


def leaderboard(registry, limit):
    """Rank completed boards by score, elapsed, moves and identifier."""
    rows = [board for board in registry.all_boards()
            if board.status() == "complete"]
    rows.sort(key=lambda board: (-board.score(), board.elapsed,
                                 board.moves, board.board_id))
    return rows[:limit]
