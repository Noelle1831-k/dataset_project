"""State-changing commands: garage registration and race simulation."""

from parser import CliError, require_id, parse_int, parse_gears
import history
import store


def arity(tokens, low, high):
    """Validate the total token count of a command line."""
    if len(tokens) < low:
        raise CliError("BAD_ARG")
    if len(tokens) > high:
        raise CliError("EXTRA_ARGS")


def split_segments(length, count):
    """Split a track into count segments, front-loading the remainder."""
    base = length // count
    rem = length % count
    parts = []
    for i in range(count):
        if i < rem:
            parts.append(base + 1)
        else:
            parts.append(base)
    return parts


def is_curve(index, corners):
    """Deterministic curve layout derived from corner count and segment index."""
    if corners <= 0:
        return False
    return (index * 5 + corners * 3) % 11 < 4


def simulate(car, track, gears):
    """Run the exact integer physics model and return the race metrics."""
    parts = split_segments(track["length"], len(gears))
    speed = car["top"] // 6
    shifts = 0
    total = 0
    max_gear = gears[0]
    for i in range(len(gears)):
        gear = gears[i]
        if i > 0 and gear != gears[i - 1]:
            shifts += 1
        if gear > max_gear:
            max_gear = gear
        target = car["top"] * gear // 6
        if target > speed:
            speed += (target - speed) * car["accel"] // 100
        elif target < speed:
            speed -= (speed - target) * car["handling"] // 100
        if speed < 1:
            speed = 1
        seg_time = parts[i] * 1000 // speed
        if is_curve(i, track["corners"]):
            cap = car["top"] * (55 + car["handling"]) // 155
            if speed > cap:
                speed = cap
            if speed < 1:
                speed = 1
            seg_time = parts[i] * 1000 // speed
            seg_time += seg_time * track["corners"] // 100
        total += seg_time
    avg = car["top"] * 60 // 100
    par = track["length"] * 1000 // avg
    ratio = total * 10000 // par
    if ratio <= 10000:
        base = 100000
    else:
        base = 100000 - (ratio - 10000) * 15
        if base < 0:
            base = 0
    bonus = (car["top"] * max_gear // 6) * car["handling"] // 100
    score = base + bonus - shifts * 2
    if score < 0:
        score = 0
    wear = shifts * 3 + track["corners"] * 2
    return total, score, shifts, wear, max_gear


def car_command(engine, tokens):
    """Register a car after duplicate, id and range validation."""
    arity(tokens, 5, 5)
    car_id = require_id(tokens[1], "BAD_ID")
    if store.find_car(engine, car_id) is not None:
        raise CliError("DUP_CAR")
    top = parse_int(tokens[2], 30, 400, "BAD_ARG")
    accel = parse_int(tokens[3], 1, 100, "BAD_ARG")
    handling = parse_int(tokens[4], 1, 100, "BAD_ARG")
    history.record(engine, "CAR", car_id)
    store.add_car(engine, car_id, top, accel, handling)
    return ["OK CAR " + car_id + " " + str(len(engine["cars"]))]


def track_command(engine, tokens):
    """Register a track after duplicate, id and range validation."""
    arity(tokens, 4, 4)
    track_id = require_id(tokens[1], "BAD_ID")
    if store.find_track(engine, track_id) is not None:
        raise CliError("DUP_TRACK")
    length = parse_int(tokens[2], 100, 20000, "BAD_ARG")
    corners = parse_int(tokens[3], 0, 60, "BAD_ARG")
    history.record(engine, "TRACK", track_id)
    store.add_track(engine, track_id, length, corners)
    return ["OK TRACK " + track_id + " " + str(len(engine["tracks"]))]


def run_command(engine, tokens):
    """Simulate a race, update aggregates and append the race record."""
    arity(tokens, 4, 3 + 16)
    car_id = require_id(tokens[1], "BAD_ID")
    track_id = require_id(tokens[2], "BAD_ID")
    car = store.find_car(engine, car_id)
    if car is None:
        raise CliError("NO_CAR")
    track = store.find_track(engine, track_id)
    if track is None:
        raise CliError("NO_TRACK")
    gears = parse_gears(tokens[3:])
    if len(engine["races"]) >= store.MAX_RACES:
        raise CliError("CAPACITY")
    time_ms, score, shifts, wear, max_gear = simulate(car, track, gears)
    history.record(engine, "RUN", car_id)
    record = {
        "car": car_id,
        "track": track_id,
        "time": time_ms,
        "score": score,
        "shifts": shifts,
        "wear": wear,
        "gears": list(gears),
        "distance": track["length"],
    }
    store.add_race(engine, record)
    car["races"] += 1
    car["wear"] += wear
    car["time"] += time_ms
    if score > car["best"]:
        car["best"] = score
    track["runs"] += 1
    return [
        "OK RACE "
        + record["id"]
        + " time="
        + str(time_ms)
        + " score="
        + str(score)
        + " shifts="
        + str(shifts)
        + " wear="
        + str(wear)
        + " gear="
        + str(max_gear)
    ]
