"""stdin-to-stdout command router for the mosaic engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def numeric_command(store, tokens):
    """Dispatch the fixed-arity numeric commands."""
    command = tokens[0]
    if command == "ADD":
        parser.expect_argc(tokens, 5)
        pid = parser.expect_id(tokens[1])
        cid = parser.expect_id(tokens[2])
        cell = parser.parse_int(tokens[3], 0, 63)
        duration = parser.parse_int(tokens[4], 100, 600000)
        speed = parser.parse_int(tokens[5], 250, 40000)
        return mutations.add_clip(store, pid, cid, cell, duration, speed)
    if command == "MOVE":
        parser.expect_argc(tokens, 2)
        return mutations.move_clip(store, parser.expect_id(tokens[1]), parser.parse_int(tokens[2], 0, 63))
    if command == "UPDATE":
        parser.expect_argc(tokens, 3)
        cid = parser.expect_id(tokens[1])
        duration = parser.parse_int(tokens[2], 100, 600000)
        speed = parser.parse_int(tokens[3], 250, 40000)
        return mutations.update_clip(store, cid, duration, speed)
    return None


def query_command(store, tokens):
    """Validate QUERY syntax and optional filter range."""
    if len(tokens) == 2:
        return query.query_report(store, parser.expect_id(tokens[1]))
    if len(tokens) != 5:
        raise parser.CommandError("SYNTAX")
    pid = parser.expect_id(tokens[1])
    field = tokens[2]
    if field not in ("cell", "duration", "speed"):
        raise parser.CommandError("ARGS")
    low = parser.parse_int(tokens[3], 0, 1000000000)
    high = parser.parse_int(tokens[4], 0, 1000000000)
    if low > high:
        raise parser.CommandError("ARGS")
    return query.query_report(store, pid, field, low, high)


def dispatch(store, line):
    """Execute one line and return its complete output block."""
    tokens = parser.tokenize(line)
    if len(tokens) == 0:
        return None
    command = tokens[0]
    if command == "CREATE":
        parser.expect_argc(tokens, 3)
        return mutations.create_project(
            store,
            parser.expect_id(tokens[1]),
            parser.parse_int(tokens[2], 1, 8),
            parser.parse_int(tokens[3], 1, 8),
        )
    if command == "REMOVE":
        parser.expect_argc(tokens, 1)
        return mutations.remove_clip(store, parser.expect_id(tokens[1]))
    if command == "UNDO":
        parser.expect_argc(tokens, 0)
        return "OK UNDO %s" % history.undo(store)
    if command == "QUERY":
        return query_command(store, tokens)
    if command == "RANK":
        parser.expect_argc(tokens, 2)
        return ranking.rank_report(
            store, parser.expect_id(tokens[1]), parser.parse_int(tokens[2], 1, 1024)
        )
    if command == "STATS":
        parser.expect_argc(tokens, 1)
        return analytics.stats_report(store, parser.expect_id(tokens[1]))
    numeric = numeric_command(store, tokens)
    if numeric is not None:
        return numeric
    raise parser.CommandError("SYNTAX")


def run():
    """Drain stdin, recover from every command error, and flush line blocks."""
    store = Store()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if len(tokens) == 1 and tokens[0] == "QUIT":
            break
        if len(tokens) == 0:
            continue
        try:
            output = dispatch(store, raw)
        except parser.CommandError as error:
            print("ERR %s" % error.code)
            continue
        if output is not None:
            print(output)


if __name__ == "__main__":
    run()
