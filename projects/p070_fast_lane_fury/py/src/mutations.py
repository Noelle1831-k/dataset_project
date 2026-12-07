"""State transitions: car lifecycle and deterministic race timing."""
from store import (MAX_CARS, MAX_RESULTS, car_index, find_car,
                   fold_code, track_profile)

FIELD_BOUNDS = {"speed": (50, 400), "grip": (10, 100),
                "reliability": (1, 100)}


def add_car(state, cid, name, speed, grip, rel):
    if len(state["cars"]) >= MAX_CARS:
        return "FULL"
    if find_car(state, cid) is not None:
        return "DUP_ID"
    state["cars"].append({"id": cid, "name": name, "speed": speed,
                          "grip": grip, "reliability": rel})
    return None


def update_car(state, cid, field, value):
    car = find_car(state, cid)
    if car is None:
        return "NOT_FOUND"
    bounds = FIELD_BOUNDS.get(field)
    if bounds is None:
        return "BAD_FIELD"
    if value < bounds[0] or value > bounds[1]:
        return "RANGE"
    car[field] = value
    return None


def delete_car(state, cid):
    idx = car_index(state, cid)
    if idx < 0:
        return "NOT_FOUND"
    del state["cars"][idx]
    return None


def race_time(track, car):
    prof = track_profile(track)
    straight = (prof["length_m"] * 3600) // car["speed"]
    turn = (prof["turns"] * 12000) // car["grip"]
    lap = ((straight + turn) * prof["surface_bp"]) // 1000
    risk = (fold_code(track) * 7 + fold_code(car["id"])) % 100
    penalty = 0
    if risk >= car["reliability"]:
        penalty = 1500 + (risk % 7) * 250
    return lap * prof["laps"] + penalty


def record_race(state, track, car):
    if len(state["results"]) >= MAX_RESULTS:
        return None
    total = race_time(track, car)
    state["seq"] += 1
    state["results"].append({"track": track, "car": car["id"],
                             "ms": total, "seq": state["seq"]})
    return total
