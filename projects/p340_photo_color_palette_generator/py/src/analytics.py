"""Aggregate statistics and palette rendering."""

import query
from parser import channel, hex_text, pack_color, parse_id
from store import find_image


def complement(packed):
    red = 255 - channel(packed, 16)
    green = 255 - channel(packed, 8)
    blue = 255 - channel(packed, 0)
    return pack_color(red, green, blue)


def render_palette(verb, ident, rows, invert):
    lines = ["%s %s %d" % (verb, ident, len(rows))]
    for row in rows:
        count, key, red, green, blue = row
        packed = pack_color(red, green, blue)
        if invert:
            packed = complement(packed)
        lines.append("%s %d" % (hex_text(packed), count))
    return lines


def stats_line(image, colors):
    filled = len(colors)
    if filled == 0:
        return "STATS %s 0 0 0 0 0 -1 -1 0" % image.ident
    sums = query.channel_totals(colors)
    distinct = query.distinct_count(colors)
    low, high = query.luminance_range(colors)
    bins = query.occupied_bins(colors)
    return "STATS %s %d %d %d %d %d %d %d %d" % (
        image.ident,
        filled,
        distinct,
        sums[0] // filled,
        sums[1] // filled,
        sums[2] // filled,
        low,
        high,
        bins,
    )


def cmd_stats(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    ident = parse_id(args[0])
    if ident is None:
        return ["ERR ARG"]
    image = find_image(store, ident)
    if image is None:
        return ["ERR ID"]
    return [stats_line(image, query.iter_colors(image))]
