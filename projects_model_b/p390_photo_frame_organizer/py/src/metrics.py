"""Integer statistical rollups and canonical output formatting."""

from domain import Frame


def mean_int(values: list[int]) -> int:
    """Return non-negative integer floor mean, or zero for no values."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values: list[int]) -> int:
    """Return the lower-order median after an ascending copy sort."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile_nearest(values: list[int], percent: int) -> int:
    """Compute an exact nearest-rank percentile for 1..99."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    if rank < 1:
        rank = 1
    if rank > len(ordered):
        rank = len(ordered)
    return ordered[rank - 1]


def summarize(frames: list[Frame]) -> dict[str, int]:
    """Build all displayed integer statistics from a filtered frame set."""
    ratings = [frame.rating for frame in frames]
    areas = [frame.area for frame in frames]
    return {
        "count": len(frames),
        "mean_rating": mean_int(ratings),
        "median_rating": lower_median(ratings),
        "p90_rating": percentile_nearest(ratings, 90),
        "min_area": min(areas) if areas else 0,
        "max_area": max(areas) if areas else 0,
        "mean_area": mean_int(areas),
    }


def format_stats(frames: list[Frame]) -> str:
    """Render the fixed-order STATS line consumed by all language ports."""
    stats = summarize(frames)
    return (f"STATS count={stats['count']} mean_rating={stats['mean_rating']} "
            f"median_rating={stats['median_rating']} p90_rating={stats['p90_rating']} "
            f"min_area={stats['min_area']} max_area={stats['max_area']} "
            f"mean_area={stats['mean_area']}")
