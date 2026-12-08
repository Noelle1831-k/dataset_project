"""Image statistics, histograms and canonical output formatting."""

from domain import pixel_checksum


class Stats:
    """Immutable integer summary of one grayscale canvas."""

    def __init__(self, image):
        ordered = sorted(image.px)
        n = len(ordered)
        self.n = n
        self.min = ordered[0]
        self.max = ordered[-1]
        self.mean = sum(ordered) // n
        self.median = ordered[(n - 1) // 2]
        p90_index = ((90 * n + 99) // 100) - 1
        self.p90 = ordered[max(0, min(n - 1, p90_index))]
        self.checksum = pixel_checksum(image)


def histogram(image):
    """Count pixels across eight fixed 32-level tonal bins."""
    counts = [0] * 8
    for value in image.px:
        counts[min(7, value // 32)] += 1
    return counts


def metric_value(image, name):
    """Return an integer ranking metric or None for an unknown name."""
    ordered = sorted(image.px)
    if name == "min":
        return ordered[0]
    if name == "max":
        return ordered[-1]
    if name == "mean":
        return sum(ordered) // len(ordered)
    if name == "checksum":
        return pixel_checksum(image)
    return None


def format_inspect(image):
    """Render one stable key-order inspection line."""
    stats = Stats(image)
    bins = ",".join(str(count) for count in histogram(image))
    return "OK INSPECT {} {} {} {} {} {} {} {} {} {} {}".format(
        image.id, image.w, image.h, stats.n, stats.min, stats.max,
        stats.mean, stats.median, stats.p90, stats.checksum, bins)
