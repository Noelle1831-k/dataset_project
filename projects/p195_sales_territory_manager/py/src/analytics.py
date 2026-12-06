"""Aggregate statistics with integer means, medians and attainment ratios."""

import parser


def median_of(values):
    """Integer median: lower of the two middle values for an even count."""
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def summarize(items):
    """Fold a territory list into a tuple of integer aggregates."""
    n = len(items)
    assigned = 0
    sales = 0
    quota = 0
    values = []
    for item in items:
        if item.rep is not None:
            assigned += 1
        sales += item.sales
        quota += item.quota
        values.append(item.sales)
    if quota > 0:
        bps = (sales * 10000) // quota
    else:
        bps = 0
    mean = sales // n if n > 0 else 0
    med = median_of(values)
    return (n, assigned, sales, quota, bps, mean, med)


def cmd_stats(store_obj, rest):
    """STATS | STATS <region>"""
    tokens = parser.tokenize(rest)
    if len(tokens) > 1:
        return ["ERR ARGS"]
    scope = "ALL"
    selected = []
    if len(tokens) == 0:
        for key in store_obj.terrs:
            selected.append(store_obj.terrs[key])
    else:
        scope = tokens[0]
        if not parser.valid_region(scope):
            return ["ERR ARGS"]
        for key in store_obj.terrs:
            item = store_obj.terrs[key]
            if item.region == scope:
                selected.append(item)
    if not selected and scope != "ALL":
        return ["ERR NOENT"]
    parts = summarize(selected)
    line = "STATS " + scope
    labels = ["TERR", "ASSIGNED", "SALES", "QUOTA", "BPS", "MEAN", "MEDIAN"]
    for idx in range(len(labels)):
        line += " " + labels[idx] + " " + str(parts[idx])
    return [line]
