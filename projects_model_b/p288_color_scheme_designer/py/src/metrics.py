"""Integer statistical rollups and stable report formatting."""
from typing import List

from domain import ROLES, Color


def integer_mean(values: List[int]) -> int:
    """Floor the arithmetic mean of a non-empty integer sequence."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_value(values: List[int]) -> int:
    """Choose the middle value, or floor the central pair average."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_90(values: List[int]) -> int:
    """Pick the nearest-rank P90 using a clamped integer index."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) * 9) // 10
    return ordered[min(index, len(ordered) - 1)]


def summarize(colors: List[Color]) -> dict:
    """Build all report aggregates from a deterministic color list."""
    count = len(colors)
    role_counts = {role: 0 for role in ROLES}
    lums: List[int] = []
    score_total = 0
    for color in colors:
        role_counts[color.role] += 1
        lums.append(color.lum)
        score_total += color.score
    return {
        "count": count,
        "roles": role_counts,
        "avg_lum": integer_mean(lums) if lums else 0,
        "median_lum": median_value(lums),
        "p90_lum": percentile_90(lums),
        "min_lum": min(lums) if lums else 0,
        "max_lum": max(lums) if lums else 0,
        "avg_score": score_total // count if count else 0,
    }


def render_report(colors: List[Color]) -> List[str]:
    """Render the canonical multi-line report consumed by every language."""
    stats = summarize(colors)
    lines = [f"COUNT {stats['count']}"]
    for role in ROLES:
        lines.append(f"ROLE {role} {stats['roles'][role]}")
    lines.extend([
        f"AVG_LUM {stats['avg_lum']}",
        f"MEDIAN_LUM {stats['median_lum']}",
        f"P90_LUM {stats['p90_lum']}",
        f"MIN_LUM {stats['min_lum']}",
        f"MAX_LUM {stats['max_lum']}",
        f"AVG_SCORE {stats['avg_score']}",
    ])
    return lines
