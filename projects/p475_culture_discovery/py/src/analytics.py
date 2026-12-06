"""Integer aggregate statistics for catalog subsets."""

from query import matches
from store import distinct_regions


def lower_median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def collect_subset(store, region, kind):
    chosen = []
    for entry in store["items"].values():
        if matches(entry, region, kind, 0):
            chosen.append(entry)
    return chosen


def compute_stats(store, region, kind):
    chosen = collect_subset(store, region, kind)
    count = len(chosen)
    if count == 0:
        return {
            "count": 0, "total_quality": 0, "avg_quality": 0,
            "median_quality": 0, "max_quality": 0, "total_visits": 0,
            "avg_visits": 0, "median_visits": 0, "regions": 0,
        }
    qualities = []
    total_quality = 0
    total_visits = 0
    max_quality = 0
    visits = []
    for entry in chosen:
        quality = entry["quality"]
        qualities.append(quality)
        visits.append(entry["visits"])
        total_quality += quality
        total_visits += entry["visits"]
        if quality > max_quality:
            max_quality = quality
    return {
        "count": count,
        "total_quality": total_quality,
        "avg_quality": total_quality // count,
        "median_quality": lower_median(qualities),
        "max_quality": max_quality,
        "total_visits": total_visits,
        "avg_visits": total_visits // count,
        "median_visits": lower_median(visits),
        "regions": distinct_regions(chosen),
    }


def stats_line(stats):
    return ("STATS {} {} {} {} {} {} {} {} {}").format(
        stats["count"], stats["total_quality"], stats["avg_quality"],
        stats["median_quality"], stats["max_quality"],
        stats["total_visits"], stats["avg_visits"],
        stats["median_visits"], stats["regions"]
    )
