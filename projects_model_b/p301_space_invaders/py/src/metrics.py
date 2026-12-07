"""Integer-only statistical rollups and canonical formatters."""


def mean_bp(total, count):
    """Floor mean in basis points without negative-division hazards."""
    if count <= 0:
        return 0
    return (total * 10000) // count


def median_int(values):
    """Lower-middle integer median, using floor for even counts."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def describe_stats(rows, registry):
    """Build one compact aggregate statistics line."""
    total = len(rows)
    alive = registry.alive_count()
    dead = total - alive
    hp_now = registry.hp_total()
    hp_cap = sum(alien.max_hp for alien in rows)
    x_total = sum(alien.x for alien in rows)
    x_median = median_int([alien.x for alien in rows])
    return ("STATS total=%d alive=%d dead=%d hp=%d hp_max=%d "
            "x_mean_bp=%d x_median=%d" %
            (total, alive, dead, hp_now, hp_cap,
             mean_bp(x_total, total), x_median))
