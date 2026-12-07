"""Integer-only aggregate statistics and report formatting."""

from query import hunted_roster
from ranking import bounty_of
from store import active_count, active_hp_total, max_active_threat


def integer_median(values):
    """Median over sorted values; even lengths average the two middles."""
    if len(values) == 0:
        return 0

    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def hunted_bounties(world):
    values = []
    for mon in hunted_roster(world):
        values.append(bounty_of(mon))
    return values


def mean_active_hp(world):
    """Floor division is safe: hp and counts are always non-negative."""
    count = active_count(world)
    if count == 0:
        return 0
    return active_hp_total(world) // count


def stats_line(world):
    active = active_count(world)
    median = integer_median(hunted_bounties(world))
    return (
        "STATS active=%d hunted=%d escaped=%d reward=%d damage=%d tracks=%d"
        " undos=%d avg_hp=%d median_bounty=%d max_threat=%d"
        % (
            active,
            world.hunted,
            world.escaped,
            world.total_reward,
            world.total_damage,
            world.tracks,
            world.undos,
            mean_active_hp(world),
            median,
            max_active_threat(world),
        )
    )


def handle_stats(world, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    return [stats_line(world)]
