"""State transitions: rescue, care, habitat move and release."""

import parser
import store
import history

SPECIES = parser.SPECIES
ZONES = parser.ZONES


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def rescue(state, tokens):
    if len(tokens) != 5 and len(tokens) != 6:
        return "ERR ARGS"
    animal_id = tokens[1]
    if not parser.valid_id(animal_id):
        return "ERR ARGS"
    species = parser.parse_species(tokens[2])
    if species is None:
        return "ERR SPECIES"
    age = parser.parse_range(tokens[3], 0, 40)
    health = parser.parse_range(tokens[4], 0, 100)
    if age is None or health is None:
        return "ERR RANGE"
    zone = "A"
    if len(tokens) == 6:
        zone = parser.parse_zone(tokens[5])
        if zone is None:
            return "ERR ZONE"
    if store.find_index(state, animal_id) >= 0:
        return "ERR EXISTS"
    if store.count_animals(state) >= state["capacity"]:
        return "ERR FULL"
    history.record(state, "RESCUE " + animal_id)
    animal = {
        "id": animal_id,
        "species": species,
        "age": age,
        "health": health,
        "food": 0,
        "zone": zone,
    }
    store.add_animal(state, animal)
    state["steps"] += 1
    return "OK RESCUE " + animal_id


def care(state, tokens):
    if len(tokens) != 4:
        return "ERR ARGS"
    animal_id = tokens[1]
    if not parser.valid_id(animal_id):
        return "ERR ARGS"
    delta = parser.parse_range(tokens[2], -50, 50)
    units = parser.parse_range(tokens[3], 0, 100)
    if delta is None or units is None:
        return "ERR RANGE"
    animal = store.find_animal(state, animal_id)
    if animal is None:
        return "ERR NO_ANIMAL"
    if units > state["food"]:
        return "ERR NO_FOOD"
    history.record(state, "CARE " + animal_id)
    animal["health"] = clamp(animal["health"] + delta, 0, 100)
    animal["food"] = clamp(animal["food"] + units, 0, 100)
    state["food"] -= units
    state["steps"] += 1
    return "OK CARE " + animal_id + " " + str(animal["health"]) + " " + str(state["food"])


def move(state, tokens):
    if len(tokens) != 3:
        return "ERR ARGS"
    animal_id = tokens[1]
    if not parser.valid_id(animal_id):
        return "ERR ARGS"
    zone = parser.parse_zone(tokens[2])
    if zone is None:
        return "ERR ZONE"
    animal = store.find_animal(state, animal_id)
    if animal is None:
        return "ERR NO_ANIMAL"
    history.record(state, "MOVE " + animal_id)
    animal["zone"] = zone
    state["steps"] += 1
    return "OK MOVE " + animal_id + " " + zone


def release(state, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    animal_id = tokens[1]
    if not parser.valid_id(animal_id):
        return "ERR ARGS"
    animal = store.find_animal(state, animal_id)
    if animal is None:
        return "ERR NO_ANIMAL"
    history.record(state, "RELEASE " + animal_id)
    store.remove_animal(state, store.find_index(state, animal_id))
    state["released"] += 1
    state["steps"] += 1
    return "OK RELEASE " + animal_id + " " + animal["species"]
