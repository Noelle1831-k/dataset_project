"""Aggregate analytics with sign-safe integer floor means and medians."""


def signed_floor_mean(values):
    """Integer mean that truncates toward zero for either sign."""
    n = len(values)
    if n == 0:
        return 0
    total = 0
    for v in values:
        total += v
    if total < 0:
        return -(abs(total) // n)
    return total // n


def signed_floor_pair(a, b):
    """Floor mean of two signed integers with explicit sign handling."""
    total = a + b
    if total < 0:
        return -(abs(total) // 2)
    return total // 2


def median_of(values):
    """Median of an integer list, averaging the two middle slots when even."""
    n = len(values)
    if n == 0:
        return 0
    ordered = sorted(values)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return signed_floor_pair(ordered[mid - 1], ordered[mid])


def summarize(store):
    """Compute the full STATS row from the current store contents."""
    layers = store.sorted_all()
    n = len(layers)
    total_w = 0
    total_h = 0
    pixels = []
    brights = []
    contrasts = []
    for layer in layers:
        total_w += layer.w
        total_h += layer.h
        pixels.append(layer.pixels)
        brights.append(layer.bright)
        contrasts.append(layer.contrast)
    if n == 0:
        return [0, 0, 0, 0, 0, 0, 0, 0, 0]
    max_pixels = max(pixels)
    min_pixels = min(pixels)
    mean_pixels = signed_floor_mean(pixels)
    median_pixels = median_of(pixels)
    mean_bright = signed_floor_mean(brights)
    mean_contrast = signed_floor_mean(contrasts)
    return [n, total_w, total_h, mean_pixels, median_pixels, max_pixels,
            min_pixels, mean_bright, mean_contrast]


def stats_row(store):
    """Format the STATS header plus its integer fields."""
    values = summarize(store)
    parts = ["STATS"]
    for v in values:
        parts.append(str(v))
    return " ".join(parts)


def band_counts(store):
    """Count layers in low, mid and high exposure bands."""
    low = 0
    mid = 0
    high = 0
    for layer in store.all():
        if layer.pixels < 1000:
            low += 1
        elif layer.pixels < 100000:
            mid += 1
        else:
            high += 1
    return low, mid, high


def spread_report(store):
    """Human-readable single-line dispersion report used by diagnostics."""
    stats = summarize(store)
    if stats[0] == 0:
        return "STATS empty"
    span = stats[5] - stats[6]
    return "STATS span " + str(span) + " bands " + str(band_counts(store))
