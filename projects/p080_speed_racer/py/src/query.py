"""Listing, lookup and score projection queries."""

import analytics
import parser
import store


def car_line(car):
    mode = parser.MODES[car.mode]
    return "CAR %s %d %d %d %s %d" % (car.cid, car.hp, car.mass, car.grip, mode, car.tuned)


def query_cars(state):
    lines = ["CARS %d" % len(state.cars)]
    for cid in sorted(state.cars):
        lines.append(car_line(state.cars[cid]))
    return lines


def query_car(state, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    car = state.cars.get(args[0])
    if car is None:
        return ["ERR NO_CAR"]
    return [car_line(car)]


def query_races(state, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    car = state.cars.get(args[0])
    if car is None:
        return ["ERR NO_CAR"]
    rows = store.races_for(state, args[0])
    rows.sort(key=lambda r: r.rid)
    lines = ["RACES %d" % len(rows)]
    for race in rows:
        track = parser.TRACKS[race.track]
        lines.append("RACE %d %s %d %d %d" % (race.rid, track, race.ticks, race.laps, race.total))
    return lines


def query_score(state, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    car = state.cars.get(args[0])
    if car is None:
        return ["ERR NO_CAR"]
    race = analytics.best_race(state, car.cid)
    if race is None:
        return ["ERR NO_DATA"]
    score = analytics.race_score(race.total, car.mass)
    return ["SCORE %s %d %d" % (car.cid, score, race.total)]


def cmd_query(state, args):
    if not args:
        return ["ERR SYNTAX"]
    verb = args[0].upper()
    if verb == "CARS":
        if len(args) != 1:
            return ["ERR ARGS"]
        return query_cars(state)
    if verb == "CAR":
        return query_car(state, args[1:])
    if verb == "RACES":
        return query_races(state, args[1:])
    if verb == "SCORE":
        return query_score(state, args[1:])
    return ["ERR SYNTAX"]
