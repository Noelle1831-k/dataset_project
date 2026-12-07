"""Derived metric algebra, tiers and aggregate statistics."""

import parser

COLOR_POWER = (5, 0, 0, 0, 9, 0)
COLOR_AGILITY = (0, 5, 0, 0, 0, 7)
COLOR_CHARM = (0, 0, 5, 7, 0, 0)
PATTERN_MULT = (100, 110, 120, 130)
PATTERN_CHARM = (0, 3, 5, 8)


def tier_of(total):
    if total >= 400:
        return "legendary"
    if total >= 280:
        return "epic"
    if total >= 180:
        return "rare"
    return "common"


def derive(creature):
    """Recompute cost and combat stats from raw part qualities."""
    head, body, wings, tail = [slot[1] for slot in creature.parts]
    ci = creature.color
    pi = creature.pattern
    base = 2 * head + 3 * body + 2 * wings + tail
    creature.cost = base * PATTERN_MULT[pi] // 100
    creature.power = 2 * head + body + wings + COLOR_POWER[ci]
    creature.agility = head + 2 * wings + tail + COLOR_AGILITY[ci]
    creature.charm = body + 2 * tail + wings + COLOR_CHARM[ci] + PATTERN_CHARM[pi]
    creature.total = creature.power + creature.agility + creature.charm


def rewrite_quality(creature, slot, quality):
    """Replace one part quality in place and refresh the cached metrics."""
    creature.parts[slot][1] = quality
    derive(creature)


def median_cost(creatures):
    if not creatures:
        return 0
    costs = sorted(c.cost for c in creatures)
    return costs[(len(costs) - 1) // 2]


def cmd_stats(world):
    creatures = world.all_creatures()
    n = len(creatures)
    total_cost = world.total_cost
    if n == 0:
        mean_cost = 0
        mean_power = 0
        median = 0
        min_power = 0
        max_power = 0
    else:
        mean_cost = total_cost // n
        mean_power = world.sum_of("power") // n
        median = median_cost(creatures)
        min_power = min(c.power for c in creatures)
        max_power = max(c.power for c in creatures)
    tier_counts = {"common": 0, "rare": 0, "epic": 0, "legendary": 0}
    color_counts = [0] * len(parser.COLORS)
    pattern_counts = [0] * len(parser.PATTERNS)
    for c in creatures:
        tier_counts[tier_of(c.total)] += 1
        color_counts[c.color] += 1
        pattern_counts[c.pattern] += 1
    lines = [
        "STATS count=%d cost=%d free=%d" % (n, total_cost, world.free_budget()),
        "MEAN cost=%d power=%d" % (mean_cost, mean_power),
        "MEDIAN cost=%d" % median,
        "RANGE power %d %d" % (min_power, max_power),
        "TIERS common=%d rare=%d epic=%d legendary=%d" % (
            tier_counts["common"], tier_counts["rare"],
            tier_counts["epic"], tier_counts["legendary"]),
        "COLORS red=%d blue=%d green=%d violet=%d gold=%d silver=%d" % tuple(color_counts),
        "PATTERNS plain=%d striped=%d spotted=%d swirl=%d" % tuple(pattern_counts),
    ]
    return lines
