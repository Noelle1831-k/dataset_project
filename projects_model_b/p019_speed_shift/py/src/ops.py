"""Stateful racing operations: registration, race setup, shifts, undo."""

from lexer import is_valid_id, decode_bounded, decode_int, split_csv
from domain import (
    build_car, build_entrant, advance, laps_for, STATUS_ERR,
    TOP_MIN, TOP_MAX, ACC_MIN, ACC_MAX, GRIP_MIN, GRIP_MAX,
    LAPS_MIN, LAPS_MAX, TRACK_MIN, TRACK_MAX, GEAR_MIN, GEAR_MAX,
)


def err(code):
    """Render one canonical error line."""
    return [STATUS_ERR[code]]


def op_register(reg, tokens):
    """REGISTER <id> <top> <accel> <grip>."""
    if len(tokens) != 5:
        return err("syntax")
    car_id = tokens[1]
    if not is_valid_id(car_id):
        return err("arg")
    top = decode_bounded(tokens[2], TOP_MIN, TOP_MAX)
    accel = decode_bounded(tokens[3], ACC_MIN, ACC_MAX)
    grip = decode_bounded(tokens[4], GRIP_MIN, GRIP_MAX)
    if top is None or accel is None or grip is None:
        return err("arg")
    car = build_car(car_id, top, accel, grip)
    if not reg.add_car(car):
        return err("dup")
    return ["OK CAR %s %d %d %d" % (car_id, top, accel, grip)]


def op_race(reg, tokens):
    """RACE <race_id> <laps> <track> <car[,car...]>."""
    if len(tokens) != 5:
        return err("syntax")
    race_id = tokens[1]
    if not is_valid_id(race_id):
        return err("arg")
    laps = decode_bounded(tokens[2], LAPS_MIN, LAPS_MAX)
    track = decode_bounded(tokens[3], TRACK_MIN, TRACK_MAX)
    roster = split_csv(tokens[4])
    if laps is None or track is None or roster is None:
        return err("arg")
    entrants = {}
    for car_id in roster:
        if not is_valid_id(car_id) or not reg.has_car(car_id):
            return err("arg")
        if car_id in entrants:
            return err("arg")
        entrants[car_id] = build_entrant(reg.get_car(car_id))
    race = {
        "id": race_id,
        "laps": laps,
        "track": track,
        "tick": 0,
        "order": list(entrants.keys()),
        "entrants": entrants,
    }
    if not reg.add_race(race):
        return err("dup")
    return ["OK RACE %s %d %d %d" % (race_id, laps, track, len(entrants))]


def op_shift(reg, jrn, tokens):
    """SHIFT <race_id> <car_id> <gear> advances one tick for one car."""
    if len(tokens) != 4:
        return err("syntax")
    race = reg.get_race(tokens[1])
    if race is None:
        return err("missing")
    car_id = tokens[2]
    if not is_valid_id(car_id):
        return err("arg")
    gear = decode_int(tokens[3])
    if gear is None or gear < GEAR_MIN or gear > GEAR_MAX:
        return err("gear")
    entrant = reg.entrant(race, car_id)
    if entrant is None:
        return err("missing")
    if entrant["finished"]:
        return err("over")
    jrn.record(race["id"], car_id, race["tick"], race["entrants"])
    speed, dist, gear = advance(entrant, gear)
    entrant["speed"] = speed
    entrant["dist"] = dist
    entrant["gear"] = gear
    race["tick"] += 1
    entrant["tick"] = race["tick"]
    laps = laps_for(dist, race["track"])
    entrant["laps"] = laps if laps < race["laps"] else race["laps"]
    if laps >= race["laps"]:
        entrant["finished"] = True
    return ["TICK %d %s %d %d %d" % (race["tick"], car_id, speed, gear, dist)]


def op_rollback(reg, jrn, tokens):
    """ROLLBACK <race_id> restores the newest recorded race image."""
    if len(tokens) != 2:
        return err("syntax")
    race = reg.get_race(tokens[1])
    if race is None:
        return err("missing")
    entry = jrn.rewind(race["id"])
    if entry is None:
        return err("history")
    race["entrants"] = entry["entrants"]
    race["tick"] = entry["tick"]
    return ["ROLLBACK %s %d %s" % (race["id"], entry["tick"], entry["car"])]


def race_is_empty(race):
    """True when a race carries no entrants (guards STATS / BOARD)."""
    return race is None or len(race["entrants"]) == 0
