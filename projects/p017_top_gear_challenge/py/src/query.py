from parser import parse_id
from store import find_car


def status_label(car):
    if car.finished:
        return "FIN"
    return "RUN"


def car_status_line(car):
    return (
        f"STATUS {car.cid} {car.speed} {car.eff} {car.pos} "
        f"{car.fuel} {car.elapsed} {car.points} {status_label(car)}"
    )


def cmd_status(state, args):
    if len(args) != 1:
        return "ERR BAD_ARGS"
    cid = args[0]
    if not parse_id(cid):
        return "ERR BAD_ID"
    car = find_car(state, cid)
    if car is None:
        return "ERR NO_CAR"
    return car_status_line(car)
