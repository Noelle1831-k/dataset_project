"""Predicate filtering, multi-key ordering and top-K selection."""


def matches(entity, crit):
    """Check channel, status and inclusive score bounds."""
    if crit["channel"] is not None and entity.channel != crit["channel"]:
        return False
    if crit["status"] is not None and entity.status != crit["status"]:
        return False
    score = entity.score()
    return crit["min_score"] <= score <= crit["max_score"]


def sort_rows(rows, mode):
    """Order rows; every mode breaks ties by ascending id."""
    if mode == "id":
        return sorted(rows, key=lambda item: item.ident)
    if mode == "bytes":
        return sorted(rows, key=lambda item: (-item.nbytes, item.ident))
    return sorted(rows, key=lambda item: (-item.score(), item.ident))


def select_rows(entities, crit, mode, limit):
    """Filter, order and optionally truncate to a leaderboard."""
    picked = [entity for entity in entities if matches(entity, crit)]
    ordered = sort_rows(picked, mode)
    if limit > 0:
        return ordered[:limit]
    return ordered


def channel_scan(entities, channel):
    """Return only the rows belonging to one attack channel."""
    return [entity for entity in entities if entity.channel == channel]
