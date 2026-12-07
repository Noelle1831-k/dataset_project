"""Filtering, range scan and listing queries."""

import ranking
import store


def buildings(emp):
    rows = []
    for key in store.BUILDING_ORDER:
        count = emp.buildings[key]
        if count > 0:
            rows.append("B %s %d" % (key, count))
    if not rows:
        rows.append("B NONE 0")
    return rows


def units(emp):
    rows = []
    for key in store.UNIT_ORDER:
        count = emp.units[key]
        if count > 0:
            rows.append("U %s %d" % (key, count))
    if not rows:
        rows.append("U NONE 0")
    return rows


def resources(emp, depth):
    return ["RES %d %d %d %d %d" % (
        emp.gold, emp.food, emp.wood, emp.turn, depth)]


def top(emp, k):
    rows = ranking.top_k(emp, k)
    lines = []
    rank = 1
    for key, count in rows:
        lines.append("T %d %s %d" % (rank, key, count))
        rank += 1
    if not lines:
        lines.append("T NONE 0")
    return lines


def in_range(emp, low, high):
    lines = []
    for key in store.BUILDING_ORDER:
        count = emp.buildings[key]
        if count >= low and count <= high:
            lines.append("R %s %d" % (key, count))
    if not lines:
        lines.append("R NONE 0")
    return lines
