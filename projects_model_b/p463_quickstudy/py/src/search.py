"""Predicate scans, multi-key ordering and top-K leaderboard selection."""


def matches(record, criteria):
    """Evaluate an inclusive filter predicate over one summary."""
    category = criteria.get("category")
    if category is not None and record.category != category:
        return False
    term = criteria.get("term")
    if term is not None and term not in record.title.lower():
        return False
    if criteria.get("min_rating") is not None:
        if record.rating < criteria["min_rating"]:
            return False
    if criteria.get("max_rating") is not None:
        if record.rating > criteria["max_rating"]:
            return False
    if criteria.get("min_minutes") is not None:
        if record.minutes < criteria["min_minutes"]:
            return False
    if criteria.get("max_minutes") is not None:
        if record.minutes > criteria["max_minutes"]:
            return False
    return True


def order_key(record):
    """Descending rating, then shortest read, then ascending id."""
    return (-record.rating, record.minutes, record.sid)


def filter_records(records, criteria):
    """Apply the predicate and return the canonically ordered matches."""
    kept = []
    for record in records:
        if matches(record, criteria):
            kept.append(record)
    kept.sort(key=order_key)
    return kept


def leaderboard(records, limit):
    """Return at most `limit` records under the canonical ordering."""
    ordered = sorted(records, key=order_key)
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]
