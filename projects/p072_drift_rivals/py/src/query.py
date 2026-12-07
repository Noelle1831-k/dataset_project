"""Filtering, listing and predicate matching over car records."""

from ranking import ranked_cars


def car_line(car):
    return ("CAR %d %s grip=%d power=%d damage=%d best=%d runs=%d"
            % (car.cid, car.name, car.grip, car.power, car.damage,
               car.best, car.runs))


def listing(world, limit):
    picks = ranked_cars(world)
    if limit > len(picks):
        limit = len(picks)
    lines = []
    pos = 0
    for car in picks:
        pos += 1
        if pos > limit:
            break
        lines.append("RANK %d %d %s %d" % (pos, car.cid, car.name, car.best))
    return lines


def matching(world, min_best):
    lines = []
    for cid in world.ordered_ids():
        car = world.cars[cid]
        if car.best < min_best:
            continue
        if car.damage > 50:
            continue
        lines.append(car_line(car))
    return lines


def lookup_line(world, cid):
    car = world.find(cid)
    if car is None:
        return None
    return car_line(car)
