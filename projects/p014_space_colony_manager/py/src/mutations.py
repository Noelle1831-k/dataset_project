from store import MAX_STRUCTURES, MAX_LEVEL, Structure, lookup
from history import push_snapshot
import ranking

BUILD_COST = {
    "HAB": (30, 10),
    "LAB": (40, 15),
    "MINE": (35, 20),
    "REACTOR": (45, 25),
    "FARM": (25, 10),
}
UPGRADE_COST = {
    "HAB": (20, 8),
    "LAB": (25, 10),
    "MINE": (20, 12),
    "REACTOR": (30, 15),
    "FARM": (15, 8),
}


def build(colony, kind, stack):
    if len(colony.structures) >= MAX_STRUCTURES:
        return "ERR CAPACITY"
    credit_cost, alloy_cost = BUILD_COST[kind]
    if colony.credits < credit_cost or colony.alloys < alloy_cost:
        return "ERR FUNDS"
    push_snapshot(stack, colony)
    colony.credits -= credit_cost
    colony.alloys -= alloy_cost
    item = Structure(colony.next_id, kind, 1)
    colony.next_id += 1
    colony.structures.append(item)
    return "BUILT {} {} lvl=1 credits={} alloys={}".format(
        item.ident, kind, colony.credits, colony.alloys
    )


def upgrade(colony, ident, stack):
    item = lookup(colony, ident)
    if item is None:
        return "ERR ID"
    if item.level >= MAX_LEVEL:
        return "ERR LEVEL"
    credit_cost, alloy_cost = UPGRADE_COST[item.kind]
    credit_cost *= item.level
    alloy_cost *= item.level
    if colony.credits < credit_cost or colony.alloys < alloy_cost:
        return "ERR FUNDS"
    push_snapshot(stack, colony)
    colony.credits -= credit_cost
    colony.alloys -= alloy_cost
    item.level += 1
    return "UPGRADED {} {} lvl={} credits={} alloys={}".format(
        ident, item.kind, item.level, colony.credits, colony.alloys
    )


def demolish(colony, ident, stack):
    item = lookup(colony, ident)
    if item is None:
        return "ERR ID"
    push_snapshot(stack, colony)
    credit_salvage = BUILD_COST[item.kind][0] // 2
    alloy_salvage = BUILD_COST[item.kind][1] // 3
    colony.credits += credit_salvage
    colony.alloys += alloy_salvage
    colony.structures.remove(item)
    capacity = colony.capacity()
    if colony.pop > capacity:
        colony.pop = capacity
    return "REMOVED {} {} salvage={}c/{}a credits={} alloys={} capacity={}".format(
        ident, item.kind, credit_salvage, alloy_salvage,
        colony.credits, colony.alloys, capacity
    )


def _simulate_tick(colony):
    upkeep = colony.total_levels()
    gains = {"alloys": 0, "energy": 0, "science": 0, "food": 0}
    for item in colony.structures:
        output = ranking.structure_output(colony, item)
        if item.kind == "MINE":
            gains["alloys"] += output
        elif item.kind == "REACTOR":
            gains["energy"] += output
        elif item.kind == "LAB":
            gains["science"] += output
        elif item.kind == "FARM":
            gains["food"] += output
    shortage = colony.energy + gains["energy"] < upkeep
    divisor = 2 if shortage else 1
    colony.alloys += gains["alloys"] // divisor
    colony.science += gains["science"] // divisor
    colony.food += gains["food"] // divisor
    colony.credits += colony.pop // 2 + 1
    colony.turn += 1
    if shortage:
        colony.energy = 0
    else:
        colony.energy += gains["energy"] - upkeep
    if colony.food >= colony.pop:
        colony.food -= colony.pop
        if colony.turn % 2 == 0 and colony.pop < colony.capacity():
            colony.pop += 1
    else:
        colony.food = 0
        if colony.pop > 1:
            colony.pop -= 1
    return shortage


def advance(colony, ticks, stack):
    push_snapshot(stack, colony)
    shortages = 0
    for _ in range(ticks):
        if _simulate_tick(colony):
            shortages += 1
    return "STEP turn={} credits={} alloys={} energy={} science={} food={} pop={}/{} shortages={}".format(
        colony.turn, colony.credits, colony.alloys, colony.energy,
        colony.science, colony.food, colony.pop, colony.capacity(), shortages
    )
