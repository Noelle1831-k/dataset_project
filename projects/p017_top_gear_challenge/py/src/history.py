from store import Car

MAX_HISTORY = 1024


def snapshot_cars(state):
    result = []
    for car in state.cars:
        copy = Car(car.cid, car.speed, car.eff, state.fuel_cap)
        copy.pos = car.pos
        copy.fuel = car.fuel
        copy.elapsed = car.elapsed
        copy.points = car.points
        copy.finished = car.finished
        result.append(copy)
    return result


def record(state, label):
    if len(state.history) >= MAX_HISTORY:
        return False
    state.history.append((label, snapshot_cars(state), state.retired))
    return True


def undo(state):
    if not state.history:
        return None
    label, cars, retired = state.history.pop()
    state.cars = cars
    state.retired = retired
    return label
