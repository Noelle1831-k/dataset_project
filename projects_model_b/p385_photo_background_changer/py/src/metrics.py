"""Aggregate statistics, report formatting, and exact integer medians."""
from domain import bounded, coverage_bp


def median_score(scores):
    """Return the floor median, averaging two middle values for even counts."""
    ordered = sorted(scores)
    size = len(ordered)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def mean_score(scores):
    return sum(scores) // len(scores) if scores else 0


def summary_line(photos):
    """Render registry-wide score and replacement-style statistics."""
    scores = [photo.score for photo in photos]
    styles = {"color": 0, "blur": 0, "gradient": 0}
    for photo in photos:
        styles[photo.bg_style] += 1
    return (f"OK SUMMARY count={len(photos)} mean_score={mean_score(scores)} "
            f"median_score={median_score(scores)} "
            f"min_score={min(scores) if scores else 0} "
            f"max_score={max(scores) if scores else 0} "
            f"color={styles['color']} blur={styles['blur']} "
            f"gradient={styles['gradient']}")


def report_line(photo):
    """Render one photo's complete symbolic editing state."""
    total = photo.total_px()
    return (f"OK REPORT id={photo.photo_id} width={photo.width} "
            f"height={photo.height} subject_px={photo.subject_px} "
            f"mask_px={photo.mask_px} score={photo.score} "
            f"coverage_bp={coverage_bp(photo.mask_px, total)} "
            f"bg_style={photo.bg_style} radius={photo.radius} "
            f"tolerance={photo.tolerance} state={photo.state} "
            f"versions={photo.version}")


def clamp_score(value):
    """Expose the domain's score clamp for reporting callers."""
    return bounded(value, 0, 10000)
