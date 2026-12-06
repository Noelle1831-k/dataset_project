"""Command router and stdin/stdout execution loop for the transport engine."""

import sys

import analytics
import mutations
import query
import ranking
from history import History
from parser import MAX_HOPS, int_in_range, is_comment, parse_int, tokenize, valid_id
from store import Store


def handle_plan(store, args):
    if len(args) != 4:
        return "ERR ARG_COUNT"
    if not valid_id(args[0]) or not valid_id(args[1]):
        return "ERR BAD_ID"
    criterion = args[2]
    if criterion not in query.CRITERIA:
        return "ERR BAD_METRIC"
    hops = parse_int(args[3])
    if hops is None:
        return "ERR BAD_INT"
    if not int_in_range(hops, 0, MAX_HOPS):
        return "ERR RANGE"
    if not store.has_stop(args[0]) or not store.has_stop(args[1]):
        return "ERR NO_STOP"
    state = query.plan_journey(store, args[0], args[1], criterion, hops)
    if state is None:
        return "ERR NO_PATH"
    totals, path = state
    joined = "+".join(path) if len(path) > 0 else "-"
    return "PATH %d %d %d %d %s" % (
        totals[0], totals[1], totals[2], totals[3], joined
    )


def handle_query(store, args):
    if len(args) != 2:
        return "ERR ARG_COUNT"
    if not valid_id(args[0]):
        return "ERR BAD_ID"
    bound = parse_int(args[1])
    if bound is None:
        return "ERR BAD_INT"
    if not int_in_range(bound, 0, 100000):
        return "ERR RANGE"
    if not store.has_stop(args[0]):
        return "ERR NO_STOP"
    rows = query.departures(store, args[0], bound)
    if len(rows) == 0:
        return "NONE"
    lines = []
    for minutes, fare, route_id, dst, dist in rows:
        lines.append("ROUTE %s %s %d %d %d" % (route_id, dst, minutes, fare, dist))
    return "\n".join(lines)


def handle_rank(store, args):
    if len(args) != 2:
        return "ERR ARG_COUNT"
    k = parse_int(args[0])
    if k is None:
        return "ERR BAD_INT"
    if not int_in_range(k, 1, 100000):
        return "ERR RANGE"
    if args[1] not in ranking.METRICS:
        return "ERR BAD_METRIC"
    return "\n".join(ranking.format_rank(ranking.rank_stops(store, k, args[1])))


def dispatch(store, history, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "STOP_ADD":
        code = mutations.stop_add(store, history, args)
        if code is not None:
            return "ERR " + code
        return "OK STOP %s %s" % (args[0], store.get_zone(args[0]))
    if command == "ROUTE_ADD":
        code = mutations.route_add(store, history, args)
        if code is not None:
            return "ERR " + code
        return "OK ROUTE " + args[0]
    if command == "ROUTE_UPD":
        code = mutations.route_upd(store, history, args)
        if code is not None:
            return "ERR " + code
        return "OK UPD " + args[0]
    if command == "ROUTE_DEL":
        code = mutations.route_del(store, history, args)
        if code is not None:
            return "ERR " + code
        return "OK DEL " + args[0]
    if command == "PLAN":
        return handle_plan(store, args)
    if command == "QUERY":
        return handle_query(store, args)
    if command == "RANK":
        return handle_rank(store, args)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR ARG_COUNT"
        kind = history.undo(store)
        if kind is None:
            return "ERR NO_HISTORY"
        return "OK UNDO " + kind
    if command == "STATS":
        if len(args) != 0:
            return "ERR ARG_COUNT"
        return analytics.summarize(store)
    return "ERR UNKNOWN"


def execute(stream):
    store = Store()
    history = History()
    for raw in stream:
        tokens = tokenize(raw)
        if len(tokens) == 0 or is_comment(tokens):
            continue
        if tokens[0].upper() == "QUIT":
            break
        line = dispatch(store, history, tokens)
        for part in line.split("\n"):
            print(part)
    return 0


def main():
    status = execute(sys.stdin)
    return status


if __name__ == "__main__":
    sys.exit(main())
