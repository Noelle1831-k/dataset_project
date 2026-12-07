"""Filtering, wave scans and enemy listing queries."""

from parser import in_range, parse_int


def collect(game, wave):
    """Select enemies for a wave number, or every enemy when wave is zero."""
    if wave <= 0:
        return list(game.enemies)
    selected = []
    for enemy in game.enemies:
        if enemy.wave == wave:
            selected.append(enemy)
    return selected


def order_for_listing(units):
    """Deterministic listing order: hp descending then id ascending."""
    units.sort(key=lambda enemy: (-enemy.hp, enemy.eid))
    return units


def list_enemies(game, args):
    """LIST <wave|ALL> returning a header plus one line per enemy."""
    if len(args) != 1:
        return None, "ARG"
    scope = args[0]
    wave = 0
    if scope != "ALL":
        wave = parse_int(scope)
        if wave is None:
            return None, "ARG"
        if not in_range(wave, 1, game.max_waves):
            return None, "RANGE"
    chosen = collect(game, wave)
    order_for_listing(chosen)
    lines = ["OK LIST scope=%s count=%d" % (scope, len(chosen))]
    for enemy in chosen:
        lines.append(
            "ENEMY id=%s type=%s hp=%d max_hp=%d atk=%d wave=%d" % (
                enemy.eid, enemy.etype, enemy.hp, enemy.max_hp,
                enemy.atk, enemy.wave))
    return lines, None
