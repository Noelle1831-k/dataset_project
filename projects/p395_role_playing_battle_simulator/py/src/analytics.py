"""Aggregate team statistics with integer-only means."""

from parser import parse_stats


def collect(battle, team):
    result = []
    for unit in battle.chars:
        if team == "ALL" or unit.team == team:
            result.append(unit)
    return result


def best_unit(units):
    alive = [unit for unit in units if unit.hp > 0]
    if not alive:
        return None
    return sorted(alive, key=lambda unit: (-unit.power(), unit.ident))[0]


def stats(battle, args):
    team = parse_stats(args)
    units = collect(battle, team)
    count = len(units)
    alive = sum(1 for unit in units if unit.hp > 0)
    total_hp = sum(unit.hp for unit in units)
    total_power = sum(unit.power() for unit in units)
    avg_hp = total_hp // count if count else 0
    avg_power = total_power // count if count else 0
    best = best_unit(units)
    best_id = best.ident if best is not None else "-"
    return "OK STATS %d %d %d %d %d %s" % (count, alive, total_hp,
                                            avg_hp, avg_power, best_id)
