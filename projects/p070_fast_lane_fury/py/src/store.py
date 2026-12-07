"""In-memory car registry, result ledger and deterministic track profiles."""

MAX_CARS = 200
MAX_RESULTS = 5000
HASH_MOD = 1000003


def fold_code(text):
    acc = 0
    for ch in text:
        acc = (acc * 31 + ord(ch)) % HASH_MOD
    return acc


def new_state():
    return {"cars": [], "results": [], "seq": 0}


def find_car(state, cid):
    for car in state["cars"]:
        if car["id"] == cid:
            return car
    return None


def car_index(state, cid):
    idx = 0
    while idx < len(state["cars"]):
        if state["cars"][idx]["id"] == cid:
            return idx
        idx += 1
    return -1


def clone_state(state):
    cars = []
    for car in state["cars"]:
        cars.append(dict(car))
    results = []
    for res in state["results"]:
        results.append(dict(res))
    return {"cars": cars, "results": results, "seq": state["seq"]}


def track_profile(code):
    h = fold_code(code)
    laps = 2 + h % 3
    length_m = 2000 + ((h // 3) % 6) * 500
    turns = 4 + ((h // 7) % 5)
    surface_bp = 900 + ((h // 11) % 101)
    return {"laps": laps, "length_m": length_m, "turns": turns,
            "surface_bp": surface_bp}
