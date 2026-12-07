"""Predicate filtering, range scans and deterministic leaderboards."""


def in_range(value, minimum, maximum):
    """Inclusive integer range predicate."""
    return minimum is None or value >= minimum


def passes(photo, filter_name, minimum, maximum):
    """Return whether a photo satisfies all requested predicates."""
    if filter_name is not None and photo.filter_name != filter_name:
        return False
    if not in_range(photo.intensity, minimum, maximum):
        return False
    if maximum is not None and photo.intensity > maximum:
        return False
    return True


def select_photos(photos, filter_name=None, minimum=None, maximum=None):
    """Apply the filter and intensity predicates without mutation."""
    chosen = []
    for photo in photos:
        if passes(photo, filter_name, minimum, maximum):
            chosen.append(photo)
    return chosen


def order_photos(photos, order):
    """Sort selected photos by a canonical ascending key."""
    if order == "id":
        return sorted(photos, key=lambda item: item.photo_id)
    if order == "score":
        return sorted(photos, key=lambda item: (item.score(), item.photo_id))
    if order == "intensity":
        return sorted(photos, key=lambda item: (item.intensity, item.photo_id))
    return sorted(photos, key=lambda item: item.photo_id)


def score_key(photo):
    """Descending score, descending revisions, ascending identifier."""
    return (-photo.score(), -photo.revisions, photo.photo_id)


def leaderboard(photos, top):
    """Return the strongest photos with stable multi-key tie-breaking."""
    ranked = sorted(photos, key=score_key)
    if top < 0:
        top = 0
    return ranked[:top]


def truncate(photos, top):
    """Limit a pre-sorted collection while treating negatives as zero."""
    if top is None or top < 0:
        return []
    return photos[:top]
