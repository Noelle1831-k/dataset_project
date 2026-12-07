"""Aggregate statistics and single-line report formatting."""

from store import alive_entities, threat_of
from ranking import top_entity


def totals(world):
    alive = alive_entities(world)
    total_hp = 0
    for entity in alive:
        total_hp += entity.hp
    return len(alive), total_hp


def average_hp(world):
    count, total_hp = totals(world)
    if count == 0:
        return 0
    return total_hp // count


def stats(world):
    count, total_hp = totals(world)
    leader = top_entity(world)
    leader_id = "none"
    if leader is not None:
        leader_id = leader.ident
    line = "STATS %d %d %d %d %s %d %d %d %d" % (
        count,
        world.defeated,
        total_hp,
        average_hp(world),
        leader_id,
        world.damage,
        world.hits,
        world.energy,
        world.score,
    )
    return [line]
