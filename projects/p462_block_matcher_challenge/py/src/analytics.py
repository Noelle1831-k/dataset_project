"""Aggregate counters and integer statistics."""


def average_score(game):
    if game.valid_swaps == 0:
        return 0
    return game.score // game.valid_swaps


def color_summary(game):
    pieces = []
    for color in range(len(game.color_counts)):
        pieces.append("{}:{}".format(color, game.color_counts[color]))
    return ",".join(pieces)


def stats_text(game):
    total = game.valid_swaps + game.invalid_swaps
    average = average_score(game)
    colors = color_summary(game)
    return (
        "STATS swaps={} valid={} invalid={} cleared={} maxcombo={} "
        "avg={} colors={}"
    ).format(
        total,
        game.valid_swaps,
        game.invalid_swaps,
        game.total_cleared,
        game.max_combo,
        average,
        colors,
    )
