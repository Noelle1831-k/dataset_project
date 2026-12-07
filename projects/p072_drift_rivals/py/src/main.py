"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import World

def need_init(world):
    if world.inited:
        return None
    return "NO_INIT"


def cmd_init(world, hist, args, out):
    if len(args) != 2:
        return "BAD_SYNTAX"
    base = parser.to_int(args[0])
    segments = parser.to_int(args[1])
    if not parser.in_range(base, 1, 1000):
        return "BAD_ARG"
    if not parser.in_range(segments, 1, 64):
        return "RANGE"
    world.init(base, segments)
    hist.clear()
    out.append("OK INIT base=%d segments=%d" % (base, segments))
    return None


def cmd_add(world, hist, args, out):
    if len(args) != 4:
        return "BAD_SYNTAX"
    cid = parser.to_int(args[0])
    if not parser.in_range(cid, 1, 100000):
        return "BAD_ARG"
    if not parser.is_name(args[1]):
        return "BAD_ARG"
    grip = parser.to_int(args[2])
    power = parser.to_int(args[3])
    if not parser.in_range(grip, 1, 100) or not parser.in_range(power, 1, 100):
        return "RANGE"
    if world.find(cid) is not None:
        return "DUP_ID"
    hist.push(world.snapshot())
    world.add_car(cid, args[1], grip, power)
    out.append("OK ADD_CAR %d" % cid)
    return None


def cmd_run(world, hist, args, out):
    if len(args) != 4:
        return "BAD_SYNTAX"
    cid = parser.to_int(args[0])
    if cid is None:
        return "BAD_ARG"
    car = world.find(cid)
    if car is None:
        return "NO_CAR"
    speed = parser.to_int(args[1])
    entry = parser.to_int(args[2])
    drift = parser.to_int(args[3])
    if not parser.in_range(speed, 1, 300):
        return "RANGE"
    if not parser.in_range(entry, 0, 100):
        return "RANGE"
    if not parser.in_range(drift, 0, 100):
        return "RANGE"
    hist.push(world.snapshot())
    result = mutations.simulate_run(world, car, speed, entry, drift)
    out.append("OK RUN %d score=%d best=%d damage=%d combo=%d"
               % (cid, result["score"], result["best"],
                  result["damage"], result["combo"]))
    return None


def cmd_upgrade(world, hist, args, out):
    if len(args) != 3:
        return "BAD_SYNTAX"
    cid = parser.to_int(args[0])
    if cid is None:
        return "BAD_ARG"
    car = world.find(cid)
    if car is None:
        return "NO_CAR"
    dg = parser.to_int(args[1])
    dp = parser.to_int(args[2])
    if not parser.in_range(dg, -10, 10) or not parser.in_range(dp, -10, 10):
        return "RANGE"
    hist.push(world.snapshot())
    mutations.apply_upgrade(car, dg, dp)
    out.append("OK UPGRADE %d grip=%d power=%d" % (cid, car.grip, car.power))
    return None


def cmd_undo(world, hist, args, out):
    if len(args) != 1:
        return "BAD_SYNTAX"
    k = parser.to_int(args[0])
    if not parser.in_range(k, 1, 2000):
        return "RANGE"
    if k > hist.depth():
        return "BAD_STATE"
    hist.rollback(world, k)
    out.append("OK UNDO %d" % k)
    return None


def cmd_query(world, hist, args, out):
    if len(args) == 2 and args[0] == "rank":
        limit = parser.to_int(args[1])
        if not parser.in_range(limit, 1, 100):
            return "LIMIT"
        for line in query.listing(world, limit):
            out.append(line)
        return None
    if len(args) != 1:
        return "BAD_SYNTAX"
    cid = parser.to_int(args[0])
    if cid is None:
        return "BAD_ARG"
    line = query.lookup_line(world, cid)
    if line is None:
        return "NO_CAR"
    out.append(line)
    return None


def cmd_rank(world, hist, args, out):
    if len(args) != 1:
        return "BAD_SYNTAX"
    limit = parser.to_int(args[0])
    if not parser.in_range(limit, 1, 100):
        return "LIMIT"
    for line in query.listing(world, limit):
        out.append(line)
    return None


def cmd_stats(world, hist, args, out):
    if len(args) != 0:
        return "BAD_SYNTAX"
    report = analytics.build_stats(world)
    out.append(analytics.stats_line(report))
    return None


def cmd_state(world, hist, args, out):
    if len(args) != 0:
        return "BAD_SYNTAX"
    out.append("STATE base=%d segments=%d cars=%d runs=%d"
               % (world.base, world.segments, world.count(), world.runs))
    for cid in world.ordered_ids():
        out.append(query.car_line(world.cars[cid]))
    return None


HANDLERS = {
    "INIT": cmd_init,
    "ADD_CAR": cmd_add,
    "RUN": cmd_run,
    "UPGRADE": cmd_upgrade,
    "UNDO": cmd_undo,
    "QUERY": cmd_query,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
    "STATE": cmd_state,
}


def dispatch(world, hist, tokens, out):
    name = tokens[0]
    if name == "QUIT":
        return "QUIT"
    handler = HANDLERS.get(name)
    if handler is None:
        out.append("ERR BAD_SYNTAX")
        return None
    guard = need_init(world)
    if guard is not None and name != "INIT":
        out.append("ERR " + guard)
        return None
    code = handler(world, hist, tokens[1:], out)
    if code is not None:
        out.append("ERR " + code)
    return None


def run_stream(text):
    world = World()
    hist = history.History()
    lines = []
    for raw in text.splitlines():
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        out = []
        status = dispatch(world, hist, tokens, out)
        for line in out:
            lines.append(line)
        if status == "QUIT":
            lines.append("OK BYE")
            break
    return lines


def main():
    data = sys.stdin.read()
    for line in run_stream(data):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
