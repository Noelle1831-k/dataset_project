"""Filtering, geometry scans and rectangle union computations."""


def elems_for_layer(app, lid):
    """Select every element whose owner layer id matches."""
    picked = []
    for elem in app.elems:
        if elem.layer == lid:
            picked.append(elem)
    return picked


def fits_canvas(app, x, y, w, h):
    """A rectangle must be non degenerate and fully inside the canvas."""
    if x < 0 or y < 0 or w < 1 or h < 1:
        return False
    return x + w <= app.w and y + h <= app.h


def max_elem_width(app):
    """Widest element width, zero when the canvas has no elements."""
    best = 0
    for elem in app.elems:
        if elem.w > best:
            best = elem.w
    return best


def style_count(app):
    """Count distinct motif styles currently used by layers."""
    seen = set()
    for layer in app.layers:
        seen.add(layer.style)
    return len(seen)


def pattern_axis(extent, size, gap):
    """Clipped coverage of one axis: period = size + gap."""
    period = size + gap
    full = extent // period
    rem = extent % period
    covered = full * size
    if rem < size:
        covered += rem
    else:
        covered += size
    return covered


def pattern_area(layer, width, height):
    """Axis separable tiling area for a layer motif."""
    if width <= 0 or height <= 0:
        return 0
    return pattern_axis(width, layer.size, layer.repeat) * pattern_axis(height, layer.size, layer.repeat)


def union_area(rects):
    """Sweep over x edges and merge y intervals for exact union area."""
    if not rects:
        return 0
    xs = []
    for rect in rects:
        xs.append(rect.x)
        xs.append(rect.x + rect.w)
    xs.sort()
    total_area = 0
    for i in range(len(xs) - 1):
        x0 = xs[i]
        x1 = xs[i + 1]
        if x1 <= x0:
            continue
        spans = []
        for rect in rects:
            if rect.x <= x0 and rect.x + rect.w >= x1:
                spans.append((rect.y, rect.y + rect.h))
        if not spans:
            continue
        spans.sort()
        merged = 0
        cur0 = spans[0][0]
        cur1 = spans[0][1]
        for j in range(1, len(spans)):
            lo = spans[j][0]
            hi = spans[j][1]
            if lo > cur1:
                merged += cur1 - cur0
                cur0 = lo
                cur1 = hi
            elif hi > cur1:
                cur1 = hi
        merged += cur1 - cur0
        total_area += (x1 - x0) * merged
    return total_area
