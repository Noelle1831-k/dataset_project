"""Aggregate statistics with sign-safe integer arithmetic."""

import ranking


def trunc_div(value, divisor):
    if divisor <= 0:
        return 0
    if value >= 0:
        return value // divisor
    return -((-value) // divisor)


def stats_line(store_obj):
    levels = store_obj.levels
    total = len(levels)
    solved = 0
    stars = 0
    traps = 0
    score_sum = 0
    moves_sum = 0
    for level in levels:
        if level.status == "SOLVED":
            solved += 1
        stars += level.stars
        traps += level.traps
        score_sum += level.score
        moves_sum += level.moves
    best = "-"
    if total > 0:
        best = ranking.ordered_levels(store_obj)[0].id
    return (
        "STATS levels=%d solved=%d playing=%d stars=%d traps=%d "
        "score_sum=%d moves_sum=%d avg_score=%d avg_moves=%d best=%s"
        % (
            total,
            solved,
            total - solved,
            stars,
            traps,
            score_sum,
            moves_sum,
            trunc_div(score_sum, total),
            trunc_div(moves_sum, total),
            best,
        )
    )
