"""Integer-only composition rollups and protocol formatting."""


def calculate_metrics(shapes):
    """Compute count, area totals, median, percentile and layer ceiling."""
    areas = sorted(shape.area() for shape in shapes)
    count = len(areas)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0, "min": 0,
                "max": 0, "p90": 0, "layer_max": 0}
    total = 0
    for value in areas:
        total += value
    half = count // 2
    if count % 2 == 1:
        median = areas[half]
    else:
        median = (areas[half - 1] + areas[half]) // 2
    p90 = areas[(9 * count + 9) // 10 - 1]
    layer_max = max(shape.layer for shape in shapes)
    return {"count": count, "total": total, "mean": total // count,
            "median": median, "min": areas[0], "max": areas[-1],
            "p90": p90, "layer_max": layer_max}


def render_report(shapes):
    """Render the aggregate REPORT line with stable key order."""
    stats = calculate_metrics(shapes)
    return ("OK REPORT count={count} area_total={total} area_mean={mean} "
            "area_median={median} area_min={min} area_max={max} "
            "area_p90={p90} layer_max={layer_max}").format(**stats)
