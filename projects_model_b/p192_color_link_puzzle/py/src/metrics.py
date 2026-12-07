"""Integer statistical rollups and canonical output formatters."""


def compute_metrics(links):
    """Compute mean, median, p90, spread and outlier counts without floats."""
    scores = [link.score for link in links]
    count = len(scores)
    if count == 0:
        return {
            "count": 0, "mean": 0, "median": 0, "p90": 0,
            "spread": 0, "outliers": 0, "best_id": "NONE", "best_score": 0,
        }
    total = sum(scores)
    mean = total // count
    ordered = sorted(scores)
    median = (ordered[(count - 1) // 2] + ordered[count // 2]) // 2
    p90 = ordered[((count - 1) * 90 + 99) // 100]
    variance = sum((value - mean) * (value - mean) for value in scores) // count
    outliers = sum(1 for value in scores if value > mean and (value - mean) ** 2 > 4 * variance)
    best = min(links, key=lambda link: (-link.score, -link.size, link.seq))
    return {
        "count": count, "mean": mean, "median": median, "p90": p90,
        "spread": variance, "outliers": outliers,
        "best_id": best.id, "best_score": best.score,
    }


def render_eval(board, registry, stats):
    """Format the EVAL and STATS response lines."""
    passed = 1 if board.score >= board.target else 0
    return [
        "EVAL score={} target={} passed={} remaining={} empty={} chains={} cleared={}".format(
            board.score, board.target, passed, board.rows * board.cols - board.empty_count(),
            board.empty_count(), registry.count(), board.cleared),
        "STATS count={count} mean={mean} median={median} p90={p90} spread={spread} "
        "outliers={outliers} best_id={best_id} best_score={best_score}".format(**stats),
    ]


def render_state(board, registry):
    """Format counters followed by one board row per line."""
    prev = "NONE" if board.prev_color == 0 else str(board.prev_color)
    lines = [
        "STATE rows={} cols={} level={} colors={} moves={} score={} target={} combo={} "
        "cleared={} chains={} empty={} prev={}".format(
            board.rows, board.cols, board.level, board.colors, board.moves, board.score,
            board.target, board.combo, board.cleared, registry.count(), board.empty_count(), prev)
    ]
    for row_index in range(board.rows):
        cells = ",".join(str(value) for value in board.grid[row_index])
        lines.append("ROW r={} cells={}".format(row_index + 1, cells))
    return lines
