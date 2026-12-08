"""Predicate filtering, multi-key ordering and top-K selection."""

from metrics import metric_value

METRICS = ("mean", "min", "max", "checksum")
ORDERS = ("asc", "desc")


def in_width_range(image, min_width, max_width):
    """Inclusive width predicate used by ranked filtering."""
    return image.w >= min_width and image.w <= max_width


def filter_images(images, min_width, max_width):
    """Keep images whose width falls inside the requested range."""
    return [image for image in images if in_width_range(image, min_width, max_width)]


def rank_images(images, metric, order, top, min_width, max_width):
    """Sort by metric then id, with a stable tie-break for every order."""
    candidates = filter_images(images, min_width, max_width)
    if order == "desc":
        candidates.sort(key=lambda image: (-metric_value(image, metric), image.id))
    else:
        candidates.sort(key=lambda image: (metric_value(image, metric), image.id))
    return candidates[:top]


def format_rows(images, metric):
    """Yield leaderboard row lines for the selected candidates."""
    for index, image in enumerate(images, start=1):
        yield "ROW {} {} {}".format(index, image.id, metric_value(image, metric))
