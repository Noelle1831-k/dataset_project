"""Network-wide integer aggregates and fixed report formatting."""

from query import count_lines
from store import MODES


def _mode_row(store, mode):
    count = 0
    capacity_sum = 0
    fare_sum = 0
    for vehicle in store.all_items():
        if vehicle["mode"] != mode:
            continue
        count += 1
        capacity_sum += vehicle["capacity"]
        fare_sum += vehicle["fare"]
    return count, capacity_sum, fare_sum


def aggregate(store):
    vehicles = store.all_items()
    total = len(vehicles)
    capacity = 0
    fare_sum = 0
    for vehicle in vehicles:
        capacity += vehicle["capacity"]
        fare_sum += vehicle["fare"]
    mean = 0 if total == 0 else fare_sum // total
    fares = sorted(vehicle["fare"] for vehicle in vehicles)
    median = 0 if total == 0 else fares[(total - 1) // 2]
    return {
        "count": total,
        "capacity": capacity,
        "fare_sum": fare_sum,
        "mean": mean,
        "median": median,
        "lines": count_lines(store),
        "modes": {mode: _mode_row(store, mode) for mode in MODES},
    }


def stats_command(store):
    report = aggregate(store)
    lines = [
        "COUNT " + str(report["count"]),
        "TOTAL_CAPACITY " + str(report["capacity"]),
        "FARE_SUM " + str(report["fare_sum"]),
        "FARE_MEAN " + str(report["mean"]),
        "FARE_MEDIAN " + str(report["median"]),
        "LINES " + str(report["lines"]),
    ]
    for mode in MODES:
        count, capacity, fares = report["modes"][mode]
        lines.append("MODE {} {} {} {}".format(mode, count, capacity, fares))
    return "\n".join(lines)
