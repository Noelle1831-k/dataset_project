"""Deterministic multi-key ranking of live forces."""

import parser
import query
import store


def power(unit):
    """Integer combat power of a unit."""
    return unit["count"] * store.UNIT_ATK[unit["type"]]


def sort_key(unit):
    """Primary: power descending. Secondary: unit id ascending."""
    return (-power(unit), unit["id"])


def rank(state, k, terr_name):
    """Render the top-k table, optionally restricted to one territory."""
    if not state["inited"]:
        return [parser.error("NOT_INIT")]
    if terr_name is not None and store.find_terr(state, terr_name) is None:
        return [parser.error("NO_TERR")]
    pool = query.filter_units(state, terr_name)
    pool.sort(key=sort_key)
    shown = k if k < len(pool) else len(pool)
    lines = ["RANK %d" % shown]
    index = 0
    while index < shown:
        unit = pool[index]
        lines.append("%d %s %s %d %d %s"
                     % (index + 1, unit["id"], unit["type"],
                        unit["count"], power(unit), unit["terr"]))
        index += 1
    return lines
