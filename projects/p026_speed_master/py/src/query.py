"""Filtering and range scans over the lap log plus the QUERY command."""

try:
    from . import parser
except ImportError:
    import parser



def cmd_query(store, stack, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    cid, err = parser.parse_id_arg(tokens, 1)
    if err is not None:
        return [err]
    car = store.find_car(cid)
    if car is None:
        return ["ERR NO_CAR"]
    best = "-" if car.best_ms < 0 else str(car.best_ms)
    line = "CAR " + cid
    line += " top=" + str(car.top)
    line += " accel=" + str(car.accel)
    line += " grip=" + str(car.grip)
    line += " boosts=" + str(car.boosts)
    line += " laps=" + str(car.laps)
    line += " best=" + best
    return [line]


def track_entries(store, tid):
    """Best time per car on one circuit as (ms, car_id) pairs."""
    best_by_car = {}
    for lap in store.laps:
        if lap.tid != tid:
            continue
        seen = best_by_car.get(lap.cid)
        if seen is None or lap.ms < seen:
            best_by_car[lap.cid] = lap.ms
    entries = []
    for cid in best_by_car:
        entries.append((best_by_car[cid], cid))
    return entries


def laps_in_range(store, low_ms, high_ms):
    picked = []
    for lap in store.laps:
        if lap.ms < low_ms or lap.ms > high_ms:
            continue
        picked.append(lap)
    return picked


def count_laps_for(store, cid):
    total = 0
    for lap in store.laps:
        if lap.cid == cid:
            total += 1
    return total
