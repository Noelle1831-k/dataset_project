"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def numeric_args(args):
    values = []
    for token in args:
        value = parser.parse_int(token)
        if value is None:
            return None
        values.append(value)
    return values


def dispatch_state(world, args):
    if len(args) != 1:
        return "ERR ARGS"
    fighter = world.find(args[0])
    if fighter is None:
        return "ERR ID"
    status = "alive" if fighter.alive else "dead"
    return "OK STATE %s %d %d %d %d %d %d %d %s" % (
        fighter.fid, fighter.hp, fighter.max_hp, fighter.atk,
        fighter.defense, fighter.energy, fighter.score, fighter.kills, status,
    )


def dispatch_query(world, args):
    if not args:
        return "ERR ARGS"
    mode = args[0].lower()
    if mode == query.MODE_HP:
        if len(args) != 3:
            return "ERR ARGS"
        bounds = numeric_args(args[1:])
        if bounds is None:
            return "ERR ARGS"
        low, high = bounds[0], bounds[1]
        if low < 0 or high > 1000000000 or low > high:
            return "ERR RANGE"
        return query.scan(world, mode, low, high)
    if mode not in (query.MODE_ALL, query.MODE_ALIVE, query.MODE_DEAD):
        return "ERR MODE"
    if len(args) != 1:
        return "ERR ARGS"
    return query.scan(world, mode, 0, 0)


def dispatch(world, tokens):
    verb = tokens[0].lower()
    args = tokens[1:]
    if verb == "quit":
        return None
    if verb == "init":
        if len(args) != 2:
            return "ERR ARGS"
        values = numeric_args(args)
        if values is None:
            return "ERR ARGS"
        return mutations.cmd_init(world, values[0], values[1])
    if verb == "add":
        if len(args) != 4:
            return "ERR ARGS"
        values = numeric_args(args[1:])
        if values is None:
            return "ERR ARGS"
        return mutations.cmd_add(world, args[0], values[0], values[1], values[2])
    if verb == "act":
        if len(args) != 3:
            return "ERR ARGS"
        return mutations.cmd_act(world, args[0], args[1], args[2].lower())
    if verb == "step":
        if len(args) != 1:
            return "ERR ARGS"
        value = parser.parse_int(args[0])
        if value is None:
            return "ERR ARGS"
        return mutations.cmd_step(world, value)
    if verb == "undo":
        if len(args) != 1:
            return "ERR ARGS"
        value = parser.parse_int(args[0])
        if value is None or value < 0:
            return "ERR ARGS" if value is None else "ERR RANGE"
        return history.run(world, value)
    if verb == "unlock":
        if len(args) != 1:
            return "ERR ARGS"
        return mutations.cmd_unlock(world, args[0].lower())
    if verb == "state":
        return dispatch_state(world, args)
    if verb == "query":
        return dispatch_query(world, args)
    if verb == "rank":
        if len(args) != 1:
            return "ERR ARGS"
        value = parser.parse_int(args[0])
        if value is None:
            return "ERR ARGS"
        if value < 1 or value > 1000:
            return "ERR RANGE"
        return ranking.run(world, value)
    if verb == "stats":
        if len(args) != 0:
            return "ERR ARGS"
        return analytics.summarize(world)
    return "ERR CMD"


def main():
    world = store.World()
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        result = dispatch(world, tokens)
        if result is None:
            break
        print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
