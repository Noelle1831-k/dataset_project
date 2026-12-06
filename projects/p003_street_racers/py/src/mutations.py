"""State transitions for INIT, ADD and MOVE with invariant checks."""

import parser
from store import Car


def handle_init(race, parts):
    if not parser.arity(parts, 4):
        return [], "ERR ARG"
    track = parser.parse_int(parts[1], 1, 100000)
    fuel = parser.parse_int(parts[2], 0, 100000)
    limit = parser.parse_int(parts[3], 1, 100000)
    if track is None or fuel is None or limit is None:
        return [], "ERR ARG"
    race.reset(track, fuel, limit)
    line = "OK INIT %d %d %d" % (track, fuel, limit)
    return [line], None


def handle_add(race, parts):
    if not race.initialized:
        return [], "ERR STATE"
    if not parser.arity(parts, 6):
        return [], "ERR ARG"
    cid = parser.parse_int(parts[1], 1, 100000)
    name = parser.parse_name(parts[2])
    speed = parser.parse_int(parts[3], 1, 100)
    handling = parser.parse_int(parts[4], 1, 100)
    nitro = parser.parse_int(parts[5], 0, 10)
    if cid is None or name is None or speed is None or handling is None or nitro is None:
        return [], "ERR ARG"
    if race.find(cid) is not None:
        return [], "ERR DUPLICATE"
    if race.full():
        return [], "ERR LIMIT"
    car = Car(cid, name, speed, handling, nitro, race.start_fuel)
    race.add_car(car)
    race.actions += 1
    return ["OK ADD %d" % cid], None


def handle_move(race, parts):
    if not race.initialized:
        return [], "ERR STATE"
    if not parser.arity(parts, 4):
        return [], "ERR ARG"
    cid = parser.parse_int(parts[1], 1, 100000)
    delta = parser.parse_int(parts[2], 1, 50)
    boost = parser.parse_flag(parts[3])
    if cid is None or delta is None or boost is None:
        return [], "ERR ARG"
    car = race.find(cid)
    if car is None:
        return [], "ERR NOTFOUND"
    if car.busted:
        return [], "ERR BUSTED"
    if car.finished:
        return [], "ERR FINISHED"
    if boost > car.nitro:
        return [], "ERR NITRO"
    step = delta
    if boost == 1:
        step = (delta * 3) // 2
    cost = step
    if car.fuel < cost:
        return [], "ERR FUEL"
    car.fuel -= cost
    car.nitro -= boost
    race.nitro_used += boost
    car.pos += step
    car.heat += delta // 2
    if boost == 1:
        car.heat += 7
    race.tick += 1
    race.actions += 1
    lines = ["OK MOVE %d %d %d %d" % (cid, car.pos, car.heat, car.fuel)]
    if car.pos >= race.track_len:
        car.pos = race.track_len
        if not car.finished:
            car.finished = True
            race.finish_counter += 1
            car.order = race.finish_counter
            lines.append("FINISH %d %d" % (cid, car.order))
    if car.heat > race.heat_limit:
        if not car.busted:
            car.busted = True
            lines.append("BUSTED %d" % cid)
    return lines, None
