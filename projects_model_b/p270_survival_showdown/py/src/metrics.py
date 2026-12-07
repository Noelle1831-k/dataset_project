"""Integer statistics and every canonical output formatter."""
from domain import current_wave


def integer_mean(values):
    """Floor the non-negative sum without float conversion."""
    if not values:
        return 0
    return sum(values) // len(values)


def upper_median(sorted_values):
    """Use the upper middle element for even-sized samples."""
    if not sorted_values:
        return 0
    return sorted_values[len(sorted_values) // 2]


def percentile(sorted_values, percent):
    """Nearest-rank-free fixed index: (n-1)*percent // 100."""
    if not sorted_values:
        return 0
    return sorted_values[((len(sorted_values) - 1) * percent) // 100]


def render_state(player, score, kills, wave, tick, registry):
    """Render the single-line player state view."""
    status = "alive" if player.alive() else "dead"
    return ("STATE state=%s hp=%d ammo=%d armor=%d sector=%d wave=%d "
            "score=%d kills=%d tick=%d alive=%d total=%d"
            % (status, player.hp, player.ammo, player.armor, player.sector,
               wave, score, kills, tick, registry.active_count(),
               registry.total()))


def render_summary(player, registry, score, kills, tick):
    """Render aggregate enemy statistics and the active threat leader."""
    enemies = registry.all()
    threats = sorted(enemy.threat for enemy in enemies)
    active = [enemy for enemy in enemies if enemy.active]
    if active:
        best = sorted(active, key=lambda enemy: (-enemy.threat, enemy.ident))[0]
        top_id = best.ident
    else:
        top_id = "none"
    status = "alive" if player.alive() else "dead"
    return ["SUMMARY state=%s hp=%d ammo=%d armor=%d sector=%d wave=%d "
            "score=%d kills=%d tick=%d alive=%d down=%d total=%d "
            "avg_threat=%d median_threat=%d p90_threat=%d top_id=%s"
            % (status, player.hp, player.ammo, player.armor, player.sector,
               current_wave(player, kills), score, kills, tick,
               registry.active_count(), registry.down_count(),
               registry.total(), integer_mean(threats),
               upper_median(threats), percentile(threats, 90), top_id)]


def render_filter_header(matches, returned, total):
    """Render the counts preceding filtered entity lines."""
    return "FILTER matches=%d returned=%d total=%d" % (matches, returned, total)


def render_enemy(enemy):
    """Render one canonical enemy record."""
    return ("ENEMY id=%s kind=%s hp=%d max_hp=%d threat=%d sector=%d state=%s"
            % (enemy.ident, enemy.kind, enemy.hp, enemy.max_hp, enemy.threat,
               enemy.sector, enemy.state_word()))
