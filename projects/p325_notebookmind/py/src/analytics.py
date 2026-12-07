"""Aggregate statistics and fixed-format reports."""

from query import ideas_on_page


def page_statistics(store, page):
    ideas = ideas_on_page(store, page)
    count = len(ideas)
    if count == 0:
        return {
            "count": 0, "sum": 0, "avg": 0, "median": 0, "min": 0, "max": 0,
            "colors": 0, "idea": 0, "map": 0, "flow": 0, "diagram": 0,
        }
    total = 0
    weights = []
    colors = set()
    kinds = {key: 0 for key in ("idea", "map", "flow", "diagram")}
    for idea in ideas:
        total += idea["weight"]
        weights.append(idea["weight"])
        colors.add(idea["color"])
        kinds[idea["kind"]] += 1
    weights.sort()
    if count % 2 == 1:
        median = weights[count // 2]
    else:
        median = weights[count // 2 - 1]
    return {
        "count": count,
        "sum": total,
        "avg": total // count,
        "median": median,
        "min": weights[0],
        "max": weights[-1],
        "colors": len(colors),
        "idea": kinds["idea"],
        "map": kinds["map"],
        "flow": kinds["flow"],
        "diagram": kinds["diagram"],
    }


def format_stats(store, page):
    stats = page_statistics(store, page)
    return (
        "STATS %d %d %d %d %d %d %d %d %d %d %d"
        % (stats["count"], stats["sum"], stats["avg"], stats["median"],
           stats["min"], stats["max"], stats["colors"], stats["idea"],
           stats["map"], stats["flow"], stats["diagram"])
    )
