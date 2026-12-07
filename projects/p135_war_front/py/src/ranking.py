"""Deterministic multi-key ranking of front sectors by combat power."""

from store import power_of, status_of


def ranked_sectors(world):
    ordered = []
    for sec in world.sectors:
        ordered.append(sec)
    ordered.sort(key=lambda sec: (-power_of(sec), sec["id"]))
    return ordered


def top_lines(world, k):
    ordered = ranked_sectors(world)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    lines = []
    pos = 1
    for sec in ordered:
        if pos > limit:
            break
        lines.append("RANK %d %d %d %s" % (
            pos, sec["id"], power_of(sec), status_of(sec)))
        pos = pos + 1
    lines.append("END RANK %d" % limit)
    return lines
