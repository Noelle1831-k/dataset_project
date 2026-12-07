"""Raster statistics and canonical INSPECT formatting."""

from domain import TRANSPARENT


def subject_count(photo):
    """Count pixels currently flagged as main subject."""
    total = 0
    for mask in photo.masks:
        if mask == 1:
            total += 1
    return total


def removed_count(photo):
    """Count pixels already blanked to the transparent sentinel."""
    total = 0
    for color in photo.colors:
        if color == TRANSPARENT:
            total += 1
    return total


def coverage_bp(photo):
    """Subject share in basis points using non-negative floor division."""
    pixels = photo.w * photo.h
    if pixels == 0:
        return 0
    return (subject_count(photo) * 10000) // pixels


def subject_colors(photo):
    """Sorted non-negative colors of subject pixels."""
    vals = []
    for i in range(len(photo.colors)):
        if photo.masks[i] == 1 and photo.colors[i] >= 0:
            vals.append(photo.colors[i])
    vals.sort()
    return vals


def mean_color(photo):
    """Integer floor mean of subject colors, zero when the subject is empty."""
    vals = subject_colors(photo)
    if len(vals) == 0:
        return 0
    total = 0
    for value in vals:
        total += value
    return total // len(vals)


def percentile(photo, pct):
    """Nearest-rank percentile with an index capped at the last element."""
    vals = subject_colors(photo)
    if len(vals) == 0:
        return 0
    index = (len(vals) * pct) // 100
    if index >= len(vals):
        index = len(vals) - 1
    return vals[index]


def bbox(photo):
    """Tight subject bounding box, or None when no subject pixel exists."""
    min_x = photo.w
    min_y = photo.h
    max_x = -1
    max_y = -1
    for y in range(photo.h):
        for x in range(photo.w):
            if photo.masks[y * photo.w + x] != 1:
                continue
            if x < min_x:
                min_x = x
            if y < min_y:
                min_y = y
            if x > max_x:
                max_x = x
            if y > max_y:
                max_y = y
    if max_x < 0:
        return None
    return (min_x, min_y, max_x, max_y)


def render_inspect(photo):
    """Render the one-line inspection report for a photo."""
    box = bbox(photo)
    box_text = "none" if box is None else "%d,%d,%d,%d" % box
    return ("OK INSPECT %s w=%d h=%d subject=%d coverage=%d removed=%d "
            "mean=%d p50=%d p90=%d bbox=%s"
            % (photo.pid, photo.w, photo.h, subject_count(photo),
               coverage_bp(photo), removed_count(photo), mean_color(photo),
               percentile(photo, 50), percentile(photo, 90), box_text))
