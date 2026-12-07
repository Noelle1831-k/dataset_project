"""Predicate filtering and deterministic multi-key leaderboard ordering."""

from lexer import Fault, int_in, require_keys
from domain import DAMAGE_LIMIT

FILTER_KEYS = ("min_points", "min_races", "status")


def filter_cars(repository, args):
    """Select cars by aggregate predicates and emit canonical CAR lines."""
    require_keys(args, (), FILTER_KEYS)
    min_points = int_in(args["min_points"], 0, 100000) if "min_points" in args else 0
    min_races = int_in(args["min_races"], 0, 100000) if "min_races" in args else 0
    status = args.get("status", "all")
    if status not in ("all", "ready", "retired"):
        raise Fault("ARG")
    selected = []
    for car in repository.cars():
        if car.points < min_points or car.races < min_races:
            continue
        if status == "ready" and car.damage >= DAMAGE_LIMIT:
            continue
        if status == "retired" and car.damage < DAMAGE_LIMIT:
            continue
        selected.append(car)
    lines = ["OK FILTER count=%d" % len(selected)]
    for car in selected:
        lines.append("CAR car=%s points=%d best=%d races=%d damage=%d tune=%d"
                     % (car.car_id, car.points, car.best, car.races, car.damage, car.tune))
    return lines


def order_cars(cars, sort_key):
    """Sort descending by aggregate key, then ascending car id."""
    if sort_key == "best":
        return sorted(cars, key=lambda car: (-car.best, car.car_id))
    if sort_key == "races":
        return sorted(cars, key=lambda car: (-car.races, car.car_id))
    return sorted(cars, key=lambda car: (-car.points, car.car_id))


def leaderboard(repository, k, sort_key):
    """Rank the top K cars and append an integer aggregate summary."""
    cars = order_cars(repository.cars(), sort_key)
    if not cars:
        raise Fault("EMPTY")
    lines = ["OK LEADERBOARD count=%d" % min(k, len(cars))]
    for index in range(min(k, len(cars))):
        car = cars[index]
        lines.append("RANK pos=%d car=%s points=%d best=%d races=%d"
                     % (index + 1, car.car_id, car.points, car.best, car.races))
    return lines
