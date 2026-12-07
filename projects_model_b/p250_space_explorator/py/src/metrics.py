"""Statistical rollups and fixed-format output rendering for the catalogue."""

from domain import KINDS

GRADE_EXEMPLARY = 9000
GRADE_PROFICIENT = 7000
GRADE_PASS = 5000


def grade_for(bp):
    """Map a basis-point score to its grade band label."""
    if bp >= GRADE_EXEMPLARY:
        return "EXEMPLARY"
    if bp >= GRADE_PROFICIENT:
        return "PROFICIENT"
    if bp >= GRADE_PASS:
        return "PASS"
    return "REMEDIAL"


def compute_stats(bodies):
    """Compute count, mean hazard, median orbit and p90 hazard."""
    count = len(bodies)
    stats = {
        "count": count,
        "avg_hazard": 0,
        "median_orbit": 0,
        "p90_hazard": 0,
    }
    if count == 0:
        return stats
    total = 0
    for body in bodies:
        total += body.hazard
    stats["avg_hazard"] = total // count
    orbits = sorted(body.orbit for body in bodies)
    mid = count // 2
    if count % 2 == 1:
        stats["median_orbit"] = orbits[mid]
    else:
        stats["median_orbit"] = (orbits[mid - 1] + orbits[mid]) // 2
    hazards = sorted(body.hazard for body in bodies)
    rank = (9 * count + 9) // 10
    stats["p90_hazard"] = hazards[rank - 1]
    return stats


def render_report(registry):
    """Render the single-line REPORT aggregate for the whole registry."""
    bodies = registry.values()
    stats = compute_stats(bodies)
    counts = registry.all_kind_counts()
    parts = ["REPORT", str(stats["count"])]
    for kind in KINDS:
        found = 0
        for name, value in counts:
            if name == kind:
                found = value
        parts.append(str(found))
    parts.append(str(stats["avg_hazard"]))
    parts.append(str(stats["median_orbit"]))
    parts.append(str(stats["p90_hazard"]))
    return " ".join(parts)
