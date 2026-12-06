"""Aggregate statistics, median handling and per-car score evaluation."""

import parser


def score_of(car):
    value = car.pos * 100 + car.speed * 7 + car.handling * 5
    value += car.nitro * 30 - car.heat * 3 - car.fuel
    if car.busted:
        value -= 500
    return value


def median_of(values):
    if not values:
        return 0
    data = sorted(values)
    n = len(data)
    if n % 2 == 1:
        return data[n // 2]
    lower = data[n // 2 - 1]
    upper = data[n // 2]
    return (lower + upper) // 2


def aggregate(race):
    cars = race.cars
    total = 0
    active = 0
    finished = 0
    busted = 0
    top = 0
    positions = []
    for car in cars:
        total += car.pos
        positions.append(car.pos)
        if car.pos > top:
            top = car.pos
        if car.busted:
            busted += 1
        elif car.finished:
            finished += 1
        else:
            active += 1
    count = len(cars)
    mean = total // count if count > 0 else 0
    median = median_of(positions)
    return {
        "cars": count,
        "active": active,
        "finished": finished,
        "busted": busted,
        "total_pos": total,
        "mean": mean,
        "median": median,
        "top": top,
    }


def handle_stats(race, parts):
    if not race.initialized:
        return [], "ERR STATE"
    if len(parts) != 1:
        return [], "ERR ARG"
    data = aggregate(race)
    line = "STATS cars=%d active=%d finished=%d busted=%d total_pos=%d " % (
        data["cars"], data["active"], data["finished"], data["busted"], data["total_pos"])
    line += "mean_pos=%d median_pos=%d top_pos=%d nitro_used=%d actions=%d" % (
        data["mean"], data["median"], data["top"], race.nitro_used, race.actions)
    return [line], None


def handle_eval(race, parts):
    if not race.initialized:
        return [], "ERR STATE"
    if len(parts) != 2:
        return [], "ERR ARG"
    cid = parser.parse_int(parts[1], 1, 100000)
    if cid is None:
        return [], "ERR ARG"
    car = race.find(cid)
    if car is None:
        return [], "ERR NOTFOUND"
    return ["EVAL %d %d" % (cid, score_of(car))], None
