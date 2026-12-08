"""Integer statistical rollups and canonical output formatters."""

from domain import metric_value


def mean_score(scores):
    """Return the non-negative integer floor mean of scores."""
    if not scores:
        return 0
    total = 0
    for value in scores:
        total += value
    return total // len(scores)


def median_score(scores):
    """Return the lower-middle integer median for even-sized samples."""
    if not scores:
        return 0
    ordered = sorted(scores)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def p90_score(scores):
    """Return the nearest-rank 90th percentile with zero for empty input."""
    if not scores:
        return 0
    ordered = sorted(scores)
    index = (90 * len(ordered) + 99) // 100 - 1
    if index < 0:
        index = 0
    return ordered[index]


def summarize(players):
    """Compute the summary counters shared by FILTER and LEADERBOARD."""
    count = len(players)
    goals = sum(player.goals for player in players)
    assists = sum(player.assists for player in players)
    saves = sum(player.saves for player in players)
    from domain import score_of
    scores = [score_of(player) for player in players]
    mean = mean_score(scores)
    outliers = 0
    for value in scores:
        if mean > 0 and value > mean * 2:
            outliers += 1
    return {"count": count, "goals": goals, "assists": assists,
            "saves": saves, "mean_score": mean,
            "median_score": median_score(scores),
            "p90_score": p90_score(scores), "outliers": outliers}


def format_player(player):
    """Render one canonical player row."""
    from domain import score_of
    return ("PLAYER id=%s name=%s sport=%s role=%s goals=%d assists=%d "
            "saves=%d score=%d" % (player.pid, player.name, player.sport,
            player.role, player.goals, player.assists, player.saves,
            score_of(player)))


def format_rank(index, player, metric):
    """Render one leaderboard row using the selected metric."""
    return "RANK n=%d id=%s name=%s value=%d" % (
        index, player.pid, player.name, metric_value(player, metric))


def format_summary(summary):
    """Render the stable aggregate footer once per query."""
    return ("SUMMARY count=%d goals=%d assists=%d saves=%d mean_score=%d "
            "median_score=%d p90_score=%d outliers=%d" % (
                summary["count"], summary["goals"], summary["assists"],
                summary["saves"], summary["mean_score"],
                summary["median_score"], summary["p90_score"],
                summary["outliers"]))
