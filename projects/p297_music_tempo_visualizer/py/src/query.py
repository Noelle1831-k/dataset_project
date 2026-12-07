"""Inclusive range scans and range report formatting."""


def scan(track, low, high):
    samples = track.samples
    pos = 0
    while pos < len(samples) and samples[pos][0] < low:
        pos += 1
    found = []
    while pos < len(samples) and samples[pos][0] <= high:
        found.append(samples[pos])
        pos += 1
    return found


def summarize(pairs):
    count = len(pairs)
    if count == 0:
        return (0, 0, 0, 0, -1, -1)
    values = [pair[1] for pair in pairs]
    total = 0
    low = values[0]
    high = values[0]
    for value in values:
        total += value
        if value < low:
            low = value
        if value > high:
            high = value
    ordered = sorted(values)
    median = ordered[count // 2]
    avg = total // count
    return (count, avg, low, high, median, pairs[0][0])


def format_range(tid, pairs):
    count, avg, low, high, median, first = summarize(pairs)
    if count == 0:
        return "RANGE %s 0 0 0 0 0 -1 -1" % tid
    last = pairs[-1][0]
    return "RANGE %s %d %d %d %d %d %d %d" % (tid, count, avg, low, high, median, first, last)


def total_span(pairs):
    if not pairs:
        return 0
    return pairs[-1][0] - pairs[0][0]


def count_above(pairs, threshold):
    hits = 0
    for pair in pairs:
        if pair[1] > threshold:
            hits += 1
    return hits
