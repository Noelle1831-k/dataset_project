"""Domain constants, building entities, and invariant-preserving calculations."""

TYPE_INFO = {
    "shop": (180, 80, 60, 40),
    "tavern": (150, 50, 100, 35),
    "tower": (220, 180, 140, 55),
    "park": (100, 40, 120, 30),
    "shrine": (260, 200, 80, 50),
}
TYPE_NAMES = ("shop", "tavern", "tower", "park", "shrine")
MAX_TIER = 3
GRID_LIMIT = 20
DEFAULT_STATE = (1200, 900, 800, 20, 5000)


def build_cost(building_type, tier):
    """Return exact gold, mana, and wood costs for a fresh building."""
    base = TYPE_INFO[building_type]
    return base[0] * tier, base[1] * tier, base[2] * tier


def upgrade_cost(building_type, next_tier):
    """Return half-base costs for a tier advancement, rounded down."""
    base = TYPE_INFO[building_type]
    return (base[0] * next_tier) // 2, (base[1] * next_tier) // 2, (base[2] * next_tier) // 2


def make_building(identifier, building_type, tier, x_coord, y_coord, tick,
                  invested_gold, invested_mana, invested_wood):
    """Construct a normalized building record with tracked investment."""
    return {
        "id": identifier,
        "type": building_type,
        "tier": tier,
        "x": x_coord,
        "y": y_coord,
        "built_tick": tick,
        "invested_gold": invested_gold,
        "invested_mana": invested_mana,
        "invested_wood": invested_wood,
    }


def building_value(building):
    """Compute a stable integer market value used by reports and sorting."""
    base = TYPE_INFO[building["type"]][3]
    return building["tier"] * 100 + base + (building["x"] + building["y"]) // 2


def building_upkeep(building):
    """Return gold and mana upkeep charged per simulation tick."""
    tier = building["tier"]
    return tier * 3 + 2, tier * 2 + 1


def production_rates(building):
    """Return one building's per-tick gold, mana, wood, and happiness yields."""
    tier = building["tier"]
    kind = building["type"]
    gold = {"shop": 12, "tavern": 8, "tower": 0, "park": 3, "shrine": 2}[kind] * tier
    mana = {"shop": 2, "tavern": 0, "tower": 6, "park": 0, "shrine": 10}[kind] * tier
    wood = {"shop": 0, "tavern": 2, "tower": 0, "park": 5, "shrine": 0}[kind] * tier
    joy = {"shop": 0, "tavern": 15, "tower": 0, "park": 25, "shrine": 10}[kind] * tier
    return gold, mana, wood, joy


def population_capacity(buildings):
    """Compute housing capacity from occupied residential buildings."""
    capacity = 24
    for item in buildings:
        if item["type"] in ("shop", "tavern", "park"):
            capacity += item["tier"] * 4
    return capacity


def prosperity(state, buildings):
    """Compute the exact non-negative town prosperity index."""
    stock = (state["gold"] + state["mana"] + state["wood"]) // 2
    values = sum(building_value(item) * 3 for item in buildings)
    return stock + state["population"] * 20 + state["happiness"] // 10 + values
