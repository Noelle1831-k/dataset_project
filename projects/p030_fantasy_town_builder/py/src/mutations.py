"""State-changing town operations with atomic validation."""
import analytics
import store

OK = 0
ERR_ARG = 1
ERR_TYPE = 2
ERR_SLOT = 3
ERR_DUP = 4
ERR_RESOURCE = 5
ERR_NOTFOUND = 6
ERR_MAXLEVEL = 7
ERR_LIMIT = 8


def build(town, building_id, type_key, slot):
    if building_id <= 0 or building_id > 999999:
        return ERR_ARG
    index = store.type_index(type_key)
    if index < 0:
        return ERR_TYPE
    if slot < 1 or slot > store.MAX_SLOTS:
        return ERR_SLOT
    if store.find_by_id(town, building_id) is not None:
        return ERR_DUP
    if store.find_by_slot(town, slot) is not None:
        return ERR_DUP
    info = store.type_info(index)
    if not store.affordability(town, info["gold"], info["wood"], info["mana"]):
        return ERR_RESOURCE
    town.gold -= info["gold"]
    town.wood -= info["wood"]
    town.mana -= info["mana"]
    town.buildings.append({"id": building_id, "type": type_key,
                           "slot": slot, "level": 1})
    town.buildings.sort(key=lambda item: item["id"])
    return OK


def upgrade(town, building_id):
    item = store.find_by_id(town, building_id)
    if item is None:
        return ERR_NOTFOUND
    if item["level"] >= store.MAX_LEVEL:
        return ERR_MAXLEVEL
    info = store.type_info(item["type"])
    factor = item["level"] + 1
    gold, wood, mana = store.scale_cost(info, factor)
    if not store.affordability(town, gold, wood, mana):
        return ERR_RESOURCE
    town.gold -= gold
    town.wood -= wood
    town.mana -= mana
    item["level"] += 1
    return OK


def demolish(town, building_id):
    item = store.find_by_id(town, building_id)
    if item is None:
        return ERR_NOTFOUND, 0
    gold, wood, mana = store.total_spent(town, item)
    refund_gold = gold // 2
    refund_wood = wood // 2
    refund_mana = mana // 2
    town.buildings.remove(item)
    town.gold += refund_gold
    town.wood += refund_wood
    town.mana += refund_mana
    return OK, refund_gold + refund_wood + refund_mana


def tick(town, turns):
    if turns <= 0 or turns > 1000:
        return ERR_ARG, None
    if town.turn + turns > town.max_turn:
        return ERR_LIMIT, None
    trial = town.clone()
    for _ in range(turns):
        trial.happiness = analytics.happiness_value(trial)
        if trial.happiness >= 60 and trial.population < store.capacity(trial):
            trial.population += 1
        elif trial.happiness < 40 and trial.population > 1:
            trial.population -= 1
        trial.happiness = analytics.happiness_value(trial)
        upkeep = sum(item["level"] for item in trial.buildings)
        if trial.wood < upkeep:
            return ERR_RESOURCE, None
        gross_gold = 0
        gross_mana = 0
        for item in trial.buildings:
            info = store.type_info(item["type"])
            gross_gold += info["out_gold"] * item["level"]
            gross_mana += info["out_mana"] * item["level"]
        multiplier = 50 + trial.happiness
        trial.gold += gross_gold * multiplier // 100
        trial.mana += gross_mana
        trial.wood -= upkeep
        trial.turn += 1
        if trial.population > trial.peak_pop:
            trial.peak_pop = trial.population
    town.gold = trial.gold
    town.wood = trial.wood
    town.mana = trial.mana
    town.turn = trial.turn
    town.population = trial.population
    town.happiness = trial.happiness
    town.peak_pop = trial.peak_pop
    return OK, trial
