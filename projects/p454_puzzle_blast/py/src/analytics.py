"""Color aggregation and integer-only statistics reporting."""


def color_counts(game):
    """Return one exact count per palette color in ascending color order."""
    counts = [0] * game["colors"]
    for row in game["board"]:
        for value in row:
            if 0 <= value < game["colors"]:
                counts[value] += 1
    return counts


def mean_color(game, counts, total):
    """Floor of the weighted color sum; no floating point is involved."""
    if total == 0:
        return 0
    weighted = 0
    for color in range(game["colors"]):
        weighted += color * counts[color]
    return weighted // total


def report_stats(game):
    """Build the complete deterministic STATS response."""
    counts = color_counts(game)
    total = game["n"] * game["n"]
    mean = mean_color(game, counts, total)
    lines = [
        "STATS score={} cleared={} moves_used={} total={} mean={}".format(
            game["score"], game["cleared"], game["moves_used"], total, mean
        )
    ]
    for color in range(game["colors"]):
        lines.append("C {} {}".format(color, counts[color]))
    return lines
