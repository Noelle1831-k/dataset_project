"""Aggregate geometry statistics and canonical output formatters."""
from domain import EngineError


def intersection_area(left, right):
    """Return the non-negative axis-aligned rectangle intersection area."""
    dx = min(left.x + left.w, right.x + right.w) - max(left.x, right.x)
    dy = min(left.y + left.h, right.y + right.h) - max(left.y, right.y)
    if dx <= 0 or dy <= 0:
        return 0
    return dx * dy


def overlap_area(placements):
    """Sum pairwise intersections, including repeated multi-overlap area."""
    total = 0
    ordered = [placements[key] for key in sorted(placements)]
    for i in range(len(ordered)):
        for j in range(i + 1, len(ordered)):
            total += intersection_area(ordered[i], ordered[j])
    return total


def percentile(sorted_values, percent):
    """Select a nearest-lower integer percentile without floating point."""
    if not sorted_values:
        return 0
    index = ((len(sorted_values) - 1) * percent) // 100
    return sorted_values[index]


def calculate(canvas):
    """Compute the complete deterministic REPORT aggregate."""
    ordered = sorted(canvas.placements[key].area() for key in canvas.placements)
    count = len(ordered)
    total_area = sum(ordered)
    capacity = canvas.capacity()
    overlap = overlap_area(canvas.placements)
    coverage_bp = min(10000, (total_area * 10000) // capacity)
    overlap_bp = (overlap * 10000) // capacity
    mean_area = total_area // count if count > 0 else 0
    median_area = percentile(ordered, 50) if count else 0
    p90_area = percentile(ordered, 90)
    outliers = 0
    if count >= 3:
        for area in ordered:
            if area > mean_area * 2:
                outliers += 1
    score = coverage_bp - min(coverage_bp, overlap_bp * 2)
    if score < 0:
        score = 0
    return {
        "images": count, "area": total_area, "coverage_bp": coverage_bp,
        "overlap": overlap, "mean_area": mean_area, "median_area": median_area,
        "p90_area": p90_area, "outliers": outliers, "score": score,
    }


def render_item(placement):
    """Render one canonical FILTER item line."""
    return ("ITEM " + placement.image_id + " x=" + str(placement.x) +
            " y=" + str(placement.y) + " w=" + str(placement.w) +
            " h=" + str(placement.h) + " rotation=" + str(placement.rotation) +
            " border=" + str(placement.border) + " area=" + str(placement.area()))


def render_report(canvas_id, values, background):
    """Render a REPORT line in fixed field order."""
    return ("REPORT " + canvas_id + " images=" + str(values["images"]) +
            " area=" + str(values["area"]) + " coverage_bp=" + str(values["coverage_bp"]) +
            " overlap=" + str(values["overlap"]) + " mean_area=" + str(values["mean_area"]) +
            " median_area=" + str(values["median_area"]) + " p90_area=" + str(values["p90_area"]) +
            " outliers=" + str(values["outliers"]) + " score=" + str(values["score"]) +
            " bg=" + str(background))


def render_create(canvas):
    """Render the CREATE acknowledgement."""
    return ("OK CREATE " + canvas.canvas_id + " " + str(canvas.width) + " " +
            str(canvas.height) + " " + str(canvas.background))


def render_place(canvas_id, placement):
    """Render the PLACE acknowledgement with normalized metadata."""
    return ("OK PLACE " + canvas_id + " " + placement.image_id + " x=" + str(placement.x) +
            " y=" + str(placement.y) + " w=" + str(placement.w) + " h=" + str(placement.h) +
            " rotation=0 border=0")


def render_adjust(canvas_id, image_id, field, value):
    """Render the ADJUST acknowledgement."""
    return "OK ADJUST " + canvas_id + " " + image_id + " " + field + "=" + str(value)
