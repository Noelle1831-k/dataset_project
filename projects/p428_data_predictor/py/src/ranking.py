"""Deterministic nearest-neighbor selection and integer prediction."""


class Neighbor:
    """A ranked candidate with its squared feature distance."""

    __slots__ = ("id", "y", "distance")

    def __init__(self, record_id, target, distance):
        self.id = record_id
        self.y = target
        self.distance = distance


def squared_distance(row, x1, x2):
    """Exact non-negative squared Euclidean distance."""
    dx = row.x1 - x1
    dy = row.x2 - x2
    return dx * dx + dy * dy


def nearest(store, x1, x2, k):
    """Select up to k rows by distance then ascending id."""
    candidates = []
    for row in store.all_rows():
        distance = squared_distance(row, x1, x2)
        candidates.append(Neighbor(row.id, row.y, distance))
    candidates.sort(key=lambda item: (item.distance, item.id))
    limit = k if k < len(candidates) else len(candidates)
    return candidates[:limit]


def lower_median(neighbors):
    """Return the integer lower median of selected target values."""
    if not neighbors:
        return None
    targets = sorted(item.y for item in neighbors)
    return targets[(len(targets) - 1) // 2]


def prediction_reply(store, k, x1, x2):
    """Build the complete PREDICT response or an empty-data error."""
    chosen = nearest(store, x1, x2, k)
    if not chosen:
        return "ERR EMPTY"
    value = lower_median(chosen)
    ids = " ".join(str(item.id) for item in chosen)
    return "OK pred=%d n=%d ids=%s" % (value, len(chosen), ids)
