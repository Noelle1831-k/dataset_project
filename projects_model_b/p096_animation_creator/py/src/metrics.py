"""Integer statistical rollups and protocol formatters for reports."""

from lexer import METRICS, decode_enum, decode_int, decode_name, require_keys


def summarize(track):
    """Compute non-negative integer summary statistics for one track."""
    values = sorted(key.value for key in track.keys)
    count = len(values)
    if count == 0:
        return None
    total = 0
    for value in values:
        total += value
    mean = total // count
    if count % 2 == 1:
        median = values[count // 2]
    else:
        median = (values[count // 2 - 1] + values[count // 2]) // 2
    p90 = values[(count - 1) * 90 // 100]
    score = (mean + median + p90) // 3
    return {
        "count": count,
        "min": values[0],
        "max": values[-1],
        "mean": mean,
        "median": median,
        "p90": p90,
        "span": values[-1] - values[0],
        "score": score,
    }


def report_lines(repository, args):
    """Format a REPORT response for an existing non-empty track."""
    require_keys(args, {"track"}, {"track"})
    name = decode_name(args["track"])
    track = repository.find(name)
    if track is None:
        from lexer import LexError
        raise LexError("NOT_FOUND")
    stats = summarize(track)
    if stats is None:
        from lexer import LexError
        raise LexError("EMPTY")
    return ["REPORT track=%s count=%d min=%d max=%d mean=%d median=%d p90=%d score=%d" %
            (name, stats["count"], stats["min"], stats["max"], stats["mean"],
             stats["median"], stats["p90"], stats["score"])]


def leaderboard_lines(repository, args):
    """Rank tracks by an aggregate metric, descending then by name."""
    require_keys(args, {"metric", "limit"}, {"metric"})
    metric = decode_enum(args["metric"], METRICS)
    limit = decode_int(args.get("limit", "3"), 1, 32)
    rows = []
    for track in repository.ordered():
        stats = summarize(track)
        if stats is None:
            value = 0
        else:
            value = stats[metric]
        rows.append((track.name, value))
    rows.sort(key=lambda row: (-row[1], row[0]))
    rows = rows[:limit]
    lines = ["LEADERBOARD metric=%s" % metric]
    for rank, (name, value) in enumerate(rows, 1):
        lines.append("RANK %d track=%s value=%d" % (rank, name, value))
    return lines
