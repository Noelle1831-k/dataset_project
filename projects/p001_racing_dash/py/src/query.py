"""Read-only projections: car state lines and standings tables."""

from parser import need_args, DashError
from ranking import rank_rows


def cmd_state(world, args):
    need_args(args, 1)
    race = world.require()
    car = race.find(args[0])
    fields = [
        "STATE",
        car.id,
        car.status,
        str(car.pos),
        str(car.lane),
        str(car.ticks),
        str(car.traffic_hits),
        str(car.nos),
    ]
    return " ".join(fields)


def cmd_standings(world, args):
    need_args(args, 0)
    race = world.require()
    rows = rank_rows(race.all_cars())
    lines = ["STANDINGS " + str(len(rows))]
    for rank, car in rows:
        lines.append(
            "ROW %d %s %s %d %d"
            % (rank, car.id, car.status, car.pos, car.ticks)
        )
    return "\n".join(lines)


def finished_cars(race):
    picked = []
    for car in race.all_cars():
        if car.is_finished():
            picked.append(car)
    return picked


def crashed_cars(race):
    picked = []
    for car in race.all_cars():
        if car.is_crashed():
            picked.append(car)
    return picked
