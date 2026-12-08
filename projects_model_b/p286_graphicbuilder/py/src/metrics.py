"""Exact-integer statistical rollups and report formatting."""
import domain
import registry


def calculate(repo):
    """Compute count and integer-only area/fill statistics."""
    shapes = repo.all_shapes()
    count = len(shapes)
    if count == 0:
        return {"count": 0, "total_area": 0, "mean_area": 0, "median_area": 0,
                "max_area": 0, "min_area": 0, "total_fill": 0}
    areas = sorted(shape.area for shape in shapes)
    total_area = sum(areas)
    total_fill = sum(shape.fill for shape in shapes)
    mean_area = total_area // count
    median_area = areas[(count - 1) // 2]
    return {"count": count, "total_area": total_area, "mean_area": mean_area,
            "median_area": median_area, "max_area": areas[-1],
            "min_area": areas[0], "total_fill": total_fill}


def report_line(repo):
    """Render a single canonical aggregate report line."""
    stats = calculate(repo)
    return ("REPORT count=%d total_area=%d mean_area=%d median_area=%d "
            "max_area=%d min_area=%d total_fill=%d" %
            (stats["count"], stats["total_area"], stats["mean_area"],
             stats["median_area"], stats["max_area"], stats["min_area"],
             stats["total_fill"]))
