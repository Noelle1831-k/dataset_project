"""Predicate filtering, multi-key sorting and bounded top-K selection."""
SORT_KEYS = ("id", "mass", "x", "v", "ke")
FILTER_LIMITS = {
    "mass": (0, 10000),
    "x": (-1000000000000, 1000000000000),
    "v": (-1000000, 1000000),
    "q": (-1000, 1000),
}


def passes(body, spec):
    """Apply every supplied inclusive range predicate."""
    for name in ("mass", "x", "v", "q"):
        value = getattr(body, name)
        low = spec.get(name + "_min")
        high = spec.get(name + "_max")
        if low is not None and value < low:
            return False
        if high is not None and value > high:
            return False
    return True


def criterion(body, key):
    """Return the primary sort value, using a non-negative energy scalar."""
    if key == "id":
        return body.ident
    if key == "ke":
        return body.energy()
    return getattr(body, key)


def select_bodies(bodies, spec, sort_key, descending, limit):
    """Filter, sort with deterministic id ties, then return matched/visible."""
    matched = [body for body in bodies if passes(body, spec)]
    ordered = sorted(matched, key=lambda body: body.ident)
    ordered.sort(key=lambda body: criterion(body, sort_key), reverse=bool(descending))
    visible = ordered[:limit]
    return len(matched), visible
