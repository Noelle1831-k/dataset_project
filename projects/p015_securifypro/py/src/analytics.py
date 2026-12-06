from parser import CATEGORIES


def source_occurrences(records):
    counts = {}
    for record in records:
        source = record["source"]
        counts[source] = counts.get(source, 0) + 1
    return counts


def median_severity(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def build_stats(records, undo_depth):
    total = 0
    maximum = 0
    minimum = 0
    severities = []
    category_counts = {name: 0 for name in CATEGORIES}
    for record in records:
        severity = record["severity"]
        total += severity
        severities.append(severity)
        category_counts[record["category"]] += 1
        if len(severities) == 1 or severity > maximum:
            maximum = severity
        if len(severities) == 1 or severity < minimum:
            minimum = severity
    count = len(severities)
    mean_hundredths = 0
    if count > 0:
        mean_hundredths = total * 100 // count
    return {
        "count": count,
        "total": total,
        "mean": mean_hundredths,
        "median": median_severity(severities),
        "max": maximum,
        "min": minimum,
        "undo": undo_depth,
        "categories": category_counts,
    }


def category_report(stats):
    lines = []
    for name in CATEGORIES:
        lines.append("CAT " + name + " " + str(stats["categories"][name]))
    return lines
