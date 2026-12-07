"""Integer statistical rollups and canonical report formatting."""

from domain import frame_text


def _mean(total, count):
    """Non-negative floor mean."""
    return total // count if count else 0


def _median(values):
    """Floor median from an ascending sorted integer list."""
    if not values:
        return 0
    middle = len(values) // 2
    if len(values) % 2:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def _p90(values):
    """Nearest-rank 90th percentile over ascending integer values."""
    if not values:
        return 0
    rank = (9 * len(values) + 9) // 10
    return values[max(0, rank - 1)]


def _outliers(values):
    """Count layers strictly above twice the floor mean area."""
    count = len(values)
    total = sum(values)
    return sum(1 for area in values if area * count > 2 * total)


def compute_metrics(template, photos):
    """Calculate all rollup fields using exact integer arithmetic."""
    areas = sorted(photo.area() for photo in photos)
    count = len(areas)
    total = sum(areas)
    canvas_area = template.canvas_w * template.canvas_h
    return {
        "count": count,
        "area": total,
        "coverage_bp": total * 10000 // canvas_area,
        "mean_area": _mean(total, count),
        "median_area": _median(areas),
        "p90_area": _p90(areas),
        "outliers": _outliers(areas),
        "border_sum": sum(photo.border for photo in photos),
    }


def render_report(template, photos):
    """Render the canonical SUMMARY line for a template."""
    metrics = compute_metrics(template, photos)
    return (f"SUMMARY template={template.id} count={metrics['count']} "
            f"area={metrics['area']} coverage_bp={metrics['coverage_bp']} "
            f"mean_area={metrics['mean_area']} "
            f"median_area={metrics['median_area']} "
            f"p90_area={metrics['p90_area']} "
            f"outliers={metrics['outliers']} "
            f"border_sum={metrics['border_sum']}")


def layer_signature(photo):
    """Compact deterministic signature used by metric fixtures."""
    return f"{photo.id}:{frame_text(photo)}:{photo.area()}"
