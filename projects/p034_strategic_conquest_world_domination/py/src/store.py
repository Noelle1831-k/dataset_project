"""World definitions, indexed lookup, and faction bookkeeping."""

import copy

OWNERS = ("P1", "A1", "A2")

BASE_REGIONS = [
    {"id": 1, "name": "Aegean", "terrain": "PLAIN", "owner": "P1", "troops": 28, "defense": 8, "income": 12, "neighbors": [2, 3]},
    {"id": 2, "name": "Balkan", "terrain": "FOREST", "owner": "P1", "troops": 21, "defense": 10, "income": 10, "neighbors": [1, 3, 4]},
    {"id": 3, "name": "Anatolia", "terrain": "MOUNTAIN", "owner": "A1", "troops": 35, "defense": 16, "income": 14, "neighbors": [1, 2, 4, 5]},
    {"id": 4, "name": "Levant", "terrain": "COAST", "owner": "A1", "troops": 24, "defense": 9, "income": 11, "neighbors": [2, 3, 5, 6]},
    {"id": 5, "name": "Mesopotamia", "terrain": "PLAIN", "owner": "A2", "troops": 31, "defense": 7, "income": 16, "neighbors": [3, 4, 6, 7]},
    {"id": 6, "name": "Arabia", "terrain": "FOREST", "owner": "A2", "troops": 18, "defense": 12, "income": 9, "neighbors": [4, 5, 7]},
    {"id": 7, "name": "Nile", "terrain": "COAST", "owner": "P1", "troops": 26, "defense": 11, "income": 13, "neighbors": [5, 6]},
]


def terrain_bonus(name):
    if name == "MOUNTAIN":
        return 5
    if name == "FOREST":
        return 3
    if name == "COAST":
        return 2
    if name == "PLAIN":
        return 1
    return 0


def make_regions():
    regions = []
    for source in BASE_REGIONS:
        region = dict(source)
        region["neighbors"] = list(source["neighbors"])
        regions.append(region)
    return regions


def new_game(scenario):
    regions = make_regions()
    gold = {"P1": 240, "A1": 180, "A2": 160}
    if scenario == 2:
        gold["P1"] = 265
        for region in regions:
            region["troops"] += 5 if region["owner"] == "P1" else 4
    elif scenario == 3:
        gold["P1"] = 190
        for region in regions:
            region["income"] += 2
            if region["owner"] == "P1":
                region["defense"] += 2
    factions = [{"name": name, "gold": gold[name], "territories": 0, "troops": 0, "income": 0} for name in OWNERS]
    game = {"scenario": scenario, "turn": 1, "max_turns": 20, "regions": regions, "factions": factions}
    recount(game)
    return game


def clone_game(game):
    return copy.deepcopy(game)


def find_region(game, region_id):
    for region in game["regions"]:
        if region["id"] == region_id:
            return region
    return None


def get_faction(game, name):
    for faction in game["factions"]:
        if faction["name"] == name:
            return faction
    return None


def neighbor_ids(game, region_id):
    region = find_region(game, region_id)
    return list(region["neighbors"]) if region is not None else []


def recount(game):
    for faction in game["factions"]:
        faction["territories"] = 0
        faction["troops"] = 0
        faction["income"] = 0
    for region in game["regions"]:
        faction = get_faction(game, region["owner"])
        if faction is not None:
            faction["territories"] += 1
            faction["troops"] += region["troops"]
            faction["income"] += region["income"]
