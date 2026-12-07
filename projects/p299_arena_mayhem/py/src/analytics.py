"""Aggregate statistics reporting for the arena simulation."""

from ranking import weapon_leader


def living_hp(arena):
    hp = []
    for f in arena.living():
        hp.append(f["hp"])
    hp.sort()
    return hp


def average_hp(arena):
    values = living_hp(arena)
    if len(values) == 0:
        return 0
    total = 0
    for v in values:
        total += v
    return total // len(values)


def median_hp(arena):
    values = living_hp(arena)
    if len(values) == 0:
        return 0
    return values[(len(values) - 1) // 2]


def do_stats(arena):
    avg = average_hp(arena)
    med = median_hp(arena)
    leader = weapon_leader(arena)
    text = "OK STATS %d %d %d %d %d %d %d %d %s" % (
        arena.tick,
        arena.moves,
        arena.attacks,
        arena.pickups,
        arena.damage,
        arena.kills,
        avg,
        med,
        leader,
    )
    return [text]
