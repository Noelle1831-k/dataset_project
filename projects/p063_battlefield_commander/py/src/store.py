"""Entity storage, terrain model and integer power calculations."""

TERRAIN = ("PLAIN", "FOREST", "HILL", "PLAIN", "RIVER", "HILL", "FOREST", "PLAIN", "RIDGE")
FACTORS = {
    "PLAIN": {"INF": 100, "CAV": 120, "ARC": 90},
    "FOREST": {"INF": 110, "CAV": 70, "ARC": 80},
    "HILL": {"INF": 90, "CAV": 80, "ARC": 120},
    "RIVER": {"INF": 80, "CAV": 60, "ARC": 100},
    "RIDGE": {"INF": 100, "CAV": 70, "ARC": 110},
}
MAX_HISTORY = 128


def new_state():
    return {
        "initialized": False, "gold": 0, "supply": 0, "morale": 0,
        "turn": 0, "battles": 0, "wins": 0, "losses": 0,
        "units": {}, "history": [],
    }


def terrain_of(sector):
    return TERRAIN[sector]


def terrain_factor(sector, kind):
    return FACTORS[TERRAIN[sector]][kind]


def find_unit(state, unit_id):
    return state["units"].get(unit_id)


def active_units(state):
    return [u for u in state["units"].values() if u["troops"] > 0 and u["active"]]


def sector_units(state, sector):
    return [u for u in active_units(state) if u["sector"] == sector]


def unit_power(unit):
    base = unit["troops"] * (unit["attack"] * 2 + unit["defense"])
    return base * terrain_factor(unit["sector"], unit["kind"]) // 1000


def army_power(state, sector):
    total = 0
    for unit in sector_units(state, sector):
        total += unit_power(unit)
    return total * (50 + state["morale"]) // 100


def total_troops(state):
    return sum(u["troops"] for u in state["units"].values())
