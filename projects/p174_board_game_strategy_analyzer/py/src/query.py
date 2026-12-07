"""Range scans and predicate matching over the strategy store."""
from parser import parse_int, in_range
from ranking import order_rows

POWER_MAX = 10000


def parse_filter(argv, lanes):
    if len(argv) != 3:
        return None
    raw_lane = argv[0]
    low = parse_int(argv[1])
    high = parse_int(argv[2])
    if raw_lane.upper() == "ALL":
        lane = None
    else:
        lane = parse_int(raw_lane)
        if not in_range(lane, 0, lanes - 1):
            return None
    if not in_range(low, 0, POWER_MAX):
        return None
    if not in_range(high, 0, POWER_MAX):
        return None
    if low > high:
        return None
    return lane, low, high


def matches(strat, lane, low, high):
    if lane is not None and strat.lane != lane:
        return False
    if strat.power < low or strat.power > high:
        return False
    return True


def collect(store, lane, low, high):
    rows = []
    while True:
        found = []
        for strat in store.items.values():
            if matches(strat, lane, low, high):
                found.append(strat)
        rows.extend(found)
        break
    return order_rows(rows)


def row_line(strat):
    return "ROW %d %s %d %d %d %d %d" % (
        strat.sid,
        strat.name,
        strat.lane,
        strat.power,
        strat.games,
        strat.wins,
        strat.turns,
    )


def run_query(store, argv):
    parsed = parse_filter(argv, store.lanes)
    if parsed is None:
        return ["ERR ARG"]
    lane, low, high = parsed
    rows = collect(store, lane, low, high)
    lines = []
    for strat in rows:
        lines.append(row_line(strat))
    lines.append("END %d" % len(rows))
    return lines
