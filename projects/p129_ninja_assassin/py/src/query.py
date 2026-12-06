"""Predicate filtering, reach scans and stable corridor listings."""

from parser import MAX_REACH
from store import alive_targets, dead_targets, target_value


def corridor_key(mission, target):
    """Primary position, secondary identifier - no locale dependence."""
    return (target.pos, target.tid)


def sort_by_corridor(mission, rows):
    return sorted(rows, key=lambda t: corridor_key(mission, t))


def sort_by_id(mission, rows):
    return sorted(rows, key=lambda t: t.tid)


def in_reach(mission, target):
    dist = mission.pos - target.pos
    if dist < 0:
        dist = -dist
    return dist <= MAX_REACH


def listing(mission, rows):
    """Render count header plus one row per target, all values computed."""
    out = ["count=%d" % len(rows)]
    for t in rows:
        out.append("T %s %d %d %d %d" % (
            t.tid, t.pos, t.pri, t.armor, target_value(mission, t)))
    return out


def query_targets(mission):
    return listing(mission, sort_by_corridor(mission, alive_targets(mission)))


def query_reach(mission):
    rows = [t for t in alive_targets(mission) if in_reach(mission, t)]
    return listing(mission, sort_by_corridor(mission, rows))


def query_dead(mission):
    return listing(mission, sort_by_id(mission, dead_targets(mission)))


def query_pos(mission):
    return ["pos=%d" % mission.pos]


def query_tiles(mission):
    return ["tiles=%d" % mission.tiles]


def dispatch_query(mission, sub):
    """Resolve one QUERY sub-verb; unknown verbs surface as a plain error."""
    if sub == "targets":
        return query_targets(mission)
    if sub == "reach":
        return query_reach(mission)
    if sub == "dead":
        return query_dead(mission)
    if sub == "pos":
        return query_pos(mission)
    if sub == "tiles":
        return query_tiles(mission)
    return None
