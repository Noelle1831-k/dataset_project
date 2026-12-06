"""Aggregate phrasebook statistics with integer-only averages and medians."""

from parser import CATEGORIES

MASTERED_AT = 80


def lower_median(values, total):
    if total == 0:
        return 0
    values.sort()
    mid = total // 2
    if total % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def do_stats(store, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    ids = store.ids_sorted()
    total = len(ids)
    masteries = []
    mastery_sum = 0
    mastered = 0
    cat_count = [0] * len(CATEGORIES)
    cat_sum = [0] * len(CATEGORIES)
    for pid in ids:
        rec = store.get(pid)
        masteries.append(rec.mastery)
        mastery_sum += rec.mastery
        if rec.mastery >= MASTERED_AT:
            mastered += 1
        slot = CATEGORIES.index(rec.cat)
        cat_count[slot] += 1
        cat_sum[slot] += rec.mastery
    avg = 0 if total == 0 else mastery_sum // total
    median = lower_median(masteries, total)
    out = [
        "TOTAL %d" % total,
        "MASTERED %d" % mastered,
        "AVG %d" % avg,
        "MEDIAN %d" % median,
    ]
    slot = 0
    while slot < len(CATEGORIES):
        cat_avg = 0 if cat_count[slot] == 0 else cat_sum[slot] // cat_count[slot]
        out.append("CAT %s %d %d" % (CATEGORIES[slot], cat_count[slot], cat_avg))
        slot += 1
    return out


def progress_band(mastery):
    if mastery >= MASTERED_AT:
        return "mastered"
    if mastery >= 40:
        return "familiar"
    if mastery > 0:
        return "learning"
    return "new"
