"""Empire entities, construction policy, and invariant helpers."""
MAX_RESOURCE = 10**9
MAX_ARMY = 500000
MAX_BUILDINGS = 24
MAX_LEVEL = 3
MAX_TURNS = 10
BUILD_SPECS = {
    "farm": {"gold": 150, "food": 100, "score": 30, "food_yield": 40, "gold_yield": 0},
    "mine": {"gold": 250, "food": 60, "score": 50, "food_yield": 0, "gold_yield": 60},
    "barracks": {"gold": 300, "food": 200, "score": 80, "food_yield": 0, "gold_yield": 0},
}

def valid_id(value):
    if not value or len(value) > 8:
        return False
    return all(ch.isalnum() or ch == "_" for ch in value)

def valid_type(value):
    return value in BUILD_SPECS

def make_building(build_id, kind, turn):
    return {"id": build_id, "type": kind, "level": 1, "built_turn": turn}

def building_score(building):
    base = BUILD_SPECS[building["type"]]["score"]
    return base + building["level"] * 10

def raid_defense(target):
    total = sum(ord(ch) for ch in target)
    return 25 + (total * 17 + len(target) * 31) % 150

def check_bounds(gold, food, army):
    if gold > MAX_RESOURCE or food > MAX_RESOURCE or army > MAX_ARMY:
        return "LIMIT"
    return None
