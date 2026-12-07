"""Filtered entity inspections and sector/kind aggregations."""

from parser import parse_id, parse_kind, parse_sector, fail
from store import (active_units, find_unit, sector_units, terrain_of,
                   unit_power, army_power)


def unit_line(unit):
    status = "ACTIVE" if unit["active"] and unit["troops"] > 0 else "INACTIVE"
    return "UNIT " + unit["id"] + " " + unit["kind"] + " " + \
        str(unit["attack"]) + " " + str(unit["defense"]) + " " + \
        str(unit["troops"]) + " " + str(unit["sector"]) + " " + \
        terrain_of(unit["sector"]) + " " + status + " " + str(unit_power(unit))


def run_query(state, args):
    if not state["initialized"]:
        return fail("E_STATE")
    if len(args) < 1:
        return fail("E_ARGS")
    mode = args[0]
    if mode == "list":
        if len(args) != 1:
            return fail("E_ARGS")
        units = sorted(active_units(state), key=lambda item: item["id"])
        lines = ["COUNT " + str(len(units))]
        for unit in units:
            lines.append(unit_line(unit))
        return "\n".join(lines)
    if mode == "unit":
        if len(args) != 2:
            return fail("E_ARGS")
        unit_id = parse_id(args[1])
        if unit_id is None:
            return fail("E_ARGS")
        unit = find_unit(state, unit_id)
        if unit is None:
            return fail("E_NOID")
        return unit_line(unit)
    if mode == "sector":
        if len(args) != 2:
            return fail("E_ARGS")
        sector = parse_sector(args[1])
        if sector is None:
            return fail("E_ARGS")
        units = sector_units(state, sector)
        troops = sum(unit["troops"] for unit in units)
        return "SECTOR " + str(sector) + " " + terrain_of(sector) + " " + \
            str(len(units)) + " " + str(troops) + " " + str(army_power(state, sector))
    if mode == "kind":
        if len(args) != 2:
            return fail("E_ARGS")
        kind = parse_kind(args[1])
        if kind is None:
            return fail("E_ARGS")
        units = [unit for unit in active_units(state) if unit["kind"] == kind]
        troops = sum(unit["troops"] for unit in units)
        power = sum(unit_power(unit) for unit in units)
        return "KIND " + kind + " " + str(len(units)) + " " + \
            str(troops) + " " + str(power)
    return fail("E_ARGS")
