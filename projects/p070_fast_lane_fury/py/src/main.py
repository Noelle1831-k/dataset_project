"""Command router and stdin->stdout execution loop for Fast Lane Fury."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import query
import ranking
from parser import ID_LIMIT, NAME_LIMIT, parse_int, parse_track, tokenize, valid_token
from store import find_car, new_state

FIELD_BOUNDS = {"speed": (50, 400), "grip": (10, 100),
                "reliability": (1, 100)}


def bounded(text, low, high):
    value = parse_int(text)
    if value is None:
        return None, "ERR ARGS"
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None


def cmd_add(state, hist, args):
    if len(args) != 5:
        return ["ERR ARGS"]
    cid, name = args[0], args[1]
    if not valid_token(cid, ID_LIMIT) or not valid_token(name, NAME_LIMIT):
        return ["ERR ARGS"]
    values = []
    for idx, low, high in ((2, 50, 400), (3, 10, 100), (4, 1, 100)):
        value, err = bounded(args[idx], low, high)
        if err is not None:
            return [err]
        values.append(value)
    if find_car(state, cid) is not None:
        return ["ERR DUP_ID"]
    history.push(hist, state)
    err = mutations.add_car(state, cid, name, values[0], values[1], values[2])
    if err is not None:
        return ["ERR " + err]
    return ["OK ADD " + cid]


def cmd_upd(state, hist, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    cid, field, raw = args
    if not valid_token(cid, ID_LIMIT):
        return ["ERR ARGS"]
    if field not in FIELD_BOUNDS:
        return ["ERR BAD_FIELD"]
    low, high = FIELD_BOUNDS[field]
    value, err = bounded(raw, low, high)
    if err is not None:
        return [err]
    if find_car(state, cid) is None:
        return ["ERR NOT_FOUND"]
    history.push(hist, state)
    mutations.update_car(state, cid, field, value)
    return ["OK UPD " + cid + " " + field + " " + str(value)]


def cmd_del(state, hist, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    cid = args[0]
    if not valid_token(cid, ID_LIMIT):
        return ["ERR ARGS"]
    if find_car(state, cid) is None:
        return ["ERR NOT_FOUND"]
    history.push(hist, state)
    mutations.delete_car(state, cid)
    return ["OK DEL " + cid]


def cmd_race(state, hist, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    track = parse_track(args[0])
    if track is None or not valid_token(args[1], ID_LIMIT):
        return ["ERR ARGS"]
    car = find_car(state, args[1])
    if car is None:
        return ["ERR NOT_FOUND"]
    if len(state["results"]) >= 5000:
        return ["ERR FULL"]
    history.push(hist, state)
    total = mutations.record_race(state, track, car)
    if total is None:
        return ["ERR FULL"]
    return ["OK RACE " + track + " " + car["id"] + " " + str(total)]


def cmd_rank(state, hist, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR ARGS"]
    track = parse_track(args[0])
    if track is None:
        return ["ERR ARGS"]
    limit = ranking.DEFAULT_LIMIT
    if len(args) == 2:
        limit, err = bounded(args[1], 1, ranking.MAX_LIMIT)
        if err is not None:
            return [err]
        limit = ranking.clamp_limit(limit)
    rows = ranking.rank_track(state, track, limit)
    lines = ["RANK " + track + " " + str(len(rows))]
    pos = 0
    for row in rows:
        pos += 1
        lines.append(str(pos) + " " + row["car"] + " " + str(row["ms"]))
    return lines


def cmd_list(state, hist, args):
    if len(args) > 1:
        return ["ERR ARGS"]
    min_speed = 0
    if len(args) == 1:
        min_speed = parse_int(args[0])
        if min_speed is None:
            return ["ERR ARGS"]
    cars = query.list_cars(state, min_speed)
    lines = ["LIST " + str(len(cars))]
    for car in cars:
        lines.append(car["id"] + " " + car["name"] + " " + str(car["speed"]) +
                     " " + str(car["grip"]) + " " + str(car["reliability"]))
    return lines


def dispatch(state, hist, line):
    parts = tokenize(line)
    if not parts:
        return []
    cmd = parts[0].upper()
    args = parts[1:]
    if cmd == "ADD":
        return cmd_add(state, hist, args)
    if cmd == "UPD":
        return cmd_upd(state, hist, args)
    if cmd == "DEL":
        return cmd_del(state, hist, args)
    if cmd == "RACE":
        return cmd_race(state, hist, args)
    if cmd == "RANK":
        return cmd_rank(state, hist, args)
    if cmd == "LIST":
        return cmd_list(state, hist, args)
    if cmd == "STATS":
        return [analytics.format_stats(analytics.stats(state))] if not args else ["ERR ARGS"]
    if cmd == "UNDO":
        if args:
            return ["ERR ARGS"]
        if not history.rewind(hist, state):
            return ["ERR EMPTY"]
        return ["OK UNDO"]
    return ["ERR INVALID_CMD"]


def main():
    state = new_state()
    hist = []
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line.upper() == "QUIT":
            break
        for out in dispatch(state, hist, line):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
