"""Predicate filters, comparators and deterministic id ordering."""

from metrics import coverage_bp, removed_count, subject_count

SELECTORS = {
    "coverage": coverage_bp,
    "subject": subject_count,
    "removed": removed_count,
    "w": lambda photo: photo.w,
    "h": lambda photo: photo.h,
}

COMPARATORS = {
    "<": lambda left, right: left < right,
    "<=": lambda left, right: left <= right,
    ">": lambda left, right: left > right,
    ">=": lambda left, right: left >= right,
    "==": lambda left, right: left == right,
}


def resolve_key(text):
    """Return the canonical filter key or None when unsupported."""
    if text is None:
        return None
    key = text.lower()
    if key in SELECTORS:
        return key
    return None


def resolve_op(text):
    """Return the comparator token or None when unsupported."""
    if text is None:
        return None
    if text in COMPARATORS:
        return text
    return None


def matches(photo, key, op, value):
    """Evaluate one predicate against one photo."""
    selector = SELECTORS[key]
    compare = COMPARATORS[op]
    return compare(selector(photo), value)


def filter_photos(photos, key, op, value):
    """Collect matching identifiers, sorted ascending for stable output."""
    hits = []
    for photo in photos:
        if matches(photo, key, op, value):
            hits.append(photo.pid)
    hits.sort()
    return hits
