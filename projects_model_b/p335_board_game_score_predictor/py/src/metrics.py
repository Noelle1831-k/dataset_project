"""Integer statistical rollups and canonical output formatters."""

from domain import projection


def score_statistics(values):
    """Compute exact floor-based metrics for a non-negative score list."""
    if not values:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0,
                "min": 0, "max": 0, "outliers": 0}
    ordered = sorted(values)
    total = 0
    for score in ordered:
        total += score
    count = len(ordered)
    mean = total // count
    middle = count // 2
    if count % 2 == 1:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    index = (9 * count + 9) // 10 - 1
    p90 = ordered[index]
    outliers = 0
    for score in ordered:
        if score > mean + 250:
            outliers += 1
    return {"count": count, "mean": mean, "median": median, "p90": p90,
            "min": ordered[0], "max": ordered[-1], "outliers": outliers}


def format_stats(game_code, player_count, values):
    """Render the single-line STATS report."""
    stats = score_statistics(values)
    return ("STATS {} players={} matches={} mean={} median={} p90={} "
            "min={} max={} outliers={}").format(
        game_code, player_count, stats["count"], stats["mean"],
        stats["median"], stats["p90"], stats["min"], stats["max"],
        stats["outliers"])


def format_inspect(player):
    """Render a profile with its default four-seat projection."""
    average = player.total // player.matches if player.matches else 0
    predicted = projection(player, 4)
    return ("INSPECT {} game={} skill={} strategy={} matches={} avg={} "
            "best={} predict={}").format(
        player.player_id, player.game_code, player.skill_bp,
        player.strategy, player.matches, average, player.best, predicted)


def format_rollback(requested, remaining):
    """Render the successful rollback acknowledgement."""
    return "OK ROLLBACK {} actions={}".format(requested, remaining)
