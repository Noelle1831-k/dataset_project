"""Integer-only aggregate statistics and pairwise overlap analysis."""

from store import effective_size, footprint, tile_area


def intersection_area(first, second):
    left_a, top_a, right_a, bottom_a = footprint(first)
    left_b, top_b, right_b, bottom_b = footprint(second)
    left = max(left_a, left_b)
    right = min(right_a, right_b)
    top = max(top_a, top_b)
    bottom = min(bottom_a, bottom_b)
    if right <= left or bottom <= top:
        return 0
    return (right - left) * (bottom - top)


def overlap_total(tiles):
    total = 0
    index = 0
    while index < len(tiles):
        cursor = index + 1
        while cursor < len(tiles):
            total += intersection_area(tiles[index], tiles[cursor])
            cursor += 1
        index += 1
    return total


def bounding_box(tiles):
    if not tiles:
        return 0, 0, 0, 0
    lefts = []
    tops = []
    rights = []
    bottoms = []
    for tile in tiles:
        left, top, right, bottom = footprint(tile)
        lefts.append(left)
        tops.append(top)
        rights.append(right)
        bottoms.append(bottom)
    return min(lefts), min(tops), max(rights), max(bottoms)


def median_area(areas):
    if not areas:
        return 0
    ordered = sorted(areas)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def stats(store):
    tiles = store.all_tiles()
    areas = [tile_area(tile) for tile in tiles]
    count = len(tiles)
    total = sum(areas)
    canvas_area = store.width * store.height
    coverage = 0
    if canvas_area > 0:
        coverage = total * 10000 // canvas_area
    overlap = overlap_total(tiles)
    min_x, min_y, max_x, max_y = bounding_box(tiles)
    mean = total // count if count > 0 else 0
    median = median_area(areas)
    fields = [
        count, total, canvas_area, coverage, overlap,
        min_x, min_y, max_x, max_y, mean, median,
    ]
    return "STATS {}".format(" ".join(str(value) for value in fields))


def area_rank(store):
    rows = []
    for tile in store.all_tiles():
        outer_w, outer_h = effective_size(tile)
        rows.append((outer_w * outer_h, tile["id"]))
    rows.sort(key=lambda pair: (-pair[0], pair[1]))
    return rows
