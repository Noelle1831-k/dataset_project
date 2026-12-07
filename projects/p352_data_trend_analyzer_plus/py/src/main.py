"""Command router and stdin-to-stdout execution loop."""

import sys

from analytics import compute_stats, compute_trend, forecast
from history import History
from mutations import apply_add, apply_create, apply_del
from parser import parse_line
from query import query_list, query_range
from ranking import rank_series
from store import empty_store, series_count


def print_error(code):
    print(f"ERR {code}")


def run_list(store):
    rows = query_list(store)
    print(f"LIST {len(rows)}")
    for series in rows:
        print(f"S {series['id']} {series['label']} {series_count(series)}")


def run_range(store, req):
    points = query_range(store, req["id"], req["lo"], req["hi"])
    if points is None:
        print_error("ID")
        return
    print(f"RANGE {req['id']} {len(points)}")
    for x, y in points:
        print(f"P {x} {y}")


def run_stats(store, req):
    series = store.series.get(req["id"])
    if series is None:
        print_error("ID")
        return
    stats = compute_stats(series)
    if stats is None:
        print_error("EMPTY")
        return
    print(f"STATS {req['id']} {stats['n']} {stats['sum']} {stats['min']} {stats['max']} "
          f"{stats['mean']} {stats['median']} {stats['mad']}")


def run_trend(store, req):
    series = store.series.get(req["id"])
    if series is None:
        print_error("ID")
        return
    trend = compute_trend(series)
    if trend is None:
        print_error("EMPTY")
        return
    print(f"TREND {req['id']} {trend['n']} {trend['slope']} {trend['direction']}")


def run_forecast(store, req):
    series = store.series.get(req["id"])
    if series is None:
        print_error("ID")
        return
    rows = forecast(series, req["steps"])
    if rows is None:
        print_error("EMPTY")
        return
    print(f"FORECAST {req['id']} {len(rows)}")
    for x, y in rows:
        print(f"F {x} {y}")


def run_rank(store, req):
    rows = rank_series(store, req["k"])
    print(f"RANK {len(rows)}")
    for position, row in enumerate(rows, 1):
        print(f"R {position} {row['id']} {row['slope']}")


def dispatch(store, history, req):
    cmd = req["cmd"]
    if cmd == "CREATE":
        code = apply_create(store, history, req["id"], req["label"])
        if code != "OK":
            print_error(code)
        else:
            print(f"CREATED {req['id']}")
    elif cmd == "ADD":
        code = apply_add(store, history, req["id"], req["x"], req["y"])
        if code != "OK":
            print_error(code)
        else:
            print(f"PUT {req['id']} {req['x']} {req['y']}")
    elif cmd == "DEL":
        code = apply_del(store, history, req["id"], req["x"])
        if code != "OK":
            print_error(code)
        else:
            print(f"DELETED {req['id']} {req['x']}")
    elif cmd == "LIST":
        run_list(store)
    elif cmd == "RANGE":
        run_range(store, req)
    elif cmd == "STATS":
        run_stats(store, req)
    elif cmd == "TREND":
        run_trend(store, req)
    elif cmd == "FORECAST":
        run_forecast(store, req)
    elif cmd == "RANK":
        run_rank(store, req)
    elif cmd == "UNDO":
        operation = history.undo(store)
        if operation is None:
            print_error("EMPTY")
        else:
            print(f"UNDONE {operation}")


def main():
    store = empty_store()
    history = History()
    for raw in sys.stdin:
        text = raw.strip()
        if len(text) == 0:
            continue
        if text == "QUIT":
            break
        req = parse_line(text)
        if req is None:
            continue
        if "err" in req:
            print_error(req["err"])
        else:
            dispatch(store, history, req)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
