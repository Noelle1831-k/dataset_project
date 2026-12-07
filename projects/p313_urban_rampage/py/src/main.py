"""Command router and stdin -> stdout execution loop."""

import os
import sys

if os.path.dirname(os.path.abspath(__file__)) not in sys.path:
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import query
import ranking
import store
from parser import parse_int, parse_range, tokenize


def handle_init(world, hist, tokens):
    if len(tokens) != 4:
        return ["ERR INIT_ARGS"]
    seed = parse_range(tokens[1], -1000000, 1000000000)
    cap = parse_range(tokens[2], 1, 64)
    limit = parse_range(tokens[3], 0, store.MAX_HEAT)
    if seed is None:
        return ["ERR INIT_ARGS"]
    if cap is None or limit is None:
        return ["ERR INIT_RANGE"]
    world.reset(seed, cap, limit)
    hist.clear()
    return ["OK INIT %d %d" % (cap, limit)]


def handle_undo(world, hist, tokens):
    if len(tokens) != 2:
        return ["ERR UNDO_ARGS"]
    count = parse_range(tokens[1], 1, history.UNDO_MAX)
    if count is None:
        return ["ERR UNDO_RANGE"]
    if hist.depth() == 0:
        return ["ERR UNDO_EMPTY"]
    applied = hist.undo(count, world)
    return ["OK UNDO %d %d" % (applied, hist.depth())]


def dispatch(world, hist, line):
    tokens = tokenize(line)
    if len(tokens) == 0:
        return []
    cmd = tokens[0]
    if cmd == "QUIT":
        return None
    if cmd == "INIT":
        return handle_init(world, hist, tokens)
    if not world.has_init:
        return ["ERR NO_INIT"]
    if cmd == "ADD":
        code, fields = mutations.parse_add(tokens[1:])
        if code is not None:
            return [code]
        lines, ticks = mutations.apply_add(world, fields, hist)
        world.tick += ticks
        return lines
    if cmd == "ACT":
        code, args = mutations.parse_act(tokens[1:])
        if code is not None:
            return [code]
        lines, ticks = mutations.apply_act(world, args, hist)
        world.tick += ticks
        return lines
    if cmd == "UNDO":
        return handle_undo(world, hist, tokens)
    if cmd == "QUERY":
        return query.dispatch(world, tokens)
    if cmd == "RANK":
        return ranking.rank(world, tokens)
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR STATS_ARGS"]
        return [analytics.stats(world)]
    if cmd == "STATE":
        if len(tokens) != 1:
            return ["ERR STATE_ARGS"]
        return [analytics.state(world, hist)]
    return ["ERR UNKNOWN_CMD"]


def run(stream):
    world = store.World()
    hist = history.History()
    out = sys.stdout
    for raw in stream:
        line = raw.rstrip("\n")
        lines = dispatch(world, hist, line)
        if lines is None:
            break
        for item in lines:
            out.write(item + "\n")
    out.flush()
    return 0


def main():
    code = run(sys.stdin)
    sys.exit(code)


if __name__ == "__main__":
    main()
