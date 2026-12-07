"""Integer-only roster statistics and canonical report rendering."""


def summarize(players):
    """Compute count, salary, sessions, floor mean, median, and maximum."""
    count = len(players)
    if count == 0:
        return {
            "count": 0,
            "salary": 0,
            "sessions": 0,
            "avg": 0,
            "median": 0,
            "max": 0,
        }
    ratings = sorted(player.rating for player in players)
    salary = sum(player.salary for player in players)
    sessions = sum(player.sessions for player in players)
    total = sum(ratings)
    middle = count // 2
    if count % 2 == 1:
        median = ratings[middle]
    else:
        median = (ratings[middle - 1] + ratings[middle]) // 2
    return {
        "count": count,
        "salary": salary,
        "sessions": sessions,
        "avg": total // count,
        "median": median,
        "max": ratings[-1],
    }


def render_report(players, ranked, budget, scope):
    """Emit one compact key=value line with aggregate and top-K fields."""
    values = summarize(players)
    top = ",".join(ranked) if ranked else "-"
    return (
        "REPORT scope={} count={} salary={} sessions={} avg={} median={} "
        "max={} budget={} top={}"
    ).format(
        scope,
        values["count"],
        values["salary"],
        values["sessions"],
        values["avg"],
        values["median"],
        values["max"],
        budget,
        top,
    )
