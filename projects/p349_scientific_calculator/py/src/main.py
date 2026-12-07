import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store


def handle(command, rest, store, history):
    if command == "SET":
        name, expression = parser.split_first(rest)
        if not name or not expression:
            return "ERR BAD_ARGS"
        if not parser.valid_name(name):
            return "ERR BAD_NAME"
        return mutations.cmd_set(store, history, name, expression)
    if command == "DEL":
        name, tail = parser.split_first(rest)
        if not name or tail:
            return "ERR BAD_ARGS"
        if not parser.valid_name(name):
            return "ERR BAD_NAME"
        return mutations.cmd_delete(store, history, name)
    if command == "GET":
        name, tail = parser.split_first(rest)
        if not name or tail:
            return "ERR BAD_ARGS"
        if not parser.valid_name(name):
            return "ERR BAD_NAME"
        return query.cmd_get(store, name)
    if command == "EVAL":
        if not rest:
            return "ERR BAD_ARGS"
        return mutations.cmd_eval(store, rest)
    if command == "STATS":
        if rest:
            return "ERR BAD_ARGS"
        return analytics.cmd_stats(store)
    if command == "TOP":
        limit = parser.parse_count(rest)
        if limit < 0:
            return "ERR BAD_ARG"
        return ranking.cmd_top(store, limit)
    if command == "UNDO":
        if rest:
            return "ERR BAD_ARGS"
        if not history.undo(store):
            return "ERR NO_HISTORY"
        return "UNDO OK"
    return "ERR BAD_CMD"


def run():
    store = Store()
    history = History()
    for raw in sys.stdin.read().splitlines():
        if not raw.strip():
            continue
        command, rest = parser.split_command(raw)
        if command == "QUIT":
            break
        print(handle(command, rest, store, history))


if __name__ == "__main__":
    run()
