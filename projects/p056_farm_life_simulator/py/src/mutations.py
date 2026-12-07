from analytics import market_price
from parser import ANIMALS, CROPS, GOODS, WEATHERS
from store import (
    ANIMAL_COST, ANIMAL_INTERVAL, ANIMAL_MATURE, ANIMAL_PRODUCT, ANIMAL_RATE,
    CROP_COST, CROP_GROW, CROP_YIELD, MAX_ENERGY, Farm,
)


def plant(farm, kind, qty):
    if qty <= 0:
        return False, "ERR ARGS"
    if not farm.crop_capacity():
        return False, "ERR CAPACITY"
    cost = CROP_COST[kind] * qty
    if farm.cash < cost:
        return False, "ERR CASH"
    if farm.energy < qty:
        return False, "ERR ENERGY"
    farm.cash -= cost
    farm.energy -= qty
    crop = {"id": farm.next_crop_id, "kind": kind, "qty": qty, "age": 0}
    farm.next_crop_id += 1
    farm.crops.append(crop)
    return True, "OK PLANT id=%d kind=%s qty=%d age=0" % (crop["id"], CROPS[kind], qty)


def step(farm, days):
    if days <= 0 or days > 60:
        return False, "ERR ARGS"
    produced = [0, 0, 0]
    for _ in range(days):
        farm.day += 1
        farm.energy = min(MAX_ENERGY, farm.energy + 3)
        if farm.day % 30 == 0:
            farm.season = (farm.season + 1) % 4
        weather_idx = farm.day % len(WEATHERS)
        growth = 0
        if weather_idx == 0 or weather_idx == 1:
            growth = 1
        elif weather_idx == 2:
            growth = 2
        for crop in farm.crops:
            crop["age"] = min(CROP_GROW[crop["kind"]], crop["age"] + growth)
        for animal in farm.animals:
            animal["age"] += 1
            kind = animal["kind"]
            if animal["age"] >= ANIMAL_MATURE[kind]:
                if animal["age"] % ANIMAL_INTERVAL[kind] == 0:
                    units = ANIMAL_RATE[kind] * animal["qty"]
                    good = ANIMAL_PRODUCT[kind]
                    farm.stock[good] += units
                    produced[good - 3] += units
    matured = 0
    for crop in farm.crops:
        if crop["age"] >= CROP_GROW[crop["kind"]]:
            matured += 1
    weather = WEATHERS[farm.day % len(WEATHERS)]
    from parser import SEASONS
    season_name = SEASONS[farm.season]
    lines = [
        "OK STEP days=%d day=%d weather=%s season=%s" % (
            days, farm.day, weather, season_name),
        "GROWTH crops=%d matured=%d" % (len(farm.crops), matured),
        "PRODUCE EGG=%d MILK=%d WOOL=%d" % (produced[0], produced[1], produced[2]),
    ]
    return True, "\n".join(lines)


def harvest(farm, crop_id):
    found = -1
    for i in range(len(farm.crops)):
        if farm.crops[i]["id"] == crop_id:
            found = i
            break
    if found < 0:
        return False, "ERR NOT_FOUND"
    crop = farm.crops[found]
    kind = crop["kind"]
    if crop["age"] < CROP_GROW[kind]:
        return False, "ERR NOT_READY"
    units = crop["qty"] * CROP_YIELD[kind]
    farm.stock[kind] += units
    farm.total_harvested += units
    gain = crop["qty"] * 2
    farm.xp += gain
    del farm.crops[found]
    return True, "OK HARVEST id=%d %s=%d xp=%d" % (crop_id, GOODS[kind], units, gain)


def buy(farm, kind, qty):
    if qty <= 0:
        return False, "ERR ARGS"
    if not farm.animal_capacity():
        return False, "ERR CAPACITY"
    cost = ANIMAL_COST[kind] * qty
    if farm.cash < cost:
        return False, "ERR CASH"
    farm.cash -= cost
    animal = {"id": farm.next_animal_id, "kind": kind, "qty": qty, "age": 0}
    farm.next_animal_id += 1
    farm.animals.append(animal)
    return True, "OK BUY id=%d kind=%s qty=%d" % (animal["id"], ANIMALS[kind], qty)


def sell(farm, good, qty):
    if qty <= 0:
        return False, "ERR ARGS"
    if farm.stock[good] < qty:
        return False, "ERR STOCK"
    unit = market_price(farm, good)
    total = unit * qty
    farm.stock[good] -= qty
    farm.cash += total
    farm.total_sold += qty
    farm.total_earned += total
    farm.xp += total // 10
    return True, "OK SELL %s qty=%d price=%d total=%d cash=%d" % (
        GOODS[good], qty, unit, total, farm.cash)
