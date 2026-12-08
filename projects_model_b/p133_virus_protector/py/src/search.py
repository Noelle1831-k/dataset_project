"""Predicate filtering and deterministic multi-key leaderboard selection."""
from lexer import parse_int, valid_zone

ERR_ARG = "ERR ARG"


def filter_items(items, args):
    """Apply STATUS, ZONE or RISK predicates; return (matches, error)."""
    if not args:
        return None, ERR_ARG
    mode = args[0].upper()
    if mode == "STATUS":
        if len(args) != 2 or args[1].upper() not in ("ACTIVE", "QUARANTINED"):
            return None, ERR_ARG
        wanted = args[1].upper()
        return [item for item in items if item.status == wanted], None
    if mode == "ZONE":
        if len(args) != 2 or not valid_zone(args[1]):
            return None, ERR_ARG
        return [item for item in items if item.zone == args[1]], None
    if mode == "RISK":
        if len(args) != 3:
            return None, ERR_ARG
        low = parse_int(args[1], 0, 10000)
        high = parse_int(args[2], 0, 10000)
        if low is None or high is None or low > high:
            return None, ERR_ARG
        return [item for item in items if low <= item.risk <= high], None
    return None, ERR_ARG


def leaderboard_key(item):
    """Risk and threats descend while the unique id ascends."""
    return (-item.risk, -item.threats, item.id)


def top_k(items, count):
    """Select at most count leaders under a total, deterministic ordering."""
    ordered = sorted(items, key=leaderboard_key)
    return ordered[:count]
