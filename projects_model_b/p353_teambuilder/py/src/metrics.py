"""Statistical rollups and canonical result-line formatters."""
from domain import median


def calculate_statistics(values):
    """Return integer mean, median, P90, maximum and outlier count."""
    size = len(values)
    if size == 0:
        return {"count": 0, "mean": 0, "median": 0,
                "p90": 0, "top": 0, "outliers": 0}
    mean = sum(values) // size
    ordered = sorted(values)
    rank = (size * 9 + 9) // 10
    return {"count": size, "mean": mean,
            "median": median(ordered), "p90": ordered[rank - 1],
            "top": ordered[-1],
            "outliers": sum(1 for value in values if value > mean + 15)}


def format_filter_header(stats):
    """Render the FILTER result header from one statistics rollup."""
    return ("OK FILTER count=%d mean_skill=%d median_skill=%d "
            "p90_skill=%d top_skill=%d outliers=%d"
            % (stats["count"], stats["mean"], stats["median"],
               stats["p90"], stats["top"], stats["outliers"]))


def format_athlete_row(athlete):
    """Render one filtered athlete row."""
    return ("ROW athlete=%s team=%s role=%s skill=%d stamina=%d salary=%d"
            % (athlete["id"], athlete["team"], athlete["role"],
               athlete["skill"], athlete["stamina"], athlete["salary"]))


def format_rank_header(metric, count):
    """Render the LEADERBOARD heading."""
    return "OK LEADERBOARD metric=%s count=%d" % (metric, count)


def format_rank_row(position, team_id, value):
    """Render one ordinal leaderboard row."""
    return "RANK pos=%d team=%s value=%d" % (position, team_id, value)
