"""Validated state transitions for setup, tuning and race execution."""

import history
import parser
import store


def do_init(garage, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    track = parser.parse_track(tokens[1])
    if track is None:
        return "ERR BAD_TRACK"
    laps = parser.parse_int(tokens[2], 1, 50)
    if laps is None:
        return "ERR BAD_LAPS"
    garage["track"] = track
    garage["laps"] = laps
    garage["drivers"] = []
    garage["snapshots"] = []
    return "OK INIT %s %d" % (track, laps)


def do_add(garage, tokens):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    if garage["track"] is None:
        return "ERR NO_RACE"
    did = parser.parse_id(tokens[1], 16)
    if did is None:
        return "ERR BAD_ID"
    vehicle = parser.parse_vehicle(tokens[2])
    if vehicle is None:
        return "ERR BAD_VEHICLE"
    skill = parser.parse_int(tokens[3], 0, 100)
    if skill is None:
        return "ERR BAD_SKILL"
    consistency = parser.parse_int(tokens[4], 0, 100)
    if consistency is None:
        return "ERR BAD_CONSISTENCY"
    if store.find_driver(garage, did) is not None:
        return "ERR DUP_ID"
    if len(garage["drivers"]) >= store.MAX_DRIVERS:
        return "ERR CAPACITY"
    history.push(garage)
    garage["drivers"].append(
        store.new_driver(did, vehicle, skill, consistency))
    return "OK ADD %s %s" % (did, vehicle)


def do_tune(garage, tokens):
    if len(tokens) != 4:
        return "ERR SYNTAX"
    did = parser.parse_id(tokens[1], 16)
    if did is None:
        return "ERR BAD_ID"
    drv = store.find_driver(garage, did)
    if drv is None:
        return "ERR NOT_FOUND"
    skill = parser.parse_int(tokens[2], 0, 100)
    if skill is None:
        return "ERR BAD_SKILL"
    consistency = parser.parse_int(tokens[3], 0, 100)
    if consistency is None:
        return "ERR BAD_CONSISTENCY"
    history.push(garage)
    drv["skill"] = skill
    drv["consistency"] = consistency
    return "OK TUNE %s %d %d" % (did, skill, consistency)


def do_boost(garage, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    did = parser.parse_id(tokens[1], 16)
    if did is None:
        return "ERR BAD_ID"
    drv = store.find_driver(garage, did)
    if drv is None:
        return "ERR NOT_FOUND"
    amount = parser.parse_int(tokens[2], 1, 100)
    if amount is None:
        return "ERR BAD_AMOUNT"
    row = store.vehicle_row(drv["vehicle"])
    history.push(garage)
    total = drv["boost"] + amount
    if total > row["capacity"]:
        total = row["capacity"]
    drv["boost"] = total
    return "OK BOOST %s %d" % (did, total)


def simulate_laps(track, row, drv, laps):
    seed = 0
    for ch in drv["id"]:
        seed = (seed * 31 + ord(ch)) % 997
    energy = drv["boost"]
    total = 0
    best = store.NO_TIME
    clean = 0
    lap = 1
    while lap <= laps:
        lap_ms = track["base_ms"] + row["pace"] + (100 - drv["skill"]) * 3
        drift = (lap * 37 + seed) % (101 - drv["consistency"])
        lap_ms += drift * 2
        used = 0
        if energy >= 20 and lap % 2 == 1:
            energy -= 20
            used = 1
            lap_ms -= row["power"]
        if lap_ms < 60:
            lap_ms = 60
        hazard = (lap * 131 + seed * 7 + track["hazard_bp"]) % 1000
        if hazard < track["hazard_bp"] and used == 0:
            lap_ms += 80 + track["hazard_bp"] // 4
        else:
            clean += 1
        total += lap_ms
        if best < 0 or lap_ms < best:
            best = lap_ms
        lap += 1
    return total, best, clean, energy


def do_run(garage, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    did = parser.parse_id(tokens[1], 16)
    if did is None:
        return "ERR BAD_ID"
    if garage["track"] is None:
        return "ERR NO_RACE"
    drv = store.find_driver(garage, did)
    if drv is None:
        return "ERR NOT_FOUND"
    track = store.track_row(garage["track"])
    row = store.vehicle_row(drv["vehicle"])
    history.push(garage)
    total, best, clean, energy = simulate_laps(track, row, drv, garage["laps"])
    drv["boost"] = energy
    drv["runs"] += 1
    drv["clean_laps"] += clean
    if drv["best_total"] < 0 or total < drv["best_total"]:
        drv["best_total"] = total
    if drv["best_lap"] < 0 or best < drv["best_lap"]:
        drv["best_lap"] = best
    return "OK RUN %s %d %d %d" % (did, total, best, clean)


def do_drop(garage, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    did = parser.parse_id(tokens[1], 16)
    if did is None:
        return "ERR BAD_ID"
    if store.find_driver(garage, did) is None:
        return "ERR NOT_FOUND"
    history.push(garage)
    store.remove_driver(garage, did)
    return "OK DROP %s" % did
