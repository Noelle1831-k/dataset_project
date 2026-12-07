"""Statistical rollups and canonical REPORT formatting."""
from domain import CANVAS, outer_dims, visible_area
from lexer import FRAMES


def percentile90(values):
    """Nearest-rank 90th percentile over a non-empty sorted list."""
    if not values:
        return 0
    index = max(0, (90 * len(values) + 99) // 100 - 1)
    return values[index]


def median(values):
    if not values:
        return 0
    middle = len(values) // 2
    if len(values) % 2:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def build_report(registry):
    """Build aggregate lines without relying on floating point."""
    photos = registry.ordered()
    placed = [photo for photo in photos if photo.placed]
    areas = [visible_area(photo) for photo in placed]
    total_area = sum(areas)
    coverage = (total_area * 10000) // (CANVAS * CANVAS)
    scales = sorted(photo.scale_bp for photo in placed)
    mean_scale = sum(scales) // len(scales) if scales else 0
    layers = len({photo.layer for photo in placed})
    outliers = sum(1 for scale in scales if scale < 5000 or scale > 15000)
    if placed:
        top = min(placed, key=lambda p: (-visible_area(p), p.id))
        top_line = f"TOP id={top.id} area={visible_area(top)}"
    else:
        top_line = "TOP none"
    frames = " ".join(f"{frame}={sum(1 for p in photos if p.frame == frame)}" for frame in FRAMES)
    return [
        f"REPORT items={len(photos)} placed={len(placed)} layers={layers} coverage_bp={coverage} "
        f"mean_scale={mean_scale} median_scale={median(scales)} p90_scale={percentile90(scales)} "
        f"outliers={outliers}",
        top_line,
        "FRAMES " + frames,
    ]
