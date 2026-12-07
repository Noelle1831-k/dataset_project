"""Predicate scans and aggregate lookups over the live mosaic grid."""

def covered_cells(canvas):
    """Yield (row, col, color, owner) for every non-background cell."""
    for row in range(canvas.height):
        for col in range(canvas.width):
            owner = canvas.owners[row][col]
            if owner != 0:
                yield row, col, canvas.colors[row][col], owner


def covered_total(canvas):
    """Count cells currently occupied by any tile."""
    total = 0
    for row in canvas.owners:
        for owner in row:
            if owner != 0:
                total += 1
    return total


def color_histogram(canvas):
    """Return color frequencies over covered cells only."""
    histogram = {}
    for _, _, color, _ in covered_cells(canvas):
        histogram[color] = histogram.get(color, 0) + 1
    return histogram


def tile_areas(canvas):
    """Aggregate covered cell counts by one-based tile owner slot."""
    areas = {}
    for _, _, _, owner in covered_cells(canvas):
        areas[owner] = areas.get(owner, 0) + 1
    return areas


def used_tile_count(canvas):
    """Count distinct tiles that still own at least one visible cell."""
    return len(tile_areas(canvas))
