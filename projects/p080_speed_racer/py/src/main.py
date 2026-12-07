"""stdin -> stdout command loop and dispatcher."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def cmd_stats(state, args):
    if not args:
        cars, races, total, avg, best = analytics.global_stats(state)
        return ["STATS cars=%d races=%d total=%d avg=%d best=%d" % (cars, races, total, avg, best)]
    if len(args) != 1:
        return ["ERR ARGS"]
    car = state.cars.get(args[0])
    if car is None:
        return ["ERR NO_CAR"]
    races, total, avg, best = analytics.car_stats(state, car.cid)
    return ["STATS %s races=%d total=%d avg=%d best=%d" % (car.cid, races, total, avg, best)]


def handle(state, hist, line):
    tokens = parser.tokenize(line)
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "QUIT":
        return None
    if cmd == "INIT":
        if len(args) != 1:
            return ["ERR ARGS"]
        if not parser.valid_id(args[0]):
            return ["ERR DOMAIN"]
        hist.clear()
        state.reset(args[0])
        state.initialized = True
        return ["OK " + args[0]]
    if not state.initialized:
        return ["ERR NO_INIT"]
    if cmd == "ADD_CAR":
        return [mutations.cmd_add_car(state, hist, args)]
    if cmd == "TUNE":
        return [mutations.cmd_tune(state, hist, args)]
    if cmd == "RACE":
        return [mutations.cmd_race(state, hist, args)]
    if cmd == "WEATHER":
        return [mutations.cmd_weather(state, hist, args)]
    if cmd == "UNDO":
        if args:
            return ["ERR ARGS"]
        if not hist.undo(state):
            return ["ERR EMPTY_HISTORY"]
        return ["OK %d" % hist.depth()]
    if cmd == "RANK":
        return ranking.cmd_rank(state, args)
    if cmd == "QUERY":
        return query.cmd_query(state, args)
    if cmd == "STATS":
        return cmd_stats(state, args)
    return ["ERR SYNTAX"]


def run():
    state = store.State()
    hist = history.History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        out = handle(state, hist, line)
        if out is None:
            break
        for item in out:
            print(item)
    return 0


if __name__ == "__main__":
    sys.exit(run())
