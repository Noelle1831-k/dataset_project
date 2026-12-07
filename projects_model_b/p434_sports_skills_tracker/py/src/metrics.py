"""Integer mastery scoring, statistical rollups, and output formats."""


def mastery_bp(record):
    """Compute weighted best-score and target-completion basis points."""
    target = max(record.target, 1)
    rep_part = (min(record.reps, target) * 10000) // target
    return record.best * 60 + (rep_part * 40) // 100


def aggregate(values):
    """Return exact-integer mean, median, min, and max."""
    if not values:
        return {"mean": 0, "median": 0, "min": 0, "max": 0}
    total = 0
    for value in values:
        total += value
    ordered = sorted(values)
    size = len(ordered)
    if size % 2 == 1:
        median = ordered[size // 2]
    else:
        median = (ordered[size // 2 - 1] + ordered[size // 2]) // 2
    return {"mean": total // size, "median": median, "min": ordered[0], "max": ordered[-1]}


def summary_line(values):
    stats = aggregate(values)
    return "SUMMARY mean={0} median={1} min={2} max={3}".format(
        stats["mean"], stats["median"], stats["min"], stats["max"])


def render_filter(rows):
    """Render a filtered skill table followed by mastery statistics."""
    lines = ["FILTER " + str(len(rows))]
    values = []
    for row in rows:
        score = mastery_bp(row)
        values.append(score)
        lines.append("SKILL {0} {1} {2} {3} {4} {5}".format(
            row.sid, row.name, row.sport, row.level, score, row.reps))
    lines.append(summary_line(values))
    return lines


def render_board(rows):
    """Render ranked skills with exact tie-bearing numeric columns."""
    lines = ["LEADERBOARD " + str(len(rows))]
    values = []
    position = 1
    for row in rows:
        score = mastery_bp(row)
        values.append(score)
        lines.append("RANK {0} {1} {2} {3} {4}".format(
            position, row.sid, score, row.best, row.reps))
        position += 1
    lines.append(summary_line(values))
    return lines
