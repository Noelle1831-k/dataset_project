"""Deterministic multi-key ranking and top-K listing."""


def rank_key(car):
    return (-car["score"], -car["combo"], car["id"])


def ranked(world):
    cars = list(world["cars"])
    cars.sort(key=rank_key)
    return cars


def top_k(world, top):
    out = []
    for car in ranked(world):
        if len(out) >= top:
            break
        out.append(car)
    return out


def rank_lines(world, top):
    lines = []
    cars = top_k(world, top)
    for i in range(len(cars)):
        car = cars[i]
        lines.append("RANK %d %d %s %d" % (i + 1, car["id"], car["name"], car["score"]))
    lines.append("END %d" % len(cars))
    return lines


def best_car(world):
    cars = ranked(world)
    if len(cars) == 0:
        return None
    return cars[0]
