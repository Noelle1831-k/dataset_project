"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, parse_args, parse_int, in_range
from store import make_world, MAX_GOLD, MAX_SUPPLY
import mutations
import history
import query
import analytics


def handle_init(world, tokens):
    vals = parse_args(tokens, 3)
    if vals is None:
        return ["ERR ARGS"]
    gold, supply, limit = vals
    ok = in_range(gold, 0, MAX_GOLD)
    ok = ok and in_range(supply, 0, MAX_SUPPLY)
    ok = ok and in_range(limit, 1, 1000)
    if not ok:
        return ["ERR RANGE"]
    world.reset(gold, supply, limit)
    return ["OK INIT %d %d %d" % (gold, supply, limit)]


def handle_query(world, tokens):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    kind = tokens[1]
    value = parse_int(tokens[2])
    if value is None:
        return ["ERR ARGS"]
    if kind != "SECTOR" and kind != "TOP":
        return ["ERR ARGS"]
    return query.query_lines(world, kind, value)


def dispatch(world, tokens):
    cmd = tokens[0]
    if cmd == "QUIT":
        return None
    if cmd == "INIT":
        return handle_init(world, tokens)
    if not world.initialized:
        return ["ERR STATE"]
    if cmd == "RECRUIT":
        vals = parse_args(tokens, 1)
        if vals is None:
            return ["ERR ARGS"]
        return [mutations.recruit(world, vals[0])]
    if cmd == "DEPLOY":
        vals = parse_args(tokens, 2)
        if vals is None:
            return ["ERR ARGS"]
        return [mutations.deploy(world, vals[0], vals[1])]
    if cmd == "STEP":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return [mutations.step(world)]
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        result = history.undo(world)
        if result is None:
            return ["ERR NO_UNDO"]
        return ["OK UNDO %d %d" % result]
    if cmd == "STATE":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return query.state_lines(world)
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return analytics.stats_lines(world)
    if cmd == "QUERY":
        return handle_query(world, tokens)
    return ["ERR UNKNOWN"]


def run(lines):
    world = make_world()
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        out = dispatch(world, tokens)
        if out is None:
            break
        for line in out:
            print(line)
    return 0


def main():
    data = sys.stdin.read()
    lines = data.splitlines()
    return run(lines)


if __name__ == "__main__":
    sys.exit(main())
