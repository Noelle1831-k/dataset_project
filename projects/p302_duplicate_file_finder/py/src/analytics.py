"""Inventory aggregates and duplicate statistics."""

from ranking import group_duplicates


def integer_median(values):
    if not values:
        return 0
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def stats_lines(store):
    items = store.all()
    total = 0
    sizes = []
    for item in items:
        total += item["size"]
        sizes.append(item["size"])
    sizes.sort()
    count = len(sizes)
    mean = total // count if count > 0 else 0
    median = integer_median(sizes)
    values = {}
    for kind in ("content", "name", "size"):
        groups = group_duplicates(items, kind)
        wasted = 0
        for group in groups:
            wasted += group["wasted"]
        values[kind] = (len(groups), wasted)
    lines = [
        "FILES %d" % count,
        "TOTAL %d" % total,
        "MEAN %d" % mean,
        "MEDIAN %d" % median,
        "GROUPS content=%d name=%d size=%d"
        % (
            values["content"][0],
            values["name"][0],
            values["size"][0],
        ),
        "WASTED content=%d name=%d size=%d"
        % (
            values["content"][1],
            values["name"][1],
            values["size"][1],
        ),
    ]
    return lines
