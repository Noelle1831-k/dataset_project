"""Predicate filtering, multi-key ordering, and ranked leaderboard selection."""

from domain import DomainError, HP_MAX, ROLES, STATUS_DOWN, STATUS_UP, WEAPONS
from domain import read_int

SORT_FIELDS = ("id", "name", "hp", "bounty", "score")
METRIC_FIELDS = ("hp", "bounty", "accuracy", "kills", "score")


def sort_value(entity, field):
    """Map a public sort name to an integer or string key."""
    if field == "name":
        return entity.name
    if field == "hp":
        return entity.hp
    if field == "bounty":
        return entity.bounty
    if field == "score":
        return entity.score()
    return entity.ident


def metric_value(entity, metric):
    """Map a leaderboard metric to its exact integer value."""
    if metric == "accuracy":
        return entity.acc
    if metric == "hp":
        return entity.hp
    if metric == "bounty":
        return entity.bounty
    if metric == "kills":
        return entity.kills
    return entity.score()


def filter_entries(entities, args):
    """Apply inclusive predicates, deterministic sort, and a result limit."""
    role = args.get("role", "").lower()
    weapon = args.get("weapon", "").lower()
    status = args.get("status", "").lower()
    if role and role not in ROLES:
        raise DomainError("ROLE")
    if weapon and weapon not in WEAPONS:
        raise DomainError("WEAPON")
    if status and status not in (STATUS_UP, STATUS_DOWN):
        raise DomainError("ARG")
    low = read_int(args, "min_hp", 0, HP_MAX, 0)
    high = read_int(args, "max_hp", 0, HP_MAX, HP_MAX)
    if low > high:
        raise DomainError("RANGE")
    sort = args.get("sort", "id").lower()
    order = args.get("order", "asc").lower()
    if sort not in SORT_FIELDS or order not in ("asc", "desc"):
        raise DomainError("ARG")
    limit = read_int(args, "limit", 1, 50, 20)
    selected = []
    for entity in entities:
        if role and entity.role != role:
            continue
        if weapon and entity.weapon != weapon:
            continue
        if status and entity.status != status:
            continue
        if entity.hp < low or entity.hp > high:
            continue
        selected.append(entity)
    selected = sorted(selected, key=lambda item: item.ident)
    if sort != "id":
        selected = sorted(selected, key=lambda item: sort_value(item, sort),
                          reverse=order == "desc")
    elif order == "desc":
        selected = sorted(selected, key=lambda item: item.ident, reverse=True)
    return selected[:limit], limit


def leaderboard(entities, metric, limit):
    """Select top entries by metric desc, score desc, then identifier asc."""
    if metric not in METRIC_FIELDS:
        raise DomainError("METRIC")
    ordered = sorted(entities, key=lambda item: item.ident)
    ordered = sorted(ordered, key=lambda item: item.score(), reverse=True)
    ordered = sorted(ordered, key=lambda item: metric_value(item, metric),
                     reverse=True)
    return ordered[:limit]
