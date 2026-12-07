"""Static domain tables, entity builders and civilization invariants."""

MAX_STRUCTURES = 48
MAX_LEVEL = 9
RES_KEYS = ("food", "wood", "stone", "gold")
STRUCT_TYPES = ("housing", "temple", "marketplace")
BASE_COST = {
    "housing": {"food": 10, "wood": 20, "stone": 5, "gold": 0},
    "temple": {"food": 0, "wood": 15, "stone": 25, "gold": 10},
    "marketplace": {"food": 0, "wood": 30, "stone": 0, "gold": 15},
}
BASE_PROD = {
    "housing": {"food": 4, "wood": 0, "stone": 0, "gold": 0},
    "temple": {"food": 0, "wood": 0, "stone": 0, "gold": 3},
    "marketplace": {"food": 0, "wood": 2, "stone": 0, "gold": 4},
}
CAPACITY = {"housing": 10, "temple": 3, "marketplace": 5}
VALUE = {"housing": 12, "temple": 20, "marketplace": 18}
ERA_NAMES = {1: "stone", 2: "bronze", 3: "iron"}
ERA_BP = {1: 10000, 2: 11500, 3: 13000}
ERA_GATE = {2: 250, 3: 700}
FAMINE_PENALTY = 10


class DomainError(Exception):
    """Domain rule violation carrying a stable ERR code."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def clamp(value, lo, hi):
    """Clamp an integer into an inclusive range."""
    if value < lo:
        return lo
    if value > hi:
        return hi
    return value


def new_state(era, res):
    """Build a fresh civilization state with normalized resources."""
    state = {"turn": 0, "era": era, "res": {k: res.get(k, 0) for k in RES_KEYS}}
    state["happiness"] = happiness([], 0)
    return state


def new_structure(sid, stype, level=1):
    """Create a structure entity as a plain serializable mapping."""
    return {"id": sid, "type": stype, "level": level}


def era_name(era):
    """Render the era label used in STATE lines."""
    return ERA_NAMES.get(era, "stone")


def scaled_cost(stype, multiplier):
    """Cost vector for a build (multiplier 1) or upgrade (level+1)."""
    base = BASE_COST[stype]
    return {k: base[k] * multiplier for k in RES_KEYS}


def production(st, era):
    """Per-turn resource gains for one structure, each floored."""
    base = BASE_PROD[st["type"]]
    bp = ERA_BP.get(era, 10000)
    return {k: base[k] * st["level"] * bp // 10000 for k in RES_KEYS}


def output_total(st, era):
    """Total per-turn output summed across all four resources."""
    gains = production(st, era)
    return sum(gains[k] for k in RES_KEYS)


def structure_value(st):
    """Intrinsic score contribution of one structure."""
    return VALUE[st["type"]] * st["level"]


def population(items):
    """Civilization population derived from structure capacity."""
    return sum(CAPACITY[st["type"]] * st["level"] for st in items)


def happiness(items, famine):
    """Happiness rollup with temple/market bonuses and famine pressure."""
    temples = sum(st["level"] for st in items if st["type"] == "temple")
    markets = sum(st["level"] for st in items if st["type"] == "marketplace")
    base = 50 + temples * 6 + markets * 3 - famine * FAMINE_PENALTY
    base -= max(0, population(items) - 40) // 10
    return clamp(base, 0, 100)


def civ_score(items, state):
    """Composite civilization score: structures, treasury and mood."""
    value = sum(structure_value(st) for st in items)
    value += sum(state["res"][k] for k in RES_KEYS) // 10
    value += state["happiness"] // 2
    return value


def era_after_score(era, score):
    """Advance at most one era when the score gate is satisfied."""
    if era < 3 and score >= ERA_GATE[era + 1]:
        return era + 1
    return era
