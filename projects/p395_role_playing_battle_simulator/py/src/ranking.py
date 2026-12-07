"""Deterministic multi-key ordering for combat power rankings."""

from parser import parse_rank


def power_order(units):
    return sorted(units, key=lambda unit: (-unit.power(), -unit.hp, unit.ident))


def eligible(battle):
    result = []
    for unit in battle.chars:
        if unit.hp <= 0:
            continue
        result.append(unit)
    return result


def top_alive(battle, limit):
    ordered = power_order(eligible(battle))
    rows = []
    for unit in ordered:
        if len(rows) >= limit:
            break
        rows.append(unit)
    return rows


def rank(battle, args):
    limit = parse_rank(args)
    rows = top_alive(battle, limit)
    lines = ["OK RANK %d" % len(rows)]
    for place, unit in enumerate(rows, 1):
        lines.append("%d %s %d" % (place, unit.ident, unit.power()))
    return "\n".join(lines)
