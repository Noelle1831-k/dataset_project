def race_key(car):
    if car.finished:
        return (0, car.elapsed, -car.points, car.cid)
    return (1, -car.pos, -car.points, car.cid)


def ordered_cars(state):
    return sorted(state.cars, key=race_key)


def status_label(car):
    if car.finished:
        return "FIN"
    return "RUN"


def place_line(place, car):
    status = status_label(car)
    return f"{place} {car.cid} {status} {car.pos} {car.points} {car.elapsed}"


def cmd_rank(state, args):
    if args:
        return "ERR BAD_ARGS"
    ordered = ordered_cars(state)
    lines = [f"RANK {len(ordered)}"]
    for place, car in enumerate(ordered, 1):
        lines.append(place_line(place, car))
    return lines
