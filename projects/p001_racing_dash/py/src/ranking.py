"""Deterministic multi-key ordering and rank table construction."""

from store import STATUS_FINISHED, STATUS_RUNNING


def key_finished(car):
    return (car.ticks, car.id)


def key_position(car):
    return (-car.pos, car.id)


def classify(car):
    if car.status == STATUS_FINISHED:
        return 0
    if car.status == STATUS_RUNNING:
        return 1
    return 2


def order_cars(cars):
    finished = []
    running = []
    crashed = []
    for car in cars:
        group = classify(car)
        if group == 0:
            finished.append(car)
        elif group == 1:
            running.append(car)
        elif group == 2:
            crashed.append(car)
    finished.sort(key=key_finished)
    running.sort(key=key_position)
    crashed.sort(key=key_position)
    return finished + running + crashed


def rank_rows(cars):
    rows = []
    rank = 1
    for car in order_cars(cars):
        rows.append((rank, car))
        rank += 1
    return rows


def leader(cars):
    ordered = order_cars(cars)
    if not ordered:
        return None
    return ordered[0]
