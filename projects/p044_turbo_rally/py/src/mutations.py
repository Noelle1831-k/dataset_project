"""State transitions: stage setup, garage edits and segment simulation."""

from parser import (SURFACES, WEATHERS, TIRES, parse_int, parse_word,
                    parse_count, in_range, lookup, clamp)
from store import seed_hash

ERR_ARGS = "ERR ARGS"
ERR_CMD = "ERR CMD"
ERR_NUM = "ERR NUM"
ERR_ID = "ERR ID"
ERR_RANGE = "ERR RANGE"
ERR_TIRE = "ERR TIRE"
ERR_STATE = "ERR STATE"
ERR_DUP = "ERR DUP"
ERR_FULL = "ERR FULL"
ERR_NOENT = "ERR NOENT"
ERR_RETIRED = "ERR RETIRED"
ERR_FINISHED = "ERR FINISHED"
ERR_EMPTY = "ERR EMPTY"
ERR_SURFACE = "ERR SURFACE"
ERR_WEATHER = "ERR WEATHER"

READY = 0
RACING = 1
FINISHED = 2
RETIRED = 3

GRIP_BASE = (95, 78, 65)
GRIP_WEATHER = (0, 8, 18)
GRIP_TIRE = (6, 0, -5)
SURF_PCT = (100, 92, 80)
WX_PCT = (100, 90, 78)
TIRE_PCT = (104, 100, 96)
SURF_HAZARD = (8, 18, 25)
WX_HAZARD = (0, 5, 12)


def grip_for(store, tire):
    """Traction ceiling for the current stage and the chosen tyre."""
    value = GRIP_BASE[store.surface] - GRIP_WEATHER[store.weather] + GRIP_TIRE[tire]
    return clamp(value, 20, 100)


def hazard_rate(store):
    return SURF_HAZARD[store.surface] + WX_HAZARD[store.weather]


def lcg_next(seed):
    """Deterministic 31-bit linear congruential step."""
    return (seed * 16807 + 11) % 2147483647


def segment_seed(store, vid, number):
    h = seed_hash(vid)
    return (h + store.stage_seed() + number * 7919) % 2147483647


def base_speed(power, mass):
    value = (power * 100) // mass
    if value < 1:
        return 1
    return value


def do_init(store, tokens):
    if not parse_count(tokens, 4, 4):
        return ([ERR_ARGS], False)
    surface = lookup(SURFACES, tokens[1])
    if surface < 0:
        return ([ERR_SURFACE], False)
    weather = lookup(WEATHERS, tokens[2])
    if weather < 0:
        return ([ERR_WEATHER], False)
    length, ok = parse_int(tokens[3])
    if not ok:
        return ([ERR_NUM], False)
    if not in_range(length, 100, 100000):
        return ([ERR_RANGE], False)
    store.reset()
    store.initialized = True
    store.surface = surface
    store.weather = weather
    store.length = length
    line = "OK INIT %s %s %d" % (SURFACES[surface], WEATHERS[weather], length)
    return ([line], True)


def do_add(store, tokens):
    if not parse_count(tokens, 6, 6):
        return ([ERR_ARGS], False)
    if not store.initialized:
        return ([ERR_STATE], False)
    if not parse_word(tokens[1], 16) or not parse_word(tokens[2], 20):
        return ([ERR_ID], False)
    power, ok1 = parse_int(tokens[3])
    mass, ok2 = parse_int(tokens[4])
    if not ok1 or not ok2:
        return ([ERR_NUM], False)
    tire = lookup(TIRES, tokens[5])
    if tire < 0:
        return ([ERR_TIRE], False)
    if not in_range(power, 50, 900) or not in_range(mass, 500, 2500):
        return ([ERR_RANGE], False)
    if store.find(tokens[1]) >= 0:
        return ([ERR_DUP], False)
    vehicle = {
        "vid": tokens[1],
        "name": tokens[2],
        "power": power,
        "mass": mass,
        "tire": tire,
        "damage": 0,
        "done": 0,
        "total_ms": 0,
        "status": READY,
    }
    if not store.add(vehicle):
        return ([ERR_FULL], False)
    return (["OK ADD " + tokens[1]], True)


def do_del(store, tokens):
    if not parse_count(tokens, 2, 2):
        return ([ERR_ARGS], False)
    if not store.remove(tokens[1]):
        return ([ERR_NOENT], False)
    return (["OK DEL " + tokens[1]], True)


def do_run(store, tokens):
    if not parse_count(tokens, 4, 4):
        return ([ERR_ARGS], False)
    throttle, ok1 = parse_int(tokens[2])
    segments, ok2 = parse_int(tokens[3])
    if not ok1 or not ok2:
        return ([ERR_NUM], False)
    if not store.initialized:
        return ([ERR_STATE], False)
    index = store.find(tokens[1])
    if index < 0:
        return ([ERR_NOENT], False)
    if not in_range(throttle, 0, 100) or not in_range(segments, 1, 20):
        return ([ERR_RANGE], False)
    vehicle = store.vehicles[index]
    if vehicle["status"] == RETIRED:
        return ([ERR_RETIRED], False)
    if vehicle["status"] == FINISHED:
        return ([ERR_FINISHED], False)
    remaining = store.segments_cap() - vehicle["done"]
    if remaining <= 0:
        return ([ERR_FINISHED], False)
    if segments > remaining:
        return ([ERR_RANGE], False)
    grip = grip_for(store, vehicle["tire"])
    hazard = hazard_rate(store)
    v_base = base_speed(vehicle["power"], vehicle["mass"])
    eff = throttle if throttle < grip else grip
    wheelspin = throttle - grip if throttle > grip else 0
    before_ms = vehicle["total_ms"]
    ran = 0
    while ran < segments:
        number = vehicle["done"] + ran + 1
        s0 = segment_seed(store, vehicle["vid"], number)
        r0 = lcg_next(s0)
        vary = 100 - r0 % 11
        num = v_base * SURF_PCT[store.surface] * WX_PCT[store.weather]
        num = num * TIRE_PCT[vehicle["tire"]] * eff * vary
        speed = num // 10000000000
        if speed < 1:
            speed = 1
        dt = 100000 // speed
        dmg = wheelspin // 8
        r1 = lcg_next(r0)
        if r1 % 100 < hazard:
            r2 = lcg_next(r1)
            dt += 200 + r2 % 1301
            r3 = lcg_next(r2)
            dmg += 5 + r3 % 15
        vehicle["total_ms"] += dt
        vehicle["damage"] += dmg
        ran += 1
        if vehicle["damage"] >= 100:
            vehicle["damage"] = 100
            vehicle["status"] = RETIRED
            break
    vehicle["done"] += ran
    if vehicle["status"] == READY:
        vehicle["status"] = RACING
    lines = ["OK RUN %s %d %d %d %d" % (vehicle["vid"], ran,
                                        vehicle["total_ms"] - before_ms,
                                        vehicle["damage"], vehicle["total_ms"])]
    if vehicle["status"] == RETIRED:
        lines.append("RETIRE %s %d" % (vehicle["vid"], vehicle["total_ms"]))
    elif vehicle["done"] >= store.segments_cap():
        vehicle["status"] = FINISHED
        lines.append("FINISH %s %d" % (vehicle["vid"], vehicle["total_ms"]))
    return (lines, True)
