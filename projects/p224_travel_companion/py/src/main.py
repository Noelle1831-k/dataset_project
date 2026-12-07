"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from parser import ParseError, parse_int, require_args
from store import Store


def handle_add(store, args):
    require_args(args, 7)
    rid = parser.parse_id(args[0])
    name = parser.parse_name(args[1])
    mode = parser.parse_mode(args[2])
    start = parse_int(args[3], 0, parser.START_MAX)
    end = parse_int(args[4], 0, parser.START_MAX)
    dist = parse_int(args[5], 1, parser.DIST_MAX)
    cost = parse_int(args[6], 0, parser.COST_MAX)
    return mutations.add_leg(store, rid, name, mode, start, end, dist, cost)


def handle_update(store, args):
    require_args(args, 3)
    rid = parser.parse_id(args[0])
    field = parser.parse_field(args[1])
    return mutations.update_leg(store, rid, field, args[2])


def handle_get(store, args):
    require_args(args, 1)
    return query.get_route(store, parser.parse_id(args[0]))


def handle_list(store, args):
    require_args(args, 2)
    mode = None if args[0] == "*" else parser.parse_mode(args[0])
    cap = parser.parse_optional_int(args[1], 0, parser.COST_MAX)
    return query.list_routes(store, mode, cap)


def handle_rank(store, args):
    require_args(args, 2)
    k = parse_int(args[0], 1, parser.K_MAX)
    key = parser.parse_key(args[1])
    return ranking.rank_routes(store, k, key)


def handle_plan(store, args):
    require_args(args, 2)
    win_start = parse_int(args[0], 0, parser.START_MAX)
    win_end = parse_int(args[1], 0, parser.START_MAX)
    if win_end < win_start:
        raise ParseError("ARG")
    return ranking.plan_trip(store, win_start, win_end)


def dispatch(store, cmd, args):
    if cmd == "ADD":
        return handle_add(store, args)
    if cmd == "UPDATE":
        return handle_update(store, args)
    if cmd == "DEL":
        require_args(args, 1)
        return mutations.delete_leg(store, parser.parse_id(args[0]))
    if cmd == "UNDO":
        require_args(args, 0)
        return history.undo_last(store)
    if cmd == "GET":
        return handle_get(store, args)
    if cmd == "LIST":
        return handle_list(store, args)
    if cmd == "RANK":
        return handle_rank(store, args)
    if cmd == "PLAN":
        return handle_plan(store, args)
    if cmd == "STATS":
        require_args(args, 0)
        return analytics.stats(store)
    raise ParseError("SYNTAX")


def main():
    store = Store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        cmd = tokens[0].upper()
        if cmd == "QUIT":
            break
        try:
            lines = dispatch(store, cmd, tokens[1:])
        except ParseError as exc:
            lines = ["ERR " + exc.code]
        for out in lines:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
