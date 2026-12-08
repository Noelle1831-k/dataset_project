"""Predicate filtering, multi-key ordering and damage leaderboards."""

from lexer import MAX_HP_FILTER, MAX_LIMIT, parse_int

SORTS = ("id", "hp", "name", "dmg")
STATUSES = ("alive", "dead", "all")


def parse_filter(args):
    """Decode and bound optional FILTER arguments, or return None."""
    min_hp = 0
    if "min_hp" in args:
        min_hp = parse_int(args["min_hp"], 0, MAX_HP_FILTER)
        if min_hp is None:
            return None
    status = args.get("status", "all")
    if status not in STATUSES:
        return None
    sort = args.get("sort", "id")
    if sort not in SORTS:
        return None
    limit = MAX_LIMIT
    if "limit" in args:
        limit = parse_int(args["limit"], 1, MAX_LIMIT)
        if limit is None:
            return None
    return {"min_hp": min_hp, "status": status, "sort": sort, "limit": limit}


def matches(enemy, spec):
    """Status predicate plus inclusive hp floor."""
    if spec["status"] == "alive" and not enemy["alive"]:
        return False
    if spec["status"] == "dead" and enemy["alive"]:
        return False
    return enemy["hp"] >= spec["min_hp"]


def order_key(sort):
    """Build a total-order key for one sort mode."""
    if sort == "hp":
        return lambda enemy: (enemy["hp"], enemy["id"])
    if sort == "name":
        return lambda enemy: (enemy["name"], enemy["id"])
    if sort == "dmg":
        return lambda enemy: (-enemy["damage"], enemy["id"])
    return lambda enemy: (enemy["id"],)


def select(registry, spec):
    """Status filter, hp floor, deterministic sort, then top-K cut."""
    picked = []
    for enemy in registry.items():
        if matches(enemy, spec):
            picked.append(enemy)
    picked.sort(key=order_key(spec["sort"]))
    return picked[:spec["limit"]]


def leaderboard(registry, top):
    """Highest absorbed damage first, ties broken by ascending id."""
    return sorted(registry.items(), key=order_key("dmg"))[:top]
