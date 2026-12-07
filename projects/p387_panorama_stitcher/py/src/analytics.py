"""Aggregate statistics and deterministic report formatting."""

MODULUS = 1000003


def checksum_of(store):
    total = 0
    for frame in store.frames:
        total += frame.x * 3 + frame.y * 5 + frame.w * 7 + frame.h * 11
        total += frame.lum * 13
    remainder = total % MODULUS
    if remainder < 0:
        remainder += MODULUS
    return remainder


def compute_stats(store):
    count = store.count()
    if count == 0:
        return (0, 0, 0, 0, 0, 0, 0, 0)
    total_area = 0
    total_lum = 0
    lums = []
    for frame in store.frames:
        total_area += frame.w * frame.h
        total_lum += frame.lum
        lums.append(frame.lum)
    lums.sort()
    mean = total_lum // count
    if count % 2 == 1:
        median = lums[count // 2]
    else:
        median = (lums[count // 2 - 1] + lums[count // 2]) // 2
    span = store.span_width()
    return (count, total_area, mean, median, lums[0], lums[-1], span,
            checksum_of(store))


def ids_line(prefix, ids):
    if not ids:
        return prefix + " 0"
    return prefix + " " + str(len(ids)) + " " + " ".join(ids)


def stats_line(stats):
    parts = ["OK STATS"]
    for value in stats:
        parts.append(str(value))
    return " ".join(parts)
