"""Room scans, predicate filters and multi-key top-K leaderboards."""


def room_scan(dungeon):
    """Every slot in ascending order as `(slot, encounter_or_None)`."""
    out = []
    slot = 1
    while slot <= dungeon.depth:
        out.append((slot, dungeon.rooms[slot - 1]))
        slot += 1
    return out


def filled_rooms(dungeon):
    """Occupied slots only, ascending."""
    out = []
    for slot, room in room_scan(dungeon):
        if room is not None:
            out.append((slot, room))
    return out


def meets(encounter, min_threat, max_reward):
    """Closed-range predicate over two encounter axes."""
    return encounter.threat >= min_threat and encounter.reward <= max_reward


def filter_rooms(dungeon, min_threat, max_reward):
    """Range scan keeping encounters that satisfy both bounds."""
    out = []
    for slot, room in filled_rooms(dungeon):
        if meets(room, min_threat, max_reward):
            out.append((slot, room))
    return out


def top_rooms(dungeon, limit):
    """Leaderboard: reward desc, threat asc, slot asc, truncated to limit."""
    pool = filled_rooms(dungeon)
    ordered = sorted(
        pool,
        key=lambda pair: (-pair[1].reward, pair[1].threat, pair[0]),
    )
    if limit < len(ordered):
        return ordered[:limit]
    return ordered
