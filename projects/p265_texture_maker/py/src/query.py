"""Region resolution, range scans and predicate stats over the canvas."""

import parser


def resolve_region(canvas, args):
    if canvas is None:
        return None, "ERR NO_CANVAS"
    if len(args) < 4:
        return None, "ERR ARG"
    x0 = parser.int_arg(args, 0)
    y0 = parser.int_arg(args, 1)
    x1 = parser.int_arg(args, 2)
    y1 = parser.int_arg(args, 3)
    if x0 is None or y0 is None or x1 is None or y1 is None:
        return None, "ERR ARG"
    if not parser.valid_coord(x0, canvas.width):
        return None, "ERR RANGE"
    if not parser.valid_coord(x1, canvas.width):
        return None, "ERR RANGE"
    if not parser.valid_coord(y0, canvas.height):
        return None, "ERR RANGE"
    if not parser.valid_coord(y1, canvas.height):
        return None, "ERR RANGE"
    if x0 > x1 or y0 > y1:
        return None, "ERR RANGE"
    return (x0, y0, x1, y1), None


def scan_region(canvas, region):
    x0, y0, x1, y1 = region
    values = []
    y = y0
    while y <= y1:
        x = x0
        row = y * canvas.width
        while x <= x1:
            values.append(canvas.grid[row + x])
            x += 1
        y += 1
    return values


def range_stat(canvas, region):
    values = scan_region(canvas, region)
    if len(values) == 0:
        return None
    total = sum(values)
    low = min(values)
    high = max(values)
    count = len(values)
    return {"min": low, "max": high, "sum": total, "count": count,
            "mean": total // count}


def filter_above(canvas, region, threshold):
    kept = 0
    for value in scan_region(canvas, region):
        if value > threshold:
            kept += 1
    return kept


def seam_metrics(canvas):
    if canvas is None:
        return 0, 0
    horizontal = 0
    vertical = 0
    top = 0
    bottom = (canvas.height - 1) * canvas.width
    for row_start in range(0, canvas.pixel_count(), canvas.width):
        horizontal += abs(canvas.grid[row_start] - canvas.grid[row_start + canvas.width - 1])
    for x in range(canvas.width):
        vertical += abs(canvas.grid[top + x] - canvas.grid[bottom + x])
    return horizontal, vertical
