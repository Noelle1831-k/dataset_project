"""Aggregate statistics, integer mean/median and report formatting."""

from query import alive_units, team_alive, team_units


def mean_hp(units):
    if not units:
        return 0
    total = 0
    for unit in units:
        total += unit.hp
    return total // len(units)


def median_hp(units):
    """Lower-middle median of the surviving hp values (integer only)."""
    if not units:
        return 0
    values = sorted([unit.hp for unit in units])
    return values[(len(values) - 1) // 2]


def top_killer(arena):
    best = None
    for unit in arena.order:
        if best is None:
            best = unit
        elif unit.kills > best.kills:
            best = unit
        elif unit.kills == best.kills and unit.uid < best.uid:
            best = unit
    if best is None:
        return ("-", 0)
    return (best.uid, best.kills)


def team_line(arena, team):
    units = team_alive(arena, team)
    hp_total = 0
    atk_total = 0
    for unit in units:
        hp_total += unit.hp
        atk_total += unit.atk
    return ("TEAM " + team + " " + str(len(units)) + " " + str(hp_total) + " "
            + str(atk_total))


def cmd_stats(arena, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    living = alive_units(arena)
    eliminated = len(arena.order) - len(living)
    killer_id, killer_kills = top_killer(arena)
    header = ("OK STATS " + str(len(living)) + " " + str(eliminated) + " "
              + str(arena.damage_total) + " " + str(mean_hp(living)) + " "
              + str(median_hp(living)) + " " + killer_id + " " + str(killer_kills))
    lines = [header, team_line(arena, "A"), team_line(arena, "B")]
    return lines
