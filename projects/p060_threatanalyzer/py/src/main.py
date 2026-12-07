"""ThreatAnalyzer stdin-to-stdout command loop and top-level router."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store


def handle(command, args, store, history):
    if command == "STATS":
        return analytics.stats(store, args)
    if command == "LIST":
        return query.list_threats(store, args)
    if command == "RANK":
        return ranking.rank(store, args)
    response = mutations.dispatch(store, history, command, args)
    if response is not None:
        return [response]
    return ["ERR UNKNOWN_CMD"]


def execute(line, store, history):
    tokens = parser.tokenize(line)
    if not tokens:
        return []
    command = tokens[0]
    args = tokens[1:]
    if command == "QUIT":
        if args:
            return ["ERR ARGS"]
        return None
    return handle(command, args, store, history)


def run():
    store = Store()
    history = History()
    for raw_line in sys.stdin:
        line = raw_line.rstrip("\n")
        if not line.strip():
            continue
        result = execute(line, store, history)
        if result is None:
            break
        for output_line in result:
            print(output_line)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
