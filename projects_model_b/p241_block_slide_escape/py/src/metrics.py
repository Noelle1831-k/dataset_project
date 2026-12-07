"""Integer statistics, scoring policy and renderers."""

from domain import ESCAPED, metric_distance


def statistics(values):
    """Compute deterministic integer summary values for action awards."""
    count = len(values)
    if count == 0:
        return {"mean": 0, "median": 0, "p90": 0, "max": 0, "outliers": 0}
    ordered = sorted(values)
    total = 0
    for value in ordered:
        total += value
    mean = total // count
    median = ordered[(count - 1) // 2]
    index = (9 * count + 9) // 10 - 1
    if index >= count:
        index = count - 1
    p90 = ordered[index]
    outliers = 0
    for value in ordered:
        if value * 2 < mean or value > mean * 2:
            outliers += 1
    return {
        "mean": mean,
        "median": median,
        "p90": p90,
        "max": ordered[-1],
        "outliers": outliers,
    }


def puzzle_score(board, journal):
    """Unsigned integer score from retained actions, escapes and penalties."""
    points = journal.total_points()
    if board.status == ESCAPED:
        points += 100
    points -= metric_distance(board) * 2
    points -= board.undos * 3
    if points < 0:
        return 0
    return points


def grade_for(score):
    """Map a score to a stable letter grade."""
    if score >= 160:
        return "S"
    if score >= 110:
        return "A"
    if score >= 60:
        return "B"
    return "C"


def render_report(board, journal, block_count):
    """Format the REPORT command as two canonical lines."""
    score = puzzle_score(board, journal)
    stats = statistics(journal.point_values())
    line = (
        "REPORT moves={0} pushes={1} undos={2} shifts={3} blocks={4} "
        "distance={5} score={6} mean={7} median={8} p90={9} max={10} "
        "outliers={11} status={12}"
    ).format(
        board.moves, board.pushes, board.undos, board.shifts, block_count,
        metric_distance(board), score, stats["mean"], stats["median"],
        stats["p90"], stats["max"], stats["outliers"], board.status,
    )
    return [line, "GRADE " + grade_for(score)]


def render_state_header(board, block_count):
    """Format the first line of STATE."""
    return (
        "STATE w={0} h={1} player={2},{3} exit={4},{5} status={6} moves={7} "
        "pushes={8} blocks={9} distance={10}"
    ).format(
        board.width, board.height, board.player[0], board.player[1],
        board.exit[0], board.exit[1], board.status, board.moves,
        board.pushes, block_count, metric_distance(board),
    )
