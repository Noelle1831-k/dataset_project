"""State transitions: init, add car, step, traffic and boost."""

from parser import DashError, need_args, parse_ranged
from store import Car, Race, STATUS_CRASHED, STATUS_FINISHED, LANES
from history import push


def valid_id(token):
    if not token or len(token) > 24:
        return False
    for ch in token:
        ok = ch.isalnum() or ch == "_" or ch == "-"
        if not ok:
            return False
    return True


def cmd_init(world, args):
    need_args(args, 1)
    length = parse_ranged(args[0], 1, 100000)
    world.undo = []
    push(world, "INIT")
    world.race = Race(length)
    return "OK INIT " + str(length)


def cmd_add_car(world, args):
    need_args(args, 5)
    race = world.require()
    car_id = args[0]
    if not valid_id(car_id):
        raise DashError("ERR SYNTAX")
    if race.has(car_id):
        raise DashError("ERR DUP_ID")
    speed = parse_ranged(args[1], 1, 999)
    boost = parse_ranged(args[2], 0, 999)
    nos = parse_ranged(args[3], 0, 999)
    lane = parse_ranged(args[4], 0, LANES - 1)
    push(world, "ADD_CAR")
    race.add(Car(car_id, speed, boost, nos, lane))
    return "OK ADD_CAR " + car_id


def cmd_step(world, args):
    need_args(args, 1)
    count = parse_ranged(args[0], 1, 1000)
    race = world.require()
    push(world, "STEP")
    moved = 0
    tick = 0
    while tick < count:
        tick += 1
        race.tick += 1
        for car in race.all_cars():
            if not car.is_running():
                continue
            delta = car.tick_delta()
            if car.nos > 0:
                car.nos -= 1
            before = car.pos
            car.pos += delta
            if car.pos >= race.length:
                car.pos = race.length
                car.status = STATUS_FINISHED
            car.ticks += 1
            moved += car.pos - before
    return "OK STEP " + str(count) + " " + str(moved)


def cmd_traffic(world, args):
    need_args(args, 2)
    lane = parse_ranged(args[0], 0, LANES - 1)
    density = parse_ranged(args[1], 1, 9)
    race = world.require()
    push(world, "TRAFFIC")
    crashed = 0
    for car in race.lane_cars(lane):
        if density >= 2:
            car.status = STATUS_CRASHED
            car.traffic_hits += density
            crashed += 1
        else:
            car.traffic_hits += 1
    return "OK TRAFFIC " + str(lane) + " " + str(crashed)


def cmd_boost(world, args):
    need_args(args, 2)
    race = world.require()
    car_id = args[0]
    if not valid_id(car_id):
        raise DashError("ERR SYNTAX")
    amount = parse_ranged(args[1], 1, 999)
    car = race.find(car_id)
    push(world, "BOOST")
    car.nos = min(car.nos + amount, 9999)
    return "OK BOOST " + car_id + " " + str(car.nos)
