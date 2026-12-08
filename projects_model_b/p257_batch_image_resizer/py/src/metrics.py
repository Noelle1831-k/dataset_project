"""Integer statistical rollups and canonical report rendering."""


def calculate_metrics(records, resized_count):
    """Compute totals, integer mean, lower median, p90 and outlier count."""
    sizes = sorted(record.area() for record in records)
    count = len(sizes)
    if count == 0:
        return {"count": 0, "resized": resized_count, "total": 0,
                "mean": 0, "median": 0, "p90": 0, "outliers": 0}
    total = 0
    for value in sizes:
        total += value
    mean = total // count
    middle = count // 2
    if count % 2 == 1:
        median = sizes[middle]
    else:
        median = (sizes[middle - 1] + sizes[middle]) // 2
    rank = (9 * count + 9) // 10
    p90 = sizes[rank - 1]
    outliers = 0
    for value in sizes:
        if value > mean * 2:
            outliers += 1
    return {"count": count, "resized": resized_count, "total": total,
            "mean": mean, "median": median, "p90": p90, "outliers": outliers}


def render_report(records, resized_count):
    """Render the report as one stable key=value protocol line."""
    data = calculate_metrics(records, resized_count)
    return ("OK REPORT count=%d resized=%d total=%d mean=%d median=%d "
            "p90=%d outliers=%d" % (data["count"], data["resized"], data["total"],
                                    data["mean"], data["median"], data["p90"],
                                    data["outliers"]))
