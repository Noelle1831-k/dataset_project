"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import store


def cmd_init(emp, hist, toks):
    if not parser.arity(toks, 4):
        return ["ERR SYNTAX"]
    gold = parser.parse_bounded(toks[1], 0, parser.MAX_RESOURCE)
    food = parser.parse_bounded(toks[2], 0, parser.MAX_RESOURCE)
    wood = parser.parse_bounded(toks[3], 0, parser.MAX_RESOURCE)
    if gold is None or food is None or wood is None:
        return ["ERR ARG"]
    hist.clear()
    fresh = store.new_empire(gold, food, wood)
    store.restore(emp, store.capture(fresh))
    return ["INIT ok gold=%d food=%d wood=%d" % (emp.gold, emp.food, emp.wood)]


def cmd_build(emp, hist, toks):
    if not parser.arity(toks, 3):
        return ["ERR SYNTAX"]
    btype = toks[1].upper()
    if btype not in store.BUILDING_ORDER:
        return ["ERR DOMAIN"]
    count = parser.parse_bounded(toks[2], 1, parser.MAX_COUNT)
    if count is None:
        return ["ERR ARG"]
    if not mutations.affordable_build(emp, btype, count):
        return ["ERR RESOURCE"]
    hist.push(emp)
    return [mutations.apply_build(emp, btype, count)]


def cmd_train(emp, hist, toks):
    if not parser.arity(toks, 3):
        return ["ERR SYNTAX"]
    utype = toks[1].upper()
    if utype not in store.UNIT_ORDER:
        return ["ERR DOMAIN"]
    count = parser.parse_bounded(toks[2], 1, parser.MAX_COUNT)
    if count is None:
        return ["ERR ARG"]
    if not mutations.affordable_train(emp, utype, count):
        return ["ERR RESOURCE"]
    hist.push(emp)
    return [mutations.apply_train(emp, utype, count)]


def cmd_raid(emp, hist, toks):
    if not parser.arity(toks, 3):
        return ["ERR SYNTAX"]
    target = parser.parse_name(toks[1])
    if target is None:
        return ["ERR DOMAIN"]
    garrison = parser.parse_bounded(toks[2], 1, parser.MAX_GARRISON)
    if garrison is None:
        return ["ERR ARG"]
    hist.push(emp)
    return [mutations.apply_raid(emp, target, garrison)]


def cmd_tick(emp, hist, toks):
    if not parser.arity(toks, 2):
        return ["ERR SYNTAX"]
    ticks = parser.parse_bounded(toks[1], 1, parser.MAX_TICKS)
    if ticks is None:
        return ["ERR ARG"]
    hist.push(emp)
    return [mutations.apply_tick(emp, ticks)]


def cmd_undo(emp, hist, toks):
    if not parser.arity(toks, 1):
        return ["ERR SYNTAX"]
    remaining = hist.undo(emp)
    if remaining is None:
        return ["ERR EMPTY_HISTORY"]
    return ["UNDO ok depth=%d" % remaining]


def cmd_query(emp, hist, toks):
    if len(toks) < 2:
        return ["ERR SYNTAX"]
    sub = toks[1].upper()
    if sub == "BUILDINGS" and parser.arity(toks, 2):
        return query.buildings(emp)
    if sub == "UNITS" and parser.arity(toks, 2):
        return query.units(emp)
    if sub == "RES" and parser.arity(toks, 2):
        return query.resources(emp, hist.depth())
    if sub == "TOP" and parser.arity(toks, 3):
        k = parser.parse_bounded(toks[2], 1, 50)
        if k is None:
            return ["ERR ARG"]
        return query.top(emp, k)
    if sub == "RANGE" and parser.arity(toks, 4):
        low = parser.parse_bounded(toks[2], 0, parser.MAX_COUNT)
        high = parser.parse_bounded(toks[3], 0, parser.MAX_COUNT)
        if low is None or high is None:
            return ["ERR ARG"]
        if low > high:
            return ["ERR ARG"]
        return query.in_range(emp, low, high)
    return ["ERR SYNTAX"]


def cmd_stats(emp, hist, toks):
    if not parser.arity(toks, 1):
        return ["ERR SYNTAX"]
    return analytics.stats(emp, hist.depth())


def dispatch(emp, hist, toks):
    cmd = toks[0].upper()
    if cmd == "QUIT":
        return None
    if cmd == "INIT":
        return cmd_init(emp, hist, toks)
    if cmd == "BUILD":
        return cmd_build(emp, hist, toks)
    if cmd == "TRAIN":
        return cmd_train(emp, hist, toks)
    if cmd == "RAID":
        return cmd_raid(emp, hist, toks)
    if cmd == "TICK":
        return cmd_tick(emp, hist, toks)
    if cmd == "UNDO":
        return cmd_undo(emp, hist, toks)
    if cmd == "QUERY":
        return cmd_query(emp, hist, toks)
    if cmd == "STATS":
        return cmd_stats(emp, hist, toks)
    return ["ERR SYNTAX"]


def main():
    emp = store.new_empire(0, 0, 0)
    hist = history.History()
    for line in sys.stdin:
        toks = parser.tokenize(line)
        if not toks:
            continue
        result = dispatch(emp, hist, toks)
        if result is None:
            break
        for row in result:
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
