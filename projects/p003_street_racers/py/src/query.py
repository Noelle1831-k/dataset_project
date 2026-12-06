"""Range scans and predicate filtering over the car roster."""

import parser



def matches(car, status):
    if status == "ANY":
        return True
    return car.status() == status


def scan_range(race, lo, hi, status):
    hits = []
    for car in race.cars:
        if car.pos < lo or car.pos > hi:
            continue
        if not matches(car, status):
            continue
        hits.append(car)
    hits.sort(key=lambda car: car.cid)
    return hits


def format_car(car):
    return "CAR %d %s %d %s" % (car.cid, car.name, car.pos, car.status())


def handle_query(race, parts):
    if not race.initialized:
        return [], "ERR STATE"
    if len(parts) != 3 and len(parts) != 4:
        return [], "ERR ARG"
    lo = parser.parse_int(parts[1], 0, race.track_len)
    hi = parser.parse_int(parts[2], 0, race.track_len)
    status = parser.parse_status(parts[3] if len(parts) == 4 else None)
    if lo is None or hi is None or status is None:
        return [], "ERR ARG"
    if lo > hi:
        return [], "ERR RANGE"
    hits = scan_range(race, lo, hi, status)
    lines = ["QUERY %d" % len(hits)]
    for car in hits:
        lines.append(format_car(car))
    return lines, None
