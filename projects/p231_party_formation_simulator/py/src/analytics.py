"""Aggregate roster statistics and formation report formatting."""
from parser import ROLES


def median_of(values):
    if not values:
        return 0
    arr = []
    for value in values:
        arr.append(value)
    arr.sort()
    n = len(arr)
    if n % 2 == 1:
        return arr[n // 2]
    return (arr[n // 2 - 1] + arr[n // 2]) // 2


def stats_lines(store):
    arr = store.sorted_heroes()
    count = len(arr)
    lines = ["STATS %d" % count]
    counts = store.role_counts()
    ridx = 0
    for role in ROLES:
        lines.append("ROLE %s %d" % (role, counts[ridx]))
        ridx += 1
    sum_a = 0
    sum_d = 0
    sum_u = 0
    vals_a = []
    vals_d = []
    vals_u = []
    best = None
    for hero in arr:
        sum_a += hero.atk
        sum_d += hero.dfn
        sum_u += hero.util
        vals_a.append(hero.atk)
        vals_d.append(hero.dfn)
        vals_u.append(hero.util)
        if best is None or hero.total() > best.total():
            best = hero
    if count > 0:
        avg_a = sum_a // count
        avg_d = sum_d // count
        avg_u = sum_u // count
    else:
        avg_a = 0
        avg_d = 0
        avg_u = 0
    lines.append("TOTAL %d %d %d" % (sum_a, sum_d, sum_u))
    lines.append("AVG %d %d %d" % (avg_a, avg_d, avg_u))
    lines.append("MEDIAN %d %d %d" % (median_of(vals_a), median_of(vals_d), median_of(vals_u)))
    if best is None:
        lines.append("BEST - 0")
    else:
        lines.append("BEST %s %d" % (best.hid, best.total()))
    return lines


def eval_lines(info):
    """Render the additive breakdown of the current formation score."""
    return [
        "EVAL %d" % info["score"],
        "STAT %d" % info["stats"],
        "COVER %d %d" % (info["cover"], info["distinct"]),
        "SYN %d" % info["synergy"],
        "PENALTY %d" % info["penalty"],
    ]
