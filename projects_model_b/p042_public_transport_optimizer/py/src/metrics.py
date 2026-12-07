"""Integer statistical rollups and report formatting."""
from lexer import CliError
from domain import score_route

def _median(values):
    ordered = sorted(values)
    size = len(ordered)
    if size % 2 == 1:
        return ordered[size // 2]
    return (ordered[size // 2 - 1] + ordered[size // 2]) // 2

def _p90(values):
    ordered = sorted(values)
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[max(0, min(len(ordered) - 1, index))]

def calculate_report(registry, journal):
    """Compute deterministic aggregate statistics."""
    routes = registry.all_routes()
    if not routes:
        raise CliError("ERR_EMPTY")
    fares = [route.fare for route in routes]
    minutes = [route.minutes for route in routes]
    mean_fare = sum(fares) // len(fares)
    median_fare = _median(fares)
    p90_minutes = _p90(minutes)
    best = min(routes, key=lambda route: (-score_route(route), route.id))
    return {
        "routes": len(routes),
        "mean_fare": mean_fare,
        "median_fare": median_fare,
        "p90_minutes": p90_minutes,
        "best": best.id,
        "best_score": score_route(best),
        "ops": journal.depth,
    }

def format_report(report):
    """Render the report as one canonical protocol line."""
    return ("REPORT routes={routes} mean_fare={mean_fare} "
            "median_fare={median_fare} p90_minutes={p90_minutes} "
            "best={best} best_score={best_score} ops={ops}").format(**report)
