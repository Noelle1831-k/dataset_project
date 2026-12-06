"""State transitions for construction, recruitment, warfare and turns."""

from store import BUILD_COSTS, UNIT_COSTS, Kingdom


def _pay(kingdom, gold, wood):
    if kingdom.gold < gold or kingdom.wood < wood:
        return "ERR RESOURCE"
    kingdom.gold -= gold
    kingdom.wood -= wood
    return None


def add_kingdom(store, kid, name, terrain, gold, food, wood, army):
    if store.get(kid) is not None:
        return "ERR DUP"
    if min(gold, food, wood, army) < 0:
        return "ERR ARG"
    store.add(Kingdom(kid, name, terrain, gold, food, wood, army))
    return "OK ADD %s" % kid


def build(store, kid, kind, count):
    kingdom = store.get(kid)
    if kingdom is None:
        return "ERR NOTFOUND"
    if not kingdom.alive:
        return "ERR DEAD"
    if count < 1:
        return "ERR ARG"
    gold_cost, wood_cost = BUILD_COSTS[kind]
    gold_cost *= count
    wood_cost *= count
    failure = _pay(kingdom, gold_cost, wood_cost)
    if failure is not None:
        return failure
    if kind == "FARM":
        kingdom.farms += count
    elif kind == "MINE":
        kingdom.mines += count
    elif kind == "MILL":
        kingdom.mills += count
    else:
        kingdom.barracks += count
    return "OK BUILD %s %s %d" % (kid, kind, count)


def train(store, kid, unit, units):
    kingdom = store.get(kid)
    if kingdom is None:
        return "ERR NOTFOUND"
    if not kingdom.alive:
        return "ERR DEAD"
    if units < 1:
        return "ERR ARG"
    gold_cost, food_cost, wood_cost, strength = UNIT_COSTS[unit]
    gold_cost *= units
    food_cost *= units
    wood_cost *= units
    if kingdom.gold < gold_cost or kingdom.food < food_cost or kingdom.wood < wood_cost:
        return "ERR RESOURCE"
    kingdom.gold -= gold_cost
    kingdom.food -= food_cost
    kingdom.wood -= wood_cost
    kingdom.army += strength * units
    return "OK TRAIN %s %s %d" % (kid, unit, units)


def battle(store, attacker_id, defender_id, units):
    attacker = store.get(attacker_id)
    defender = store.get(defender_id)
    if attacker is None or defender is None:
        return "ERR NOTFOUND"
    if attacker_id == defender_id:
        return "ERR SELF"
    if not attacker.alive or not defender.alive:
        return "ERR DEAD"
    if units < 1:
        return "ERR ARG"
    if attacker.army < units:
        return "ERR ARMY"
    attack_power = (units * attacker.mods()[4]) // 10000
    defense_power = defender.defense()
    store.battles += 1
    if attack_power > defense_power:
        lost = (units * 3) // 10
        attacker.army -= lost if lost > 0 else 1
        defender.army = (defender.army * 7) // 10
        loot_gold = defender.gold * 2 // 10
        loot_food = defender.food * 2 // 10
        loot_wood = defender.wood * 2 // 10
        defender.gold -= loot_gold
        defender.food -= loot_food
        defender.wood -= loot_wood
        attacker.gold += loot_gold
        attacker.food += loot_food
        attacker.wood += loot_wood
        if defender.army <= 0:
            defender.alive = False
            attacker.prestige += 100
            store.conquests += 1
            verdict = "WIN CONQUER"
        else:
            verdict = "WIN"
        return "OK BATTLE %s %s %s %d %d" % (attacker_id, defender_id, verdict, attack_power, defense_power)
    attacker.army -= units if units <= attacker.army else attacker.army
    defender.army = (defender.army * 85) // 100
    return "OK BATTLE %s %s LOSE %d %d" % (attacker_id, defender_id, attack_power, defense_power)


def tick(store, turns):
    if turns < 1:
        return "ERR ARG"
    for _ in range(turns):
        for kid in store.all_ids():
            kingdom = store.get(kid)
            if not kingdom.alive:
                continue
            mods = kingdom.mods()
            kingdom.gold += (kingdom.mines * 5 + 2) * mods[1] // 10000
            kingdom.food += (kingdom.farms * 6 + 3) * mods[0] // 10000
            kingdom.wood += (kingdom.mills * 4 + 2) * mods[2] // 10000
            upkeep = kingdom.army // 3
            if kingdom.food >= upkeep:
                kingdom.food -= upkeep
                continue
            kingdom.food = 0
            kingdom.army = (kingdom.army * 9) // 10
        store.tick += 1
    return "OK TICK %d" % store.tick
