"""Integer statistical rollups and canonical REPORT rendering."""


def nearest_rank(values, numerator, denominator):
    """Return the nearest-rank percentile value for a non-empty sample."""
    if not values:
        return 0
    rank = (len(values) * numerator + denominator - 1) // denominator
    if rank < 1:
        rank = 1
    if rank > len(values):
        rank = len(values)
    return values[rank - 1]


def calculate(teams, history):
    """Compute a pure integer summary over all registered teams."""
    if not teams:
        return {
            "teams": 0, "updates": 0, "score_sum": 0, "score_mean": 0,
            "score_median": 0, "score_p90": 0, "outliers": 0,
            "ticks_sum": 0, "ticks_mean": 0, "spread": 0, "history": history,
        }
    scores = sorted(team.score for team in teams)
    total_score = sum(scores)
    total_ticks = sum(team.ticks for team in teams)
    total_updates = sum(team.updates for team in teams)
    mean_score = total_score // len(teams)
    median_score = scores[(len(scores) - 1) // 2]
    p90_score = nearest_rank(scores, 90, 100)
    outliers = 0
    for score in scores:
        if score > p90_score:
            outliers += 1
    return {
        "teams": len(teams),
        "updates": total_updates,
        "score_sum": total_score,
        "score_mean": mean_score,
        "score_median": median_score,
        "score_p90": p90_score,
        "outliers": outliers,
        "ticks_sum": total_ticks,
        "ticks_mean": total_ticks // len(teams),
        "spread": scores[-1] - scores[0],
        "history": history,
    }


def render_report(stats):
    """Render one canonical key=value REPORT line."""
    order = ("teams", "updates", "score_sum", "score_mean", "score_median",
             "score_p90", "outliers", "ticks_sum", "ticks_mean", "spread",
             "history")
    fields = ["REPORT"]
    for key in order:
        fields.append(key + "=" + str(stats[key]))
    return [" ".join(fields)]
