"""Integer statistical rollups, outlier detection and text formatters."""

from domain import BOARD_SIZE, STATUSES
from lexer import ensure_keys, parse_int
from search import leaderboard


def _mean(values):
    total = 0
    for value in values:
        total += value
    return total // len(values) if values else 0


def _median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def _p90(values):
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def stats(registry, args):
    """Compute run-score rollups and render outliers plus the leaderboard."""
    ensure_keys(args, ("level", "limit"))
    level = parse_int(args, "level", low=1, high=5)
    limit = parse_int(args, "limit", default=3, low=1, high=10)
    runs = [run for run in registry.ordered()
            if level is None or run.level == level]
    scores = [run.score for run in runs]
    moves = sum(run.moves for run in runs)
    lines = sum(run.lines for run in runs)
    counts = []
    for status in STATUSES:
        count = 0
        for run in runs:
            if run.status == status:
                count += 1
        counts.append(count)
    mean = _mean(scores)
    output = ["STATS runs=%d active=%d complete=%d stuck=%d abandoned=%d moves=%d lines=%d mean=%d median=%d p90=%d max=%d" %
              (len(runs), counts[0], counts[1], counts[2], counts[3],
               moves, lines, mean, _median(scores), _p90(scores), max(scores) if scores else 0)]
    outliers = [run for run in runs if run.score > mean * 2]
    outliers.sort(key=lambda run: run.run_id)
    outliers.sort(key=lambda run: run.score, reverse=True)
    for run in outliers:
        output.append("OUTLIER id=%d score=%d" % (run.run_id, run.score))
    top = leaderboard(registry, level, limit)
    for rank, run in enumerate(top, 1):
        output.append("TOP rank=%d id=%d score=%d lines=%d level=%d status=%s" %
                      (rank, run.run_id, run.score, run.lines, run.level, run.status))
    output.append("END top=%d" % len(top))
    return output


def render_state(run):
    """Render one run, its hand, and an eight-row canonical board."""
    output = ["RUN id=%d level=%d status=%s score=%d lines=%d moves=%d target=%d combo=%d" %
              (run.run_id, run.level, run.status, run.score, run.lines,
               run.moves, run.target, run.combo)]
    output.append("HAND slot0=%s slot1=%s slot2=%s" % tuple(run.hand))
    filled = 0
    for row in range(BOARD_SIZE):
        cells = []
        for col in range(BOARD_SIZE):
            value = run.board[row][col]
            filled += 1 if value else 0
            cells.append("#" if value else ".")
        output.append("ROW r=%d data=%s" % (row, "".join(cells)))
    output.append("END board=%dx%d filled=%d empty=%d" %
                  (BOARD_SIZE, BOARD_SIZE, filled, BOARD_SIZE * BOARD_SIZE - filled))
    return output
