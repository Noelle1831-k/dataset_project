import history
from parser import parse_id, parse_int
from store import MAX_CARS, add_car, find_car, find_index, remove_car, reset_state


def cmd_init(state, args):
    if len(args) != 3:
        return "ERR BAD_ARGS"
    track_len = parse_int(args[0], 10, 100000)
    time_limit = parse_int(args[1], 1, 100000)
    fuel_cap = parse_int(args[2], 1, 100000)
    if track_len is None or time_limit is None or fuel_cap is None:
        return "ERR BAD_ARGS"
    reset_state(state, track_len, time_limit, fuel_cap)
    return f"OK INIT {track_len} {time_limit} {fuel_cap}"


def cmd_add(state, args):
    if len(args) != 3:
        return "ERR BAD_ARGS"
    cid = args[0]
    if not parse_id(cid):
        return "ERR BAD_ID"
    speed = parse_int(args[1], 10, 500)
    eff = parse_int(args[2], 1, 100)
    if speed is None or eff is None:
        return "ERR BAD_ARGS"
    if find_index(state, cid) >= 0:
        return "ERR DUP_ID"
    if len(state.cars) >= MAX_CARS:
        return "ERR CAPACITY"
    if not history.record(state, "ADD"):
        return "ERR HISTORY_FULL"
    add_car(state, cid, speed, eff)
    return f"OK ADD {cid}"


def cmd_tune(state, args):
    if len(args) != 3:
        return "ERR BAD_ARGS"
    cid = args[0]
    if not parse_id(cid):
        return "ERR BAD_ID"
    car = find_car(state, cid)
    if car is None:
        return "ERR NO_CAR"
    speed = parse_int(args[1], 10, 500)
    eff = parse_int(args[2], 1, 100)
    if speed is None or eff is None:
        return "ERR BAD_ARGS"
    if not history.record(state, "TUNE"):
        return "ERR HISTORY_FULL"
    car.speed = speed
    car.eff = eff
    return f"OK TUNE {cid} {speed} {eff}"


def cmd_retire(state, args):
    if len(args) != 1:
        return "ERR BAD_ARGS"
    cid = args[0]
    if not parse_id(cid):
        return "ERR BAD_ID"
    index = find_index(state, cid)
    if index < 0:
        return "ERR NO_CAR"
    if not history.record(state, "RETIRE"):
        return "ERR HISTORY_FULL"
    remove_car(state, index)
    state.retired += 1
    return f"OK RETIRE {cid}"


def cmd_drive(state, args):
    if len(args) != 2:
        return "ERR BAD_ARGS"
    cid = args[0]
    if not parse_id(cid):
        return "ERR BAD_ID"
    gear = parse_int(args[1], 1, 5)
    if gear is None:
        return "ERR BAD_GEAR"
    car = find_car(state, cid)
    if car is None:
        return "ERR NO_CAR"
    if car.finished:
        return "ERR FINISHED"
    distance = (car.speed * gear + 9) // 10
    fuel_used = max(1, (distance + car.eff - 1) // car.eff)
    if car.fuel < fuel_used:
        return "ERR NO_FUEL"
    if car.elapsed + gear > state.time_limit:
        return "ERR NO_TIME"
    if not history.record(state, "DRIVE"):
        return "ERR HISTORY_FULL"
    old_pos = car.pos
    car.pos = min(state.track_len, old_pos + distance)
    car.elapsed += gear
    car.fuel -= fuel_used
    car.points += distance
    for position in range(old_pos + 1, car.pos + 1):
        if position % 6 == 0:
            car.points += 20
        if position % 11 == 0:
            car.points -= 15
            if car.points < 0:
                car.points = 0
    if car.pos >= state.track_len:
        car.finished = 1
    status = "FIN" if car.finished else "RUN"
    return f"OK DRIVE {cid} {car.pos} {car.elapsed} {car.fuel} {car.points} {status}"
