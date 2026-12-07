"""Aggregate traffic statistics and letter grading."""

GRADE_A = 9500
GRADE_B = 8500
GRADE_C = 7000
GRADE_D = 5000


def median_queue(city):
    """Middle of the sorted queue vector; even counts floor the mean pair."""
    waiting = []
    for road in city.roads:
        waiting.append(road["queue"])
    if len(waiting) == 0:
        return 0
    waiting.sort()
    middle = len(waiting) // 2
    if len(waiting) % 2 == 1:
        return waiting[middle]
    return (waiting[middle - 1] + waiting[middle]) // 2


def grade_for(service_bp):
    if service_bp >= GRADE_A:
        return "A"
    elif service_bp >= GRADE_B:
        return "B"
    elif service_bp >= GRADE_C:
        return "C"
    elif service_bp >= GRADE_D:
        return "D"
    return "F"


def service_ratio(city):
    """Basis points of injected vehicles that were actually served."""
    if city.arrived == 0:
        return 10000
    return city.moved * 10000 // city.arrived


def cmd_stats(city, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    queued = city.total_queued()
    roads = len(city.roads)
    mean = queued // roads if roads > 0 else 0
    ratio = service_ratio(city)
    line = "STATS %d %d %d %d %d %d %d %d %d %d %s" % (
        city.tick, roads, city.arrived, city.moved, city.delay, queued,
        city.peak, mean, median_queue(city), ratio, grade_for(ratio))
    return [line]
