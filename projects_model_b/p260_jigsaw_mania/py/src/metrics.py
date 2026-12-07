"""Integer metric rollups and canonical output formatters."""


def render_board(board):
    """Render one board in the canonical key=value order."""
    return ("BOARD id=%s difficulty=%d pieces=%d placed=%d moves=%d "
            "elapsed=%d hints=%d status=%s score=%d progress_bp=%d" %
            (board.board_id, board.difficulty, board.pieces, board.placed,
             board.moves, board.elapsed, board.hints, board.status(),
             board.score(), board.progress_bp()))


def median(values):
    """Return a floor-valued median, averaging the middle pair when even."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def render_filter(boards):
    """Render a filtered board list plus integer aggregate statistics."""
    if not boards:
        return ["EMPTY"]
    lines = [render_board(board) for board in boards]
    total = len(boards)
    complete = 0
    progress_sum = 0
    scores = []
    for board in boards:
        progress_sum += board.progress_bp()
        if board.status() == "complete":
            complete += 1
            scores.append(board.score())
    lines.append("TOTAL count=%d complete=%d avg_progress_bp=%d median_score=%d" %
                 (total, complete, progress_sum // total, median(scores)))
    return lines


def render_leaderboard(boards):
    """Render ranked rows, or EMPTY when no completed board qualifies."""
    if not boards:
        return ["EMPTY"]
    lines = []
    for index, board in enumerate(boards, 1):
        lines.append("RANK pos=%d id=%s score=%d elapsed=%d moves=%d" %
                     (index, board.board_id, board.score(),
                      board.elapsed, board.moves))
    return lines
