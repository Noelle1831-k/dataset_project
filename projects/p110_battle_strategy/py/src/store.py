"""Battlefield state container, unit indexing and counter helpers."""

MAX_UNITS = 128
MAX_SECTORS = 64
ACTIVE = 0
DEFEATED = 1
STATUS_NAMES = ("ACTIVE", "DEFEATED")


def new_world():
    return {
        "ready": False,
        "sectors": 0,
        "supply_total": 0,
        "supply_left": 0,
        "units": [],
    }


def reset_world(world, sectors, supply):
    world["ready"] = True
    world["sectors"] = sectors
    world["supply_total"] = supply
    world["supply_left"] = supply
    world["units"] = []


def find_unit(world, unit_id):
    for unit in world["units"]:
        if unit["id"] == unit_id:
            return unit
    return None


def add_unit(world, unit_id, name, power, sector, cost):
    if len(world["units"]) >= MAX_UNITS:
        return None
    unit = {
        "id": unit_id,
        "name": name,
        "power": power,
        "sector": sector,
        "cost": cost,
        "status": ACTIVE,
    }
    world["units"].append(unit)
    world["supply_left"] -= cost
    return unit


def count_status(world, status):
    total = 0
    for unit in world["units"]:
        if unit["status"] == status:
            total += 1
    return total


def distinct_sectors(world):
    seen = []
    for unit in world["units"]:
        if unit["sector"] not in seen:
            seen.append(unit["sector"])
    return len(seen)
