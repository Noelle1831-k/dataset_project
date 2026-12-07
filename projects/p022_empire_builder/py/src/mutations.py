"""State transitions for BUILD, TRAIN, RAID and TICK."""

import store


def attack_power(emp):
    power = 0
    for key in store.UNIT_ORDER:
        power += store.UNIT_ATTACK[key] * emp.units[key]
    return power


def defense_value(emp):
    defense = 0
    for key in store.BUILDING_ORDER:
        defense += store.BUILDING_DEFENSE[key] * emp.buildings[key]
    return defense


def upkeep_value(emp):
    upkeep = 0
    for key in store.UNIT_ORDER:
        upkeep += store.UNIT_UPKEEP[key] * emp.units[key]
    return upkeep


def remove_units(emp, losses):
    removed = 0
    for key in store.UNIT_ORDER:
        if removed >= losses:
            break
        take = losses - removed
        if emp.units[key] < take:
            take = emp.units[key]
        emp.units[key] -= take
        removed += take
    return removed


def affordable_build(emp, btype, count):
    cost = store.BUILDING_COST[btype]
    return emp.gold >= cost[0] * count and emp.wood >= cost[1] * count


def affordable_train(emp, utype, count):
    cost = store.UNIT_COST[utype]
    return emp.gold >= cost[0] * count and emp.food >= cost[1] * count


def apply_build(emp, btype, count):
    cost = store.BUILDING_COST[btype]
    need_gold = cost[0] * count
    need_wood = cost[1] * count
    if emp.gold < need_gold or emp.wood < need_wood:
        return "ERR RESOURCE"
    emp.gold -= need_gold
    emp.wood -= need_wood
    emp.buildings[btype] += count
    return "BUILD %s %d total=%d gold=%d wood=%d" % (
        btype, count, emp.buildings[btype], emp.gold, emp.wood)


def apply_train(emp, utype, count):
    cost = store.UNIT_COST[utype]
    need_gold = cost[0] * count
    need_food = cost[1] * count
    if emp.gold < need_gold or emp.food < need_food:
        return "ERR RESOURCE"
    emp.gold -= need_gold
    emp.food -= need_food
    emp.units[utype] += count
    return "TRAIN %s %d total=%d gold=%d food=%d" % (
        utype, count, emp.units[utype], emp.gold, emp.food)


def apply_raid(emp, target, garrison):
    power = attack_power(emp)
    emp.raids += 1
    loot_gold = 0
    loot_wood = 0
    losses = 0
    if power > garrison:
        result = "WIN"
        loot_gold = garrison * 4
        loot_wood = garrison * 2
        losses = garrison // 4
        emp.wins += 1
    elif power == garrison:
        result = "DRAW"
        losses = 1
    else:
        result = "LOSS"
        losses = garrison // 2 + 1
    lost = remove_units(emp, losses)
    emp.gold += loot_gold
    emp.wood += loot_wood
    return "RAID %s %s loot=%d loot=%d lost=%d" % (
        target, result, loot_gold, loot_wood, lost)


def apply_tick(emp, ticks):
    deserters = 0
    for _ in range(ticks):
        emp.turn += 1
        for key in store.BUILDING_ORDER:
            yield_gold, yield_food, yield_wood = store.BUILDING_YIELD[key]
            emp.gold += yield_gold * emp.buildings[key]
            emp.food += yield_food * emp.buildings[key]
            emp.wood += yield_wood * emp.buildings[key]
        emp.food -= upkeep_value(emp)
        if emp.food < 0:
            emp.food = 0
            gone = remove_units(emp, 1)
            if gone > 0:
                deserters += 1
                emp.deserters += 1
    return "TICK %d turn=%d gold=%d food=%d wood=%d deserters=%d" % (
        ticks, emp.turn, emp.gold, emp.food, emp.wood, deserters)
