"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import store

MUTATIONS = ("SPAWN", "ENGAGE", "RELOAD", "UPGRADE")


def handle_init(world, stack, tokens):
    if not parser.has_args(tokens, 2):
        return (world, "ERR ARGS")
    ok, soldiers = parser.arg_int(tokens, 1)
    if not ok:
        return (world, "ERR ARGS")
    ok, funds = parser.arg_int(tokens, 2)
    if not ok:
        return (world, "ERR ARGS")
    if not parser.in_range(soldiers, 1, 20) or not parser.in_range(funds, 0, 100000):
        return (world, "ERR RANGE")
    history.clear(stack)
    fresh = store.make_world(soldiers, funds)
    return (fresh, "OK INIT soldiers=%d funds=%d" % (soldiers, funds))


def handle_mutation(world, stack, tokens):
    name = parser.cmd_name(tokens)
    history.push(stack, world)
    if name == "SPAWN":
        out = mutations.spawn(world, tokens)
    elif name == "ENGAGE":
        out = mutations.engage(world, tokens)
    elif name == "RELOAD":
        out = mutations.reload(world, tokens)
    else:
        out = mutations.upgrade(world, tokens)
    if not out.startswith("OK "):
        history.pop(stack)
    return (world, out)


def process(world, stack, tokens):
    name = parser.cmd_name(tokens)
    if name == "INIT":
        return handle_init(world, stack, tokens)
    if not world["inited"]:
        return (world, "ERR NO_INIT")
    if name == "UNDO":
        if not parser.has_args(tokens, 0):
            return (world, "ERR ARGS")
        return (world, history.undo(world, stack))
    if name == "QUERY":
        return (world, query.dispatch(world, tokens))
    if name == "STATS":
        if not parser.has_args(tokens, 0):
            return (world, "ERR ARGS")
        return (world, analytics.stats_report(world))
    if name in MUTATIONS:
        return handle_mutation(world, stack, tokens)
    return (world, "ERR UNKNOWN_CMD")


def main():
    world = store.empty_world()
    stack = history.make_history()
    data = sys.stdin.read()
    for line in data.splitlines():
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if parser.cmd_name(tokens) == "QUIT":
            break
        world, out = process(world, stack, tokens)
        if out:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
