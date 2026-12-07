"""State transitions: build, upgrade, demolish and tick advancement."""

from parser import clamp_nonneg
from store import Building, COST, MAX_BUILDINGS, MAX_LEVEL, YIELD


def can_pay(kingdom, gold, food, stone):
    if kingdom.gold < gold:
        return False
    if kingdom.food < food:
        return False
    if kingdom.stone < stone:
        return False
    return True


def pay(kingdom, gold, food, stone):
    kingdom.gold -= gold
    kingdom.food -= food
    kingdom.stone -= stone


def build(kingdom, name, kind):
    """Create a level-1 building, returning None or an error code."""
    if len(kingdom.buildings) >= MAX_BUILDINGS:
        return "RANGE"
    cost = COST[kind]
    if not can_pay(kingdom, cost[0], cost[1], cost[2]):
        return "RESOURCE"
    pay(kingdom, cost[0], cost[1], cost[2])
    kingdom.add(Building(name, kind, 1, cost[0], cost[1], cost[2]))
    return None


def upgrade_cost(building):
    """Price of the next level: base cost multiplied by current level."""
    base = COST[building.kind]
    return (base[0] * building.level, base[1] * building.level, base[2] * building.level)


def upgrade(kingdom, name):
    """Raise a building one level, charging base_cost * current_level."""
    index = kingdom.find(name)
    if index < 0:
        return "MISSING"
    building = kingdom.buildings[index]
    if building.level >= MAX_LEVEL:
        return "MAXLEVEL"
    gold, food, stone = upgrade_cost(building)
    if not can_pay(kingdom, gold, food, stone):
        return "RESOURCE"
    pay(kingdom, gold, food, stone)
    building.inv_gold += gold
    building.inv_food += food
    building.inv_stone += stone
    building.level += 1
    return None


def demolish(kingdom, name):
    """Remove a building and refund half of everything invested."""
    index = kingdom.find(name)
    if index < 0:
        return "MISSING"
    building = kingdom.remove_at(index)
    kingdom.gold += building.inv_gold // 2
    kingdom.food += building.inv_food // 2
    kingdom.stone += building.inv_stone // 2
    return None


def advance_one(kingdom):
    """Apply exactly one deterministic production/upkeep/event tick."""
    kingdom.tick += 1
    for building in kingdom.buildings:
        out = YIELD[building.kind]
        kingdom.gold += out[0] * building.level
        kingdom.food += out[1] * building.level
        kingdom.stone += out[2] * building.level
        kingdom.prestige += out[3] * building.level
        kingdom.defense += out[4] * building.level
        kingdom.army += out[5] * building.level
    upkeep = kingdom.level_total() + kingdom.army // 5
    kingdom.food -= upkeep
    if kingdom.food < 0:
        kingdom.food = 0
        kingdom.prestige = clamp_nonneg(kingdom.prestige - 2)
    current = kingdom.tick
    if current % 7 == 0:
        kingdom.food += 12 + 4 * kingdom.count_kind("farm")
    if current % 11 == 0:
        threat = 8 + (current // 11) * 3
        if kingdom.defense >= threat:
            kingdom.prestige += 5
        else:
            kingdom.gold = kingdom.gold // 2
            kingdom.prestige = clamp_nonneg(kingdom.prestige - 3)
    if kingdom.gold < 0:
        kingdom.gold = 0


def tick(kingdom, count):
    for _ in range(count):
        advance_one(kingdom)
