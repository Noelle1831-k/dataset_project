"""Undo stack: immutable snapshots and inverse state replay."""

from parser import DashError
from store import Car, Race

MAX_DEPTH = 256


def snapshot(race):
    if race is None:
        return None
    cars = {}
    for car_id in race.order:
        car = race.cars[car_id]
        cars[car_id] = {
            "speed": car.speed,
            "boost": car.boost,
            "nos": car.nos,
            "lane": car.lane,
            "pos": car.pos,
            "status": car.status,
            "traffic_hits": car.traffic_hits,
            "ticks": car.ticks,
        }
    return {
        "length": race.length,
        "tick": race.tick,
        "order": list(race.order),
        "cars": cars,
    }


def restore(world, data):
    if data is None:
        world.race = None
        return
    race = Race(data["length"])
    race.tick = data["tick"]
    for car_id in data["order"]:
        saved = data["cars"][car_id]
        car = Car(car_id, saved["speed"], saved["boost"], saved["nos"], saved["lane"])
        car.pos = saved["pos"]
        car.status = saved["status"]
        car.traffic_hits = saved["traffic_hits"]
        car.ticks = saved["ticks"]
        race.add(car)
    world.race = race


def push(world, label):
    entry = {"label": label, "state": snapshot(world.race)}
    world.undo.append(entry)
    while len(world.undo) > MAX_DEPTH:
        world.undo.pop(0)


def undo(world):
    if not world.undo:
        raise DashError("ERR NO_UNDO")
    entry = world.undo.pop()
    restore(world, entry["state"])
    return entry["label"]


def depth(world):
    return len(world.undo)
