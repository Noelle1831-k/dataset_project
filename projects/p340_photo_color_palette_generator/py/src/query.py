"""Predicate scans, colour sets and integer luminance aggregation."""

from parser import channel
from store import UNSET, in_bounds, cell_index


def red(packed):
    return channel(packed, 16)


def green(packed):
    return channel(packed, 8)


def blue(packed):
    return channel(packed, 0)


def bin_id(packed):
    return (red(packed) >> 4) * 256 + (green(packed) >> 4) * 16 + (blue(packed) >> 4)


def occupied_bins(colors):
    seen = {}
    total = 0
    for value in colors:
        key = bin_id(value)
        if key not in seen:
            seen[key] = 1
            total += 1
    return total


def luminance(packed):
    red = channel(packed, 16)
    green = channel(packed, 8)
    blue = channel(packed, 0)
    return (299 * red + 587 * green + 114 * blue) // 1000


def iter_colors(image):
    colors = []
    for value in image.cells:
        if value != UNSET:
            colors.append(value)
    return colors


def distinct_count(colors):
    seen = {}
    total = 0
    for value in colors:
        if value not in seen:
            seen[value] = 1
            total += 1
    return total


def channel_totals(colors):
    sums = [0, 0, 0]
    for value in colors:
        sums[0] += channel(value, 16)
        sums[1] += channel(value, 8)
        sums[2] += channel(value, 0)
    return sums


def luminance_range(colors):
    if not colors:
        return (-1, -1)
    low = luminance(colors[0])
    high = low
    for value in colors:
        level = luminance(value)
        if level < low:
            low = level
        if level > high:
            high = level
    return (low, high)


def rect_scan(image, x0, y0, x1, y1):
    """Collect packed colours inside the inclusive rectangle that are set."""
    found = []
    y = y0
    while y <= y1:
        x = x0
        while x <= x1:
            if in_bounds(image, x, y):
                value = image.cells[cell_index(image, x, y)]
                if value != UNSET:
                    found.append(value)
            x += 1
        y += 1
    return found


def color_in_range(packed, bounds):
    red = channel(packed, 16)
    green = channel(packed, 8)
    blue = channel(packed, 0)
    if red < bounds[0] or red > bounds[1]:
        return False
    if green < bounds[2] or green > bounds[3]:
        return False
    if blue < bounds[4] or blue > bounds[5]:
        return False
    return True
