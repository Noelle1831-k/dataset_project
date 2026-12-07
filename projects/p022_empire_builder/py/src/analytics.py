"""Aggregate statistics and report formatting."""

import mutations
import store


def score(emp):
    base = emp.gold // 2 + emp.food // 3 + emp.wood // 4
    base += mutations.attack_power(emp) * 10
    base += mutations.defense_value(emp) * 5
    base += emp.turn
    return base


def stats(emp, depth):
    lines = []
    lines.append("STAT gold %d" % emp.gold)
    lines.append("STAT food %d" % emp.food)
    lines.append("STAT wood %d" % emp.wood)
    lines.append("STAT turn %d" % emp.turn)
    lines.append("STAT power %d" % mutations.attack_power(emp))
    lines.append("STAT defense %d" % mutations.defense_value(emp))
    lines.append("STAT upkeep %d" % mutations.upkeep_value(emp))
    lines.append("STAT buildings %d" % store.total_buildings(emp))
    lines.append("STAT units %d" % store.total_units(emp))
    lines.append("STAT score %d" % score(emp))
    lines.append("STAT raids %d" % emp.raids)
    lines.append("STAT wins %d" % emp.wins)
    lines.append("STAT deserters %d" % emp.deserters)
    lines.append("STAT winrate %d" % ratio_percent(emp.wins, emp.raids))
    lines.append("STAT depth %d" % depth)
    return lines


def ratio_percent(part, whole):
    if whole <= 0:
        return 0
    return (part * 100) // whole
