"""Deterministic multi-key ranking of quantized color buckets."""

from parser import trunc_div

BUCKET_SHIFT = 5
BUCKET_SPAN = 8


def bucket_key(color):
    r = color[0] >> BUCKET_SHIFT
    g = color[1] >> BUCKET_SHIFT
    b = color[2] >> BUCKET_SHIFT
    if r > 7:
        r = 7
    if g > 7:
        g = 7
    if b > 7:
        b = 7
    return r * BUCKET_SPAN * BUCKET_SPAN + g * BUCKET_SPAN + b


def accumulate(colors):
    buckets = {}
    for color in colors:
        key = bucket_key(color)
        cell = buckets.get(key)
        if cell is None:
            cell = [0, 0, 0, 0]
            buckets[key] = cell
        cell[0] += 1
        cell[1] += color[0]
        cell[2] += color[1]
        cell[3] += color[2]
    return buckets


def merge_key(item):
    """Sort by population descending, then packed bucket index ascending."""
    return (-item[0], item[1])


def rank_buckets(buckets, limit):
    merged = []
    for key, cell in buckets.items():
        count = cell[0]
        if count <= 0:
            continue
        mean_r = trunc_div(cell[1], count)
        mean_g = trunc_div(cell[2], count)
        mean_b = trunc_div(cell[3], count)
        merged.append((count, key, mean_r, mean_g, mean_b))
    merged.sort(key=merge_key)
    ranked = []
    for index in range(len(merged)):
        if index >= limit:
            break
        row = merged[index]
        ranked.append((row[2], row[3], row[4], row[0]))
    return ranked


def build_palette(colors, limit):
    if limit <= 0:
        return []
    buckets = accumulate(colors)
    return rank_buckets(buckets, limit)
