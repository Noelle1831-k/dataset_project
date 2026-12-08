"""Predicate filtering and multi-key leaderboard ordering."""
from metrics import plan_totals

METRICS = ("VOLUME", "STRAIN", "SESSIONS")


def metric_value(plan, metric):
    """Read one integer ranking metric from a plan."""
    totals = plan_totals(plan)
    if metric == "VOLUME":
        return totals["volume"]
    if metric == "STRAIN":
        return totals["strain"]
    return totals["count"]


def rank_plans(registry, sport, metric, limit):
    """Filter by sport, then sort by metric descending and ID ascending."""
    selected = []
    for plan in registry.by_sport(sport):
        selected.append((plan, metric_value(plan, metric)))
    selected.sort(key=lambda item: (-item[1], item[0].plan_id))
    return selected[:limit]


def filter_sessions(plan, minimum_strain):
    """Return sessions meeting an inclusive strain predicate."""
    return [item for item in plan.sessions if item.strain >= minimum_strain]


def sport_summary(registry):
    """Count plans by sport for deterministic query decoration."""
    counts = {}
    for plan in registry.all_plans():
        counts[plan.sport] = counts.get(plan.sport, 0) + 1
    return counts
