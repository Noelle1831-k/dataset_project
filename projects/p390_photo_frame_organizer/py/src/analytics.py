"""Aggregate statistics over the frame registry."""

RATING_MAX = 10000


def counting_ratings(frames):
    """Histogram of rating buckets, sparse by exact value."""
    buckets = {}
    for frame in frames:
        value = frame.rating
        if value in buckets:
            buckets[value] += 1
        else:
            buckets[value] = 1
    return buckets


def total_of(frames):
    total = 0
    for frame in frames:
        total += frame.rating
    return total


def mean_floor(frames):
    if len(frames) == 0:
        return 0
    return total_of(frames) // len(frames)


def median_floor(frames):
    """Lower-middle median for even counts, exact middle for odd counts."""
    if len(frames) == 0:
        return 0
    values = []
    for frame in frames:
        values.append(frame.rating)
    values.sort()
    n = len(values)
    if n % 2 == 1:
        return values[n // 2]
    low = values[n // 2 - 1]
    high = values[n // 2]
    return (low + high) // 2


def outlier_count(frames, threshold):
    total = 0
    for frame in frames:
        if frame.rating >= threshold:
            total += 1
    return total


def stats(store):
    frames = store.all_frames()
    mean = mean_floor(frames)
    median = median_floor(frames)
    hot = outlier_count(frames, 8000)
    parts = [
        "STATS",
        str(len(frames)),
        str(store.cat_count()),
        str(store.tags_total),
        str(store.applied),
        str(mean),
        str(median),
    ]
    line = " ".join(parts)
    detail = "HOT " + str(hot) + " MEAN " + str(mean) + " MEDIAN " + str(median)
    return line, detail
