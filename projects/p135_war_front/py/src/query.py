"""Read-only projections: STATE dump, sector inspection and ranked queries."""

from parser import in_range
from store import status_of, power_of, threat_of
import ranking


def state_lines(world):
    lines = ["STATE %d %d %d %d %d %d" % (
        world.turn,
        world.turn_limit,
        world.gold,
        world.supply,
        world.reserve,
        world.controlled_count(),
    )]
    for sec in world.sectors:
        lines.append("SECTOR %d %d %d %s" % (
            sec["id"], sec["enemy"], sec["own"], status_of(sec)))
    return lines


def sector_lines(world, sid):
    if not in_range(sid, 1, len(world.sectors)):
        return ["ERR SECTOR"]
    sec = world.sector(sid)
    if sec is None:
        return ["ERR SECTOR"]
    return ["SECTOR %d %d %d %s %d %d" % (
        sec["id"],
        sec["enemy"],
        sec["own"],
        status_of(sec),
        power_of(sec),
        threat_of(sec),
    )]


def top_lines(world, k):
    if not in_range(k, 1, len(world.sectors)):
        return ["ERR RANGE"]
    return ranking.top_lines(world, k)


def query_lines(world, kind, value):
    if kind == "SECTOR":
        return sector_lines(world, value)
    if kind == "TOP":
        return top_lines(world, value)
    return ["ERR ARGS"]
