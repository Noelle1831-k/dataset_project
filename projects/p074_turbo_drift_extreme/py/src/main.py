"""Command router and stdin/stdout execution loop for Turbo Drift Extreme."""

import sys

from parser import tokenize, parse_int, in_range, parse_word, parse_id
from store import make_world, reset_world, find_car
from mutations import add_car, apply_drift, step_world, VALID_TIERS
from history import record, undo, depth
from query import query_one, query_all
from ranking import rank_lines
from analytics import stats_lines

MAX_STEP = 1000
MAX_UNDO = 100
DEFAULT_TOP = 3
MAX_TOP = 32


def handle_init(world, args):
    if len(args) != 2:
        return ["ERR BAD_ARGS"]
    grip = parse_int(args[0])
    power = parse_int(args[1])
    if not in_range(grip, 1, 100) or not in_range(power, 1, 100):
        return ["ERR BAD_ARGS"]
    reset_world(world, grip, power)
    return ["OK INIT"]


def handle_add(world, args):
    if len(args) != 4:
        return ["ERR BAD_ARGS"]
    cid = parse_id(args[0])
    name = parse_word(args[1], 12)
    grip = parse_int(args[2])
    power = parse_int(args[3])
    if cid is None or name is None:
        return ["ERR BAD_ARGS"]
    if not in_range(grip, 1, 100) or not in_range(power, 1, 100):
        return ["ERR BAD_ARGS"]
    if find_car(world, cid) >= 0:
        return ["ERR DUP_ID"]
    record(world)
    code = add_car(world, cid, name, grip, power)
    if code is not None:
        world["history"].pop()
        return ["ERR " + code]
    return ["OK ADD %d" % cid]


def handle_drift(world, args):
    if len(args) != 3:
        return ["ERR BAD_ARGS"]
    cid = parse_id(args[0])
    tier = parse_int(args[1])
    quality = parse_int(args[2])
    if cid is None or tier is None or quality is None:
        return ["ERR BAD_ARGS"]
    if tier not in VALID_TIERS:
        return ["ERR BAD_ARGS"]
    if not in_range(quality, 1, 100):
        return ["ERR BAD_ARGS"]
    car = None
    for item in world["cars"]:
        if item["id"] == cid:
            car = item
    if car is None:
        return ["ERR NO_CAR"]
    if car["state"] == "SPIN":
        return ["ERR SPUN"]
    record(world)
    gain = apply_drift(world, car, tier, quality)
    return ["OK DRIFT %d %d %d" % (cid, gain, car["combo"])]


def handle_step(world, args):
    if len(args) != 1:
        return ["ERR BAD_ARGS"]
    n = parse_int(args[0])
    if not in_range(n, 1, MAX_STEP):
        return ["ERR BAD_ARGS"]
    record(world)
    tick = step_world(world, n)
    return ["OK STEP %d" % tick]


def handle_undo(world, args):
    if len(args) != 1:
        return ["ERR BAD_ARGS"]
    k = parse_int(args[0])
    if not in_range(k, 1, MAX_UNDO):
        return ["ERR BAD_ARGS"]
    if depth(world) == 0:
        return ["ERR UNDO_EMPTY"]
    code = undo(world, k)
    if code is not None:
        return ["ERR " + code]
    return ["OK UNDO %d" % k]


def handle_query(world, args):
    if len(args) != 1:
        return ["ERR BAD_ARGS"]
    if args[0] == "ALL":
        return query_all(world)
    cid = parse_id(args[0])
    if cid is None:
        return ["ERR BAD_ARGS"]
    lines = query_one(world, cid)
    if lines is None:
        return ["ERR NO_CAR"]
    return lines


def handle_rank(world, args):
    top = DEFAULT_TOP
    if len(args) > 1:
        return ["ERR BAD_ARGS"]
    if len(args) == 1:
        top = parse_int(args[0])
        if not in_range(top, 1, MAX_TOP):
            return ["ERR BAD_ARGS"]
    return rank_lines(world, top)


def dispatch(world, parts):
    cmd = parts[0]
    rest = parts[1:]
    if cmd == "INIT":
        return handle_init(world, rest), False
    if cmd == "QUIT":
        return [], True
    if cmd == "ADD_CAR":
        handler = handle_add
    elif cmd == "DRIFT":
        handler = handle_drift
    elif cmd == "STEP":
        handler = handle_step
    elif cmd == "UNDO":
        handler = handle_undo
    elif cmd == "QUERY":
        handler = handle_query
    elif cmd == "RANK":
        handler = handle_rank
    elif cmd == "STATS":
        handler = handle_stats
    else:
        return ["ERR UNKNOWN"], False
    if not world["init"]:
        return ["ERR NO_INIT"], False
    return handler(world, rest), False


def handle_stats(world, args):
    if len(args) != 0:
        return ["ERR BAD_ARGS"]
    return stats_lines(world)


def main():
    world = make_world()
    lines = sys.stdin.read().split("\n")
    for raw in lines:
        parts = tokenize(raw)
        if len(parts) == 0:
            continue
        out, stop = dispatch(world, parts)
        for line in out:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
