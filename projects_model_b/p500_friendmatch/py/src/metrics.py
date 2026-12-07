"""Aggregate statistics and canonical output formatting."""
from search import top_interest_counts


def compute_stats(registry):
    """Roll up active-profile age and interest statistics."""
    active = registry.all_active()
    ages = sorted(item.age for item in active)
    total = 0
    for age in ages:
        total += age
    mean_age = total // len(ages) if ages else 0
    median_age = ages[(len(ages) - 1) // 2] if ages else 0
    return {
        "profiles": registry.count(),
        "active": len(active),
        "mean_age": mean_age,
        "median_age": median_age,
        "cities": registry.distinct_cities(),
        "top_interests": top_interest_counts(registry, 3),
    }


def render_matches(ranked):
    """Format a MATCH response, including an empty result."""
    lines = [f"MATCH {len(ranked)}"]
    for index, row in enumerate(ranked, 1):
        lines.append(f"RANK {index} {row[2]} {row[0]} {row[1]}")
    return lines


def render_filter(selected):
    """Format a FILTER response in the documented column order."""
    lines = [f"FILTER {len(selected)}"]
    for profile in selected:
        lines.append(
            f"PROFILE {profile.pid} {profile.age} "
            f"{profile.city} {len(profile.interests)}"
        )
    return lines


def render_report(stats):
    """Format aggregate counters and the interest leaderboard."""
    if stats["top_interests"]:
        leaders = ",".join(
            f"{name}:{count}" for name, count in stats["top_interests"]
        )
    else:
        leaders = "NONE"
    return [
        f"PROFILES {stats['profiles']}",
        f"ACTIVE {stats['active']}",
        f"MEAN_AGE {stats['mean_age']}",
        f"MEDIAN_AGE {stats['median_age']}",
        f"CITIES {stats['cities']}",
        f"TOP_INTERESTS {leaders}",
    ]
