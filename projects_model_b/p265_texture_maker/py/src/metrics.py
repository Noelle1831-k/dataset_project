from search import histogram, leaderboard
from domain import edge_error, checksum


def statistics(texture):
    """Compute integer summary statistics for one texture."""
    ordered = sorted(texture.grid)
    count = len(ordered)
    total = sum(ordered)
    mean_bp = total * 100 // count
    median = ordered[count // 2] if count % 2 else (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    p90_index = (90 * count + 99) // 100 - 1
    p90 = ordered[max(0, min(count - 1, p90_index))]
    return {
        "count": count, "total": total, "min": ordered[0], "max": ordered[-1],
        "mean_bp": mean_bp, "median": median, "p90": p90,
        "edge": edge_error(texture), "checksum": checksum(texture),
        "bands": histogram(texture),
    }


def report_lines(texture, history_depth):
    """Render a stable key-free report block."""
    stats = statistics(texture)
    bands = " ".join(str(value) for value in stats["bands"])
    return [
        "REPORT {}".format(texture.ident),
        "SIZE {} {}".format(texture.width, texture.height),
        "MIN {}".format(stats["min"]),
        "MAX {}".format(stats["max"]),
        "MEAN_BP {}".format(stats["mean_bp"]),
        "MEDIAN {}".format(stats["median"]),
        "P90 {}".format(stats["p90"]),
        "EDGE_ERR {}".format(stats["edge"]),
        "SUM {}".format(stats["total"]),
        "CHECKSUM {}".format(stats["checksum"]),
        "BANDS {}".format(bands),
        "HISTORY {}".format(history_depth),
        "END",
    ]


def leaderboard_lines(textures, metric, limit):
    """Render ranked texture rows in a compact canonical format."""
    rows = leaderboard(textures, metric, limit)
    output = ["LEADERBOARD {} {}".format(metric, len(rows))]
    for rank, (value, ident) in enumerate(rows, 1):
        output.append("{} {} {}".format(rank, ident, value))
    output.append("END")
    return output
