"""Statistical rollups and canonical output formatting."""
from domain import decode_int


def render_row(trip):
    """Format a filtered trip as one canonical ROW line."""
    return ("ROW id=%s dest=%s year=%d status=%s days=%d cost=%d rating=%d activity=%s photos=%d"
            % (trip.id, trip.dest, trip.year, trip.status(), trip.days, trip.cost,
               trip.rating, trip.activity, trip.photos))


def render_rank(rank, trip, metric):
    """Format a leaderboard entry using its selected metric."""
    return "RANK rank=%d id=%s %s=%d" % (rank, trip.id, metric, getattr(trip, metric))


def compute_report(trips, fields):
    """Compute integer rollups; empty collections use zero for every statistic."""
    if any(key != "scope" for key in fields):
        return None, "BAD_ARG"
    scope = fields.get("scope", "all")
    if scope not in ("all", "past", "future"):
        return None, "BAD_ARG"
    selected = [trip for trip in trips if scope == "all" or trip.status() == scope]
    ratings = sorted(trip.rating for trip in selected)
    count = len(selected)
    total_days = sum(trip.days for trip in selected)
    total_cost = sum(trip.cost for trip in selected)
    avg_rating = sum(ratings) // count if count else 0
    median_rating = ratings[(count - 1) // 2] if count else 0
    p90_index = (9 * count + 9) // 10 - 1 if count else 0
    p90_rating = ratings[p90_index] if count else 0
    outliers = sum(1 for value in ratings if value >= 9000)
    line = ("REPORT scope=%s count=%d total_days=%d total_cost=%d avg_rating=%d "
            "median_rating=%d p90_rating=%d outliers=%d"
            % (scope, count, total_days, total_cost, avg_rating, median_rating,
               p90_rating, outliers))
    return line, ""
