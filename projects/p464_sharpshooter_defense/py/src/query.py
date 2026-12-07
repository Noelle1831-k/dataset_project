"""Read-only inspection commands over the live state."""

from analytics import acc_bps, rifle_table_lines
from parser import RIFLES


def cmd_query(state, args):
    if not state.inited:
        return ["ERR NO_INIT"]
    if len(args) != 1:
        return ["ERR SYNTAX"]
    target = args[0]
    if target == "BASE":
        return ["BASE HP=%d MAX=%d CREDITS=%d TICK=%d" % (
            state.base_hp, state.base_max, state.credits, state.tick)]
    if target == "ARSENAL":
        return rifle_table_lines()
    if target == "TICK":
        return ["TICK %d" % state.tick]
    if target == "ENEMIES":
        lines = ["ENEMIES %d" % len(state.enemies)]
        for enemy in state.enemies:
            lines.append("ENEMY %d HP=%d POS=%d,%d" % (
                enemy.id, enemy.hp, enemy.x, enemy.y))
        return lines
    unit = state.find_unit(target)
    if unit is None:
        return ["ERR NO_UNIT"]
    return ["UNIT %s RIFLE=%s POWER=%d LEVEL=%d KILLS=%d SHOTS=%d HITS=%d ACC=%d POS=%d,%d" % (
        unit.id, rifle_name(unit), unit.power, unit.level, unit.kills,
        unit.shots, unit.hits, acc_bps(unit), unit.x, unit.y)]


def rifle_name(unit):
    """Resolve the display name of a unit's rifle from its stored index."""
    if unit.rifle_idx < 0 or unit.rifle_idx >= len(RIFLES):
        return "NONE"
    return RIFLES[unit.rifle_idx]["name"]
