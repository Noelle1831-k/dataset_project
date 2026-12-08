"""Exact area statistics and canonical output line formatters."""

from domain import coverage_bp, erased_count, state_of
from journal import geometric_count, last_kind
from lexer import color_text


def area_values(image):
    """Areas of retained rectangle mutations, in journal order."""
    return [entry.area for entry in image.journal if entry.kind in ("ERASE", "RESTORE")]


def area_stats(image):
    """Return count, total, floor mean, and integer median area."""
    values = area_values(image)
    count = len(values)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0}
    ordered = sorted(values)
    middle = count // 2
    if count % 2:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    return {
        "count": count,
        "total": sum(values),
        "mean": sum(values) // count,
        "median": median,
    }


def create_line(image):
    """Format a successful CREATE response."""
    return "OK CREATE id=%s w=%d h=%d area=%d" % (
        image.image_id, image.width, image.height, image.area
    )


def erase_line(image, added):
    """Format an ERASE response with exact coverage."""
    return "OK ERASE id=%s added=%d erased=%d coverage_bp=%d rev=%d" % (
        image.image_id, added, erased_count(image), coverage_bp(image), len(image.journal)
    )


def restore_line(image, removed):
    """Format a RESTORE response with exact coverage."""
    return "OK RESTORE id=%s removed=%d erased=%d coverage_bp=%d rev=%d" % (
        image.image_id, removed, erased_count(image), coverage_bp(image), len(image.journal)
    )


def replace_line(image):
    """Format a REPLACE response."""
    return "OK REPLACE id=%s bg=%s state=%s coverage_bp=%d rev=%d" % (
        image.image_id,
        color_text(image.bg),
        state_of(image),
        coverage_bp(image),
        len(image.journal),
    )


def rollback_line(image, steps, old_revision):
    """Format a ROLLBACK response."""
    return "OK ROLLBACK id=%s steps=%d rev=%d now=%d erased=%d coverage_bp=%d" % (
        image.image_id,
        steps,
        old_revision,
        len(image.journal),
        erased_count(image),
        coverage_bp(image),
    )


def inspect_line(image):
    """Format a detailed INSPECT response using exact journal statistics."""
    stats = area_stats(image)
    return (
        "OK INSPECT id=%s size=%dx%d bg=%s state=%s erased=%d kept=%d "
        "coverage_bp=%d rev=%d rect_ops=%d area_mean=%d area_median=%d last=%s"
    ) % (
        image.image_id,
        image.width,
        image.height,
        color_text(image.bg),
        state_of(image),
        erased_count(image),
        image.area - erased_count(image),
        coverage_bp(image),
        len(image.journal),
        geometric_count(image),
        stats["mean"],
        stats["median"],
        last_kind(image),
    )


def leaderboard_header(matched, shown):
    """Format the leaderboard summary header."""
    return "OK LEADERBOARD matched=%d shown=%d" % (matched, shown)


def leaderboard_row(rank, image):
    """Format one stable leaderboard row."""
    return "ROW rank=%d id=%s state=%s coverage_bp=%d erased=%d rev=%d" % (
        rank,
        image.image_id,
        state_of(image),
        coverage_bp(image),
        erased_count(image),
        len(image.journal),
    )
