"""World container, car factory and lookup/index helpers."""

MAX_CARS = 32
MAX_HISTORY = 200


def make_car(cid, name, grip, power):
    return {
        "id": cid,
        "name": name,
        "grip": grip,
        "power": power,
        "score": 0,
        "combo": 0,
        "state": "READY",
        "drifts": 0,
        "spins": 0,
    }


def make_world():
    return {
        "init": False,
        "tick": 0,
        "cars": [],
        "history": [],
        "seed_grip": 50,
        "seed_power": 50,
    }


def reset_world(world, grip, power):
    world["init"] = True
    world["tick"] = 0
    world["cars"] = []
    world["history"] = []
    world["seed_grip"] = grip
    world["seed_power"] = power


def find_car(world, cid):
    for idx in range(len(world["cars"])):
        if world["cars"][idx]["id"] == cid:
            return idx
    return -1


def car_count(world):
    return len(world["cars"])


def is_full(world):
    return len(world["cars"]) >= MAX_CARS


def clone_cars(cars):
    out = []
    for car in cars:
        out.append(dict(car))
    return out
