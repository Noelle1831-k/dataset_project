"""Deterministic multi-key ranking of territories by quota attainment."""

import parser


def attainment(item):
    """Attainment in basis points using integer floor division only."""
    if item.quota > 0:
        return (item.sales * 10000) // item.quota
    if item.sales > 0:
        return 10000
    return 0


def rank_key(item):
    """Sort key: attainment descending, quota bearing first, then id ascending."""
    zero_flag = 1 if item.quota == 0 else 0
    return (-attainment(item), zero_flag, item.tid)


def top_items(store_obj, limit):
    """Select the first limit territories under the deterministic rank key."""
    items = []
    for key in store_obj.terrs:
        items.append(store_obj.terrs[key])
    items.sort(key=rank_key)
    if limit < len(items):
        return items[:limit]
    return items


def cmd_rank(store_obj, rest):
    """RANK <n>"""
    tokens = parser.tokenize(rest)
    if len(tokens) != 1:
        return ["ERR ARGS"]
    limit = parser.parse_non_negative(tokens[0])
    if limit is None:
        return ["ERR ARGS"]
    if limit < 1:
        return ["ERR DOMAIN"]
    picked = top_items(store_obj, limit)
    if not picked:
        return ["OK EMPTY"]
    lines = []
    pos = 1
    for item in picked:
        bps = attainment(item)
        lines.append("RANK " + str(pos) + " " + item.tid + " " + str(bps) + " " + str(item.sales) + " " + str(item.quota))
        pos += 1
    return lines
