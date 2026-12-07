"""State transitions: founding, construction, research, recruitment, war and ticks."""

from parser import (
    BUILDING_COSTS, BUILDING_NAMES, MAX_BUILDING, MAX_TECH, MAX_TURNS,
    RESOURCE_CAP, UNIT_COSTS, UNIT_NAMES, bump, err, int_in_range, keyword,
    valid_id,
)
from store import Kingdom


def cmd_init(store, hist, toks):
    if len(toks) != 6:
        return [err("BAD_SYNTAX")]
    kid = toks[1]
    if not valid_id(kid):
        return [err("BAD_ARG")]
    values = []
    for raw in toks[2:6]:
        status, amount = int_in_range(raw, 0, RESOURCE_CAP)
        if status != "OK":
            return [err(status)]
        values.append(amount)
    if store.has(kid):
        return [err("DUP_ID")]
    hist.push("INIT", store)
    store.add(Kingdom(kid, values[0], values[1], values[2], values[3]))
    return ["OK INIT " + kid]


def cmd_build(store, hist, toks):
    if len(toks) != 4:
        return [err("BAD_SYNTAX")]
    kid = toks[1]
    if not valid_id(kid):
        return [err("BAD_ARG")]
    realm = store.get(kid)
    if realm is None:
        return [err("NO_KINGDOM")]
    name = keyword(toks[2])
    if name not in BUILDING_NAMES:
        return [err("BAD_BUILDING")]
    status, qty = int_in_range(toks[3], 1, MAX_BUILDING)
    if status != "OK":
        return [err(status)]
    if realm.building_count(name) + qty > MAX_BUILDING:
        return [err("CAPACITY")]
    cost_gold, cost_wood, cost_stone = BUILDING_COSTS[name]
    need_gold = cost_gold * qty
    need_wood = cost_wood * qty
    need_stone = cost_stone * qty
    if realm.gold < need_gold or realm.wood < need_wood or realm.stone < need_stone:
        return [err("INSUFFICIENT")]
    hist.push("BUILD", store)
    realm.gold -= need_gold
    realm.wood -= need_wood
    realm.stone -= need_stone
    realm.add_building(name, qty)
    total = realm.building_count(name)
    return ["OK BUILD " + kid + " " + name + " " + str(total)
            + " gold=" + str(realm.gold)
            + " wood=" + str(realm.wood)
            + " stone=" + str(realm.stone)]


def cmd_research(store, hist, toks):
    if len(toks) != 3:
        return [err("BAD_SYNTAX")]
    kid = toks[1]
    if not valid_id(kid):
        return [err("BAD_ARG")]
    realm = store.get(kid)
    if realm is None:
        return [err("NO_KINGDOM")]
    tech = keyword(toks[2])
    if tech not in ("agriculture", "metallurgy", "logistics"):
        return [err("BAD_TECH")]
    if tech == "agriculture":
        level = realm.agriculture
    elif tech == "metallurgy":
        level = realm.metallurgy
    else:
        level = realm.logistics
    if level >= MAX_TECH:
        return [err("MAXED")]
    need_gold = 20 * (level + 1)
    need_stone = 10 * (level + 1)
    if realm.gold < need_gold or realm.stone < need_stone:
        return [err("INSUFFICIENT")]
    hist.push("RESEARCH", store)
    realm.gold -= need_gold
    realm.stone -= need_stone
    if tech == "agriculture":
        realm.agriculture += 1
    elif tech == "metallurgy":
        realm.metallurgy += 1
    else:
        realm.logistics += 1
    return ["OK RESEARCH " + kid + " " + tech + " level=" + str(level + 1)
            + " gold=" + str(realm.gold) + " stone=" + str(realm.stone)]


def cmd_recruit(store, hist, toks):
    if len(toks) != 4:
        return [err("BAD_SYNTAX")]
    kid = toks[1]
    if not valid_id(kid):
        return [err("BAD_ARG")]
    realm = store.get(kid)
    if realm is None:
        return [err("NO_KINGDOM")]
    name = keyword(toks[2])
    if name not in UNIT_NAMES:
        return [err("BAD_UNIT")]
    status, qty = int_in_range(toks[3], 1, 100)
    if status != "OK":
        return [err(status)]
    if name == "cavalry" and realm.barracks == 0:
        return [err("NO_BARRACKS")]
    if realm.army() + qty > realm.army_cap():
        return [err("CAPACITY")]
    cost_gold, cost_food, cost_wood = UNIT_COSTS[name]
    need_gold = cost_gold * qty
    need_food = cost_food * qty
    need_wood = cost_wood * qty
    if realm.gold < need_gold or realm.food < need_food or realm.wood < need_wood:
        return [err("INSUFFICIENT")]
    hist.push("RECRUIT", store)
    realm.gold -= need_gold
    realm.food -= need_food
    realm.wood -= need_wood
    realm.add_units(name, qty)
    return ["OK RECRUIT " + kid + " " + name + " " + str(qty)
            + " army=" + str(realm.army())
            + " gold=" + str(realm.gold)
            + " food=" + str(realm.food)
            + " wood=" + str(realm.wood)]


def battle_power(realm, infantry, archer, cavalry):
    base = 3 * infantry + 4 * archer + 6 * cavalry
    return base * (100 + 5 * realm.metallurgy) // 100


def defence_power(realm):
    base = (2 * realm.infantry + 3 * realm.archer + 5 * realm.cavalry
            + 4 * realm.walls + 2 * realm.territory)
    return base * (100 + 5 * realm.metallurgy) // 100


def cmd_attack(store, hist, toks):
    if len(toks) != 6:
        return [err("BAD_SYNTAX")]
    attacker_id = toks[1]
    defender_id = toks[2]
    attacker = store.get(attacker_id)
    defender = store.get(defender_id)
    if attacker is None or defender is None:
        return [err("NO_KINGDOM")]
    if attacker_id == defender_id:
        return [err("SAME_KINGDOM")]
    committed = []
    for raw in toks[3:6]:
        status, amount = int_in_range(raw, 0, 1000000)
        if status != "OK":
            return [err(status)]
        committed.append(amount)
    total = committed[0] + committed[1] + committed[2]
    if total < 1:
        return [err("BAD_ARG")]
    if (attacker.infantry < committed[0] or attacker.archer < committed[1]
            or attacker.cavalry < committed[2]):
        return [err("UNITS")]
    ap = battle_power(attacker, committed[0], committed[1], committed[2])
    dp = defence_power(defender)
    hist.push("ATTACK", store)
    attacker.infantry -= committed[0]
    attacker.archer -= committed[1]
    attacker.cavalry -= committed[2]
    captured = 0
    loot_gold = 0
    loot_food = 0
    if ap > dp:
        old_territory = defender.territory
        captured = ap // (dp + 1)
        if captured < 1:
            captured = 1
        if captured > old_territory - 1:
            captured = old_territory - 1
        defender.territory -= captured
        attacker.territory += captured
        loot_gold = defender.gold * captured // old_territory
        loot_food = defender.food * captured // old_territory
        defender.gold -= loot_gold
        defender.food -= loot_food
        attacker.gold = bump(attacker.gold, loot_gold)
        attacker.food = bump(attacker.food, loot_food)
        for name in ("infantry", "archer", "cavalry"):
            loss = defender.unit_count(name) * captured // old_territory
            defender.remove_units(name, loss)
    outcome = "WIN" if ap > dp else "LOSS"
    return ["BATTLE " + attacker_id + " " + defender_id + " " + outcome
            + " ap=" + str(ap) + " dp=" + str(dp)
            + " captured=" + str(captured)
            + " loot_gold=" + str(loot_gold)
            + " loot_food=" + str(loot_food)
            + " gold=" + str(attacker.gold) + " food=" + str(attacker.food)]


def cmd_tick(store, hist, toks):
    if len(toks) != 2:
        return [err("BAD_SYNTAX")]
    status, turns = int_in_range(toks[1], 1, MAX_TURNS)
    if status != "OK":
        return [err(status)]
    hist.push("TICK", store)
    lines = []
    starved = 0
    step = 0
    while step < turns:
        step += 1
        for realm in store.all():
            realm.turn += 1
            if realm.turn % 5 == 0 and realm.territory < 25:
                realm.territory += 1
            gain_gold = 2 + 2 * realm.mines + realm.metallurgy
            gain_food = 3 + 4 * realm.farms + 2 * realm.agriculture
            gain_wood = 2 + 3 * realm.lumberyards
            gain_stone = 1 + 2 * realm.mines
            realm.gold = bump(realm.gold, gain_gold)
            realm.food = bump(realm.food, gain_food)
            realm.wood = bump(realm.wood, gain_wood)
            realm.stone = bump(realm.stone, gain_stone)
            upkeep = realm.army() // 2
            if realm.food >= upkeep:
                realm.food -= upkeep
                continue
            shortage = upkeep - realm.food
            realm.food = 0
            target = shortage // 2 + 1
            lost = 0
            for name in ("cavalry", "archer", "infantry"):
                if lost >= target:
                    break
                take = target - lost
                if take > realm.unit_count(name):
                    take = realm.unit_count(name)
                lost += realm.remove_units(name, take)
            if lost > 0:
                starved += 1
                lines.append("FAMINE " + realm.kid + " lost=" + str(lost))
    gold_total = 0
    food_total = 0
    army_total = 0
    for realm in store.all():
        gold_total += realm.gold
        food_total += realm.food
        army_total += realm.army()
    lines.append("OK TICK " + str(turns) + " kingdoms=" + str(store.count())
                 + " starved=" + str(starved)
                 + " gold=" + str(gold_total)
                 + " food=" + str(food_total)
                 + " army=" + str(army_total))
    return lines
