"""Integer statistics: basis points, medians, percentiles and outlier counts."""

from domain import OUTLIER_DELTA
from lexer import decode_game, expect_arity


def trunc_div(value, divisor):
    """Signed integer division truncating toward zero in every language."""
    sign = -1 if value < 0 else 1
    return sign * (abs(value) // divisor)


def mean_bp(total, count):
    """Mean expressed in basis points without floating point."""
    if count <= 0:
        return 0
    return trunc_div(total * 10000, count)


def median_value(values, count):
    """Lower-middle for odd counts, truncating pair average for even counts."""
    if count % 2 == 1:
        return values[count // 2]
    left = values[count // 2 - 1]
    right = values[count // 2]
    return trunc_div(left + right, 2)


def percentile_nearest(values, count, percent):
    """Nearest-rank percentile with a ceil(percent*n/100) index."""
    rank = (count * percent + 99) // 100
    if rank < 1:
        rank = 1
    if rank > count:
        rank = count
    return values[rank - 1]


def count_outliers(values, center):
    """Rows farther than the fixed delta band from the median center."""
    total = 0
    for value in values:
        distance = value - center
        if distance < 0:
            distance = -distance
        if distance >= OUTLIER_DELTA:
            total += 1
    return total


def report(registry, tokens):
    """Render the aggregate report line for one game."""
    expect_arity(tokens, 2, 2)
    game = decode_game(tokens[1])
    rows = registry.game_players(game)
    if not rows:
        return ["OK REPORT game=%s count=0" % game]
    values = sorted([p.score for p in rows])
    count = len(values)
    total = sum(values)
    center = median_value(values, count)
    line = ("OK REPORT game=%s count=%d total=%d min=%d max=%d "
            "mean_bp=%d median_bp=%d p90=%d outliers=%d")
    return [line % (game, count, total, values[0], values[count - 1],
                    mean_bp(total, count), center * 10000,
                    percentile_nearest(values, count, 90),
                    count_outliers(values, center))]
