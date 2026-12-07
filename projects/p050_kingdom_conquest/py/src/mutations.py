"""State transitions: construction, army training, ticking and raids."""

import history
import store


def build(kingdom, kind, count):
    unit_gold, unit_wood = store.BUILD_COST[kind]
    total_gold = unit_gold * count
    total_wood = unit_wood * count
    if kingdom.gold < total_gold or kingdom.wood < total_wood:
        return ["ERR RES"]
    history.push(kingdom)
    kingdom.gold -= total_gold
    kingdom.wood -= total_wood
    kingdom.buildings[kind] += count
    return ["OK BUILD type=%s count=%d gold=%d wood=%d"
            % (kind, kingdom.buildings[kind], kingdom.gold, kingdom.wood)]


def train(kingdom, unit, count):
    unit_gold, unit_food = store.UNIT_COST[unit]
    total_gold = unit_gold * count
    total_food = unit_food * count
    if kingdom.gold < total_gold or kingdom.food < total_food:
        return ["ERR RES"]
    if kingdom.army_total() + count > kingdom.army_cap():
        return ["ERR CAP"]
    history.push(kingdom)
    kingdom.gold -= total_gold
    kingdom.food -= total_food
    kingdom.army[unit] += count
    return ["OK TRAIN unit=%s count=%d gold=%d food=%d"
            % (unit, kingdom.army[unit], kingdom.gold, kingdom.food)]


def remove_units(kingdom, casualties):
    remaining = casualties
    removed = 0
    for unit in store.UNIT_TYPES:
        if remaining <= 0:
            break
        available = kingdom.army[unit]
        take = available if available < remaining else remaining
        kingdom.army[unit] -= take
        remaining -= take
        removed += take
    return removed


def tick(kingdom, ticks):
    history.push(kingdom)
    step = 0
    while step < ticks:
        kingdom.tick += 1
        kingdom.gold += 4 * kingdom.buildings["mine"] + 1
        kingdom.wood += 3 + kingdom.buildings["mine"]
        kingdom.food += 6 * kingdom.buildings["farm"]
        upkeep = (kingdom.army_total() + 3) // 4
        kingdom.food -= upkeep
        if kingdom.food < 0:
            kingdom.food = 0
            lose = (kingdom.army_total() + 9) // 10
            remove_units(kingdom, lose)
        step += 1
    return ["OK TICK ticks=%d gold=%d food=%d wood=%d army=%d"
            % (ticks, kingdom.gold, kingdom.food, kingdom.wood, kingdom.army_total())]


def raid(kingdom, target_id):
    target = kingdom.find_target(target_id)
    if target is None:
        return ["ERR ID"]
    if target["conquered"]:
        return ["ERR CONQUERED"]
    if kingdom.army_total() == 0:
        return ["ERR ARMY"]
    power = kingdom.combat_power()
    defense = target["defense"]
    history.push(kingdom)
    if power >= defense:
        casualties = defense // 5
        kingdom.gold += target["loot"]
        kingdom.food += target["food"]
        target["conquered"] = True
        result = "win"
    else:
        casualties = (defense - power) // 3 + 1
        result = "loss"
    removed = remove_units(kingdom, casualties)
    return ["OK RAID target=%d result=%s casualties=%d gold=%d food=%d"
            % (target_id, result, removed, kingdom.gold, kingdom.food)]
