"""Integer-only catalog statistics."""


def median_size(sizes):
    if not sizes:
        return 0
    ordered = sorted(sizes)
    return ordered[(len(ordered) - 1) // 2]


def catalog_stats(store):
    items = store.all()
    count = len(items)
    sum_size = 0
    sum_uses = 0
    sizes = []
    for item in items:
        sum_size += item.size
        sum_uses += item.uses
        sizes.append(item.size)
    avg = sum_size // count if count else 0
    med = median_size(sizes)
    return (count, sum_size, avg, med, sum_uses,
            store.unique_languages(), store.unique_tags())


def format_stats(values):
    return "STAT {} {} {} {} {} {} {}".format(*values)


def histogram(sizes, bucket):
    if bucket <= 0:
        return []
    counts = {}
    for value in sizes:
        key = value // bucket
        counts[key] = counts.get(key, 0) + 1
    rows = []
    for key in sorted(counts):
        rows.append((key * bucket, counts[key]))
    return rows
