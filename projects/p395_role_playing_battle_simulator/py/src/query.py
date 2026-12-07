"""Roster filtering and stable line-oriented projection."""

from parser import parse_query


def matches(unit, team, status):
    if team != "ALL" and unit.team != team:
        return False
    if status == "ALIVE":
        return unit.hp > 0
    if status == "DEAD":
        return unit.hp == 0
    return True


def query(battle, args):
    team, status = parse_query(args)
    selected = []
    for unit in battle.chars:
        if matches(unit, team, status):
            selected.append(unit)
    selected.sort(key=lambda unit: unit.ident)
    lines = ["OK QUERY %d" % len(selected)]
    for unit in selected:
        lines.append("%s %s %d %d %d %d" % (unit.ident, unit.team, unit.hp,
                                            unit.atk, unit.deff, unit.spd))
    return "\n".join(lines)
