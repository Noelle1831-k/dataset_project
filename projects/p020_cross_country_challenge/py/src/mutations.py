"""State transitions for adding vehicles and advancing one race tick."""

from parser import parse_int, terrain_bp, valid_id
from store import MAX_VEHICLES, Vehicle


def add_vehicle(race, history, args):
    if len(args) != 4:
        return "ERR ARG_COUNT"
    vid = args[0]
    if not valid_id(vid):
        return "ERR ID"
    speed = parse_int(args[1], -1000000, 1000000)
    fuel = parse_int(args[2], -1000000, 1000000)
    grip = parse_int(args[3], -1000000, 1000000)
    if speed is None or fuel is None or grip is None:
        return "ERR TYPE"
    if speed < 10 or speed > 300 or fuel < 10 or fuel > 1000:
        return "ERR RANGE"
    if grip < 1 or grip > 100:
        return "ERR RANGE"
    if race.get(vid) is not None:
        return "ERR DUPLICATE"
    if len(race.vehicles) >= MAX_VEHICLES:
        return "ERR CAPACITY"
    if not history.push(race):
        return "ERR HISTORY_FULL"
    race.add(Vehicle(vid, speed, fuel, grip))
    return "OK ADD " + vid


def step_vehicle(race, history, args):
    if len(args) != 2:
        return "ERR ARG_COUNT"
    vid = args[0]
    throttle = parse_int(args[1], -1000000, 1000000)
    if throttle is None:
        return "ERR TYPE"
    if throttle < 0 or throttle > 100:
        return "ERR RANGE"
    vehicle = race.get(vid)
    if vehicle is None:
        return "ERR UNKNOWN"
    if vehicle.finished:
        return "ERR FINISHED"
    if not history.push(race):
        return "ERR HISTORY_FULL"

    bp = terrain_bp(vehicle.progress)
    base = vehicle.speed * throttle * bp * (50 + vehicle.grip)
    distance = base // 100000000
    distance = distance * (120 - vehicle.damage) // 120
    need = throttle // 10 + distance // 25 + 1
    shortage = 0
    if vehicle.fuel >= need:
        vehicle.fuel -= need
    elif vehicle.fuel > 0:
        distance = distance // 2
        vehicle.fuel = 0
        shortage = 1
    else:
        distance = distance // 4
        if throttle > 0:
            shortage = 1

    risk = throttle * (10000 - bp) // 10000
    gain = (risk * (100 - vehicle.grip) // 100) // 6 + shortage
    vehicle.damage = min(100, vehicle.damage + gain)
    vehicle.progress = min(race.track_len, vehicle.progress + distance)
    vehicle.ticks += 1
    race.clock += 1
    if vehicle.progress >= race.track_len:
        vehicle.progress = race.track_len
        vehicle.finished = True
        vehicle.finish_time = race.clock
    finished = 1 if vehicle.finished else 0
    return "OK STEP %s %d %d %d %d %d" % (
        vid, distance, vehicle.progress, vehicle.fuel,
        vehicle.damage, finished,
    )
