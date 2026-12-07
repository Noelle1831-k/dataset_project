"""Predicate filtering, multi-key sorting and top-K selection over rooms."""

SORT_KEYS = ("id", "reward", "tier")


def _sort_key(sort_mode):
    """Build a deterministic comparison key for the requested sort mode."""
    if sort_mode == "reward":
        return lambda r: (-r.reward, r.id)
    if sort_mode == "tier":
        return lambda r: (-r.tier, -r.reward, r.id)
    return lambda r: (r.id,)


def matches(room, args):
    """Evaluate the optional predicate set against one room."""
    if "state" in args and room.state != args["state"]:
        return False
    if "tier" in args and room.tier != int(args["tier"]):
        return False
    if "minreward" in args and room.reward < int(args["minreward"]):
        return False
    if "id" in args and room.id != args["id"]:
        return False
    return True


def select_rooms(repo, args):
    """Filter, order and truncate the room table for a FILTER command."""
    mode = args.get("sort", "id")
    key = _sort_key(mode)
    picked = [room for room in repo.rooms.values() if matches(room, args)]
    picked.sort(key=key)
    if "k" in args:
        limit = int(args["k"])
        picked = picked[:limit]
    return picked
