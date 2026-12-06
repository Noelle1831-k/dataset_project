from parser import TERRAIN_FACTOR, in_range, parse_int, valid_terrain, valid_word
from store import add_animal, animal_count, find_animal, remove_animal, reset_state
from history import push_snapshot


def cmd_init(engine, tokens):
    if len(tokens) != 4:
        return "ERR SYNTAX"
    terrain = tokens[1]
    if not valid_terrain(terrain):
        return "ERR TERRAIN"
    water = parse_int(tokens[2])
    supplies = parse_int(tokens[3])
    if water is None or supplies is None:
        return "ERR SYNTAX"
    if not in_range(water, 0, 100000) or not in_range(supplies, 0, 100000):
        return "ERR RANGE"
    reset_state(engine)
    engine["initialized"] = True
    engine["terrain"] = terrain
    engine["water"] = water
    engine["supplies"] = supplies
    return f"OK INIT {terrain} day=0 water={water} supplies={supplies}"


def cmd_add(engine, tokens):
    if len(tokens) != 6:
        return "ERR SYNTAX"
    if not engine["initialized"]:
        return "ERR STATE"
    animal_id = tokens[1]
    if not valid_word(animal_id, 16, True):
        return "ERR ID"
    if find_animal(engine, animal_id) is not None:
        return "ERR DUP_ID"
    species = tokens[2]
    if not valid_word(species, 24, False):
        return "ERR SPECIES"
    habitat = tokens[3]
    if not valid_terrain(habitat):
        return "ERR TERRAIN"
    rarity = parse_int(tokens[4])
    points = parse_int(tokens[5])
    if rarity is None or points is None:
        return "ERR SYNTAX"
    if not in_range(rarity, 1, 5) or not in_range(points, 1, 1000):
        return "ERR RANGE"
    if animal_count(engine) >= 64:
        return "ERR CAPACITY"
    push_snapshot(engine)
    animal = {
        "id": animal_id,
        "species": species,
        "habitat": habitat,
        "rarity": rarity,
        "points": points,
        "tracked": 0,
        "distance": 0,
        "photos": 0,
        "best_quality": 0,
        "score": points,
    }
    add_animal(engine, animal)
    return f"OK ADD id={animal_id} animals={animal_count(engine)}"


def cmd_track(engine, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    if not engine["initialized"]:
        return "ERR STATE"
    animal = find_animal(engine, tokens[1])
    if animal is None:
        return "ERR NOT_FOUND"
    distance = parse_int(tokens[2])
    if distance is None:
        return "ERR SYNTAX"
    if not in_range(distance, 1, 500):
        return "ERR RANGE"
    water_cost = distance * TERRAIN_FACTOR[engine["terrain"]]
    if engine["water"] < water_cost or engine["supplies"] < 1:
        return "ERR RESOURCE"
    push_snapshot(engine)
    engine["water"] -= water_cost
    engine["supplies"] -= 1
    engine["day"] += 1
    animal["tracked"] = 1
    animal["distance"] += distance
    gain = distance // 2 + animal["rarity"]
    animal["score"] += gain
    return f"OK TRACK id={animal['id']} gain={gain} water={engine['water']} supplies={engine['supplies']} score={animal['score']}"


def cmd_photo(engine, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    if not engine["initialized"]:
        return "ERR STATE"
    animal = find_animal(engine, tokens[1])
    if animal is None:
        return "ERR NOT_FOUND"
    if not animal["tracked"]:
        return "ERR UNTRACKED"
    quality = parse_int(tokens[2])
    if quality is None:
        return "ERR SYNTAX"
    if not in_range(quality, 1, 10):
        return "ERR RANGE"
    if engine["supplies"] < quality or engine["water"] < 2:
        return "ERR RESOURCE"
    push_snapshot(engine)
    engine["supplies"] -= quality
    engine["water"] -= 2
    engine["day"] += 1
    animal["photos"] += 1
    if quality > animal["best_quality"]:
        animal["best_quality"] = quality
    gain = (animal["points"] * quality) // (animal["rarity"] + 1) + quality * animal["rarity"]
    animal["score"] += gain
    return f"OK PHOTO id={animal['id']} quality={quality} gain={gain} supplies={engine['supplies']} photos={animal['photos']} score={animal['score']}"


def cmd_remove(engine, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    if not engine["initialized"]:
        return "ERR STATE"
    animal = find_animal(engine, tokens[1])
    if animal is None:
        return "ERR NOT_FOUND"
    push_snapshot(engine)
    remove_animal(engine, tokens[1])
    engine["day"] += 1
    return f"OK REMOVE id={tokens[1]} animals={animal_count(engine)}"
