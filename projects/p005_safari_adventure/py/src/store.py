MAX_ANIMALS = 64
MAX_HISTORY = 128


def new_engine():
    return {
        "initialized": False,
        "terrain": "savanna",
        "day": 0,
        "water": 0,
        "supplies": 0,
        "animals": {},
        "history": [],
    }


def reset_state(engine):
    engine["initialized"] = False
    engine["terrain"] = "savanna"
    engine["day"] = 0
    engine["water"] = 0
    engine["supplies"] = 0
    engine["animals"] = {}
    engine["history"] = []


def animal_count(engine):
    return len(engine["animals"])


def find_animal(engine, animal_id):
    return engine["animals"].get(animal_id)


def add_animal(engine, animal):
    engine["animals"][animal["id"]] = animal


def remove_animal(engine, animal_id):
    if animal_id in engine["animals"]:
        del engine["animals"][animal_id]
        return True
    return False


def sorted_animals(engine):
    return [engine["animals"][key] for key in sorted(engine["animals"].keys())]


def tracked_count(engine):
    total = 0
    for animal in engine["animals"].values():
        if animal["tracked"]:
            total += 1
    return total


def total_score(engine):
    total = 0
    for animal in engine["animals"].values():
        total += animal["score"]
    return total


def clone_snapshot(engine):
    animals = {}
    for key, animal in engine["animals"].items():
        animals[key] = dict(animal)
    return {
        "terrain": engine["terrain"],
        "day": engine["day"],
        "water": engine["water"],
        "supplies": engine["supplies"],
        "animals": animals,
    }


def restore_snapshot(engine, snap):
    engine["terrain"] = snap["terrain"]
    engine["day"] = snap["day"]
    engine["water"] = snap["water"]
    engine["supplies"] = snap["supplies"]
    engine["animals"] = snap["animals"]
    engine["initialized"] = True
