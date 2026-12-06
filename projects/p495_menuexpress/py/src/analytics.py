"""Aggregate statistics and the fixed-format STATS report."""

import ranking
import store


def totals(st):
    nrest = len(st["rest"])
    ndish = len(st["dish"])
    nmenu = len(st["menu"])
    nlines = 0
    items = 0
    subtotal = 0
    for menu in st["menu"]:
        nlines += len(menu["lines"])
        items += store.menu_items(menu)
        subtotal += store.menu_subtotal(st, menu)
    return nrest, ndish, nmenu, nlines, items, subtotal


def tag_stats(st):
    counts = {}
    sums = {}
    for dish in st["dish"]:
        tag = dish["tag"]
        counts[tag] = counts.get(tag, 0) + 1
        sums[tag] = sums.get(tag, 0) + dish["price"]
    best = None
    for tag in counts:
        count = counts[tag]
        if best is None:
            best = tag
        elif count > counts[best]:
            best = tag
        elif count == counts[best] and tag < best:
            best = tag
    if best is None:
        return None
    return best, counts[best], sums[best] // counts[best]


def cmd_stats(st, hist, args):
    if len(args) != 0:
        return "ERR ARGS"
    nrest, ndish, nmenu, nlines, items, subtotal = totals(st)
    out = ["STATS %d %d %d %d %d %d" % (nrest, ndish, nmenu, nlines, items, subtotal)]
    top = ranking.top_restaurant(st)
    if top is None:
        out.append("TOP - 0")
    else:
        out.append("TOP %s %d" % (top["rid"], top["n"]))
    tag = tag_stats(st)
    if tag is None:
        out.append("TAG - 0 0")
    else:
        out.append("TAG %s %d %d" % (tag[0], tag[1], tag[2]))
    return "\n".join(out)
