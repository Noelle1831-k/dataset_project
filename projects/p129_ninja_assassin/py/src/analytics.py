"""Aggregate mission statistics using exact integer arithmetic only."""

from store import alive_targets, dead_targets, target_value


def sum_value(mission):
    total = 0
    for t in alive_targets(mission):
        total += target_value(mission, t)
    return total


def sum_armor(mission):
    total = 0
    for t in alive_targets(mission):
        total += t.armor
    return total


def mean_value(mission, count):
    """Floor division is safe here: numerator and denominator stay positive."""
    if count <= 0:
        return 0
    return sum_value(mission) // count


def median_pri(mission, count):
    """Lower median of priority, sorted ascending, integer slice indexing."""
    if count <= 0:
        return 0
    pris = sorted(t.pri for t in alive_targets(mission))
    return pris[(count - 1) // 2]


def stats_line(mission):
    alive = alive_targets(mission)
    dead = dead_targets(mission)
    count = len(alive)
    avg = mean_value(mission, count)
    med = median_pri(mission, count)
    return "OK STATS tiles=%d pos=%d energy=%d noise=%d alive=%d dead=%d kills=%d combo=%d score=%d avg=%d median=%d armor=%d" % (
        mission.tiles, mission.pos, mission.energy, mission.noise,
        count, len(dead), mission.kills, mission.combo, mission.score,
        avg, med, sum_armor(mission))


def state_line(mission):
    return "OK STATE tiles=%d pos=%d energy=%d noise=%d combo=%d kills=%d score=%d alive=%d dead=%d" % (
        mission.tiles, mission.pos, mission.energy, mission.noise,
        mission.combo, mission.kills, mission.score,
        len(alive_targets(mission)), len(dead_targets(mission)))
