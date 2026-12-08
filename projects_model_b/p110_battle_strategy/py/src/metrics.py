"""Statistical rollups and canonical output formatters for REPORT."""

from search import sort_units

READY_MORALE = 20
READY_STRENGTH = 25


def mean(values):
    """Integer floor mean, zero for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    """Lower median of an integer sample."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def ready_count(units):
    """Formations fit enough to keep fighting."""
    total = 0
    for unit in units:
        if unit.morale >= READY_MORALE and unit.str >= READY_STRENGTH:
            total += 1
    return total


def board_digest(registry):
    """Full board summary block, one dense line per section."""
    lines = []
    active = registry.active_units()
    lines.append("REPORT tick=%d zones=%d active=%d"
                 % (registry.tick, registry.zones, len(active)))
    for side in ("BLUE", "RED"):
        count = 0
        strength = 0
        morale = 0
        for unit in active:
            if unit.side == side:
                count += 1
                strength += unit.str
                morale += unit.morale
        lines.append("FORCE side=%s units=%d str=%d morale=%d"
                     % (side, count, strength, morale))
    strengths = [unit.str for unit in active]
    morales = [unit.morale for unit in active]
    lines.append("STATS n=%d str_mean=%d str_median=%d morale_mean=%d ready=%d"
                 % (len(active), mean(strengths), lower_median(strengths),
                    mean(morales), ready_count(active)))
    blue = registry.total_str("BLUE")
    red = registry.total_str("RED")
    if blue == 0 and red == 0:
        lines.append("LEADER side=NONE str=0")
    elif blue >= red:
        lines.append("LEADER side=BLUE str=%d" % blue)
    else:
        lines.append("LEADER side=RED str=%d" % red)
    return lines


def render_units(units):
    """Sorted UNIT rows followed by the printed row count."""
    lines = []
    for unit in sort_units(units):
        lines.append(unit.render())
    lines.append("COUNT n=%d" % len(units))
    return lines
