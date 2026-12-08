"""Integer statistics, outlier detection, and canonical report rendering."""
from domain import score_of, status_of


def mean_int(values):
    """Return a non-negative integer floor mean."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_int(values):
    """Return a lower-middle-biased median using integer floor arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_nearest_rank(values, percent):
    """Return a nearest-rank percentile with a bounded ceiling index."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    index = min(max(rank - 1, 0), len(ordered) - 1)
    return ordered[index]


def score_outlier(registry):
    """Select the largest absolute score deviation, id ascending on ties."""
    planets = registry.sorted_planets()
    if not planets:
        return None, 0
    mean_score = mean_int([score_of(planet) for planet in planets])
    choice = min(planets, key=lambda planet: (
        -abs(score_of(planet) - mean_score), planet.pid))
    return choice.pid, abs(score_of(choice) - mean_score)


def report_lines(registry):
    """Render the three deterministic REPORT output lines."""
    planets = registry.sorted_planets()
    resources = [planet.resource for planet in planets]
    scores = [score_of(planet) for planet in planets]
    hazard = sum(1 for planet in planets if status_of(planet) == "HAZARD")
    first = ("REPORT planets=%d resource_mean=%d resource_median=%d "
             "score_p90=%d score_min=%d score_max=%d hazard=%d") % (
                 len(planets), mean_int(resources), median_int(resources),
                 percentile_nearest_rank(scores, 90),
                 min(scores) if scores else 0, max(scores) if scores else 0,
                 hazard)
    counts = registry.status_counts()
    second = "STATUS thriving=%d stable=%d fragile=%d hazard=%d" % (
        counts["THRIVING"], counts["STABLE"], counts["FRAGILE"],
        counts["HAZARD"])
    outlier_id, deviation = score_outlier(registry)
    third = "OUTLIER id=%s deviation=%d" % (
        outlier_id if outlier_id is not None else "none", deviation)
    return [first, second, third]
