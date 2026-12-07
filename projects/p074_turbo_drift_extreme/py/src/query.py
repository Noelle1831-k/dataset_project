"""Read-side queries: single car lookup and ordered fleet listing."""


def format_car(car):
    return "CAR %d %s %d %d %d %d %s" % (
        car["id"],
        car["name"],
        car["grip"],
        car["power"],
        car["score"],
        car["combo"],
        car["state"],
    )


def find_car(world, cid):
    for car in world["cars"]:
        if car["id"] == cid:
            return car
    return None


def query_one(world, cid):
    car = find_car(world, cid)
    if car is None:
        return None
    return [format_car(car)]


def sorted_by_id(world):
    cars = list(world["cars"])
    cars.sort(key=lambda car: car["id"])
    return cars


def query_all(world):
    lines = []
    cars = sorted_by_id(world)
    for car in cars:
        lines.append(format_car(car))
    lines.append("END %d" % len(cars))
    return lines


def list_names(world):
    names = []
    for car in sorted_by_id(world):
        names.append(car["name"])
    return names
