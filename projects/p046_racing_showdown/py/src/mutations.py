"""State transitions: car registration, upgrades, race simulation and feats."""

from parser import parse_int, in_range, valid_feat, require_count
from store import build_car


def simulate(car, track_len, obstacles, powerups):
    """Deterministic integer tick simulation; returns (ticks, score, distance)."""
    power, grip, mass = car.effective()
    base = 40 + power * 3 - mass
    target = track_len * 100
    dist = 0
    ticks = 0
    while dist < target:
        ticks += 1
        gain = base + (grip % 7)
        if obstacles >= 2 and ticks % obstacles == 0:
            gain -= (ticks // obstacles) + obstacles
        if powerups >= 2 and ticks % powerups == 0:
            gain += grip + 2
        if gain < 1:
            gain = 1
        dist += gain
    score = 10000 - ticks * 7 + (track_len // 10)
    if score < 0:
        score = 0
    return (ticks, score, dist)


def cmd_car(garage, args):
    car, code = build_car(args)
    if code is not None:
        return ("ERR " + code, None)
    if garage.get(car.cid) is not None:
        return ("ERR DUP_CAR", None)
    garage.insert(car)
    return ("OK CAR %s %s" % (car.cid, car.klass), {"action": "CAR", "id": car.cid})


def cmd_upgrade(garage, args):
    if not require_count(args, 2):
        return ("ERR BAD_ARG", None)
    delta = parse_int(args[1])
    if not in_range(delta, 1, 5):
        return ("ERR BAD_ARG", None)
    car = garage.get(args[0])
    if car is None:
        return ("ERR NO_CAR", None)
    if car.level + delta > 20:
        return ("ERR CAP", None)
    previous = car.level
    car.level = previous + delta
    record = {"action": "UPGRADE", "id": car.cid, "prev": previous}
    return ("OK UPGRADE %s %d" % (car.cid, car.level), record)


def cmd_race(garage, args):
    if not require_count(args, 4):
        return ("ERR BAD_ARG", None)
    track = parse_int(args[1])
    obstacles = parse_int(args[2])
    powerups = parse_int(args[3])
    if not in_range(track, 100, 2000):
        return ("ERR BAD_ARG", None)
    if not in_range(obstacles, 0, 40):
        return ("ERR BAD_ARG", None)
    if not in_range(powerups, 0, 40):
        return ("ERR BAD_ARG", None)
    car = garage.get(args[0])
    if car is None:
        return ("ERR NO_CAR", None)
    ticks, score, dist = simulate(car, track, obstacles, powerups)
    entry = {"id": car.cid, "time": ticks, "score": score, "dist": dist}
    garage.add_race(entry)
    text = "OK RACE %s time=%d score=%d dist=%d" % (car.cid, ticks, score, dist)
    return (text, {"action": "RACE"})


def cmd_feat(garage, args):
    if not require_count(args, 2):
        return ("ERR BAD_ARG", None)
    name = args[1]
    if not valid_feat(name):
        return ("ERR BAD_FEAT", None)
    car = garage.get(args[0])
    if car is None:
        return ("ERR NO_CAR", None)
    if car.slots >= 3:
        return ("ERR FEAT_CAP", None)
    old_power = car.power
    old_grip = car.grip
    old_slots = car.slots
    if name == "nitro":
        car.power = min(999, car.power + 2)
    elif name == "drift":
        car.grip = min(999, car.grip + 2)
    else:
        car.power = min(999, car.power + 1)
        car.grip = min(999, car.grip + 1)
    car.slots = old_slots + 1
    record = {
        "action": "FEAT",
        "id": car.cid,
        "power": old_power,
        "grip": old_grip,
        "slots": old_slots,
    }
    text = "OK FEAT %s %s slots=%d" % (car.cid, name, car.slots)
    return (text, record)
