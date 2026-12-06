"""Vendor filtering and deterministic listing queries."""

import parser


def cmd_query(store, toks):
    if len(toks) != 3:
        return ["ERR SYNTAX"]
    category = parser.parse_category(toks[1])
    min_rating = parser.parse_int(toks[2], 0, 10000)
    if category is None or min_rating is None:
        return ["ERR ARG"]
    picked = []
    for vendor in store.vendors.values():
        if vendor.category != category:
            continue
        if vendor.rating < min_rating:
            continue
        picked.append(vendor)
    picked.sort(key=lambda v: (-v.rating, v.price, v.vid))
    lines = []
    for vendor in picked:
        lines.append("Q %d %s %d %d %d"
                     % (vendor.vid, vendor.name, vendor.price,
                        vendor.capacity, vendor.rating))
    lines.append("END %d" % len(picked))
    return lines


def count_category(store, category):
    total = 0
    for vendor in store.vendors.values():
        if vendor.category == category:
            total += 1
    return total
