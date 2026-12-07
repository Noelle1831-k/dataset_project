"""State transitions for cars, tuning, races and weather."""

import analytics
import parser
import store


def cmd_add_car(state, hist, args):
    if len(args) != 5:
        return "ERR ARGS"
    cid = args[0]
    if not parser.valid_id(cid):
        return "ERR DOMAIN"
    hp = parser.parse_bounded(args[1], 0, 1200)
    mass = parser.parse_bounded(args[2], 100, 3000)
    grip = parser.parse_bounded(args[3], 0, 10000)
    mode = parser.mode_index(args[4])
    if hp is None or mass is None or grip is None or mode < 0:
        return "ERR DOMAIN"
    if cid in state.cars:
        return "ERR DUP_CAR"
    if len(state.cars) >= store.MAX_CARS:
        return "ERR DOMAIN"
    hist.push(state)
    state.cars[cid] = store.Car(cid, hp, mass, grip, mode)
    return "OK " + cid


def cmd_tune(state, hist, args):
    if len(args) != 2:
        return "ERR ARGS"
    car = state.cars.get(args[0])
    if car is None:
        return "ERR NO_CAR"
    amount = parser.parse_bounded(args[1], 1, 50)
    if amount is None:
        return "ERR DOMAIN"
    hist.push(state)
    tuned = car.tuned + amount
    if tuned > 100:
        tuned = 100
    car.tuned = tuned
    return "OK " + car.cid + " " + str(tuned)


def cmd_race(state, hist, args):
    if len(args) != 5:
        return "ERR ARGS"
    rid = parser.parse_bounded(args[0], 1, 1000000000)
    if rid is None:
        return "ERR DOMAIN"
    if rid <= store.max_rid(state):
        return "ERR DUP_RACE"
    cid = args[1]
    car = state.cars.get(cid)
    if car is None:
        return "ERR NO_CAR"
    track = parser.track_index(args[2])
    if track < 0:
        return "ERR BAD_TRACK"
    ticks = parser.parse_bounded(args[3], 1, 600)
    laps = parser.parse_bounded(args[4], 1, 9)
    if ticks is None or laps is None:
        return "ERR DOMAIN"
    if len(state.races) >= store.MAX_RACES:
        return "ERR DOMAIN"
    weather = analytics.weather_for(state, track)
    total = analytics.simulate(car.hp, car.mass, car.grip, car.mode, car.tuned,
                               track, ticks, laps, weather)
    hist.push(state)
    state.races.append(store.Race(rid, cid, track, ticks, laps, total))
    return "OK " + str(rid) + " " + str(total)


def cmd_weather(state, hist, args):
    if len(args) == 1:
        code = parser.weather_index(args[0])
        if code < 0:
            return "ERR DOMAIN"
        hist.push(state)
        state.weather = code
        return "OK " + parser.WEATHERS[code]
    if len(args) == 2:
        track = parser.track_index(args[0])
        if track < 0:
            return "ERR BAD_TRACK"
        code = parser.weather_index(args[1])
        if code < 0:
            return "ERR DOMAIN"
        hist.push(state)
        state.overrides[track] = code
        return "OK " + parser.WEATHERS[code]
    return "ERR ARGS"
