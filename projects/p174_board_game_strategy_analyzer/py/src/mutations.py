"""State transitions: add, move (turn action) and delete."""
from store import Strategy
from parser import parse_int, in_range, valid_name

FROZEN_GAMES = 500
POWER_MAX = 10000


def _clamp(value):
    if value < 0:
        return 0
    if value > POWER_MAX:
        return POWER_MAX
    return value


def add_strategy(store, history, argv):
    if len(argv) != 4:
        return "ERR ARG"
    sid = parse_int(argv[0])
    lane = parse_int(argv[2])
    power = parse_int(argv[3])
    name = argv[1]
    if not in_range(sid, 1, 1000000):
        return "ERR ARG"
    if not in_range(lane, 0, store.lanes - 1):
        return "ERR ARG"
    if not in_range(power, 0, POWER_MAX):
        return "ERR ARG"
    if not valid_name(name):
        return "ERR ARG"
    if store.has(sid):
        return "ERR DUP_ID"
    if store.count() >= store.capacity:
        return "ERR CAPACITY"
    strat = Strategy(sid, name, lane, power)
    history.push("A", strat.snapshot())
    store.insert(strat)
    return "OK ADD %d" % sid


def move_strategy(store, history, argv):
    if len(argv) != 4:
        return "ERR ARG"
    sid = parse_int(argv[0])
    lane = parse_int(argv[1])
    delta = parse_int(argv[2])
    turns = parse_int(argv[3])
    if not in_range(sid, 1, 1000000):
        return "ERR ARG"
    if lane is None or turns is None or delta is None:
        return "ERR ARG"
    strat = store.get(sid)
    if strat is None:
        return "ERR NO_ID"
    if strat.games >= FROZEN_GAMES:
        return "ERR FROZEN"
    if not in_range(lane, 0, store.lanes - 1):
        return "ERR ARG"
    if not in_range(delta, -POWER_MAX, POWER_MAX):
        return "ERR ARG"
    if not in_range(turns, 0, 1000):
        return "ERR ARG"
    previous = strat.snapshot()
    history.push("M", previous)
    source_lane = strat.lane
    strat.lane = lane
    strat.power = _clamp(strat.power + delta)
    strat.turns += turns
    strat.games += 1
    won = strat.power >= 5000 and lane != source_lane
    if won:
        strat.wins += 1
    verdict = "win" if won else "loss"
    return "OK MOVE %d %s %d" % (sid, verdict, strat.power)


def delete_strategy(store, history, argv):
    if len(argv) != 1:
        return "ERR ARG"
    sid = parse_int(argv[0])
    if not in_range(sid, 1, 1000000):
        return "ERR ARG"
    strat = store.get(sid)
    if strat is None:
        return "ERR NO_ID"
    history.push("D", strat.snapshot())
    store.remove(sid)
    return "OK DEL %d" % sid
