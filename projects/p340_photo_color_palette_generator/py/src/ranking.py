"""Deterministic multi-key ranking of 4-bit colour bins."""

import analytics
import query
from parser import parse_id, parse_scalar
from store import find_image


def build_bins(colors):
    buckets = {}
    for value in colors:
        key = query.bin_id(value)
        bucket = buckets.get(key)
        if bucket is None:
            buckets[key] = [1, query.red(value), query.green(value), query.blue(value)]
        else:
            bucket[0] += 1
            bucket[1] += query.red(value)
            bucket[2] += query.green(value)
            bucket[3] += query.blue(value)
    return buckets


def rank_rows(colors, limit):
    buckets = build_bins(colors)
    rows = []
    for key in buckets:
        bucket = buckets[key]
        count = bucket[0]
        rows.append((count, key, bucket[1] // count, bucket[2] // count, bucket[3] // count))
    rows.sort(key=lambda row: (-row[0], row[1]))
    if len(rows) > limit:
        rows = rows[:limit]
    return rows


def cmd_palette(store, args, invert):
    verb = "COMP" if invert else "PALETTE"
    if len(args) != 2:
        return ["ERR SYNTAX"]
    ident = parse_id(args[0])
    if ident is None:
        return ["ERR ARG"]
    image = find_image(store, ident)
    if image is None:
        return ["ERR ID"]
    limit = parse_scalar(args[1], 1, 32)
    if limit is None:
        return ["ERR ARG"]
    colors = query.iter_colors(image)
    rows = rank_rows(colors, limit)
    return analytics.render_palette(verb, ident, rows, invert)
