"""Predicate filtering, range scans, frequency ordering and top-K."""


def frequency_rows(dataset):
    """Return (value, count) pairs sorted by count desc, then value asc."""
    counts = {}
    for value in dataset.values:
        counts[value] = counts.get(value, 0) + 1
    rows = [(value, count) for value, count in counts.items()]
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows


def leaderboard_rows(dataset, limit):
    """First `limit` rows of the frequency ordering."""
    rows = frequency_rows(dataset)
    return rows[:limit]


def range_scan(dataset, low, high):
    """Partition observations into below / inside / above buckets."""
    inside = 0
    below = 0
    above = 0
    for value in dataset.values:
        if value < low:
            below += 1
        elif value > high:
            above += 1
        else:
            inside += 1
    return {"inside": inside, "below": below, "above": above}


def extreme_values(dataset):
    """Return the (min, max) observation pair for a non-empty dataset."""
    smallest = dataset.values[0]
    largest = dataset.values[0]
    for value in dataset.values:
        if value < smallest:
            smallest = value
        if value > largest:
            largest = value
    return smallest, largest
