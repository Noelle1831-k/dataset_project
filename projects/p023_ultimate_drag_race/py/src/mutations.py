"""Validated state transitions: track setup, car tuning, race ticks, nitro."""

from parser import is_valid_id, parse_range
from store import MAX_CARS, find_car, new_car, new_race

BOOST_TICKS = 3
MAX_NITRO = 5


def do_init(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    track_len = parse_range(args[0], 10, 100000)
    if track_len is None:
        return ["ERR ARG"]
    state["track_len"] = track_len
    state["cars"] = []
    state["race"] = None
    state["races_done"] = 0
    return ["OK INIT %d" % track_len]


def do_car(state, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    cid = args[0]
    if not is_valid_id(cid):
        return ["ERR ARG"]
    accel = parse_range(args[1], 1, 300)
    top_speed = parse_range(args[2], 1, 2000)
    nitro = parse_range(args[3], 0, MAX_NITRO)
    if accel is None or top_speed is None or nitro is None:
        return ["ERR ARG"]
    if state["track_len"] <= 0:
        return ["ERR NO_INIT"]
    if accel > top_speed:
        return ["ERR DOMAIN"]
    if find_car(state, cid) >= 0:
        return ["ERR DUP_CAR"]
    if len(state["cars"]) >= MAX_CARS:
        return ["ERR FULL"]
    state["cars"].append(new_car(cid, accel, top_speed, nitro))
    return ["OK CAR %s %d %d %d" % (cid, accel, top_speed, nitro)]


def do_race(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    cid_a = args[0]
    cid_b = args[1]
    if not is_valid_id(cid_a) or not is_valid_id(cid_b):
        return ["ERR ARG"]
    if state["track_len"] <= 0:
        return ["ERR NO_INIT"]
    if cid_a == cid_b:
        return ["ERR DOMAIN"]
    race = state["race"]
    if race is not None and race["active"]:
        return ["ERR RACE_ACTIVE"]
    ia = find_car(state, cid_a)
    ib = find_car(state, cid_b)
    if ia < 0 or ib < 0:
        return ["ERR NO_CAR"]
    state["race"] = new_race(ia, ib, cid_a, cid_b)
    return ["OK RACE %s %s" % (cid_a, cid_b)]


def do_nitro(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    cid = args[0]
    if not is_valid_id(cid):
        return ["ERR ARG"]
    race = state["race"]
    if race is None or not race["active"]:
        return ["ERR NO_RACE"]
    index = find_car(state, cid)
    if index < 0:
        return ["ERR NO_CAR"]
    if index != race["ia"] and index != race["ib"]:
        return ["ERR NOT_RACING"]
    car = state["cars"][index]
    if car["nitro"] <= 0:
        return ["ERR NO_NITRO"]
    is_lane_a = index == race["ia"]
    if is_lane_a and race["boost_a"] > 0:
        return ["ERR NITRO_ACTIVE"]
    if not is_lane_a and race["boost_b"] > 0:
        return ["ERR NITRO_ACTIVE"]
    if is_lane_a:
        race["boost_a"] = BOOST_TICKS
    else:
        race["boost_b"] = BOOST_TICKS
    car["nitro"] -= 1
    return ["OK NITRO %s %d" % (cid, car["nitro"])]


def apply_tick(cars, race):
    car_a = cars[race["ia"]]
    accel_a = car_a["accel"]
    if race["boost_a"] > 0:
        accel_a = accel_a * 2
        race["boost_a"] -= 1
    speed_a = race["spd_a"] + accel_a
    if speed_a > car_a["top_speed"]:
        speed_a = car_a["top_speed"]
    race["spd_a"] = speed_a
    race["pos_a"] += speed_a
    car_b = cars[race["ib"]]
    accel_b = car_b["accel"]
    if race["boost_b"] > 0:
        accel_b = accel_b * 2
        race["boost_b"] -= 1
    speed_b = race["spd_b"] + accel_b
    if speed_b > car_b["top_speed"]:
        speed_b = car_b["top_speed"]
    race["spd_b"] = speed_b
    race["pos_b"] += speed_b
    race["ticks"] += 1


def resolve_finish(state, race):
    track_len = state["track_len"]
    cars = state["cars"]
    crossed_a = race["pos_a"] >= track_len
    crossed_b = race["pos_b"] >= track_len
    if not crossed_a and not crossed_b:
        return None
    winner_lane = 0
    if crossed_a and crossed_b:
        if race["pos_b"] > race["pos_a"]:
            winner_lane = 1
        elif race["pos_a"] == race["pos_b"] and race["b"] < race["a"]:
            winner_lane = 1
    elif crossed_b:
        winner_lane = 1
    race["active"] = False
    race["time"] = race["ticks"]
    winner = race["a"] if winner_lane == 0 else race["b"]
    race["winner"] = winner
    cars[race["ia"]]["races"] += 1
    cars[race["ib"]]["races"] += 1
    winner_car = cars[race["ia"]] if winner_lane == 0 else cars[race["ib"]]
    winner_car["wins"] += 1
    if winner_car["best"] == 0 or race["time"] < winner_car["best"]:
        winner_car["best"] = race["time"]
    if winner_car["nitro"] < MAX_NITRO:
        winner_car["nitro"] += 1
    state["races_done"] += 1
    return winner


def do_step(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    ticks = parse_range(args[0], 1, 5000)
    if ticks is None:
        return ["ERR ARG"]
    race = state["race"]
    if race is None or not race["active"]:
        return ["ERR NO_RACE"]
    cars = state["cars"]
    applied = 0
    winner = None
    while applied < ticks:
        if not race["active"]:
            break
        apply_tick(cars, race)
        applied += 1
        winner = resolve_finish(state, race)
    out = ["OK STEP %d" % applied]
    if winner is not None:
        out.append("FINISH %s %d" % (winner, race["time"]))
    return out
