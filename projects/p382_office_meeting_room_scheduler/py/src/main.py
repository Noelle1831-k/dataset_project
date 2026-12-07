"""Command-line protocol dispatcher for the meeting room scheduler."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def emit_error(code):
    print("ERR %s" % code)


def dispatch(store, undo_stack, tokens):
    command = parser.command_of(tokens)
    if command is None:
        return True
    if command == "QUIT":
        return False
    if command == "ROOM":
        args = parser.parse_uint_args(tokens, 3)
        if args is None:
            emit_error("SYNTAX" if len(tokens) != 4 else "ARG")
            return True
        undo_stack.record(store, "ROOM")
        result = mutations.room_command(store, args[0], args[1], args[2])
        finish_mutation(undo_stack, result)
        return True
    if command == "BOOK":
        args = parser.parse_uint_args(tokens, 5)
        if args is None:
            emit_error("SYNTAX" if len(tokens) != 6 else "ARG")
            return True
        undo_stack.record(store, "BOOK")
        result = mutations.book_command(
            store, args[0], args[1], args[2], args[3], args[4]
        )
        finish_mutation(undo_stack, result)
        return True
    if command == "CANCEL":
        args = parser.parse_uint_args(tokens, 1)
        if args is None:
            emit_error("SYNTAX" if len(tokens) != 2 else "ARG")
            return True
        undo_stack.record(store, "CANCEL")
        result = mutations.cancel_command(store, args[0])
        finish_mutation(undo_stack, result)
        return True
    if command == "MOVE":
        args = parser.parse_uint_args(tokens, 4)
        if args is None:
            emit_error("SYNTAX" if len(tokens) != 5 else "ARG")
            return True
        undo_stack.record(store, "MOVE")
        result = mutations.move_command(store, args[0], args[1], args[2], args[3])
        finish_mutation(undo_stack, result)
        return True
    if command == "QUERY":
        return handle_query(store, tokens)
    if command == "RANK":
        args = parser.parse_uint_args(tokens, 1)
        if args is None:
            emit_error("SYNTAX" if len(tokens) != 2 else "ARG")
            return True
        if args[0] <= 0:
            emit_error("RANGE")
            return True
        for line in ranking.format_rank(ranking.ranked_rooms(store, args[0])):
            print(line)
        return True
    if command == "STATS":
        if len(tokens) != 1:
            emit_error("SYNTAX")
            return True
        print(analytics.format_stats(analytics.collect_stats(store)))
        return True
    if command == "UNDO":
        if len(tokens) != 1:
            emit_error("SYNTAX")
            return True
        action = undo_stack.undo(store)
        if action is None:
            emit_error("NO_UNDO")
        else:
            print("OK UNDO %s" % action)
        return True
    emit_error("UNKNOWN")
    return True


def finish_mutation(undo_stack, result):
    if result["error"] is not None:
        undo_stack.discard()
        emit_error(result["error"])
        return
    print(result["line"])


def handle_query(store, tokens):
    args = parser.parse_uint_args(tokens, 3)
    if args is None:
        emit_error("SYNTAX" if len(tokens) != 4 else "ARG")
        return True
    if store.room(args[0]) is None:
        emit_error("ROOM_NOT_FOUND")
        return True
    time_error = mutations.validate_interval(args[1], args[2])
    if time_error is not None:
        emit_error(time_error)
        return True
    selected = query.query_bookings(store, args[0], args[1], args[2])
    for line in query.format_query(selected):
        print(line)
    return True


def run():
    store = Store()
    undo_stack = history.History()
    for raw_line in sys.stdin:
        tokens = parser.tokenize(raw_line)
        if tokens is None:
            continue
        if not dispatch(store, undo_stack, tokens):
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
