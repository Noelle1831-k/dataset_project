"""Aggregate statistics and report formatting."""

from parser import need_args
from ranking import leader
from store import STATUS_RUNNING, STATUS_FINISHED, STATUS_CRASHED


def count_status(cars, status):
    total = 0
    for car in cars:
        if car.status == status:
            total += 1
    return total


def sum_positions(cars):
    total = 0
    for car in cars:
        total += car.pos
    return total


def fastest_finish(cars):
    best = None
    for car in cars:
        if car.status != STATUS_FINISHED:
            continue
        if best is None or car.ticks < best:
            best = car.ticks
    return best


def cmd_stats(world, args):
    need_args(args, 0)
    race = world.require()
    cars = race.all_cars()
    total = len(cars)
    running = count_status(cars, STATUS_RUNNING)
    finished = count_status(cars, STATUS_FINISHED)
    crashed = count_status(cars, STATUS_CRASHED)
    pos_sum = sum_positions(cars)
    top = leader(cars)
    lead = top.id if top is not None else "-"
    avg = pos_sum // total if total > 0 else 0
    best = fastest_finish(cars)
    best_text = str(best) if best is not None else "-"
    parts = [
        "STATS",
        "cars=" + str(total),
        "running=" + str(running),
        "finished=" + str(finished),
        "crashed=" + str(crashed),
        "total_pos=" + str(pos_sum),
        "lead=" + lead,
        "avg_pos=" + str(avg),
        "best_ticks=" + best_text,
    ]
    return " ".join(parts)
