"""State transitions: car creation, drift resolution and tick advancement."""

from store import find_car, is_full, make_car

VALID_TIERS = (1, 2, 3, 4)
SPIN_QUALITY = 20
CLEAN_QUALITY = 90
COMBO_BOOST = 3


def add_car(world, cid, name, grip, power):
    if find_car(world, cid) >= 0:
        return "DUP_ID"
    if is_full(world):
        return "CAPACITY"
    world["cars"].append(make_car(cid, name, grip, power))
    return None


def base_gain(car, tier, quality):
    raw = tier * quality * (car["grip"] + car["power"])
    return raw // 100


def apply_drift(world, car, tier, quality):
    gain = base_gain(car, tier, quality)
    if car["combo"] >= COMBO_BOOST:
        gain = gain * 2
    car["drifts"] += 1
    if quality < SPIN_QUALITY:
        gain = gain // 2
        car["combo"] = 0
        car["state"] = "SPIN"
        car["spins"] += 1
    else:
        car["combo"] += 1
        car["state"] = "DRIFT"
        if quality >= CLEAN_QUALITY:
            gain = gain + tier * 5
    car["score"] += gain
    return gain


def advance_tick(world):
    world["tick"] += 1
    for car in world["cars"]:
        if car["state"] == "SPIN":
            car["state"] = "READY"
            continue
        if car["combo"] > 0:
            car["combo"] -= 1
        if car["combo"] == 0 and car["state"] == "DRIFT":
            car["state"] = "READY"
    return world["tick"]


def step_world(world, n):
    for _ in range(n):
        advance_tick(world)
    return world["tick"]
